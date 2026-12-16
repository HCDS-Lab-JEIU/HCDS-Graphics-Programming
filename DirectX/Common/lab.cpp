#include "lab.h"

#include <d3dcompiler.h>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace lab {
void check(HRESULT status, const char* operation) {
    if (FAILED(status)) {
        char code[24]{};
        std::snprintf(code, sizeof(code), " (HRESULT 0x%08lX)", static_cast<unsigned long>(status));
        throw std::runtime_error(std::string(operation) + code);
    }
}

static ComPtr<ID3DBlob> compile(const char* text, const char* target) {
    ComPtr<ID3DBlob> code, messages;
    auto result = D3DCompile(text, std::strlen(text), "main.cpp HLSL",
                             nullptr, nullptr, "main", target,
                             D3DCOMPILE_ENABLE_STRICTNESS, 0, &code, &messages);
    if (messages) {
        std::cerr << static_cast<const char*>(messages->GetBufferPointer()) << '\n';
    }
    check(result, target);
    return code;
}

ComPtr<ID3DBlob> program(Frame& f, const char* vertex, const char* pixel) {
    auto vs = compile(vertex, "vs_5_0");
    auto ps = compile(pixel, "ps_5_0");
    ComPtr<ID3D11VertexShader> vertexShader;
    ComPtr<ID3D11PixelShader> pixelShader;
    check(f.device->CreateVertexShader(vs->GetBufferPointer(), vs->GetBufferSize(),
                                      nullptr, &vertexShader), "create vertex shader");
    check(f.device->CreatePixelShader(ps->GetBufferPointer(), ps->GetBufferSize(),
                                     nullptr, &pixelShader), "create pixel shader");
    f.context->VSSetShader(vertexShader.Get(), nullptr, 0);
    f.context->PSSetShader(pixelShader.Get(), nullptr, 0);
    return vs;
}

void triangle(Frame& f, const float (&positions)[6], const char* pixel) {
    const char* vertex = R"(
float4 main(float2 pos : POSITION) : SV_Position {
    return float4(pos, 0, 1);
}
)";
    auto vs = program(f, vertex, pixel);
    D3D11_BUFFER_DESC desc{};
    desc.ByteWidth = sizeof(positions);
    desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    D3D11_SUBRESOURCE_DATA data{};
    data.pSysMem = positions;
    ComPtr<ID3D11Buffer> buffer;
    check(f.device->CreateBuffer(&desc, &data, &buffer), "vertex buffer");
    const D3D11_INPUT_ELEMENT_DESC field{
        "POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0
    };
    ComPtr<ID3D11InputLayout> layout;
    check(f.device->CreateInputLayout(&field, 1, vs->GetBufferPointer(),
                                      vs->GetBufferSize(), &layout), "input layout");
    UINT stride = 2 * sizeof(float), offset = 0;
    f.context->IASetInputLayout(layout.Get());
    f.context->IASetVertexBuffers(0, 1, buffer.GetAddressOf(), &stride, &offset);
}

ComPtr<ID3DBlob> colorShaders(Frame& f) {
    const char* vertex = R"(
struct Varying { float4 position : SV_Position; float3 color : COLOR; };
Varying main(float2 pos : POSITION, float3 rgb : COLOR) {
    Varying result;
    result.position = float4(pos, 0, 1);
    result.color = rgb;
    return result;
}
)";
    const char* pixel = R"(
float4 main(float4 position : SV_Position, float3 color : COLOR) : SV_Target {
    return float4(color, 1);
}
)";
    return program(f, vertex, pixel);
}

