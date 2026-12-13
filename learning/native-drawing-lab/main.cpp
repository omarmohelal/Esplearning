// Standalone Win32 image-composition lesson. No external process or game APIs.
#define UNICODE
#define _UNICODE
#define NOMINMAX
#include <windows.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wincodec.h>
#include <wrl/client.h>
#include <algorithm>
#include <string>
#include <cwchar>
#pragma comment(lib,"d2d1.lib")
#pragma comment(lib,"dwrite.lib")
#pragma comment(lib,"windowscodecs.lib")
#pragma comment(lib,"ole32.lib")
using Microsoft::WRL::ComPtr;
using namespace D2D1;

struct Studio {
    ComPtr<ID2D1Factory> factory;
    ComPtr<IDWriteFactory> fonts;
    ComPtr<IWICImagingFactory> imaging;
    ComPtr<ID2D1HwndRenderTarget> target;
    ComPtr<ID2D1SolidColorBrush> brush;
    ComPtr<IDWriteTextFormat> heading, body;
    ComPtr<IWICFormatConverter> source;
    ComPtr<ID2D1Bitmap> picture;
    std::wstring file = L"..\\..\\2_src_port\\icons\\car_fukurou_spark_8.png";
    bool light = false;
    float scale = 1.0f;
    HRESULT imageError = S_OK;

