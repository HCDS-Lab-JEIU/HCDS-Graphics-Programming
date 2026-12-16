#include "room.h"
#include "scene.h"

#include <array>
#include <cstdint>
#include <stdexcept>
#include <string>

namespace {
constexpr GLenum vertexStage = 0x8B31;       // GL_VERTEX_SHADER
constexpr GLenum fragmentStage = 0x8B30;     // GL_FRAGMENT_SHADER
constexpr GLenum compileStatus = 0x8B81;     // GL_COMPILE_STATUS
constexpr GLenum linkStatus = 0x8B82;        // GL_LINK_STATUS
constexpr GLenum framebufferSRGB = 0x8DB9;   // GL_FRAMEBUFFER_SRGB

struct Exercise {
    int number;
    const char* send;
    const char* shade;
    room::Sampler sampler;
};
Exercise exercise{};

// Main.cpp supplies the two short functions declared below. Interpolated
// values use smooth (perspective-correct) interpolation by default.
const char* const vertexPreamble = R"(#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 faceColor;
layout(location = 2) in vec2 aUV;
layout(location = 3) in vec3 aNormal;
uniform mat4 model, view, projection;
uniform vec4 tint;
out vec2 uv;
out vec3 worldNormal;
out vec3 base;
void send();
void main() {
    gl_Position = projection * view * model * vec4(position, 1.0);
    base = tint.rgb * faceColor;
    send();
}
#line 1
)";

const char* const fragmentPreamble = R"(#version 330 core
in vec2 uv;
in vec3 worldNormal;
in vec3 base;
uniform vec4 tint;
uniform int objectID;
uniform sampler2D checker;
out vec4 outColor;
vec3 shade();
void main() {
    outColor = vec4(shade(), 1.0);
}
#line 1
)";

template<class Proc>
Proc load(const char* name) {
    auto p = wglGetProcAddress(name);
    auto id = reinterpret_cast<std::uintptr_t>(p);
    if (id <= 3 || id == static_cast<std::uintptr_t>(-1))
        throw std::runtime_error(std::string("Unavailable: ") + name);
    return reinterpret_cast<Proc>(p);
}

void attach(GLuint program, GLenum stage, const char* preamble, const char* body) {
    GLuint shader = glCreateShader(stage);
    const char* sources[] = {preamble, body};
    glShaderSource(shader, 2, sources, nullptr);
    glCompileShader(shader);
    GLint ok = 0;
    glGetShaderiv(shader, compileStatus, &ok);
    if (!ok) {
        char log[4096]{};
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        glDeleteShader(shader);
        const char* name = stage == vertexStage ? "Vertex" : "Fragment";
        throw std::runtime_error(std::string(name) + " shader error:\n" + log);
    }
    glAttachShader(program, shader);
    glDeleteShader(shader);
}

void linkMaterial(lab::Mesh& mesh) {
    // Common/lab.cpp bootstraps the original 04 program. Replace it once,
    // keeping that project's source and build unchanged.
    glUseProgram(0);
    glDeleteProgram(mesh.program);
    mesh.program = glCreateProgram();
    const char* defaultSend = "void send() { uv = aUV; }\n";
    attach(mesh.program, vertexStage, vertexPreamble,
           exercise.send ? exercise.send : defaultSend);
    attach(mesh.program, fragmentStage, fragmentPreamble, exercise.shade);
    glLinkProgram(mesh.program);
    GLint ok = 0;
    glGetProgramiv(mesh.program, linkStatus, &ok);
    if (!ok) {
        char log[4096]{};
        glGetProgramInfoLog(mesh.program, sizeof(log), nullptr, log);
        throw std::runtime_error(std::string("Shader interface error:\n") + log);
    }
    glUseProgram(mesh.program);
}

// Add two attributes to each of the 24 original room vertices.
struct Vertex {
    scene::Vertex p;
    float uv[2];
    float normal[3];
};
static_assert(sizeof(Vertex) == 11 * sizeof(float));

