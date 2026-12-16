#include "lab.h"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
struct Frame { lab::Mesh mesh; lab::Draw draw = nullptr; };
constexpr int width = 960, height = 540;
constexpr wchar_t className[] = L"HCDS-Graphics-GL33";

void require(bool ok, const char* what) {
    if (!ok) throw std::runtime_error(what);
}

template<class Proc>
Proc glProc(const char* name) {
    const auto address = wglGetProcAddress(name);
    const auto value = reinterpret_cast<std::uintptr_t>(address);
    if (value <= 3 || value == static_cast<std::uintptr_t>(-1)) {
        throw std::runtime_error(std::string("Driver lacks ") + name +
            ". Please update the GPU driver and verify OpenGL 3.3 support.");
    }
    return reinterpret_cast<Proc>(address);
}

void loadGL() {
#define GL33(R, name, ...) name = glProc<name##Proc>(#name);
#include "gl33.inc"
#undef GL33
}

void render(int w, int h, const Frame& frame) {
    if (w <= 0 || h <= 0) return;
    glViewport(0, 0, w, h);
    glClearColor(6.0f/255, 18.0f/255, 37.0f/255, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    frame.draw(frame.mesh, static_cast<float>(w) / h);
}

LRESULT CALLBACK events(HWND window, UINT msg, WPARAM key, LPARAM param) {
    if (msg == WM_CLOSE || (msg == WM_KEYDOWN && key == VK_ESCAPE)) {
        PostQuitMessage(0);
        return 0;
    }
    if (msg == WM_PAINT) {
        PAINTSTRUCT paint{};
        BeginPaint(window, &paint);
        auto draw = reinterpret_cast<const Frame*>(GetWindowLongPtrW(window, GWLP_USERDATA));
        if (draw) {
            RECT rect{};
            GetClientRect(window, &rect);
            render(rect.right, rect.bottom, *draw);
            SwapBuffers(wglGetCurrentDC());
        }
        EndPaint(window, &paint);
        return 0;
    }
    return DefWindowProcW(window, msg, key, param);
}

struct Window {
    HINSTANCE instance = GetModuleHandleW(nullptr);
    HWND window{};
    HDC dc{};
    HGLRC context{};

    void open(const wchar_t* title) {
        SetProcessDPIAware();
        WNDCLASSW wc{};
        wc.style = CS_OWNDC | CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc = events;
        wc.hInstance = instance;
        wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
        wc.lpszClassName = className;
        require(RegisterClassW(&wc) != 0, "Failed to register the window class.");
        RECT rect{0, 0, width, height};
        constexpr DWORD style = WS_OVERLAPPEDWINDOW;
        AdjustWindowRect(&rect, style, FALSE);
        window = CreateWindowExW(0, className, title,
                    style, CW_USEDEFAULT, CW_USEDEFAULT, rect.right - rect.left,
                    rect.bottom - rect.top, nullptr, nullptr, instance, nullptr);
        require(window != nullptr, "Failed to create the application window.");
        dc = GetDC(window);
        PIXELFORMATDESCRIPTOR format{};
        format.nSize = sizeof(format);
        format.nVersion = 1;
        format.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
        format.iPixelType = PFD_TYPE_RGBA;
        format.cColorBits = 32;
        format.cDepthBits = 24;
        const int index = ChoosePixelFormat(dc, &format);
        require(index && SetPixelFormat(dc, index, &format), "Failed to select an OpenGL pixel format.");
        PIXELFORMATDESCRIPTOR selected{};
        require(DescribePixelFormat(dc, index, sizeof(selected), &selected) &&
                selected.cDepthBits >= 16, "A depth buffer of at least 16 bits is required.");
        // A temporary context lets us obtain the WGL extension for a core context.
        context = wglCreateContext(dc);
        require(context && wglMakeCurrent(dc, context), "Could not initialize WGL.");
        using Create = HGLRC (WINAPI *)(HDC, HGLRC, const int*);
        auto create = glProc<Create>("wglCreateContextAttribsARB");
        constexpr int attributes[] = {
            0x2091, 3,  // WGL_CONTEXT_MAJOR_VERSION_ARB
            0x2092, 3,  // WGL_CONTEXT_MINOR_VERSION_ARB
            0x9126, 1,  // WGL_CONTEXT_PROFILE_MASK_ARB, CORE_PROFILE_BIT
            0
        };
        const HGLRC core = create(dc, nullptr, attributes);
        require(core != nullptr, "OpenGL 3.3 core could not be created. Check the GPU driver.");
        wglMakeCurrent(nullptr, nullptr);
        wglDeleteContext(context);
        context = core;
        require(wglMakeCurrent(dc, context) != FALSE, "Could not activate OpenGL 3.3.");
        loadGL();
        std::cout << "OpenGL " << glGetString(GL_VERSION) << "\n"
                  << "Renderer: " << glGetString(GL_RENDERER) << std::endl;
    }
    ~Window() {
        if (context) {
            wglMakeCurrent(nullptr, nullptr);
            wglDeleteContext(context);
        }
        if (dc) ReleaseDC(window, dc);
        if (window) DestroyWindow(window);
        UnregisterClassW(className, instance);
    }
    void show(const Frame& frame) const {
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(&frame));
        ShowWindow(window, SW_SHOW);
        UpdateWindow(window);
        MSG msg{};
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
};

constexpr GLenum GL_VERTEX_SHADER = 0x8B31, GL_FRAGMENT_SHADER = 0x8B30;
constexpr GLenum GL_COMPILE_STATUS = 0x8B81, GL_LINK_STATUS = 0x8B82;
GLuint compile(GLenum type, const char* source) {
    const GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    GLint ok{};
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[4096]{};
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        glDeleteShader(shader);
        throw std::runtime_error(std::string(type == GL_VERTEX_SHADER ? "Vertex" : "Fragment") +
                                 " shader failed:\n" + log);
    }
    return shader;
}


