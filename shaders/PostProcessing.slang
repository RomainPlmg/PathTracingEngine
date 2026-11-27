import Utils;

[[vk::binding(0, 0)]]
Texture2D<float4> Ref;

[[vk::binding(0, 1)]]
RWTexture2D<float4> Canvas;

[[vk::binding(0, 2)]]
cbuffer Settings {
    float Exposure;
}

[shader("compute")]
[numthreads(16, 16, 1)]
void PostProcessMain(uint3 id: SV_DispatchThreadID) {
    uint w, h;
    Canvas.GetDimensions(w, h);
    if (id.x >= w || id.y >= h)
        return;

    float3 c = Ref[id.xy].rgb;
    c *= Exposure;

    float3 tm = ACESToneMapping(c);
    float3 srgb = LinearToSRGB(tm);

    Canvas[id.xy] = float4(srgb, 1.0);
}
