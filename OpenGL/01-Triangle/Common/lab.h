#pragma once

#include <windows.h>
#include <GL/gl.h>

namespace lab {
// The draw callback runs with the shader program and vertex array already bound.
int run(int argc, char** argv, const float (&positions)[6],
        const char* fragmentSource, void (*draw)());
}
