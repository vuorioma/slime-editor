using Godot;

namespace Mandelbox.Template.Scenes.World;

/// <summary>
/// The player: a character body moved with WASD (Space jumps), in one of four
/// movement modes, switched with F1-F4:
/// <list type="bullet">
/// <item>F1, first person: the camera is the player's eyes.</item>
/// <item>F2, third person: the camera orbits behind the player, pulled in when a wall is in the way.
/// The avatar turns to face where it walks.</item>
/// <item>F3, free fly: the camera flies on its own (WASD, Space up, Ctrl down, Shift faster)
/// and the body stays where it was.</item>
/// <item>F4, Source: first person with Source-engine style movement (ported from
/// <c>source_controller.gd</c>): ground friction, air strafing up to a speed cap, so
/// bunny hopping and strafe jumping build speed; holding Space hops on landing; steep
/// walls can be surfed. Shift sprints.</item>
/// </list>
/// Mouse to look; Esc releases the mouse and clicking captures it again.
/// Keys are read by physical position, so WASD works on any keyboard layout.
/// Falling out of the world puts the player back at the spawn point.
/// <para>
/// The body moves in physics ticks and is drawn interpolated between them.
/// The camera is top-level and placed every rendered frame from the body's
/// interpolated position and the latest mouse yaw and pitch, so looking around
/// never waits for a physics tick. The body itself never rotates; movement is
/// relative to the camera's yaw. <c>SdfWorld</c> draws the avatar from
/// <see cref="AvatarTransform"/> while <see cref="AvatarVisible"/>.
/// </para>
/// </summary>
public partial class Player : CharacterBody3D
{
    public enum MovementMode
    {
        FirstPerson,
        ThirdPerson,
        FreeFly,
        Source,
    }

    [Export]
    public float WalkSpeed { get; set; } = 5f;

    /// <summary>m/s² while speeding up on the ground: 50 reaches walking speed in 0.1 s.</summary>
    [Export]
    public float Acceleration { get; set; } = 50f;

    /// <summary>m/s² while slowing down on the ground (no key held, or turning).</summary>
    [Export]
    public float Deceleration { get; set; } = 60f;

    /// <summary>Fraction of <see cref="Acceleration"/> and <see cref="Deceleration"/> available in the air.</summary>
    [Export]
    public float AirControl { get; set; } = 0.3f;

    [Export]
    public float JumpVelocity { get; set; } = 4.5f;

    /// <summary>Radians turned per pixel of mouse movement.</summary>
    [Export]
    public float MouseSensitivity { get; set; } = 0.002f;

    /// <summary>How far behind the player's eyes the third-person camera sits, when nothing is in the way.</summary>
    [Export]
    public float ThirdPersonDistance { get; set; } = 3.5f;

    /// <summary>Free-fly speed in m/s; Shift triples it.</summary>
    [Export]
    public float FlySpeed { get; set; } = 6f;

    /// <summary>Source movement: jump speed in m/s.</summary>
    [Export]
    public float SourceJumpVelocity { get; set; } = 6f;

    /// <summary>Source movement: holding Space jumps again on every landing.</summary>
    [Export]
    public bool SourceAutoBhop { get; set; } = true;

    /// <summary>Source movement: ground speed in m/s, and with Shift held.</summary>
    [Export]
    public float SourceWalkSpeed { get; set; } = 7f;

    [Export]
    public float SourceSprintSpeed { get; set; } = 8.5f;

    /// <summary>Source movement: ground acceleration, as a multiple of the move speed per second.</summary>
    [Export]
    public float SourceGroundAccel { get; set; } = 14f;

    /// <summary>Source movement: friction works on at least this speed, so slow movement stops quickly.</summary>
    [Export]
    public float SourceGroundDecel { get; set; } = 10f;

    [Export]
    public float SourceGroundFriction { get; set; } = 6f;

