// D3D9 stream 0 is shared. Stream 1 advances once per instance.
// The legacy texture stages and alpha/depth tests remain active.
float4 mode : register(c0);
float4 diffuse : register(c11);
float4 fog : register(c16);
float4 heightFog : register(c22);

struct LitVertex
{
    float4 position : POSITION;
    float4 color : COLOR0;
    float2 uv : TEXCOORD0;
    float2 baseUV : TEXCOORD1;
    float visibility : FOG;
#ifdef ENV_SKIN
    float4 factor : COLOR1;
#endif
};

LitVertex StaticInstance(float4 pos : POSITION, float3 normal : NORMAL, float2 uv : TEXCOORD0,
                         float4 x : TEXCOORD1, float4 y : TEXCOORD2, float4 z : TEXCOORD3,
                         float4 w : TEXCOORD4, float4 viewZ : TEXCOORD5,
                         float4 light : TEXCOORD6, float4 ambient : TEXCOORD7)
{
    LitVertex o;
    o.position = float4(dot(pos,x), dot(pos,y), dot(pos,z), dot(pos,w));
    o.color = saturate(float4(ambient.xyz, 1) + diffuse * max(dot(normal, light.xyz), 0));
    o.uv = o.baseUV = uv;
#ifdef ENV_SKIN
    o.factor = 1;
#endif
    float depth = dot(pos, viewZ);
    float density = depth * fog.w;
    float distanceFog = mode.x ? exp2(-density * density) : (fog.y - depth) * fog.z;
    float altitude = abs(pos.y + light.w - heightFog.x) - heightFog.y;
    float vertical = 1 - altitude * heightFog.w * heightFog.z;
    o.visibility = saturate(mode.y ? min(distanceFog, vertical) : distanceFog);
    return o;
}

// RGB declaration swizzles packed byte slots. Slot zero is the identity matrix.
#ifdef TEXTURE_POSE
sampler2D poseTexture : register(s0);
float4 PoseRow(int row, float actor)
{
#ifdef CYCLE_POSE
    // Two 4-bit page indices and a fractional time. Half range prevents carry at t=1.
    float pair = floor(actor);
    float first = floor(pair / 16.0);
    float second = pair - first * 16.0;
    float u = (row + 0.5) / 256.0;
    float4 a = tex2Dlod(poseTexture,float4(u,(first+0.5)/16.0,0,0));
    float4 b = tex2Dlod(poseTexture,float4(u,(second+0.5)/16.0,0,0));
    return lerp(a,b,frac(actor)*2.0);
#else
    return tex2Dlod(poseTexture,float4((row+0.5)/256.0,(actor+0.5)/16.0,0,0));
#endif
}
#ifdef CYCLE_POSE
#ifdef ENV_SKIN
#define SkinInstance EnvCycleTextureSkinInstance
#else
#define SkinInstance CycleTextureSkinInstance
#endif
#elif defined(ENV_SKIN)
#define SkinInstance EnvTextureSkinInstance
#else
#define SkinInstance TextureSkinInstance
#endif
#else
#ifdef ENV_SKIN
#define SkinInstance EnvSkinInstance
#endif
float4 boneRows[216] : register(c32);
float4 PoseRow(int row, float baseRow)
{
    return boneRows[row + (int)baseRow];
}
#endif
LitVertex SkinInstance(float4 pos : POSITION, float weight : BLENDWEIGHT,
                       float4 slots : BLENDINDICES, float3 normal : NORMAL, float2 uv : TEXCOORD0,
                       float4 x : TEXCOORD1, float4 y : TEXCOORD2, float4 z : TEXCOORD3,
                       float4 w : TEXCOORD4, float4 viewZ : TEXCOORD5,
                       float4 light : TEXCOORD6, float4 ambient : TEXCOORD7
#ifdef ENV_SKIN
                       , float3 envX : TEXCOORD8, float3 envY : TEXCOORD9, float4 factor : COLOR0
#endif
                       )
{
    int2 idx = (int2)(slots.zy * 255.0 + 0.5) * 3;
    float4 a = lerp(PoseRow(idx.y,ambient.w),   PoseRow(idx.x,ambient.w),   weight);
    float4 b = lerp(PoseRow(idx.y+1,ambient.w), PoseRow(idx.x+1,ambient.w), weight);
    float4 c = lerp(PoseRow(idx.y+2,ambient.w), PoseRow(idx.x+2,ambient.w), weight);
    float4 p = float4(dot(pos,a), dot(pos,b), dot(pos,c), 1);
    float3 n = float3(dot(normal,a.xyz), dot(normal,b.xyz), dot(normal,c.xyz));
    n *= rsqrt(max(dot(n,n), 1e-12));
    // vss2 linear height fog uses the unposed height, exponential uses the posed height.
    if (!mode.x)
        light.w += pos.y - p.y;
    LitVertex result = StaticInstance(p,n,uv,x,y,z,w,viewZ,light,ambient);
#ifdef ENV_SKIN
    // vss2 SPEC: normalized skinned normal, no world translation.
    result.uv = float2(dot(n,envX), dot(n,envY)) + 0.5;
    result.factor = factor;
#else
    // Equipment uses the original two texture stages. The pulse replaces
    // TFACTOR via diffuse, leaving stage 1 on the unmodified mesh UV.
    if (mode.z > 0.5)
    {
        result.uv = uv + light.xy;
        result.color = float4(ambient.xyz, 1);
    }
#endif
    return result;
}

