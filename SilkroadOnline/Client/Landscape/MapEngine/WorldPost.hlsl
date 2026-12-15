// D3D9 ps_3_0. Rebuild the embedded bytecode with CompileWorldPost.ps1.
sampler2D source : register(s0);
sampler2D bloom : register(s1);
float4 stepUV : register(c0);  // source texel or blur axis
float4 settings : register(c1); // threshold, intensity, FXAA, unused

float luma(float3 c)
{
    return dot(c, float3(0.299, 0.587, 0.114));
}

float4 Bright(float2 uv : TEXCOORD0) : COLOR0
{
    float2 d = stepUV.xy;
    float3 c = (tex2D(source, uv + d).rgb + tex2D(source, uv - d).rgb +
                tex2D(source, uv + float2(d.x,-d.y)).rgb +
                tex2D(source, uv + float2(-d.x,d.y)).rgb) * 0.25;
    float peak = max(max(c.r, c.g), c.b);
    float knee = 0.12;
    float soft = clamp(peak - settings.x + knee, 0.0, 2.0 * knee);
    float excess = max(peak - settings.x, soft * soft / (4.0 * knee));
    return float4(c * (excess / max(peak, 0.001)), 1.0);
}

float4 Blur(float2 uv : TEXCOORD0) : COLOR0
{
    // Two pairs of bilinear samples cover the eight off-centre Gaussian taps.
    float2 a = stepUV.xy * 1.384615;
    float2 b = stepUV.xy * 3.230769;
    return tex2D(source, uv) * 0.227027 +
           (tex2D(source, uv - a) + tex2D(source, uv + a)) * 0.316216 +
           (tex2D(source, uv - b) + tex2D(source, uv + b)) * 0.070270;
}

float3 FilterEdge(float2 uv, float3 centre)
{
    float2 d = stepUV.xy;
    float nw = luma(tex2D(source, uv - d).rgb);
    float ne = luma(tex2D(source, uv + float2(d.x,-d.y)).rgb);
    float sw = luma(tex2D(source, uv + float2(-d.x,d.y)).rgb);
    float se = luma(tex2D(source, uv + d).rgb);
    float mid = luma(centre);
    float hi = max(mid, max(max(nw, ne), max(sw, se)));
    float lo = min(mid, min(min(nw, ne), min(sw, se)));
    [branch] if (hi - lo < max(0.03125, hi * 0.125))
        return centre;

    float2 dir = float2(sw + se - nw - ne, nw + sw - ne - se);
    float reduce = max((nw + ne + sw + se) / 32.0, 1.0 / 128.0);
    dir = clamp(dir / (min(abs(dir.x), abs(dir.y)) + reduce), -8.0, 8.0) * d;
    float3 nearPair = 0.5 * (tex2Dlod(source, float4(uv - dir / 6.0,0,0)).rgb +
                             tex2Dlod(source, float4(uv + dir / 6.0,0,0)).rgb);
    float3 wide = 0.5 * nearPair + 0.25 * (tex2Dlod(source, float4(uv - dir * 0.5,0,0)).rgb +
                                           tex2Dlod(source, float4(uv + dir * 0.5,0,0)).rgb);
    float y = luma(wide);
    return (y < lo || y > hi) ? nearPair : wide;
}

float4 Composite(float2 uv : TEXCOORD0) : COLOR0
{
    float4 pixel = tex2D(source, uv);
    if (settings.z > 0.5)
        pixel.rgb = FilterEdge(uv, pixel.rgb);
    if (settings.y > 0)
        pixel.rgb += tex2D(bloom, uv).rgb * settings.y;
    return pixel;
}