void upload(lab::Mesh& mesh) {
    constexpr float uv[4][2]{{0,0}, {1,0}, {1,1}, {0,1}};
    constexpr float normals[6][3]{
        {0,0,1}, {1,0,0}, {0,1,0}, {0,0,-1}, {-1,0,0}, {0,-1,0}
    };
    Vertex vertices[24]{};
    for (int i = 0; i < 24; ++i) {
        const auto& t = uv[i % 4];
        const auto& n = normals[i / 4];
        vertices[i] = {scene::roomCube[i], {t[0],t[1]}, {n[0],n[1],n[2]}};
    }
    glGenVertexArrays(1, &mesh.vao);
    glBindVertexArray(mesh.vao);
    glGenBuffers(1, &mesh.vbo);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof vertices, vertices, GL_STATIC_DRAW);
    auto attribute = [](GLuint slot, int count, std::size_t offset) {
        glVertexAttribPointer(slot, count, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                              reinterpret_cast<const void*>(offset));
        glEnableVertexAttribArray(slot);
    };
    attribute(0, 3, 0);
    attribute(1, 3, offsetof(scene::Vertex, r));
    attribute(2, 2, offsetof(Vertex, uv));
    attribute(3, 3, offsetof(Vertex, normal));
    lab::indices(mesh, scene::indices, sizeof scene::indices);
}

void setInt(GLuint program, const char* name, GLint value) {
    using Uniform1i = void (APIENTRY *)(GLint, GLint);
    static const auto glUniform1i = load<Uniform1i>("glUniform1i");
    // Inactive uniforms are allowed: each exercise uses a different subset.
    glUniform1i(glGetUniformLocation(program, name), value);
}

void uploadChecker(GLuint program) {
    using Pixel = std::array<GLubyte, 4>;
    constexpr int side = 128;
    Pixel pixels[side][side];
    for (int y = 0; y < side; ++y)
        for (int x = 0; x < side; ++x)
            pixels[y][x] = ((x / 64 + y / 64) % 2 == 0)
                ? Pixel{230,237,246,255} : Pixel{28,53,89,255};

    // A single texture stays bound on the initial texture unit, GL_TEXTURE0.
    // Destroying the only WGL context at program exit releases the texture.
    GLuint texture = 0;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, side, side, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    setInt(program, "checker", 0);
    exercise.sampler();
}

void setup(lab::Mesh& mesh) {
    linkMaterial(mesh);
    upload(mesh);
    if (exercise.sampler) uploadChecker(mesh.program);
    glEnable(GL_CULL_FACE);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glDisable(GL_DITHER);
    // Exercise 08 encodes explicitly in the fragment shader.
    glDisable(framebufferSRGB);
}

void draw(const lab::Mesh& mesh, float aspect) {
    glClear(GL_DEPTH_BUFFER_BIT);
    const auto view = scene::view();
    const auto projection = scene::projection(aspect, false);
    mesh.matrix("view", view.m);
    mesh.matrix("projection", projection.m);
    auto objects = scene::room();
    if (exercise.number == 7) {
        // Local rotation *before* nonuniform scaling makes the difference
        // between M and the inverse transpose visible even on a flat face.
        objects[6].model = scene::translate(-.43f, -.96f, .76f)
                         * scene::scale(.96f, .83f, .42f)
                         * scene::rotateY(-.60f);
    }
    int index = 0;
    for (const auto& object : objects) {
        mesh.matrix("model", object.model.m);
        glUniform4fv(glGetUniformLocation(mesh.program, "tint"), 1, object.tint);
        setInt(mesh.program, "objectID", index++);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_SHORT, nullptr);
    }
}
} // namespace

void room::generateMipmap(GLenum target) {
    using Generate = void (APIENTRY *)(GLenum);
    const auto glGenerateMipmap = load<Generate>("glGenerateMipmap");
    glGenerateMipmap(target);
}

int room::run(int argc, char** argv, int lesson, const char* vertex,
              const char* fragment, Sampler sampler) {
    exercise = {lesson, vertex, fragment, sampler};
    const auto title = L"OpenGL 0" + std::to_wstring(lesson) + L" - GLSL";
    return lab::run(argc, argv, title.c_str(), lab::roomVS, setup, draw);
}
