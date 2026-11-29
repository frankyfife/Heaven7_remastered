#include "gfx.h"

#include <d3dcompiler.h>
#include <dxgi1_6.h>

#include <algorithm>
#include <cmath>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")

using Microsoft::WRL::ComPtr;

namespace {

const char kShader[] = R"hlsl(
cbuffer CB : register(b0) {
    float4 srcSize;   // w, h, 1/w, 1/h of the engine frame
    float4 opts;      // x: 1 = FXAA, y: box taps per axis (supersampling), z/w unused
    float4 smooth;    // x: radius in pixels, y: 1 / (2 tau^2), z: flatness tolerance, w: strength
    float4 hdr;       // x: SDR white in scRGB units (nits / 80), 0 = SDR output; y: gain at full white; z: knee; w: mip level of the surroundings
};
Texture2D tex : register(t0);
SamplerState smp : register(s0);

struct VSOut { float4 pos : SV_Position; float2 uv : TEXCOORD0; };

VSOut VSMain(uint id : SV_VertexID)
{
    VSOut o;
    float2 p = float2((id << 1) & 2, id & 2);
    o.uv = p;
    o.pos = float4(p * float2(2, -2) + float2(-1, 1), 0, 1);
    return o;
}

float3 Fetch(float2 uv) { return tex.SampleLevel(smp, uv, 0).rgb; }
float Luma(float3 c) { return dot(c, float3(0.299, 0.587, 0.114)); }

// Compact FXAA: blur along the local edge direction, reject if it leaves the
// local luma range.
float3 Fxaa(float2 uv)
{
    float2 px = srcSize.zw;
    float3 cNW = Fetch(uv + float2(-1, -1) * px);
    float3 cNE = Fetch(uv + float2( 1, -1) * px);
    float3 cSW = Fetch(uv + float2(-1,  1) * px);
    float3 cSE = Fetch(uv + float2( 1,  1) * px);
    float3 cM  = Fetch(uv);
    float lNW = Luma(cNW), lNE = Luma(cNE), lSW = Luma(cSW), lSE = Luma(cSE), lM = Luma(cM);
    float lMin = min(lM, min(min(lNW, lNE), min(lSW, lSE)));
    float lMax = max(lM, max(max(lNW, lNE), max(lSW, lSE)));
    if (lMax - lMin < max(0.0312, lMax * 0.125)) return cM;      // flat area: keep sharp

    float2 dir = float2(-((lNW + lNE) - (lSW + lSE)), (lNW + lSW) - (lNE + lSE));
    float reduce = max((lNW + lNE + lSW + lSE) * (0.25 * 0.125), 1.0 / 128.0);
    float rcpMin = 1.0 / (min(abs(dir.x), abs(dir.y)) + reduce);
    dir = clamp(dir * rcpMin, -8.0, 8.0) * px;

    float3 a = 0.5 * (Fetch(uv + dir * (1.0 / 3.0 - 0.5)) + Fetch(uv + dir * (2.0 / 3.0 - 0.5)));
    float3 b = a * 0.5 + 0.25 * (Fetch(uv - dir * 0.5) + Fetch(uv + dir * 0.5));
    float lB = Luma(b);
    return (lB < lMin || lB > lMax) ? a : b;
}

// Texture smoothing.  The engine samples its 256 x 256 textures without any filtering, so
// at high resolutions they show as flat little blocks.  Where a pixel sits in such a block
// (most of its direct neighbours have practically its colour), it is replaced by an
// average of similar colours nearby; real edges - text, silhouettes, particles - differ too
// much to take part and stay as they are.
float4 PSSmooth(VSOut i) : SV_Target
{
    float2 px = srcSize.zw;
    float3 c = Fetch(i.uv);
    static const float2 n8[8] = { float2(-1, 0), float2(1, 0), float2(0, -1), float2(0, 1),
                                  float2(-1, -1), float2(1, 1), float2(-1, 1), float2(1, -1) };
    float flat = 0;
    [unroll] for (int k = 0; k < 8; k++) {
        float3 d = abs(Fetch(i.uv + n8[k] * px) - c);
        flat += max(d.r, max(d.g, d.b)) < smooth.z ? 0.125 : 0.0;
    }
    float amount = saturate((flat - 0.35) / 0.4) * smooth.w;
    if (amount <= 0.0) return float4(c, 1);
    float3 acc = c;
    float wsum = 1.0;
    [unroll] for (int t = 0; t < 40; t++) {
        float r = smooth.x * sqrt((t + 0.5) / 40.0);
        float a = t * 2.39996323;                       // golden angle: even spread over the disc
        float2 o = round(float2(cos(a), sin(a)) * r);
        float3 n = Fetch(i.uv + o * px);
        float3 d = n - c;
        float w = exp(-dot(d, d) * smooth.y);
        acc += n * w;
        wsum += w;
    }
    return float4(lerp(c, acc / wsum, amount), 1);
}

float4 PSMain(VSOut i) : SV_Target
{
    float2 footprint = float2(ddx(i.uv.x), ddy(i.uv.y));   // uv covered by one output pixel
    float3 c;
    if (opts.x > 0.5) {
        c = Fxaa(i.uv);
    } else if (opts.y > 1.5) {
        // supersampling: average an n x n grid of bilinear taps over the pixel's footprint
        float n = opts.y;
        c = 0;
        for (int y = 0; y < 4; y++)
            for (int x = 0; x < 4; x++)
                if (x < n && y < n)
                    c += Fetch(i.uv + ((float2(x, y) + 0.5) / n - 0.5) * footprint);
        c /= n * n;
    } else {
        c = Fetch(i.uv);
    }
    if (hdr.x > 0.0) {
        // HDR output (scRGB, linear).  Everything up to the knee sits exactly where Windows shows
        // SDR content; above it, lights and glow are lifted smoothly up to hdr.y times white.
        float3 s = saturate(c);
        float3 l = lerp(s / 12.92, pow((s + 0.055) / 1.055, 2.4), step(0.04045, s));
        float m = 0.5 * (max(l.r, max(l.g, l.b)) + dot(l, float3(0.2126, 0.7152, 0.0722)));
        float t = saturate((m - hdr.z) / (1.0 - hdr.z));
        // small lights in dark surroundings get the full lift, large bright areas (clouds, a white
        // sky) only 30 % of it - otherwise half the screen would turn into a lamp
        float around = Luma(tex.SampleLevel(smp, i.uv, hdr.w).rgb);
        float top = 1.0 + (hdr.y - 1.0) * (1.0 - 0.7 * smoothstep(0.30, 0.85, around));
        c = l * ((1.0 + (top - 1.0) * t * t * (3.0 - 2.0 * t)) * hdr.x);
    }
    return float4(c, 1);
}
)hlsl";

