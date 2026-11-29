// Direct3D 11 output: uploads one engine frame into a texture and draws it
// letterboxed into the window (or into an offscreen target for self tests).
#pragma once
#include "common.h"

#include <d3d11.h>
#include <dxgi1_2.h>
#include <wrl/client.h>

class Gfx {
public:
    enum Aa { AaOff = 0, AaFxaa = 1 };
    // HDR output: mode 0 off, 1 subtle, 2 strong highlight expansion.  whiteNits / peakNits of 0
    // are taken from the display (Windows' SDR brightness setting and the panel's peak).
    struct Hdr { int mode = 0; float whiteNits = 0, peakNits = 0; };
    void SetHdr(const Hdr& h) { m_hdrWant = h; }      // before InitWindow / InitOffscreen
    bool HdrOn() const { return m_hdr; }
    float HdrWhite() const { return m_white; }
    float HdrPeak() const { return m_peak; }
    int BytesPerPixel() const { return m_hdr ? 8 : 4; }   // of Readback: BGRA8 or RGBA half float

    bool InitWindow(HWND hwnd, std::wstring& error);
    bool InitOffscreen(int width, int height, std::wstring& error);
    void Resize(int width, int height);              // window client size changed
    bool SetSource(int width, int height);           // size of the engine frames
    bool Upload(const uint8_t* bgrx, int pitch);     // one frame, top-down
    void Draw(Aa aa, int smooth = 0);                // smooth: 0 off, 1 subtle, 2 stronger texture smoothing
    bool Present(int syncInterval);                  // false: device lost
    bool Readback(std::vector<uint8_t>& bgra, int& width, int& height);
    int OutW() const { return m_outW; }
    int OutH() const { return m_outH; }

private:
    bool InitCommon(std::wstring& error);
    bool CreateTargetView();

    Microsoft::WRL::ComPtr<ID3D11Device> m_dev;
    Microsoft::WRL::ComPtr<ID3D11DeviceContext> m_ctx;
    Microsoft::WRL::ComPtr<IDXGISwapChain1> m_swap;
    Microsoft::WRL::ComPtr<ID3D11Texture2D> m_target;      // back buffer or offscreen target
    Microsoft::WRL::ComPtr<ID3D11RenderTargetView> m_rtv;
    Microsoft::WRL::ComPtr<ID3D11Texture2D> m_frame;
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_frameSrv;
    Microsoft::WRL::ComPtr<ID3D11VertexShader> m_vs;
    Microsoft::WRL::ComPtr<ID3D11PixelShader> m_ps, m_psSmooth;
    Microsoft::WRL::ComPtr<ID3D11Texture2D> m_mid;         // smoothed frame, same size as the source
    Microsoft::WRL::ComPtr<ID3D11RenderTargetView> m_midRtv;
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_midSrv;
    Microsoft::WRL::ComPtr<ID3D11SamplerState> m_sampler;
    Microsoft::WRL::ComPtr<ID3D11RasterizerState> m_raster;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_cb;
    int m_outW = 0, m_outH = 0, m_srcW = 0, m_srcH = 0;
    bool m_haveFrame = false;
    Hdr m_hdrWant;
    bool m_hdr = false;
    float m_white = 200.0f, m_peak = 1000.0f;
};