    /// <summary>
    /// Source movement: the most speed air strafing adds along the wish direction. It caps the
    /// speed along the input, not the total, so turning while strafing keeps adding speed.
    /// </summary>
    [Export]
    public float SourceAirCap { get; set; } = 0.85f;

    [Export]
    public float SourceAirAccel { get; set; } = 800f;

    [Export]
    public float SourceAirMoveSpeed { get; set; } = 2222500f;

    [Export]
    public bool CaptureMouseOnStart { get; set; } = true;

    [Export]
    public float RespawnHeight { get; set; } = -20f;

    public MovementMode Mode { get; private set; } = MovementMode.FirstPerson;

    /// <summary>Whether the avatar should be drawn (not in the first-person modes, where the camera is inside it).</summary>
    public bool AvatarVisible => Mode is not (MovementMode.FirstPerson or MovementMode.Source);

    /// <summary>Where to draw the avatar: at the body's interpolated position, turned to face <see cref="_bodyYaw"/>.</summary>
    public Transform3D AvatarTransform => new(new Basis(Vector3.Up, _bodyYaw), GetGlobalTransformInterpolated().Origin);

    public Camera3D Camera => _camera;

    private Camera3D _camera = null!;
    private Vector3 _eyeOffset;
    private float _yaw;
    private float _pitch;
    private float _bodyYaw;
    private Vector3 _flyPosition;
    private float _gravity;
    private Vector3 _spawn;
    private float _spawnYaw;
    private bool _jumpHeld;

    public override void _Ready()
    {
        _camera = GetNode<Camera3D>("Camera3D");
        _eyeOffset = _camera.Position;
        _pitch = _camera.Rotation.X;
        _yaw = _bodyYaw = Rotation.Y;
        Rotation = Vector3.Zero;
        _camera.TopLevel = true;
        _camera.PhysicsInterpolationMode = PhysicsInterpolationModeEnum.Off;

        _gravity = (float)ProjectSettings.GetSetting("physics/3d/default_gravity");
        _spawn = GlobalPosition;
        _spawnYaw = _yaw;
        if (CaptureMouseOnStart)
        {
            Input.MouseMode = Input.MouseModeEnum.Captured;
        }
    }

    /// <summary>Moves the player to <paramref name="position"/> facing <paramref name="yawDegrees"/>, and makes that the respawn point.</summary>
    public void Teleport(Vector3 position, float yawDegrees)
    {
        _spawn = position;
        _spawnYaw = Mathf.DegToRad(yawDegrees);
        GlobalPosition = position;
        Velocity = Vector3.Zero;
        _yaw = _bodyYaw = _spawnYaw;
        _pitch = 0;
        MotionMode = MotionModeEnum.Grounded;
        ResetPhysicsInterpolation();
        if (Mode == MovementMode.FreeFly)
        {
            SetMode(MovementMode.FirstPerson);
        }
    }

    public void SetMode(MovementMode mode)
    {
        if (mode == MovementMode.FreeFly && Mode != MovementMode.FreeFly)
        {
            _flyPosition = _camera.GlobalPosition;
        }
        // Surfing in Source movement can leave the body floating; the other modes need floors.
        MotionMode = MotionModeEnum.Grounded;
        Mode = mode;
    }

    public override void _UnhandledInput(InputEvent @event)
    {
        switch (@event)
        {
            case InputEventMouseMotion motion when Input.MouseMode == Input.MouseModeEnum.Captured:
                _yaw -= motion.Relative.X * MouseSensitivity;
                _pitch = Mathf.Clamp(_pitch - motion.Relative.Y * MouseSensitivity, -1.5f, 1.5f);
                break;
            case InputEventKey { Pressed: true, Echo: false, PhysicalKeycode: Key.F1 }:
                SetMode(MovementMode.FirstPerson);
                break;
            case InputEventKey { Pressed: true, Echo: false, PhysicalKeycode: Key.F2 }:
                SetMode(MovementMode.ThirdPerson);
                break;
            case InputEventKey { Pressed: true, Echo: false, PhysicalKeycode: Key.F3 }:
                SetMode(MovementMode.FreeFly);
                break;
            case InputEventKey { Pressed: true, Echo: false, PhysicalKeycode: Key.F4 }:
                SetMode(MovementMode.Source);
                break;
            case InputEventKey { Pressed: true, PhysicalKeycode: Key.Escape }:
                Input.MouseMode = Input.MouseModeEnum.Visible;
                break;
            case InputEventMouseButton { Pressed: true }:
                Input.MouseMode = Input.MouseModeEnum.Captured;
                break;
        }
    }