struct CbData { float srcSize[4]; float opts[4]; float smooth[4]; float hdr[4]; };

// Windows' "SDR content brightness" for a monitor, in nits (0 if unknown).
float SdrWhiteNits(HMONITOR mon)
{
    MONITORINFOEXW mi = {};
    mi.cbSize = sizeof mi;
    if (!GetMonitorInfoW(mon, &mi)) return 0;
    UINT32 np = 0, nm = 0;
    if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &np, &nm) != ERROR_SUCCESS) return 0;
    std::vector<DISPLAYCONFIG_PATH_INFO> paths(np);
    std::vector<DISPLAYCONFIG_MODE_INFO> modes(nm);
    if (QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &np, paths.data(), &nm, modes.data(), nullptr) != ERROR_SUCCESS) return 0;
    for (UINT32 i = 0; i < np; i++) {
        DISPLAYCONFIG_SOURCE_DEVICE_NAME src = {};
        src.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME;
        src.header.size = sizeof src;
        src.header.adapterId = paths[i].sourceInfo.adapterId;
        src.header.id = paths[i].sourceInfo.id;
        if (DisplayConfigGetDeviceInfo(&src.header) != ERROR_SUCCESS || wcscmp(src.viewGdiDeviceName, mi.szDevice) != 0) continue;
        DISPLAYCONFIG_SDR_WHITE_LEVEL wl = {};
        wl.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_SDR_WHITE_LEVEL;
        wl.header.size = sizeof wl;
        wl.header.adapterId = paths[i].targetInfo.adapterId;
        wl.header.id = paths[i].targetInfo.id;
        if (DisplayConfigGetDeviceInfo(&wl.header) == ERROR_SUCCESS) return wl.SDRWhiteLevel / 1000.0f * 80.0f;
    }
    return 0;
}