namespace {
constexpr UINT width = 960, height = 540;
constexpr DXGI_FORMAT rgba = DXGI_FORMAT_R8G8B8A8_UNORM;
constexpr auto className = L"HCDS_Direct3D11_Lab";

LRESULT CALLBACK events(HWND wnd, UINT msg, WPARAM key, LPARAM param) {
    if (msg == WM_EXITSIZEMOVE || msg == WM_SIZE) {
        InvalidateRect(wnd, nullptr, FALSE);
        return 0;
    }
    if (msg == WM_CLOSE || (msg == WM_KEYDOWN && key == VK_ESCAPE)) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(wnd, msg, key, param);
}

struct Window {
    HINSTANCE instance = GetModuleHandleW(nullptr);
    HWND handle{};
    void open(const std::wstring& title) {
        SetProcessDPIAware();
        WNDCLASSW wc{};
        wc.lpfnWndProc = events;
        wc.hInstance = instance;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = className;
        wc.style = CS_HREDRAW | CS_VREDRAW;
        if (!RegisterClassW(&wc)) throw std::runtime_error("RegisterClass failed.");
        RECT rect{0, 0, width, height};
        constexpr DWORD style = WS_OVERLAPPEDWINDOW;
        AdjustWindowRect(&rect, style, FALSE);
        handle = CreateWindowExW(0, className, title.c_str(), style,
            CW_USEDEFAULT, CW_USEDEFAULT, rect.right - rect.left, rect.bottom - rect.top,
            nullptr, nullptr, instance, nullptr);
        if (!handle) throw std::runtime_error("CreateWindow failed.");
    }
    ~Window() {
        if (handle) {
            DestroyWindow(handle);
            UnregisterClassW(className, instance);
        }
    }
};

struct Renderer {
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> context;
    ComPtr<IDXGISwapChain> swap;
    ComPtr<ID3D11Texture2D> target;
    ComPtr<ID3D11RenderTargetView> color;
    ComPtr<ID3D11DepthStencilView> depth;

    void create(HWND window, bool forceWarp) {
        DXGI_SWAP_CHAIN_DESC desc{};
        desc.BufferDesc.Width = width;
        desc.BufferDesc.Height = height;
        desc.BufferDesc.Format = rgba;
        desc.SampleDesc.Count = 1;
        desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        desc.BufferCount = 2;
        desc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
        desc.OutputWindow = window;
        desc.Windowed = TRUE;
        auto init = [&](D3D_DRIVER_TYPE driver) {
            const D3D_FEATURE_LEVEL feature = D3D_FEATURE_LEVEL_11_0;
            return D3D11CreateDeviceAndSwapChain(nullptr, driver, nullptr, 0,
                &feature, 1, D3D11_SDK_VERSION, window ? &desc : nullptr,
                window ? swap.ReleaseAndGetAddressOf() : nullptr,
                device.ReleaseAndGetAddressOf(), nullptr, context.ReleaseAndGetAddressOf());
        };
        const bool warp = forceWarp || FAILED(init(D3D_DRIVER_TYPE_HARDWARE));
        if (warp) check(init(D3D_DRIVER_TYPE_WARP), "Create D3D11 device (WARP)");
        ComPtr<IDXGIDevice> dxgi;
        check(device.As(&dxgi), "DXGI interface");
        ComPtr<IDXGIAdapter> adapter;
        check(dxgi->GetAdapter(&adapter), "adapter");
        DXGI_ADAPTER_DESC info{};
        check(adapter->GetDesc(&info), "adapter name");
        char name[512]{};
        WideCharToMultiByte(CP_UTF8, 0, info.Description, -1, name, sizeof(name), nullptr, nullptr);
        std::cout << "Direct3D 11.0 / " << (warp ? "WARP" : "hardware")
                  << "\nRenderer: " << name << std::endl;
    }

    // Allocate resources on startup or resize. A capture uses the same format
    // and pipeline as a visible window, without creating a swap chain.
    void resize(UINT w, UINT h) {
        context->ClearState();
        color.Reset();
        target.Reset();
        depth.Reset();
        D3D11_TEXTURE2D_DESC td{};
        td.Width = w;
        td.Height = h;
        td.MipLevels = td.ArraySize = td.SampleDesc.Count = 1;
        td.Format = rgba;
        td.BindFlags = D3D11_BIND_RENDER_TARGET;
        if (swap) {
            check(swap->ResizeBuffers(0, w, h, DXGI_FORMAT_UNKNOWN, 0), "resize buffers");
            check(swap->GetBuffer(0, IID_PPV_ARGS(&target)), "back buffer");
        } else {
            check(device->CreateTexture2D(&td, nullptr, &target), "capture target");
        }
        check(device->CreateRenderTargetView(target.Get(), nullptr, &color), "color view");
        td.Format = DXGI_FORMAT_D32_FLOAT;
        td.BindFlags = D3D11_BIND_DEPTH_STENCIL;
        ComPtr<ID3D11Texture2D> z;
        check(device->CreateTexture2D(&td, nullptr, &z), "depth texture");
        check(device->CreateDepthStencilView(z.Get(), nullptr, &depth), "depth view");
    }