    public override void _Process(double delta)
    {
        var look = Basis.FromEuler(new Vector3(_pitch, _yaw, 0));
        var eyes = GetGlobalTransformInterpolated().Origin + _eyeOffset;
        switch (Mode)
        {
            case MovementMode.FirstPerson or MovementMode.Source:
                _bodyYaw = _yaw;
                _camera.GlobalTransform = new Transform3D(look, eyes);
                break;
            case MovementMode.ThirdPerson:
                var walk = new Vector2(Velocity.X, Velocity.Z);
                if (walk.Length() > 0.5f)
                {
                    // Face the walking direction (forward is -Z, so the yaw of velocity v is atan2(-v.x, -v.z)).
                    var target = Mathf.Atan2(-walk.X, -walk.Y);
                    _bodyYaw = Mathf.LerpAngle(_bodyYaw, target, 1 - Mathf.Exp(-12 * (float)delta));
                }
                _camera.GlobalTransform = new Transform3D(look, ThirdPersonCameraPosition(eyes, look));
                break;
            case MovementMode.FreeFly:
                var input = new Vector3(Axis(Key.A, Key.D), Axis(Key.Ctrl, Key.Space), Axis(Key.W, Key.S));
                var speed = FlySpeed * (Input.IsPhysicalKeyPressed(Key.Shift) ? 3 : 1);
                _flyPosition += look * input.Normalized() * speed * (float)delta;
                _camera.GlobalTransform = new Transform3D(look, _flyPosition);
                break;
        }
    }

    /// <summary>Behind the eyes along the view direction, pulled in to just short of anything solid in between.</summary>
    private Vector3 ThirdPersonCameraPosition(Vector3 eyes, Basis look)
    {
        var wanted = eyes + look.Z * ThirdPersonDistance;
        var query = PhysicsRayQueryParameters3D.Create(eyes, wanted, exclude: new Godot.Collections.Array<Rid> { GetRid() });
        var hit = GetWorld3D().DirectSpaceState.IntersectRay(query);
        if (hit.Count == 0)
        {
            return wanted;
        }
        var point = (Vector3)hit["position"];
        return point - look.Z * 0.2f;
    }

    public override void _PhysicsProcess(double delta)
    {
        var dt = (float)delta;
        if (Mode == MovementMode.Source)
        {
            SourceMove(dt);
        }
        else
        {
            Walk(dt);
        }
        MoveAndSlide();

        if (GlobalPosition.Y < RespawnHeight)
        {
            Teleport(_spawn, Mathf.RadToDeg(_spawnYaw));
        }
    }

    /// <summary>The first-person, third-person and free-fly movement: steady acceleration toward the input direction.</summary>
    private void Walk(float dt)
    {
        var velocity = Velocity;
        var walking = Mode != MovementMode.FreeFly;
        if (!IsOnFloor())
        {
            velocity.Y -= _gravity * dt;
        }
        else if (walking && Input.IsPhysicalKeyPressed(Key.Space))
        {
            velocity.Y = JumpVelocity;
        }

        var input = walking ? new Vector3(Axis(Key.A, Key.D), 0, Axis(Key.W, Key.S)).Normalized() : Vector3.Zero;
        var target = new Basis(Vector3.Up, _yaw) * input * WalkSpeed;
        var horizontal = new Vector3(velocity.X, 0, velocity.Z);
        var speedingUp = input != Vector3.Zero && horizontal.Dot(target) >= 0;
        var rate = (speedingUp ? Acceleration : Deceleration) * (IsOnFloor() ? 1f : AirControl);
        horizontal = horizontal.MoveToward(target, rate * dt);
        velocity.X = horizontal.X;
        velocity.Z = horizontal.Z;
        Velocity = velocity;
    }