// Is the monitor showing this window in HDR mode?  Returns its peak brightness too.
bool MonitorHdr(HMONITOR mon, float& peakNits)
{
    ComPtr<IDXGIFactory1> factory;
    if (FAILED(CreateDXGIFactory1(IID_PPV_ARGS(&factory)))) return false;
    ComPtr<IDXGIAdapter1> adapter;
    for (UINT ai = 0; factory->EnumAdapters1(ai, &adapter) != DXGI_ERROR_NOT_FOUND; ai++) {
        ComPtr<IDXGIOutput> output;
        for (UINT oi = 0; adapter->EnumOutputs(oi, &output) != DXGI_ERROR_NOT_FOUND; oi++) {
            ComPtr<IDXGIOutput6> o6;
            DXGI_OUTPUT_DESC1 d = {};
            if (SUCCEEDED(output.As(&o6)) && SUCCEEDED(o6->GetDesc1(&d)) && d.Monitor == mon) {
                peakNits = d.MaxLuminance;
                return d.ColorSpace == DXGI_COLOR_SPACE_RGB_FULL_G2084_NONE_P2020;
            }
            output.Reset();
        }
        adapter.Reset();
    }
    return false;
}

bool Compile(const char* entry, const char* target, ComPtr<ID3DBlob>& blob, std::wstring& error)
{
    ComPtr<ID3DBlob> msg;
    HRESULT hr = D3DCompile(kShader, sizeof kShader - 1, "h7present", nullptr, nullptr, entry, target,
                            D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &blob, &msg);
    if (FAILED(hr)) {
        std::string text = msg ? std::string((const char*)msg->GetBufferPointer(), msg->GetBufferSize()) : "";
        Log("shader %s failed: %s", entry, text.c_str());
        error = L"The shader could not be compiled.";
        return false;
    }
    return true;
}

} // namespace

bool Gfx::InitCommon(std::wstring& error)
{
    UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
    D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_0};
    D3D_FEATURE_LEVEL got;
    HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags, levels, 1,
                                   D3D11_SDK_VERSION, &m_dev, &got, &m_ctx);
    if (FAILED(hr)) { error = L"Direct3D 11 is not available."; return false; }

    ComPtr<ID3DBlob> vs, ps, pss;
    if (!Compile("VSMain", "vs_5_0", vs, error) || !Compile("PSMain", "ps_5_0", ps, error) ||
        !Compile("PSSmooth", "ps_5_0", pss, error)) return false;
    m_dev->CreatePixelShader(pss->GetBufferPointer(), pss->GetBufferSize(), nullptr, &m_psSmooth);
    m_dev->CreateVertexShader(vs->GetBufferPointer(), vs->GetBufferSize(), nullptr, &m_vs);
    m_dev->CreatePixelShader(ps->GetBufferPointer(), ps->GetBufferSize(), nullptr, &m_ps);

    D3D11_SAMPLER_DESC sd = {};
    sd.Filter = D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT;
    sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    sd.MaxLOD = D3D11_FLOAT32_MAX;
    m_dev->CreateSamplerState(&sd, &m_sampler);

    D3D11_RASTERIZER_DESC rd = {};
    rd.FillMode = D3D11_FILL_SOLID;
    rd.CullMode = D3D11_CULL_NONE;
    rd.DepthClipEnable = TRUE;
    m_dev->CreateRasterizerState(&rd, &m_raster);

    D3D11_BUFFER_DESC bd = {};
    bd.ByteWidth = sizeof(CbData);
    bd.Usage = D3D11_USAGE_DYNAMIC;
    bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    m_dev->CreateBuffer(&bd, nullptr, &m_cb);
    if (!m_vs || !m_ps || !m_sampler || !m_raster || !m_cb) { error = L"Direct3D objects could not be created."; return false; }
    return true;
}

bool Gfx::CreateTargetView()
{
    m_rtv.Reset();
    if (m_swap) {
        m_target.Reset();
        if (FAILED(m_swap->GetBuffer(0, IID_PPV_ARGS(&m_target)))) return false;
    }
    D3D11_TEXTURE2D_DESC td;
    m_target->GetDesc(&td);
    m_outW = (int)td.Width;
    m_outH = (int)td.Height;
    return SUCCEEDED(m_dev->CreateRenderTargetView(m_target.Get(), nullptr, &m_rtv));
}

