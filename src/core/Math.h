#pragma once

// Vector, matrix and quaternion types shared with shaders (see shaders/common/Shared.h).
// Conventions: right-handed, Y up, cameras look down -Z. Matrices are stored row-major and
// transform column vectors (v' = M * v); shaders use row-major layout and mul(M, v).

#include <cmath>
#include <cstdint>

constexpr float kPi = 3.14159265358979323846f;

constexpr float Radians(float degrees) { return degrees * (kPi / 180.0f); }

struct float2 {
    float x = 0, y = 0;
};

struct float3 {
    float x = 0, y = 0, z = 0;
};

struct float4 {
    float x = 0, y = 0, z = 0, w = 0;
};

struct quat {
    float x = 0, y = 0, z = 0, w = 1;
};

struct float4x4 {
    float m[4][4] = {};  // m[row][column]
};

inline float2 operator+(float2 a, float2 b) { return {a.x + b.x, a.y + b.y}; }
inline float2 operator-(float2 a, float2 b) { return {a.x - b.x, a.y - b.y}; }
inline float2 operator*(float2 a, float s) { return {a.x * s, a.y * s}; }
inline float Dot(float2 a, float2 b) { return a.x * b.x + a.y * b.y; }
inline float Length(float2 a) { return std::sqrt(Dot(a, a)); }

inline float3 operator+(float3 a, float3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline float3 operator-(float3 a, float3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline float3 operator-(float3 a) { return {-a.x, -a.y, -a.z}; }
inline float3 operator*(float3 a, float3 b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
inline float3 operator/(float3 a, float3 b) { return {a.x / b.x, a.y / b.y, a.z / b.z}; }
inline float3 operator*(float3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
inline float3 operator*(float s, float3 a) { return a * s; }
inline float3 operator/(float3 a, float s) { return a * (1.0f / s); }
inline float3& operator+=(float3& a, float3 b) { return a = a + b; }
inline float3& operator-=(float3& a, float3 b) { return a = a - b; }
inline bool operator==(float3 a, float3 b) { return a.x == b.x && a.y == b.y && a.z == b.z; }

inline float Dot(float3 a, float3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float3 Cross(float3 a, float3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline float Length(float3 a) { return std::sqrt(Dot(a, a)); }
inline float3 Normalize(float3 a) { return a * (1.0f / Length(a)); }
inline float3 Abs(float3 a) { return {std::fabs(a.x), std::fabs(a.y), std::fabs(a.z)}; }
inline float3 Min(float3 a, float3 b) { return {std::fmin(a.x, b.x), std::fmin(a.y, b.y), std::fmin(a.z, b.z)}; }
inline float3 Max(float3 a, float3 b) { return {std::fmax(a.x, b.x), std::fmax(a.y, b.y), std::fmax(a.z, b.z)}; }
inline float MaxComponent(float3 a) { return std::fmax(a.x, std::fmax(a.y, a.z)); }

// --- Quaternions ------------------------------------------------------------

inline quat operator*(quat a, quat b) {
    return {a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
            a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
            a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w,
            a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z};
}

inline quat AxisAngle(float3 axis, float radians) {
    float3 a = Normalize(axis) * std::sin(radians * 0.5f);
    return {a.x, a.y, a.z, std::cos(radians * 0.5f)};
}

inline quat Conjugate(quat q) { return {-q.x, -q.y, -q.z, q.w}; }

inline bool operator==(quat a, quat b) { return a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w; }

inline quat Normalize(quat q) {
    float s = 1.0f / std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    return {q.x * s, q.y * s, q.z * s, q.w * s};
}

// The shortest rotation taking unit vector from onto unit vector to.
inline quat RotationBetween(float3 from, float3 to) {
    float d = Dot(from, to);
    if (d < -0.999999f) {
        float3 axis = Cross({1, 0, 0}, from);
        if (Dot(axis, axis) < 1e-6f) axis = Cross({0, 1, 0}, from);
        return AxisAngle(axis, kPi);
    }
    float3 c = Cross(from, to);
    return Normalize(quat{c.x, c.y, c.z, 1.0f + d});
}

inline float3 Rotate(quat q, float3 v) {
    float3 u = {q.x, q.y, q.z};
    float3 t = 2.0f * Cross(u, v);
    return v + q.w * t + Cross(u, t);
}

// --- Matrices ---------------------------------------------------------------

inline float4x4 Identity() {
    float4x4 r;
    for (int i = 0; i < 4; ++i) r.m[i][i] = 1.0f;
    return r;
}

inline float4x4 operator*(const float4x4& a, const float4x4& b) {
    float4x4 r;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            for (int k = 0; k < 4; ++k) r.m[i][j] += a.m[i][k] * b.m[k][j];
    return r;
}

inline float4 operator*(const float4x4& a, float4 v) {
    auto row = [&](int i) { return a.m[i][0] * v.x + a.m[i][1] * v.y + a.m[i][2] * v.z + a.m[i][3] * v.w; };
    return {row(0), row(1), row(2), row(3)};
}

inline float3 TransformPoint(const float4x4& a, float3 p) {
    float4 r = a * float4{p.x, p.y, p.z, 1.0f};
    return {r.x / r.w, r.y / r.w, r.z / r.w};
}

inline float4x4 Transpose(const float4x4& a) {
    float4x4 r;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) r.m[i][j] = a.m[j][i];
    return r;
}

inline float4x4 Translation(float3 t) {
    float4x4 r = Identity();
    r.m[0][3] = t.x;
    r.m[1][3] = t.y;
    r.m[2][3] = t.z;
    return r;
}

inline float4x4 RotationMatrix(quat q) {
    float xx = q.x * q.x, yy = q.y * q.y, zz = q.z * q.z;
    float xy = q.x * q.y, xz = q.x * q.z, yz = q.y * q.z;
    float wx = q.w * q.x, wy = q.w * q.y, wz = q.w * q.z;
    float4x4 r = Identity();
    r.m[0][0] = 1 - 2 * (yy + zz), r.m[0][1] = 2 * (xy - wz), r.m[0][2] = 2 * (xz + wy);
    r.m[1][0] = 2 * (xy + wz), r.m[1][1] = 1 - 2 * (xx + zz), r.m[1][2] = 2 * (yz - wx);
    r.m[2][0] = 2 * (xz - wy), r.m[2][1] = 2 * (yz + wx), r.m[2][2] = 1 - 2 * (xx + yy);
    return r;
}

// General 4x4 inverse by cofactors. Returns the zero matrix for a singular input.
float4x4 Inverse(const float4x4& a);

// Right-handed perspective with reversed Z and an infinite far plane:
// view-space z = -nearZ maps to depth 1, z -> -infinity maps to depth 0.
inline float4x4 PerspectiveReverseZ(float fovY, float aspect, float nearZ) {
    float f = 1.0f / std::tan(fovY * 0.5f);
    float4x4 r;
    r.m[0][0] = f / aspect;
    r.m[1][1] = f;
    r.m[2][3] = nearZ;
    r.m[3][2] = -1.0f;
    return r;
}
