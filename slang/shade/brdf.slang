// Metallic-roughness BRDF (GGX specular, Lambert diffuse).
//
// Light values follow the sdf-demo convention: a light of color c on a white diffuse surface
// facing it reflects c. So the BRDF here is pi times the usual one, and lights carry no 1/pi.

// The surface properties at a point, after textures and material blending.
public struct Surface {
    public float3 baseColor;
    public float metallic;
    public float roughness;
    public float occlusion;  // ambient occlusion from the ORM map: 1 for none
    public float3 normal;    // shading normal, in the space the material was sampled in
    public float3 emissive;
    public float3 transmission;  // the share of the light that is not reflected that passes through (GpuMaterial)
    public float3 absorption;    // per meter inside

    public static Surface zero() {
        Surface s;
        s.baseColor = 0;
        s.metallic = 0;
        s.roughness = 0;
        s.occlusion = 0;
        s.normal = 0;
        s.emissive = 0;
        s.transmission = 0;
        s.absorption = 0;
        return s;
    }

    [mutating]
    public void addWeighted(Surface other, float weight) {
        baseColor += other.baseColor * weight;
        metallic += other.metallic * weight;
        roughness += other.roughness * weight;
        occlusion += other.occlusion * weight;
        normal += other.normal * weight;
        emissive += other.emissive * weight;
        transmission += other.transmission * weight;
        absorption += other.absorption * weight;
    }

    public float3 diffuseColor() { return baseColor * (1.0 - metallic); }
    public float3 f0() { return lerp(float3(0.04), baseColor, metallic); }
}

static const float kPi = 3.14159265;

float3 fresnelSchlick(float3 f0, float cosTheta) {
    return f0 + (1.0 - f0) * pow(1.0 - cosTheta, 5.0);
}

// Light reflected towards v from light arriving along l, times n.l.
public float3 evalBrdf(Surface s, float3 n, float3 v, float3 l) {
    float ndl = saturate(dot(n, l));
    if (ndl <= 0.0) return 0;
    float ndv = max(dot(n, v), 1e-4);
    float3 h = normalize(v + l);
    float ndh = saturate(dot(n, h));
    float vdh = saturate(dot(v, h));

    float a = max(s.roughness * s.roughness, 0.002);
    float a2 = a * a;
    float d = a2 / (kPi * pow(ndh * ndh * (a2 - 1.0) + 1.0, 2.0));
    // Height-correlated Smith visibility.
    float vis = 0.5 / (ndl * sqrt(ndv * ndv * (1.0 - a2) + a2) + ndv * sqrt(ndl * ndl * (1.0 - a2) + a2));
    float3 f = fresnelSchlick(s.f0(), vdh);

    return (s.diffuseColor() * (1.0 - f) + kPi * d * vis * f) * ndl;
}

// Split-sum environment BRDF, analytic fit (Karis, "Physically Based Shading on Mobile").
public float3 envBrdf(Surface s, float ndv) {
    const float4 c0 = float4(-1.0, -0.0275, -0.572, 0.022);
    const float4 c1 = float4(1.0, 0.0425, 1.04, -0.04);
    float4 r = s.roughness * c0 + c1;
    float a004 = min(r.x * r.x, exp2(-9.28 * ndv)) * r.x + r.y;
    float2 ab = float2(-1.04, 1.04) * a004 + r.zw;
    return s.f0() * ab.x + ab.y;
}
