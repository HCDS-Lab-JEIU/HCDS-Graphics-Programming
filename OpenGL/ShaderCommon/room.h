#pragma once

#include "lab.h"

namespace room {
// The room owns a single checker texture on texture unit zero in lesson 06.
// The student's sampler callback runs after level zero has been uploaded.
void generateMipmap(GLenum target);

using Sampler = void (*)();
int run(int argc, char** argv, int lesson,
        const char* vertex, const char* fragment,
        Sampler sampler = nullptr);
} // namespace room
