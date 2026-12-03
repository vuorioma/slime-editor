// The desert's noise and its ground's height, shared by its shapes. examples/desert/Terrain.h has the same math in C++,
// which places the Objects on the ground: a change here goes there too.
//
// Value noise of x and z: a hash of each lattice corner gives a value in [-1, 1], blended with smoothstep curves.
// Octaves double the frequency and halve the weight, and the sum is divided by the total weight: in [-1, 1].
import sdf;

public float desertLattice(int x, int z) {
    uint h = uint(x) * 374761393u + uint(z) * 668265263u;
    h = (h ^ (h >> 13u)) * 1274126177u;
    h ^= h >> 16u;
    return float(h & 16777215u) / 8388607.5 - 1.0;
}

[Differentiable]
public float desertNoise(float x, float z) {
    float fx = floor(x), fz = floor(z);
    int ix = int(fx), iz = int(fz);
    float u = x - fx, v = z - fz;
    float su = u * u * (3.0 - 2.0 * u), sv = v * v * (3.0 - 2.0 * v);
    float c00 = desertLattice(ix, iz), c10 = desertLattice(ix + 1, iz);
    float c01 = desertLattice(ix, iz + 1), c11 = desertLattice(ix + 1, iz + 1);
    float low = c00 + (c10 - c00) * su;
    float high = c01 + (c11 - c01) * su;
    return low + (high - low) * sv;
}

[Differentiable]
public float desertFractal(float x, float z, no_diff float frequency, no_diff uint octaves) {
    float sum = 0.0, weight = 0.0, amplitude = 1.0;
    float fx = x * frequency, fz = z * frequency;
    [MaxIters(4)]
    for (uint i = 0; i < octaves; ++i) {
        sum += amplitude * desertNoise(fx, fz);
        weight += amplitude;
        amplitude *= 0.5;
        fx *= 2.0;
        fz *= 2.0;
    }
    return sum / weight;
}

[Differentiable]
public float desertSmooth(float t) {
    t = clamp(t, 0.0, 1.0);
    return t * t * (3.0 - 2.0 * t);
}

// How much of a dune field the ground at (x, z) is in: 0 on the flat hardpan between fields, 1 in the dunes.
[Differentiable]
public float desertDuneField(float x, float z) {
    return desertSmooth((desertFractal(x - 4100, z + 2300, 1.0 / 3000, 2) + 0.15) / 0.5);
}

// The ground's height at (x, z), in meters: broad swells, then in the dune fields long dunes across the wind (gentle on
// the windward side, steep on the lee, their crests bent by noise), and short ones across those. Its steepest slope is
// about 0.95: the lee faces at 35 degrees, and the rest on top.
[Differentiable]
public float desertHeight(float x, float z) {
    float swell = 45.0 * desertFractal(x + 1700, z - 900, 1.0 / 5000, 3);
    float field = desertDuneField(x, z);

    // The wind blows along (kCos, kSin): the long dunes' crests run across it, 220 m apart.
    const float kCos = 0.94, kSin = 0.34;
    float u = (x * kCos + z * kSin) / 220.0 + 0.5 * desertFractal(x, z, 1.0 / 1100, 2);
    float f = u - floor(u);
    float profile = f < 0.78 ? desertSmooth(f / 0.78) : 1.0 - desertSmooth((f - 0.78) / 0.22);
    float dunes = 16.0 * field * (0.65 + 0.35 * desertFractal(x + 300, z + 800, 1.0 / 1600, 2)) * profile;

    float v = (z * kCos - x * kSin) / 38.0 + 0.4 * desertFractal(x - 50, z + 70, 1.0 / 300, 2);
    float small = 1.6 * (0.3 + 0.7 * field) * (0.5 - 0.5 * cos(6.28318531 * v));
    return swell + dunes + small;
}