bool Gfx::InitWindow(HWND hwnd, std::wstring& error)
{
    if (!InitCommon(error)) return false;
    ComPtr<IDXGIDevice> dxgiDev;
    ComPtr<IDXGIAdapter> adapter;
    ComPtr<IDXGIFactory2> factory;
    if (FAILED(m_dev.As(&dxgiDev)) || FAILED(dxgiDev->GetAdapter(&adapter)) ||
        FAILED(adapter->GetParent(IID_PPV_ARGS(&factory)))) {
        error = L"DXGI is not available.";
        return false;
    }
    m_hdr = false;
    if (m_hdrWant.mode > 0) {
        const HMONITOR mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
        float peak = 0;
        if (MonitorHdr(mon, peak)) {
            const float white = SdrWhiteNits(mon);
            m_hdr = true;
            m_white = m_hdrWant.whiteNits > 0 ? m_hdrWant.whiteNits : white > 0 ? white : 200.0f;
            m_peak = m_hdrWant.peakNits > 0 ? m_hdrWant.peakNits : peak > 0 ? peak : 1000.0f;
        } else {
            Log("hdr: the display is not in HDR mode - normal output");
        }
    }
    DXGI_SWAP_CHAIN_DESC1 sc = {};
    sc.Format = m_hdr ? DXGI_FORMAT_R16G16B16A16_FLOAT : DXGI_FORMAT_B8G8R8A8_UNORM;
    sc.SampleDesc.Count = 1;
    sc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sc.BufferCount = 2;
    sc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    sc.AlphaMode = DXGI_ALPHA_MODE_IGNORE;
    sc.Scaling = DXGI_SCALING_STRETCH;
    if (FAILED(factory->CreateSwapChainForHwnd(m_dev.Get(), hwnd, &sc, nullptr, nullptr, &m_swap))) {
        error = L"The swap chain could not be created.";
        return false;
    }
    if (m_hdr) {
        ComPtr<IDXGISwapChain3> s3;
        const HRESULT hr = SUCCEEDED(m_swap.As(&s3)) ? s3->SetColorSpace1(DXGI_COLOR_SPACE_RGB_FULL_G10_NONE_P709) : E_NOINTERFACE;
        Log("hdr: scRGB output, white %.0f nits, display peak %.0f nits, colour space %s", m_white, m_peak, SUCCEEDED(hr) ? "set" : "NOT set");
    }
    factory->MakeWindowAssociation(hwnd, DXGI_MWA_NO_ALT_ENTER);
    if (!CreateTargetView()) { error = L"The frame buffer could not be created."; return false; }
    return true;
}

bool Gfx::InitOffscreen(int width, int height, std::wstring& error)
{
    if (!InitCommon(error)) return false;
    D3D11_TEXTURE2D_DESC td = {};
    td.Width = width;
    td.Height = height;
    td.MipLevels = td.ArraySize = 1;
    m_hdr = m_hdrWant.mode > 0;                      // self test: no display to ask
    if (m_hdr) {
        m_white = m_hdrWant.whiteNits > 0 ? m_hdrWant.whiteNits : 200.0f;
        m_peak = m_hdrWant.peakNits > 0 ? m_hdrWant.peakNits : 1000.0f;
    }
    td.Format = m_hdr ? DXGI_FORMAT_R16G16B16A16_FLOAT : DXGI_FORMAT_B8G8R8A8_UNORM;
    td.SampleDesc.Count = 1;
    td.BindFlags = D3D11_BIND_RENDER_TARGET;
    if (FAILED(m_dev->CreateTexture2D(&td, nullptr, &m_target)) || !CreateTargetView()) {
        error = L"The frame buffer could not be created.";
        return false;
    }
    return true;
}

void Gfx::Resize(int width, int height)
{
    if (!m_swap || width <= 0 || height <= 0 || (width == m_outW && height == m_outH)) return;
    m_ctx->OMSetRenderTargets(0, nullptr, nullptr);
    m_rtv.Reset();
    m_target.Reset();
    if (SUCCEEDED(m_swap->ResizeBuffers(0, width, height, DXGI_FORMAT_UNKNOWN, 0))) CreateTargetView();
}