LitVertex GlyphInstance(float2 corner : POSITION, float4 bounds : TEXCOORD0,
                        float4 atlas : TEXCOORD1, float4 tint : COLOR0, float2 depthPage : TEXCOORD2)
{
    LitVertex o;
    float2 pixel = lerp(bounds.xy, bounds.zw, corner);
    o.position = float4(pixel * mode.xy + float2(-1,1), depthPage.x, 1);
    o.uv = lerp(atlas.xy, atlas.zw, corner);
    o.baseUV = depthPage.yy;
#ifdef ENV_SKIN
    o.factor = 1;
#endif
    o.color = tint;
    o.visibility = 1;
    return o;
}

#ifndef TEXTURE_POSE
sampler2D atlasTex : register(s0);
float4 fogColor : register(c0); // rgb = fog colour, a = fog enable
float4 texMode  : register(c1); // x = textured (0 or 1), y = modulate scale (1 or 2)

float4 StaticPixel(float4 color : COLOR0, float2 uv : TEXCOORD0, float visibility : FOG) : COLOR0
{
    float4 outColor = color;
    if (texMode.x > 0.5)
    {
        float4 tex = tex2D(atlasTex, uv);
        outColor.rgb = saturate(outColor.rgb * tex.rgb * texMode.y);
        outColor.a *= tex.a;
    }
    if (fogColor.a > 0.5)
        outColor.rgb = lerp(fogColor.rgb, outColor.rgb, saturate(visibility));
    return outColor;
}

sampler2D baseTexture : register(s1);
float4 EquipmentPixel(float4 tint : COLOR0, float2 scrollUV : TEXCOORD0,
                      float2 baseUV : TEXCOORD1, float visibility : FOG) : COLOR0
{
    float4 base = tex2D(baseTexture, baseUV);
    float3 pulse = tex2D(atlasTex, scrollUV).rgb * tint.rgb * texMode.y;
    base.rgb = saturate(base.rgb + pulse);
    if (fogColor.a > 0.5)
        base.rgb = lerp(fogColor.rgb, base.rgb, saturate(visibility));
    return base;
}

// Stage 0 is the sphere map. Stage 1 always supplies the alpha test value.
float4 EnvPixel(float4 diffuseLight : COLOR0, float4 factor : COLOR1,
                float2 sphereUV : TEXCOORD0, float2 baseUV : TEXCOORD1, float visibility : FOG) : COLOR0
{
    float3 env = tex2D(atlasTex, sphereUV).rgb;
    float4 base = tex2D(baseTexture, baseUV);
    float op = texMode.z;
    float3 rgb;
    if (op < 0.5) // ApplyPass0: MODULATEALPHA_ADDCOLOR, ADD
        rgb = base.rgb + saturate(factor.rgb + factor.a * env);
    else if (op < 1.5) // colour source, base alpha, directional lighting
    {
        float3 stage0 = saturate(env * factor.rgb * texMode.y);
        rgb = saturate(base.rgb + base.a * stage0) * diffuseLight.rgb * 2;
    }
    else if (op == 2) rgb = base.rgb;
    else if (op == 3) rgb = env;
    else if (op == 4) rgb = base.rgb * env;
    else if (op == 5) rgb = 2 * base.rgb * env;
    else if (op == 6) rgb = 4 * base.rgb * env;
    else if (op == 7) rgb = base.rgb + env;
    else if (op == 8) rgb = base.rgb + env - 0.5;
    else if (op == 9) rgb = 2 * (base.rgb + env - 0.5);
    else if (op == 10) rgb = base.rgb - env;
    else if (op == 11) rgb = base.rgb + env - base.rgb * env;
    else rgb = base.rgb + base.a * env; // MODULATEALPHA_ADDCOLOR
    base.rgb = saturate(rgb);
    if (fogColor.a > 0.5)
        base.rgb = lerp(fogColor.rgb, base.rgb, saturate(visibility));
    return base;
}

sampler2D glyphPage2 : register(s2);
sampler2D glyphPage3 : register(s3);
float4 GlyphPagesPixel(float4 color : COLOR0, float2 uv : TEXCOORD0, float2 page : TEXCOORD1) : COLOR0
{
    // Page is constant across a quad. Preserve painter order even across font atlases.
    float2 dx = ddx(uv), dy = ddy(uv);
    if (uv.x < -1.0) return color;
    [branch] if (page.x < 0.5) return tex2Dgrad(atlasTex, uv, dx, dy) * color;
    [branch] if (page.x < 1.5) return tex2Dgrad(baseTexture, uv, dx, dy) * color;
    [branch] if (page.x < 2.5) return tex2Dgrad(glyphPage2, uv, dx, dy) * color;
    return tex2Dgrad(glyphPage3, uv, dx, dy) * color;
}

float4 GlyphPixel(float4 color : COLOR0, float2 uv : TEXCOORD0) : COLOR0
{
    // Solid label background precedes its glyphs in the same instance stream.
    return uv.x < -1.0 ? color : tex2D(atlasTex, uv) * color;
}
#endif
