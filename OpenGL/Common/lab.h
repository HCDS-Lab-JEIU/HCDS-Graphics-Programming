#pragma once

#include <windows.h>
#include <GL/gl.h>
#include <cstddef>

constexpr GLenum GL_ARRAY_BUFFER = 0x8892;
constexpr GLenum GL_ELEMENT_ARRAY_BUFFER = 0x8893;
constexpr GLenum GL_STATIC_DRAW = 0x88E4;

// Win32 exports GL 1.1. Declare the GL 3.3 entry points used by these lessons.
#define GL33(R, name, ...) \
    using name##Proc = R (APIENTRY *)(__VA_ARGS__); \
    inline name##Proc name = nullptr;
#include "gl33.inc"
#undef GL33

namespace lab {
struct Mesh {
    GLuint program{}, vao{}, vbo{}, ebo{};
    Mesh() = default;
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    ~Mesh();

    GLint uniform(const char* name) const;
    void matrix(const char* name, const float* data) const;
};

extern const char* const triangleVS;
extern const char* const cubeVS;
extern const char* const roomVS;

// Reuse earlier exercises, uploading interleaved XYZ/RGB and 16-bit indices.
void vertices(Mesh& m, const void* data, size_t bytes);
void indices(Mesh& m, const void* data, size_t bytes);

using Setup = void (*)(Mesh&);
using Draw = void (*)(const Mesh&, float aspect);
int run(int argc, char** argv, const wchar_t* name,
        const char* vertex, Setup setup, Draw draw);
} // namespace lab