bool Gfx::SetSource(int width, int height)
{
    m_frame.Reset();
    m_frameSrv.Reset();
    m_haveFrame = false;
    D3D11_TEXTURE2D_DESC td = {};
    td.Width = width;
    td.Height = height;
    td.MipLevels = td.ArraySize = 1;
    td.Format = DXGI_FORMAT_B8G8R8X8_UNORM;
    td.SampleDesc.Count = 1;
    td.Usage = D3D11_USAGE_DYNAMIC;
    td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    td.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    if (FAILED(m_dev->CreateTexture2D(&td, nullptr, &m_frame))) return false;
    if (FAILED(m_dev->CreateShaderResourceView(m_frame.Get(), nullptr, &m_frameSrv))) return false;
    // target of the smoothing pass; with HDR it keeps the in-between values the averaging
    // produces, so lifted highlights do not show the 8 bit steps of the source
    td.Format = m_hdr ? DXGI_FORMAT_R16G16B16A16_FLOAT : DXGI_FORMAT_B8G8R8A8_UNORM;
    if (m_hdr) {                                     // mip chain: coarse levels tell how bright the surroundings are
        td.MipLevels = 0;
        td.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
    }
    td.Usage = D3D11_USAGE_DEFAULT;
    td.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
    td.CPUAccessFlags = 0;
    m_mid.Reset(); m_midRtv.Reset(); m_midSrv.Reset();
    if (SUCCEEDED(m_dev->CreateTexture2D(&td, nullptr, &m_mid))) {
        m_dev->CreateRenderTargetView(m_mid.Get(), nullptr, &m_midRtv);
        m_dev->CreateShaderResourceView(m_mid.Get(), nullptr, &m_midSrv);
    }
    m_srcW = width;
    m_srcH = height;
    return true;
}

bool Gfx::Upload(const uint8_t* bgrx, int pitch)
{
    if (!m_frame || !bgrx) return false;
    D3D11_MAPPED_SUBRESOURCE map;
    if (FAILED(m_ctx->Map(m_frame.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &map))) return false;
    const size_t rowBytes = (size_t)m_srcW * 4;
    if ((size_t)map.RowPitch == (size_t)pitch) {
        memcpy(map.pData, bgrx, (size_t)pitch * (m_srcH - 1) + rowBytes);
    } else {
        for (int y = 0; y < m_srcH; y++)
            memcpy((uint8_t*)map.pData + (size_t)y * map.RowPitch, bgrx + (size_t)y * pitch, rowBytes);
    }
    m_ctx->Unmap(m_frame.Get(), 0);
    m_haveFrame = true;
    return true;
}

