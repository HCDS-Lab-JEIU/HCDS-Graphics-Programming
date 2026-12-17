#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi1_2.h>
#include <wrl/client.h>
#include <cstddef>
#include <filesystem>
#include <iostream>
#include <sstream>
#include <stdexcept>

using Microsoft::WRL::ComPtr;

void check(HRESULT hr, const char* operation)
{
    if (SUCCEEDED(hr)) return;
    std::ostringstream out;
    out << operation << " failed (HRESULT 0x" << std::hex << hr << ")";
    throw std::runtime_error(out.str());
}

ComPtr<ID3DBlob> compile(const char* entry, const char* profile)
{
    const auto path = std::filesystem::u8path(SHADER_DIR) / "triangle.hlsl";
    ComPtr<ID3DBlob> code, log;
    HRESULT hr = D3DCompileFromFile(path.c_str(), nullptr, nullptr, entry, profile,
                                    D3DCOMPILE_ENABLE_STRICTNESS, 0, &code, &log);
    if (log) std::cerr << static_cast<const char*>(log->GetBufferPointer()) << '\n';
    if (FAILED(hr)) std::cerr << "File: " << path.u8string() << '\n';
    check(hr, entry);
    return code;
}

struct Vertex { float position[2]; float color[3]; };

struct Renderer
{
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> context;
    ComPtr<IDXGISwapChain1> swapChain;
    ComPtr<ID3D11RenderTargetView> target;
    ComPtr<ID3D11VertexShader> vs;
    ComPtr<ID3D11PixelShader> ps;
    ComPtr<ID3D11InputLayout> layout;
    ComPtr<ID3D11Buffer> vertices;

    void initialize(HWND window)
    {
        // 장치로 리소스를 만들고, 컨텍스트로 그리기 명령을 보낸다.
        const D3D_FEATURE_LEVEL level = D3D_FEATURE_LEVEL_11_0;
        check(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
                                &level, 1, D3D11_SDK_VERSION, &device, nullptr, &context),
              "D3D11CreateDevice");

        // 장치와 같은 어댑터의 팩터리를 따라가서 창에 백 버퍼 두 장을 연결한다.
        ComPtr<IDXGIDevice> dxgiDevice;
        ComPtr<IDXGIAdapter> adapter;
        ComPtr<IDXGIFactory2> factory;
        check(device.As(&dxgiDevice), "IDXGIDevice");
        check(dxgiDevice->GetAdapter(&adapter), "GetAdapter");
        check(adapter->GetParent(IID_PPV_ARGS(&factory)), "GetParent");
        DXGI_SWAP_CHAIN_DESC1 swap{};
        swap.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        swap.SampleDesc.Count = 1;
        swap.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        swap.BufferCount = 2;
        swap.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
        check(factory->CreateSwapChainForHwnd(device.Get(), window, &swap,
                                              nullptr, nullptr, &swapChain),
              "CreateSwapChainForHwnd");
        check(factory->MakeWindowAssociation(window, DXGI_MWA_NO_ALT_ENTER),
              "MakeWindowAssociation");

        // 같은 파일을 두 번 읽어 각 단계의 바이트코드를 얻는다.
        auto vsCode = compile("VSMain", "vs_5_0");
        auto psCode = compile("PSMain", "ps_5_0");
        check(device->CreateVertexShader(vsCode->GetBufferPointer(), vsCode->GetBufferSize(),
                                         nullptr, &vs), "CreateVertexShader");
        check(device->CreatePixelShader(psCode->GetBufferPointer(), psCode->GetBufferSize(),
                                        nullptr, &ps), "CreatePixelShader");

