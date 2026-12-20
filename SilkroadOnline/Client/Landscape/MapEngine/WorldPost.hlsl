// D3D9 ps_3_0. Rebuild the embedded bytecode with CompileWorldPost.ps1.
sampler2D source : register(s0);
sampler2D bloom : register(s1);
float4 stepUV : register(c0);  // source texel or blur axis
float4 settings : register(c1);   // threshold, intensity, FXAA, unused
float4 postParams : register(c2);  // CAS sharpness [0..1], Vibrance [0..1], Deband [0/1], Tonemap [0..1]
float4 gradeParams : register(c3); // Clarity [0..1], Contrast [0.5..1.5], Gamma [0.5..1.5], Vignette [0..1]
float4 cineParams : register(c4);  // SplitTone [0..1], MacroClarity [0..1], unused, unused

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

float3 ApplyCAS(float2 uv, float3 centre, float sharpness)
{
    float2 d = stepUV.xy;
    float3 n = tex2Dlod(source, float4(uv + float2(0.0, -d.y), 0.0, 0.0)).rgb;
    float3 s = tex2Dlod(source, float4(uv + float2(0.0,  d.y), 0.0, 0.0)).rgb;
    float3 e = tex2Dlod(source, float4(uv + float2( d.x, 0.0), 0.0, 0.0)).rgb;
    float3 w = tex2Dlod(source, float4(uv + float2(-d.x, 0.0), 0.0, 0.0)).rgb;
    float3 mn = min(centre, min(min(n, s), min(e, w)));
    float3 mx = max(centre, max(max(n, s), max(e, w)));
    float3 amp = saturate(min(mn, 1.0 - mx) / max(mx, 0.001));
    amp = sqrt(amp);
    float peak = -1.0 / lerp(8.0, 5.0, saturate(sharpness));
    float3 weight = amp * peak * saturate(sharpness);
    float3 rcp = 1.0 / (1.0 + 4.0 * weight);
    return saturate((centre + (n + s + e + w) * weight) * rcp);
}

float3 ApplyVibrance(float3 c, float strength)
{
    float l = luma(c);
    float hi = max(max(c.r, c.g), c.b);
    float lo = min(min(c.r, c.g), c.b);
    float sat = saturate(hi - lo);
    return saturate(lerp(l.xxx, c, 1.0 + strength * (1.0 - sat)));
}

float3 ApplyDeband(float2 uv, float3 c)
{
    float2 px = uv / max(stepUV.xy, 0.00001);
    float noise = frac(52.9829189 * frac(dot(px, float2(0.06711056, 0.00583715))));
    return saturate(c + (noise - 0.5) * (1.0 / 255.0));
}

float3 ApplyHighlightRollOff(float3 c, float strength)
{
    // Subtle ACES-inspired soft shoulder: prevents harsh bloom clipping while keeping midtones crisp.
    float3 x = max(c, 0.0);
    float3 mapped = (x * (2.51 * x + 0.03)) / (x * (2.43 * x + 0.59) + 0.14);
    return saturate(lerp(saturate(c), saturate(mapped), strength));
}

float3 ApplyClarity(float2 uv, float3 c, float strength)
{
    // Diagonal local micro-contrast (ReShade Clarity-inspired, UI-isolated ps_3_0 fast path).
    float2 d = stepUV.xy * 2.5;
    float3 blur = (tex2Dlod(source, float4(uv + float2( d.x,  d.y), 0.0, 0.0)).rgb +
                   tex2Dlod(source, float4(uv + float2(-d.x,  d.y), 0.0, 0.0)).rgb +
                   tex2Dlod(source, float4(uv + float2( d.x, -d.y), 0.0, 0.0)).rgb +
                   tex2Dlod(source, float4(uv + float2(-d.x, -d.y), 0.0, 0.0)).rgb) * 0.25;
    float detail = luma(c) - luma(blur);
    return saturate(c + detail * (strength * 0.85));
}

float3 ApplyMacroClarity(float2 uv, float3 c, float strength)
{
    // Wide-radius ambient contrast: deepens terrain undulations, grass roots, and tree canopies.
    float2 d = stepUV.xy * 7.5;
    float3 blur = (tex2Dlod(source, float4(uv + float2( d.x,  0.0), 0.0, 0.0)).rgb +
                   tex2Dlod(source, float4(uv + float2(-d.x,  0.0), 0.0, 0.0)).rgb +
                   tex2Dlod(source, float4(uv + float2( 0.0,  d.y), 0.0, 0.0)).rgb +
                   tex2Dlod(source, float4(uv + float2( 0.0, -d.y), 0.0, 0.0)).rgb) * 0.25;
    float diff = luma(c) - luma(blur);
    // Slightly favor crevice darkening over peak brightening for natural ambient-occlusion feel.
    float gain = (diff < 0.0) ? (strength * 1.10) : (strength * 0.55);
    return saturate(c + diff * gain);
}

float3 ApplyGrade(float3 c, float contrast, float gammaVal)
{
    float3 outC = saturate((c - 0.5) * contrast + 0.5);
    return saturate(pow(max(outC, 0.0001), gammaVal));
}

float3 ApplySplitTone(float3 c, float strength)
{
    float l = luma(c);
    float shadowMask = (1.0 - smoothstep(0.0, 0.52, l));
    float hiMask = smoothstep(0.42, 1.0, l);
    float3 cool = float3(-0.03, 0.00, 0.05);
    float3 warm = float3(0.05, 0.02, -0.03);
    return saturate(c + (cool * shadowMask + warm * hiMask) * strength);
}

float3 ApplyVignette(float2 uv, float3 c, float strength)
{
    float2 centered = (uv - 0.5) * 2.0;
    float dist2 = dot(centered, centered);
    float factor = 1.0 - smoothstep(0.55, 2.15, dist2) * (strength * 0.45);
    return saturate(c * factor);
}

float4 Composite(float2 uv : TEXCOORD0) : COLOR0
{
    float4 pixel = tex2D(source, uv);
    if (settings.z > 0.5)
        pixel.rgb = FilterEdge(uv, pixel.rgb);
    [branch] if (gradeParams.x > 0.001)
        pixel.rgb = ApplyClarity(uv, pixel.rgb, gradeParams.x);
    [branch] if (cineParams.y > 0.001)
        pixel.rgb = ApplyMacroClarity(uv, pixel.rgb, cineParams.y);
    [branch] if (postParams.x > 0.001)
        pixel.rgb = ApplyCAS(uv, pixel.rgb, postParams.x);
    if (settings.y > 0)
        pixel.rgb += tex2D(bloom, uv).rgb * settings.y;
    [branch] if (postParams.w > 0.001)
        pixel.rgb = ApplyHighlightRollOff(pixel.rgb, postParams.w);
    [branch] if (abs(gradeParams.y - 1.0) > 0.001 || abs(gradeParams.z - 1.0) > 0.001)
        pixel.rgb = ApplyGrade(pixel.rgb, gradeParams.y, gradeParams.z);
    [branch] if (cineParams.x > 0.001)
        pixel.rgb = ApplySplitTone(pixel.rgb, cineParams.x);
    [branch] if (postParams.y > 0.001)
        pixel.rgb = ApplyVibrance(pixel.rgb, postParams.y);
    [branch] if (gradeParams.w > 0.001)
        pixel.rgb = ApplyVignette(uv, pixel.rgb, gradeParams.w);
    [branch] if (postParams.z > 0.5)
        pixel.rgb = ApplyDeband(uv, pixel.rgb);
    return pixel;
}
