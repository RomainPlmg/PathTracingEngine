import Utils;

[[vk::binding(0, 0)]]
Texture2D<float4> Ref;

[[vk::binding(0, 1)]]
RWTexture2D<float4> Canvas;

[[vk::binding(0, 2)]]
cbuffer Settings {
    float Exposure;
    bool Tonemap;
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

    if (Tonemap) {
        c = ACESToneMapping(c);
    }

    c = saturate(LinearToSRGB(c));

    Canvas[id.xy] = float4(c, 1.0);
}
