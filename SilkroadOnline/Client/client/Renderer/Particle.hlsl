// Row vectors, matching the fixed function world/view/projection transforms.
row_major float4x4 transform : register(c0);
sampler2D sprite : register(s0);
struct Varying {
    float4 position : POSITION;
    float2 uv : TEXCOORD0;
    float4 tint : COLOR0;
    float3 combine : TEXCOORD1;
};

Varying ParticleInstance(float2 corner : POSITION, float4 originAge : TEXCOORD0,
    float4 velocityLife : TEXCOORD1, float4 rightStart : TEXCOORD2,
    float4 upEnd : TEXCOORD3, float4 rect : TEXCOORD4,
    float4 startColor : COLOR0, float4 endColor : COLOR1, float4 effect : TEXCOORD5)
{
    Varying o;
    float age = originAge.w;
    float life = velocityLife.w;
    float3 p = originAge.xyz;
    o.combine = float3(1, 0, 1);
    if (effect.x > 0) {
        // Age counts integration steps since the last change of direction.
        p += velocityLife.xyz * age;
        p += (corner.x - 0.5) * rightStart.xyz + (0.5 - corner.y) * upEnd.xyz;
        o.uv = rect.xy + corner * rect.zw;
        o.tint = startColor;
        float alphaScale = 1.0;
        if (effect.y > 255.0)
            alphaScale = effect.y - 255.0;
        else if (effect.y < 255.0)
            o.tint.a = floor(floor(startColor.a * 255 + 0.5) * effect.y / 256) / 255;
        o.combine = float3(effect.zw, alphaScale);
    } else if (life < 0) {
        // Collision-controlled rain. Indices 0,1,2 select top, right, left.
        float side = corner.x - 2 * corner.y;
        p += velocityLife.xyz * (age * age);
        p += rightStart.xyz * side + upEnd.xyz * (1 - corner.x);
        o.uv = float2(0.5 + 0.2 * side, corner.x);
        o.tint = startColor;
    } else {
        float t = saturate(age / max(life, 0.000001));
        float scale = lerp(rightStart.w, upEnd.w, t);
        p += velocityLife.xyz * age;
        p += ((corner.x - 0.5) * rightStart.xyz + (0.5 - corner.y) * upEnd.xyz) * scale;
        o.uv = rect.xy + corner * rect.zw;
        o.tint = lerp(startColor, endColor, t);
        if (endColor.a < startColor.a)
            o.tint.a = ceil(o.tint.a * 255.0) / 255.0;
    }
    o.position = mul(float4(p, 1), transform);
    if (age < 0 || (life >= 0 && (life == 0 || age > life)))
        o.position = float4(2,2,2,1);
    return o;
}

float4 ParticlePixel(Varying input) : COLOR0
{
    float4 texel = tex2D(sprite, input.uv);
    float4 result = texel * input.tint;
    result.rgb = saturate(result.rgb * input.combine.x + (texel.rgb + input.tint.rgb) * input.combine.y);
    result.a = saturate(result.a * input.combine.z);
    return result;
}