    /// <summary>Source movement (ported from <c>source_controller.gd</c>): ground physics on the floor, air physics off it.</summary>
    private void SourceMove(float dt)
    {
        var input = new Vector3(Axis(Key.A, Key.D), 0, Axis(Key.W, Key.S)).Normalized();
        var wishDir = new Basis(Vector3.Up, _yaw) * input;
        var jump = Input.IsPhysicalKeyPressed(Key.Space);
        var jumpPressed = jump && !_jumpHeld;
        _jumpHeld = jump;
        if (IsOnFloor())
        {
            if (jumpPressed || (SourceAutoBhop && jump))
            {
                var velocity = Velocity;
                velocity.Y = SourceJumpVelocity;
                Velocity = velocity;
            }
            SourceGroundPhysics(wishDir, dt);
        }
        else
        {
            SourceAirPhysics(wishDir, dt);
        }
    }

    /// <summary>Accelerates toward the move speed along the wish direction, then applies friction.</summary>
    private void SourceGroundPhysics(Vector3 wishDir, float dt)
    {
        var speed = Input.IsPhysicalKeyPressed(Key.Shift) ? SourceSprintSpeed : SourceWalkSpeed;
        var velocity = Velocity;
        var addSpeed = speed - velocity.Dot(wishDir);
        if (addSpeed > 0)
        {
            velocity += Mathf.Min(SourceGroundAccel * dt * speed, addSpeed) * wishDir;
        }
        var length = velocity.Length();
        var drop = Mathf.Max(length, SourceGroundDecel) * SourceGroundFriction * dt;
        var scale = Mathf.Max(length - drop, 0);
        if (length > 0)
        {
            scale /= length;
        }
        Velocity = velocity * scale;
    }

    /// <summary>
    /// Gravity, plus speed along the wish direction up to <see cref="SourceAirCap"/> (air strafing).
    /// Touching a steep wall lets the body float along it (surfing); a walkable one grounds it again.
    /// </summary>
    private void SourceAirPhysics(Vector3 wishDir, float dt)
    {
        var velocity = Velocity;
        velocity.Y -= _gravity * dt;
        var addSpeed = Mathf.Min((SourceAirMoveSpeed * wishDir).Length(), SourceAirCap) - velocity.Dot(wishDir);
        if (addSpeed > 0)
        {
            velocity += Mathf.Min(SourceAirAccel * SourceAirMoveSpeed * dt, addSpeed) * wishDir;
        }
        Velocity = velocity;
        if (IsOnWall())
        {
            var normal = GetWallNormal();
            MotionMode = IsTooSteep(normal) ? MotionModeEnum.Floating : MotionModeEnum.Grounded;
            ClipVelocity(normal);
        }
    }

    /// <summary>Removes the part of the velocity going into a surface with <paramref name="normal"/>.</summary>
    private void ClipVelocity(Vector3 normal)
    {
        var backoff = Velocity.Dot(normal);
        if (backoff < 0)
        {
            Velocity -= normal * backoff;
        }
    }

    /// <summary>Steeper than 45 degrees: too steep to stand on.</summary>
    private static bool IsTooSteep(Vector3 normal) => normal.Dot(Vector3.Up) < 0.70710678118f;

    private static float Axis(Key negative, Key positive) =>
        (Input.IsPhysicalKeyPressed(positive) ? 1f : 0f) - (Input.IsPhysicalKeyPressed(negative) ? 1f : 0f);
}