    void render(UINT w, UINT h, Draw draw) {
        const D3D11_VIEWPORT viewport{0, 0, float(w), float(h), 0, 1};
        context->RSSetViewports(1, &viewport);
        context->OMSetRenderTargets(1, color.GetAddressOf(), depth.Get());
        const float clear[] = {6.f / 255, 18.f / 255, 37.f / 255, 1.f};
        context->ClearRenderTargetView(color.Get(), clear);
        context->ClearDepthStencilView(depth.Get(), D3D11_CLEAR_DEPTH, 1.f, 0);
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

        // Both triangle lessons use counterclockwise vertices in clip space.
        D3D11_RASTERIZER_DESC raster{};
        raster.FillMode = D3D11_FILL_SOLID;
        raster.CullMode = D3D11_CULL_BACK;
        raster.FrontCounterClockwise = TRUE;
        raster.DepthClipEnable = TRUE;
        ComPtr<ID3D11RasterizerState> ccw;
        check(device->CreateRasterizerState(&raster, &ccw), "rasterizer");
        context->RSSetState(ccw.Get());
        Frame f{device.Get(), context.Get(), float(w) / h};
        draw(f);
        if (swap) check(swap->Present(1, 0), "present");
    }

    void capture(const std::string& path) {
        D3D11_TEXTURE2D_DESC desc{};
        target->GetDesc(&desc);
        desc.BindFlags = 0;
        desc.Usage = D3D11_USAGE_STAGING;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        ComPtr<ID3D11Texture2D> staging;
        check(device->CreateTexture2D(&desc, nullptr, &staging), "readback texture");
        context->CopyResource(staging.Get(), target.Get());
        D3D11_MAPPED_SUBRESOURCE map{};
        check(context->Map(staging.Get(), 0, D3D11_MAP_READ, 0, &map), "read pixels");
        std::ofstream file(path, std::ios::binary);
        file << "P6\n" << desc.Width << " " << desc.Height << "\n255\n";
        for (UINT y = 0; y < desc.Height; ++y) {
            const char* row = static_cast<const char*>(map.pData) + y * map.RowPitch;
            for (UINT x = 0; x < desc.Width; ++x) file.write(row + x * 4, 3);
        }
        context->Unmap(staging.Get(), 0);
        file.close();
        if (!file) throw std::runtime_error("Could not write " + path);
        std::cout << "Frame: " << desc.Width << " x " << desc.Height << " -> " << path << '\n';
    }
};
} // namespace

int run(int argc, char** argv, const wchar_t* lesson, Draw draw) {
    try {
        bool warp = false;
        std::string capture;
        for (int i = 1; i < argc; ++i) {
            const std::string arg = argv[i];
            if (arg == "--warp") warp = true;
            else if (arg == "--capture" && i + 1 < argc) capture = argv[++i];
            else throw std::runtime_error("Usage: example.exe [--warp] [--capture frame.ppm]");
        }
        Window window;
        if (capture.empty()) window.open(std::wstring(L"HCDS Lab | Direct3D 11 | ") + lesson);
        Renderer renderer;
        renderer.create(window.handle, warp);
        if (!capture.empty()) {
            renderer.resize(width, height);
            renderer.render(width, height, draw);
            renderer.capture(capture);
            return 0;
        }
        // These scenes are static. Redraw on paint and resize instead of
        // continuously running the GPU while the student edits the code.
        ShowWindow(window.handle, SW_SHOW);
        InvalidateRect(window.handle, nullptr, FALSE);
        MSG msg{};
        UINT w = 0, h = 0;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
            if ((msg.message != WM_PAINT && msg.message != WM_SIZE) || IsIconic(window.handle)) continue;
            RECT rect{};
            GetClientRect(window.handle, &rect);
            if (rect.right <= 0 || rect.bottom <= 0) continue;
            if (w != UINT(rect.right) || h != UINT(rect.bottom)) {
                w = UINT(rect.right);
                h = UINT(rect.bottom);
                renderer.resize(w, h);
            }
            renderer.render(w, h, draw);
        }
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
} // namespace lab
