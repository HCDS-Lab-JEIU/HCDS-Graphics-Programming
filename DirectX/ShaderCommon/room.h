#pragma once
#include "lab.h"

namespace shader {
// room.cpp supplies the shared HLSL Input, Varying and Object definitions
// before compiling each main.cpp string with the Direct3D compiler.
void room(lab::Frame&, int lesson, const char* pixel,
          const char* vertex = nullptr);
void checker(lab::Frame&, const D3D11_SAMPLER_DESC& sampler);
} // namespace shader
