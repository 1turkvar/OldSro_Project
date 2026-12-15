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
    float visibility : FOG;
};

LitVertex StaticInstance(float4 pos : POSITION, float3 normal : NORMAL, float2 uv : TEXCOORD0,
                         float4 x : TEXCOORD1, float4 y : TEXCOORD2, float4 z : TEXCOORD3,
                         float4 w : TEXCOORD4, float4 viewZ : TEXCOORD5,
                         float4 light : TEXCOORD6, float4 ambient : TEXCOORD7)
{
    LitVertex o;
    o.position = float4(dot(pos,x), dot(pos,y), dot(pos,z), dot(pos,w));
    o.color = saturate(float4(ambient.xyz, 1) + diffuse * max(dot(normal, light.xyz), 0));
    o.uv = uv;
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
    return tex2Dlod(poseTexture,float4((row+0.5)/256.0,(actor+0.5)/16.0,0,0));
}
#define SkinInstance TextureSkinInstance
#else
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
                       float4 light : TEXCOORD6, float4 ambient : TEXCOORD7)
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
    return StaticInstance(p,n,uv,x,y,z,w,viewZ,light,ambient);
}

LitVertex GlyphInstance(float2 corner : POSITION, float4 bounds : TEXCOORD0,
                        float4 atlas : TEXCOORD1, float4 tint : COLOR0)
{
    LitVertex o;
    float2 pixel = lerp(bounds.xy, bounds.zw, corner);
    o.position = float4(pixel * mode.xy + float2(-1,1), mode.z, 1);
    o.uv = lerp(atlas.xy, atlas.zw, corner);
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

float4 GlyphPixel(float4 color : COLOR0, float2 uv : TEXCOORD0) : COLOR0
{
    return tex2D(atlasTex, uv) * color;
}
#endif
