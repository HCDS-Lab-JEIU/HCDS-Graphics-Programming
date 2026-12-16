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
using Draw = void (*)();
constexpr int width = 960, height = 540;
constexpr wchar_t className[] = L"HCDS-Graphics-01";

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

// Windows exports OpenGL 1.1 directly. The active driver supplies newer calls.
struct GL {
#define LOAD(result, name, ...) \
    using name##Fn = result (APIENTRY *)(__VA_ARGS__); \
    name##Fn name = glProc<name##Fn>(#name)
    LOAD(GLuint, glCreateShader, GLenum);
    LOAD(void, glShaderSource, GLuint, GLsizei, const char* const*, const GLint*);
    LOAD(void, glCompileShader, GLuint);
    LOAD(void, glGetShaderiv, GLuint, GLenum, GLint*);
    LOAD(void, glGetShaderInfoLog, GLuint, GLsizei, GLsizei*, char*);
    LOAD(void, glDeleteShader, GLuint);
    LOAD(GLuint, glCreateProgram, void);
    LOAD(void, glAttachShader, GLuint, GLuint);
    LOAD(void, glLinkProgram, GLuint);
    LOAD(void, glGetProgramiv, GLuint, GLenum, GLint*);
    LOAD(void, glGetProgramInfoLog, GLuint, GLsizei, GLsizei*, char*);
    LOAD(void, glUseProgram, GLuint);
    LOAD(void, glDeleteProgram, GLuint);
    LOAD(void, glGenVertexArrays, GLsizei, GLuint*);
    LOAD(void, glBindVertexArray, GLuint);
    LOAD(void, glDeleteVertexArrays, GLsizei, const GLuint*);
    LOAD(void, glGenBuffers, GLsizei, GLuint*);
    LOAD(void, glBindBuffer, GLenum, GLuint);
    LOAD(void, glBufferData, GLenum, std::ptrdiff_t, const void*, GLenum);
    LOAD(void, glDeleteBuffers, GLsizei, const GLuint*);
    LOAD(void, glEnableVertexAttribArray, GLuint);
    LOAD(void, glVertexAttribPointer, GLuint, GLint, GLenum, GLboolean, GLsizei, const void*);
#undef LOAD
};

void render(int w, int h, Draw draw) {
    glViewport(0, 0, w, h);
    glClearColor(6.0f/255, 18.0f/255, 37.0f/255, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    draw();
}

LRESULT CALLBACK events(HWND window, UINT msg, WPARAM key, LPARAM param) {
    if (msg == WM_CLOSE || (msg == WM_KEYDOWN && key == VK_ESCAPE)) {
        PostQuitMessage(0);
        return 0;
    }
    if (msg == WM_PAINT) {
        PAINTSTRUCT paint{};
        BeginPaint(window, &paint);
        auto draw = reinterpret_cast<Draw>(GetWindowLongPtrW(window, GWLP_USERDATA));
        if (draw) {
            RECT rect{};
            GetClientRect(window, &rect);
            render(rect.right, rect.bottom, draw);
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

    void open() {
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
        window = CreateWindowExW(0, className, L"HCDS Lab | OpenGL 01 - Triangle",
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
        const int index = ChoosePixelFormat(dc, &format);
        require(index && SetPixelFormat(dc, index, &format), "Failed to select an OpenGL pixel format.");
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
    void show(Draw draw) const {
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(draw));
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
constexpr GLenum GL_ARRAY_BUFFER = 0x8892, GL_STATIC_DRAW = 0x88E4;

struct Triangle {
    GL api;
    GLuint program{}, vao{}, vbo{};

    GLuint compile(GLenum type, const char* source) const {
        const GLuint shader = api.glCreateShader(type);
        api.glShaderSource(shader, 1, &source, nullptr);
        api.glCompileShader(shader);
        GLint ok{};
        api.glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char log[4096]{};
            api.glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
            api.glDeleteShader(shader);
            throw std::runtime_error(std::string(type == GL_VERTEX_SHADER ? "Vertex" : "Fragment") +
                                     " shader failed:\n" + log);
        }
        return shader;
    }

    void setup(const float (&positions)[6], const char* fragment) {
        const char* vertex = R"(#version 330 core
layout(location = 0) in vec2 position;
void main() {
    gl_Position = vec4(position, 0.0, 1.0);
}
)";
        program = api.glCreateProgram();
        for (auto type : {GL_VERTEX_SHADER, GL_FRAGMENT_SHADER}) {
            const auto shader = compile(type, type == GL_VERTEX_SHADER ? vertex : fragment);
            api.glAttachShader(program, shader);
            api.glDeleteShader(shader); // stays alive as long as it is attached
        }
        api.glLinkProgram(program);
        GLint linked{};
        api.glGetProgramiv(program, GL_LINK_STATUS, &linked);
        if (!linked) {
            char log[4096]{};
            api.glGetProgramInfoLog(program, sizeof(log), nullptr, log);
            throw std::runtime_error(std::string("Program link failed:\n") + log);
        }
        api.glUseProgram(program);

        api.glGenVertexArrays(1, &vao);
        api.glBindVertexArray(vao);
        api.glGenBuffers(1, &vbo);
        api.glBindBuffer(GL_ARRAY_BUFFER, vbo);
        api.glBufferData(GL_ARRAY_BUFFER, sizeof(positions), positions, GL_STATIC_DRAW);
        api.glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), nullptr);
        api.glEnableVertexAttribArray(0);
        require(glGetError() == GL_NO_ERROR, "Failed to set up vertex data.");
    }

    ~Triangle() {
        api.glUseProgram(0);
        api.glDeleteProgram(program);
        api.glDeleteVertexArrays(1, &vao);
        api.glDeleteBuffers(1, &vbo);
    }
};

// Read the real back buffer before presentation. PPM rows start at the top.
void saveFrame(const char* file, Draw draw) {
    render(width, height, draw);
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

int lab::run(int argc, char** argv, const float (&positions)[6],
             const char* fragmentSource, void (*draw)()) {
    const bool capture = argc == 3 && std::string(argv[1]) == "--capture";
    if (argc != 1 && !capture) {
        std::cerr << "Usage: " << argv[0] << " [--capture frame.ppm]\n";
        return 2;
    }
    try {
        Window window;
        window.open();
        Triangle triangle;
        triangle.setup(positions, fragmentSource);
        if (capture) saveFrame(argv[2], draw);
        else window.show(draw);
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        if (!capture) MessageBoxA(nullptr, e.what(), "OpenGL error", MB_OK | MB_ICONERROR);
        return 1;
    }
}