        // 왼쪽 위가 원점인 화면에서 시계 방향으로 위, 오른쪽, 왼쪽 순서다.
        const Vertex triangle[] = {
            {{ 0.0f,  0.7f}, {1.00f, 0.46f, 0.42f}},
            {{ 0.7f, -0.6f}, {0.23f, 0.50f, 1.00f}},
            {{-0.7f, -0.6f}, {0.21f, 0.91f, 0.81f}}
        };
        D3D11_BUFFER_DESC buffer{};
        buffer.ByteWidth = sizeof(triangle);
        buffer.Usage = D3D11_USAGE_IMMUTABLE;
        buffer.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        D3D11_SUBRESOURCE_DATA data{};
        data.pSysMem = triangle;
        check(device->CreateBuffer(&buffer, &data, &vertices), "CreateBuffer");

        // POSITION과 COLOR0은 triangle.hlsl의 VertexInput에 대응한다.
        const D3D11_INPUT_ELEMENT_DESC elements[] = {
            {"POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, offsetof(Vertex, position),
             D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"COLOR", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, offsetof(Vertex, color),
             D3D11_INPUT_PER_VERTEX_DATA, 0}
        };
        check(device->CreateInputLayout(elements, 2, vsCode->GetBufferPointer(),
                                         vsCode->GetBufferSize(), &layout),
              "CreateInputLayout");
    }

    void resize(UINT width, UINT height)
    {
        // 첫 프레임에는 기존 백 버퍼를 사용한다. 이후에는 참조부터 모두 푼다.
        if (target) {
            context->OMSetRenderTargets(0, nullptr, nullptr);
            target.Reset();
            check(swapChain->ResizeBuffers(0, width, height, DXGI_FORMAT_UNKNOWN, 0),
                  "ResizeBuffers");
        }
        ComPtr<ID3D11Texture2D> backBuffer;
        check(swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer)), "GetBuffer");
        check(device->CreateRenderTargetView(backBuffer.Get(), nullptr, &target),
              "CreateRenderTargetView");
        D3D11_VIEWPORT viewport{0, 0, float(width), float(height), 0, 1};
        context->RSSetViewports(1, &viewport);
    }

    void draw()
    {
        // 플립 방식은 Present 후에 다음 프레임의 출력 대상을 다시 연결한다.
        const float navy[] = {0.035f, 0.055f, 0.105f, 1.0f};
        context->OMSetRenderTargets(1, target.GetAddressOf(), nullptr);
        context->ClearRenderTargetView(target.Get(), navy);

        UINT stride = sizeof(Vertex), offset = 0;
        context->IASetInputLayout(layout.Get());
        context->IASetVertexBuffers(0, 1, vertices.GetAddressOf(), &stride, &offset);
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        context->VSSetShader(vs.Get(), nullptr, 0);
        context->PSSetShader(ps.Get(), nullptr, 0);
        context->Draw(3, 0);
        check(swapChain->Present(1, 0), "Present");
    }
};

bool resizePending = true;
LRESULT CALLBACK windowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (message == WM_SIZE) {
        resizePending = true;
        return 0;
    }
    if (message == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

int main() try
{
    WNDCLASSW wc{};
    wc.lpfnWndProc = windowProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = L"TriangleWindow";
    if (!RegisterClassW(&wc)) throw std::runtime_error("RegisterClassW failed");
    RECT area{0, 0, 960, 540};
    AdjustWindowRect(&area, WS_OVERLAPPEDWINDOW, FALSE);
    HWND window = CreateWindowW(wc.lpszClassName, L"HCDS Lab | Direct3D 11 + HLSL",
                                WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                                area.right - area.left, area.bottom - area.top,
                                nullptr, nullptr, wc.hInstance, nullptr);
    if (!window) throw std::runtime_error("CreateWindowW failed");

    Renderer renderer;
    renderer.initialize(window);
    ShowWindow(window, SW_SHOW);
    for (;;) {
        MSG msg{};
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) return 0;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (resizePending) {
            GetClientRect(window, &area);
            if (IsIconic(window) || !area.right || !area.bottom) {
                WaitMessage();
                continue;
            }
            renderer.resize(area.right, area.bottom);
            resizePending = false;
        }
        renderer.draw();
    }
}
catch (const std::exception& error)
{
    std::cerr << error.what() << '\n';
    return 1;
}