void Gfx::Draw(Aa aa, int smooth)
{
    if (!m_rtv) return;
    const float black[4] = {0, 0, 0, 1};
    if (!m_haveFrame) {
        m_ctx->OMSetRenderTargets(1, m_rtv.GetAddressOf(), nullptr);
        m_ctx->ClearRenderTargetView(m_rtv.Get(), black);
        return;
    }
    const bool doSmooth = (smooth > 0 || m_hdr) && m_midRtv && m_midSrv && m_psSmooth;   // HDR needs the copy for its mips
    CbData cb = {};
    cb.srcSize[0] = (float)m_srcW;
    cb.srcSize[1] = (float)m_srcH;
    cb.srcSize[2] = 1.0f / m_srcW;
    cb.srcSize[3] = 1.0f / m_srcH;
    {   // radius grows with the frame size (tuned at 3840 wide), tolerance in colour units 0..1
        const float radius = (smooth >= 2 ? 8.0f : 6.0f) * m_srcW / 3840.0f;
        const float tau = smooth >= 2 ? 0.10f : 0.06f;
        cb.smooth[0] = std::max(1.5f, radius);
        cb.smooth[1] = 1.0f / (2.0f * tau * tau);
        cb.smooth[2] = 4.0f / 255.0f;
        cb.smooth[3] = smooth > 0 ? 1.0f : 0.0f;
    }
    if (m_hdr) {
        const float want = m_hdrWant.mode >= 2 ? 5.0f : 2.5f;      // brightest point relative to white
        cb.hdr[0] = m_white / 80.0f;
        cb.hdr[1] = std::max(1.0f, std::min(want, m_peak / m_white));
        cb.hdr[2] = m_hdrWant.mode >= 2 ? 0.40f : 0.50f;
        cb.hdr[3] = std::max(0.0f, std::round(std::log2(m_srcW / 32.0f)));
    }
    m_ctx->IASetInputLayout(nullptr);
    m_ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    m_ctx->VSSetShader(m_vs.Get(), nullptr, 0);
    m_ctx->RSSetState(m_raster.Get());
    m_ctx->PSSetSamplers(0, 1, m_sampler.GetAddressOf());
    m_ctx->PSSetConstantBuffers(0, 1, m_cb.GetAddressOf());
    if (doSmooth) {                                  // pass 1: source frame -> smoothed copy
        D3D11_MAPPED_SUBRESOURCE m0;
        if (SUCCEEDED(m_ctx->Map(m_cb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &m0))) {
            memcpy(m0.pData, &cb, sizeof cb);
            m_ctx->Unmap(m_cb.Get(), 0);
        }
        D3D11_VIEWPORT v0 = {0, 0, (float)m_srcW, (float)m_srcH, 0, 1};
        m_ctx->OMSetRenderTargets(1, m_midRtv.GetAddressOf(), nullptr);
        m_ctx->RSSetViewports(1, &v0);
        m_ctx->PSSetShader(m_psSmooth.Get(), nullptr, 0);
        m_ctx->PSSetShaderResources(0, 1, m_frameSrv.GetAddressOf());
        m_ctx->Draw(3, 0);
        ID3D11ShaderResourceView* none = nullptr;
        m_ctx->PSSetShaderResources(0, 1, &none);
        if (m_hdr) {
            m_ctx->OMSetRenderTargets(0, nullptr, nullptr);
            m_ctx->GenerateMips(m_midSrv.Get());
        }
    }
    m_ctx->OMSetRenderTargets(1, m_rtv.GetAddressOf(), nullptr);
    m_ctx->ClearRenderTargetView(m_rtv.Get(), black);

    // letterbox: largest rectangle with the frame's aspect ratio, centred
    double scale = std::min((double)m_outW / m_srcW, (double)m_outH / m_srcH);
    int vw = std::min(m_outW, (int)std::lround(m_srcW * scale));
    int vh = std::min(m_outH, (int)std::lround(m_srcH * scale));
    D3D11_VIEWPORT vp = {};
    vp.TopLeftX = (float)((m_outW - vw) / 2);
    vp.TopLeftY = (float)((m_outH - vh) / 2);
    vp.Width = (float)vw;
    vp.Height = (float)vh;
    vp.MaxDepth = 1.0f;
    m_ctx->RSSetViewports(1, &vp);

    D3D11_MAPPED_SUBRESOURCE map;
    if (SUCCEEDED(m_ctx->Map(m_cb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &map))) {
        const double shrink = 1.0 / scale;                      // source pixels per output pixel
        cb.opts[0] = (aa == AaFxaa && shrink < 1.25) ? 1.0f : 0.0f;
        cb.opts[1] = shrink < 1.25 ? 1.0f : (float)std::min(4.0, std::ceil(shrink));
        memcpy(map.pData, &cb, sizeof cb);
        m_ctx->Unmap(m_cb.Get(), 0);
    }
    m_ctx->PSSetShader(m_ps.Get(), nullptr, 0);
    m_ctx->PSSetShaderResources(0, 1, doSmooth ? m_midSrv.GetAddressOf() : m_frameSrv.GetAddressOf());
    m_ctx->Draw(3, 0);
    ID3D11ShaderResourceView* none = nullptr;
    m_ctx->PSSetShaderResources(0, 1, &none);       // the smoothed copy is a render target again next frame
}

bool Gfx::Present(int syncInterval)
{
    if (!m_swap) {
        m_ctx->Flush();
        return true;
    }
    HRESULT hr = m_swap->Present(syncInterval, 0);
    return hr != DXGI_ERROR_DEVICE_REMOVED && hr != DXGI_ERROR_DEVICE_RESET;
}

bool Gfx::Readback(std::vector<uint8_t>& bgra, int& width, int& height)
{
    if (!m_target) return false;
    D3D11_TEXTURE2D_DESC td;
    m_target->GetDesc(&td);
    td.Usage = D3D11_USAGE_STAGING;
    td.BindFlags = 0;
    td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    td.MiscFlags = 0;
    ComPtr<ID3D11Texture2D> staging;
    if (FAILED(m_dev->CreateTexture2D(&td, nullptr, &staging))) return false;
    m_ctx->CopyResource(staging.Get(), m_target.Get());
    D3D11_MAPPED_SUBRESOURCE map;
    if (FAILED(m_ctx->Map(staging.Get(), 0, D3D11_MAP_READ, 0, &map))) return false;
    width = (int)td.Width;
    height = (int)td.Height;
    const size_t bpp = (size_t)BytesPerPixel();
    bgra.resize((size_t)width * height * bpp);
    for (int y = 0; y < height; y++)
        memcpy(&bgra[(size_t)y * width * bpp], (const uint8_t*)map.pData + (size_t)y * map.RowPitch, (size_t)width * bpp);
    m_ctx->Unmap(staging.Get(), 0);
    return true;
}