void link(lab::Mesh& mesh, const char* vertex) {
    const char* fragment = R"(#version 330 core
in vec3 rgb;
out vec4 outColor;
void main() {
    outColor = vec4(rgb, 1.0);
}
)";
    mesh.program = glCreateProgram();
    for (auto type : {GL_VERTEX_SHADER, GL_FRAGMENT_SHADER}) {
        const auto shader = compile(type, type == GL_VERTEX_SHADER ? vertex : fragment);
        glAttachShader(mesh.program, shader);
        glDeleteShader(shader);
    }
    glLinkProgram(mesh.program);
    GLint linked{};
    glGetProgramiv(mesh.program, GL_LINK_STATUS, &linked);
    if (!linked) {
        char log[4096]{};
        glGetProgramInfoLog(mesh.program, sizeof(log), nullptr, log);
        throw std::runtime_error(std::string("Program link failed:\n") + log);
    }
    glUseProgram(mesh.program);
}

// Read the real back buffer before presentation. PPM rows start at the top.
void saveFrame(const char* file, const Frame& frame) {
    render(width, height, frame);
    std::vector<char> rgb(width * height * 3);
    glReadBuffer(GL_BACK);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, width, height, GL_RGB, GL_UNSIGNED_BYTE, rgb.data());
    require(glGetError() == GL_NO_ERROR, "OpenGL readback failed.");
    std::ofstream out(file, std::ios::binary);
    require(out.good(), "Cannot create PPM. Check the output directory.");
    out << "P6\n" << width << " " << height << "\n255\n";
    for (int y = height - 1; y >= 0; --y)
        out.write(rgb.data() + y * width * 3, width * 3);
    out.close();
    require(out.good(), "Failed to write the PPM file.");
    std::cout << "Frame: " << width << " x " << height << " -> " << file << "\n";
}
} // namespace


lab::Mesh::~Mesh() {
    glUseProgram(0);
    glDeleteProgram(program);
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ebo);
}

GLint lab::Mesh::uniform(const char* name) const {
    GLint slot = glGetUniformLocation(program, name);
    if (slot < 0) throw std::runtime_error(std::string("Missing uniform: ") + name);
    return slot;
}

void lab::Mesh::matrix(const char* name, const float* data) const {
    glUniformMatrix4fv(uniform(name), 1, GL_FALSE, data);
}

void lab::vertices(Mesh& m, const void* data, size_t bytes) {
    constexpr GLsizei stride = 6 * sizeof(float);
    glGenVertexArrays(1, &m.vao);
    glBindVertexArray(m.vao);
    glGenBuffers(1, &m.vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m.vbo);
    glBufferData(GL_ARRAY_BUFFER, bytes, data, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, nullptr);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
                          reinterpret_cast<const void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
}

void lab::indices(Mesh& m, const void* data, size_t bytes) {
    glGenBuffers(1, &m.ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, bytes, data, GL_STATIC_DRAW);
}

int lab::run(int argc, char** argv, const wchar_t* name,
             const char* vertex, Setup setup, Draw draw) {
    const bool capture = argc == 3 && std::string(argv[1]) == "--capture";
    if (argc != 1 && !capture) {
        std::cerr << "Usage: " << argv[0] << " [--capture frame.ppm]\n";
        return 2;
    }
    try {
        Window window;
        window.open(name);
        Frame frame;
        frame.draw = draw;
        link(frame.mesh, vertex);
        setup(frame.mesh);
        require(glGetError() == GL_NO_ERROR, "Failed to set up OpenGL state.");
        if (capture) saveFrame(argv[2], frame);
        else window.show(frame);
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        if (!capture) MessageBoxA(nullptr, e.what(), "OpenGL error", MB_OK | MB_ICONERROR);
        return 1;
    }
}
