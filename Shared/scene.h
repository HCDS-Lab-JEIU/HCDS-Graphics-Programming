#pragma once
// Shared geometry for lessons 03 and 04. Units are arbitrary world units.
// Right-handed coordinates, +Y up, camera looking along -Z.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace scene {

struct Vertex {
    float x, y, z;
    float r, g, b;
};
static_assert(sizeof(Vertex) == 6 * sizeof(float));

// The cube spans [-1, 1] on all axes. Each face gets its own four
// vertices so that a corner can have three different face colors.
// Face order: front, right, top, back, left, bottom.
inline constexpr Vertex cube[24] = {
    {-1,-1, 1, .11f,.72f,1.0f}, { 1,-1, 1, .11f,.72f,1.0f},
    { 1, 1, 1, .11f,.72f,1.0f}, {-1, 1, 1, .11f,.72f,1.0f},
    { 1,-1, 1, .09f,.30f,.81f}, { 1,-1,-1, .09f,.30f,.81f},
    { 1, 1,-1, .09f,.30f,.81f}, { 1, 1, 1, .09f,.30f,.81f},
    {-1, 1, 1, .45f,.94f,1.0f}, { 1, 1, 1, .45f,.94f,1.0f},
    { 1, 1,-1, .45f,.94f,1.0f}, {-1, 1,-1, .45f,.94f,1.0f},
    { 1,-1,-1, .72f,.21f,.55f}, {-1,-1,-1, .72f,.21f,.55f},
    {-1, 1,-1, .72f,.21f,.55f}, { 1, 1,-1, .72f,.21f,.55f},
    {-1,-1,-1,1.0f,.38f,.21f}, {-1,-1, 1,1.0f,.38f,.21f},
    {-1, 1, 1,1.0f,.38f,.21f}, {-1, 1,-1,1.0f,.38f,.21f},
    {-1,-1,-1,1.0f,.74f,.23f}, { 1,-1,-1,1.0f,.74f,.23f},
    { 1,-1, 1,1.0f,.74f,.23f}, {-1,-1, 1,1.0f,.74f,.23f}
};

// Viewed from outside, each triangle's vertices wind counterclockwise.
inline constexpr std::uint16_t indices[36] = {
     0, 1, 2,   0, 2, 3,     4, 5, 6,   4, 6, 7,
     8, 9,10,   8,10,11,    12,13,14,  12,14,15,
    16,17,18,  16,18,19,    20,21,22,  20,22,23
};

// Column vectors: clip = projection * view * model * position.
// In memory, element (row r, column c) is m[4*c + r].
struct Mat4 { float m[16]; };
static_assert(sizeof(Mat4) == 64);

inline Mat4 operator*(const Mat4& a, const Mat4& b) {
    Mat4 out{};
    for (int c = 0; c < 4; ++c)
        for (int r = 0; r < 4; ++r)
            for (int k = 0; k < 4; ++k)
                out.m[4*c + r] += a.m[4*k + r] * b.m[4*c + k];
    return out;
}

inline Mat4 translate(float x, float y, float z) {
    return {{1,0,0,0,  0,1,0,0,  0,0,1,0,  x,y,z,1}};
}
inline Mat4 scale(float x, float y, float z) {
    return {{x,0,0,0,  0,y,0,0,  0,0,z,0,  0,0,0,1}};
}
inline Mat4 rotateX(float radians) {
    float c = std::cos(radians), s = std::sin(radians);
    return {{1,0,0,0,  0,c,s,0,  0,-s,c,0,  0,0,0,1}};
}
inline Mat4 rotateY(float radians) {
    float c = std::cos(radians), s = std::sin(radians);
    return {{c,0,-s,0,  0,1,0,0,  s,0,c,0,  0,0,0,1}};
}
inline Mat4 projection(float aspect, bool d3d) {
    // 36-degree vertical field of view. Only the clip-depth mapping differs.
    constexpr float n = .25f, f = 40.0f;
    const float y = 1.0f / std::tan(.31415926536f);
    const float a = d3d ? f / (n-f) : (f+n) / (n-f);
    const float b = d3d ? f*n / (n-f) : 2*f*n / (n-f);
    return {{y/aspect,0,0,0,  0,y,0,0,  0,0,a,-1,  0,0,b,0}};
}

inline Mat4 cubeMVP(float aspect, bool d3d) {
    return projection(aspect,d3d) * translate(0,.07f,-6.15f)
         * rotateX(.38f) * rotateY(-.55f);
}

// Room surfaces use fixed face brightness, not a lighting calculation.
// Multiply by Object::tint in the shader to give each object a color.
struct GrayCube {
    Vertex vertices[24];
    constexpr GrayCube() : vertices{} {
        constexpr float light[6]{.90f,.55f,1.0f,.64f,.74f,.48f};
        for (int i=0; i<24; ++i) {
            const Vertex& p = cube[i];
            const float v = light[i/4];
            vertices[i] = {p.x,p.y,p.z,v,v,v};
        }
    }
};
inline constexpr GrayCube gray{};
inline constexpr auto& roomCube = gray.vertices;

struct Object {
    Mat4 model;
    float tint[4];
};

inline Mat4 view(float eyeX = 0.0f) {
    // Camera at (eyeX, 1.2, 8.5) looking at the origin.
    const float yaw = std::atan2(eyeX, 8.5f);
    const float down = std::atan2(1.2f, std::hypot(eyeX, 8.5f));
    return rotateX(down) * rotateY(-yaw)
         * translate(-eyeX,-1.2f,-8.5f);
}

inline std::vector<Object> room(bool reverse = false) {
    // The transformation order is local scale, then rotation, then placement.
    std::vector<Object> objects;
    auto box = [&](float x, float y, float z,
                   float sx, float sy, float sz, float yaw,
                   float r, float g, float b) {
        auto model = translate(x,y,z) * rotateY(yaw) * scale(sx,sy,sz);
        objects.push_back({model, {r,g,b,1.0f}});
    };
    // Back wall, floor, ceiling, side walls and luminous panel.
    box(0,0,-2.56f,     3.50f,1.80f,.06f, 0, .73f,.82f,.94f);
    box(0,-1.86f,-.35f, 3.50f,.06f,2.27f, 0, .57f,.66f,.78f);
    box(0, 1.86f,-.35f, 3.50f,.06f,2.27f, 0, .74f,.87f,1.0f);
    box(-3.56f,0,-.35f, .06f,1.92f,2.27f, 0,1.0f,.38f,.32f);
    box( 3.56f,0,-.35f, .06f,1.92f,2.27f, 0, .12f,.77f,.82f);
    box(0,1.42f,-2.47f, 1.23f,.08f,.02f,  0,1.0f,1.0f,1.0f);
    // The near box is submitted before the far box. Without depth testing,
    // the blue box incorrectly paints over the yellow one.
    box(-.43f,-.96f, .76f, .84f,.83f,.75f,-.35f,1.0f,.75f,.15f);
    box( .47f,-.40f,-1.38f,.78f,1.39f,.75f,.38f,.12f,.54f,1.0f);
    if (reverse) std::reverse(objects.begin(),objects.end());
    return objects;
}

} // namespace scene