    HRESULT init() {
        HRESULT h = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, factory.GetAddressOf());
        if (FAILED(h)) return h;
        h = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
            reinterpret_cast<IUnknown**>(fonts.GetAddressOf()));
        if (FAILED(h)) return h;
        h = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
            IID_PPV_ARGS(imaging.GetAddressOf()));
        if (FAILED(h)) return h;
        h = fonts->CreateTextFormat(L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 23.0f, L"en-us", heading.GetAddressOf());
        if (FAILED(h)) return h;
        h = fonts->CreateTextFormat(L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 14.0f, L"en-us", body.GetAddressOf());
        if (FAILED(h)) return h;
        ComPtr<IWICBitmapDecoder> decoder;
        ComPtr<IWICBitmapFrameDecode> frame;
        imageError = imaging->CreateDecoderFromFilename(file.c_str(), nullptr, GENERIC_READ,
            WICDecodeMetadataCacheOnLoad, decoder.GetAddressOf());
        if (SUCCEEDED(imageError)) imageError = decoder->GetFrame(0, frame.GetAddressOf());
        if (SUCCEEDED(imageError)) imageError = imaging->CreateFormatConverter(source.GetAddressOf());
        if (SUCCEEDED(imageError)) imageError = source->Initialize(frame.Get(), GUID_WICPixelFormat32bppPBGRA,
            WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeCustom);
        if (FAILED(imageError)) source.Reset();
        return S_OK; // The UI can still explain a missing or invalid image.
    }

    void discard() { picture.Reset(); brush.Reset(); target.Reset(); }
    HRESULT prepare(HWND hwnd) {
        if (target) return S_OK;
        RECT r{}; GetClientRect(hwnd, &r);
        if (r.right <= 0 || r.bottom <= 0) return S_FALSE;
        HRESULT h = factory->CreateHwndRenderTarget(RenderTargetProperties(),
            HwndRenderTargetProperties(hwnd, SizeU(r.right, r.bottom)), target.GetAddressOf());
        if (FAILED(h)) return h;
        h = target->CreateSolidColorBrush(ColorF(0xffffff), brush.GetAddressOf());
        if (FAILED(h)) { discard(); return h; }
        if (source) {
            imageError = target->CreateBitmapFromWicBitmap(source.Get(), picture.GetAddressOf());
        }
        return S_OK;
    }
    void fill(D2D1_RECT_F r, UINT32 color) {
        brush->SetColor(ColorF(color)); target->FillRectangle(r, brush.Get());
    }
    void card(D2D1_RECT_F r) {
        auto rr = RoundedRect(r, 11, 11);
        brush->SetColor(ColorF(0x141d19)); target->FillRoundedRectangle(rr, brush.Get());
        brush->SetColor(ColorF(0x34483b)); target->DrawRoundedRectangle(rr, brush.Get(), 1.0f);
    }
    void text(const std::wstring& s, D2D1_RECT_F r, IDWriteTextFormat* style, UINT32 color) {
        brush->SetColor(ColorF(color));
        target->DrawText(s.c_str(), static_cast<UINT32>(s.size()), style, r, brush.Get(),
            D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }
    void image(D2D1_RECT_F area) {
        if (!picture) return;
        const auto p = picture->GetSize();
        if (p.width <= 0 || p.height <= 0) return;
        const float k = std::min((area.right-area.left)/p.width, (area.bottom-area.top)/p.height);
        if (k <= 0) return;
        const float w=p.width*k, h=p.height*k;
        const float x=(area.left+area.right-w)*0.5f, y=(area.top+area.bottom-h)*0.5f;
        target->DrawBitmap(picture.Get(), RectF(x,y,x+w,y+h), 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
    }
    void paint(HWND hwnd) {
        if (prepare(hwnd) != S_OK) return;
        auto s=target->GetSize();
        target->BeginDraw();
        target->Clear(ColorF(0x0b100e));
        text(L"NEXUS / Native Drawing Lab", RectF(20,17,s.width-20,51), heading.Get(),0x72e5a1);
        text(L"PNG composition  |  Direct2D + DirectWrite + WIC",RectF(20,54,s.width-20,79),body.Get(),0xaabbb0);
        if (s.width >= 320 && s.height >= 350) {
            auto outer=RectF(20,95,s.width-20,s.height-66);
            card(outer);
            auto panel=RectF(outer.left+14,outer.top+14,outer.right-14,outer.bottom-78);
            fill(panel,light?0xcdd5d0:0x252f29);
            // Keep the image within the sample surface at every zoom level.
            float w=(panel.right-panel.left)*scale, h=(panel.bottom-panel.top)*scale;
            auto box=RectF((panel.left+panel.right-w)/2,(panel.top+panel.bottom-h)/2,
                (panel.left+panel.right+w)/2,(panel.top+panel.bottom+h)/2);
            target->PushAxisAlignedClip(panel,D2D1_ANTIALIAS_MODE_ALIASED);
            if(picture) image(box);
            else text(L"Image unavailable. Check the PNG path.",panel,body.Get(),light?0x252f29:0xffbd9d);
            target->PopAxisAlignedClip();
            const auto pos=file.find_last_of(L"\\/");
            text(pos==std::wstring::npos?file:file.substr(pos+1),
                RectF(outer.left+15,outer.bottom-62,outer.right-15,outer.bottom-33),body.Get(),0xf0f6f2);
            std::wstring meta=L"PNG asset";
            if (picture) {
                auto p=picture->GetPixelSize();
                meta+=L"  |  "+std::to_wstring(p.width)+L" x "+std::to_wstring(p.height)+L" px";
            } else {
                wchar_t err[32]{};
                swprintf_s(err,L"  |  HRESULT 0x%08lX",static_cast<unsigned long>(imageError));
                meta+=err;
            }
            text(meta,RectF(outer.left+15,outer.bottom-33,outer.right-15,outer.bottom-8),body.Get(),0xaabbb0);
        }
        text(L"+ / - : size     B : background     R : reset",
            RectF(20,s.height-40,s.width-20,s.height-12),body.Get(),0xaabbb0);
        HRESULT h=target->EndDraw();
        if (FAILED(h)) { discard(); if(h==D2DERR_RECREATE_TARGET) InvalidateRect(hwnd,nullptr,FALSE); }
    }
};
static Studio app;
static LRESULT CALLBACK windowProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    switch(msg) {
    case WM_PAINT: { PAINTSTRUCT ps{}; BeginPaint(hwnd,&ps); app.paint(hwnd); EndPaint(hwnd,&ps); return 0; }
    case WM_SIZE:
        if(app.target && wp!=SIZE_MINIMIZED) {
            if(FAILED(app.target->Resize(SizeU(LOWORD(lp),HIWORD(lp))))) app.discard();
        }
        InvalidateRect(hwnd,nullptr,FALSE); return 0;
    case WM_ERASEBKGND: return 1;
    case WM_KEYDOWN:
        if(wp=='B') app.light=!app.light;
        else if(wp==VK_OEM_PLUS||wp==VK_ADD) app.scale=std::min(1.0f,app.scale+0.1f);
        else if(wp==VK_OEM_MINUS||wp==VK_SUBTRACT) app.scale=std::max(0.2f,app.scale-0.1f);
        else if(wp=='R'){app.scale=1.0f;app.light=false;}
        else return DefWindowProcW(hwnd,msg,wp,lp);
        InvalidateRect(hwnd,nullptr,FALSE);return 0;
    case WM_DESTROY: app.discard(); PostQuitMessage(0);return 0;
    default:return DefWindowProcW(hwnd,msg,wp,lp);
    }
}
int wmain(int argc,wchar_t** argv) {
    HRESULT co=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
    if(FAILED(co)) return 1;
    if(argc>1) app.file=argv[1];
    if(FAILED(app.init())) {
        MessageBoxW(nullptr,L"Could not initialize graphics libraries.",L"Nexus Drawing Lab",MB_ICONERROR);
        app=Studio{}; CoUninitialize(); return 2;
    }
    WNDCLASSW wc{};wc.hInstance=GetModuleHandleW(nullptr);wc.lpfnWndProc=windowProc;
    wc.lpszClassName=L"NexusDrawingLab";wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);
    HWND hwnd=nullptr;
    if(RegisterClassW(&wc)) hwnd=CreateWindowExW(0,wc.lpszClassName,L"Nexus Drawing Lab",
        WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,760,580,nullptr,nullptr,wc.hInstance,nullptr);
    if(!hwnd){app=Studio{};CoUninitialize();return 3;}
    ShowWindow(hwnd,SW_SHOW); UpdateWindow(hwnd);
    MSG m{};int status=0;while((status=GetMessageW(&m,nullptr,0,0))>0){TranslateMessage(&m);DispatchMessageW(&m);}
    app=Studio{};CoUninitialize();return status<0?4:0;
}
