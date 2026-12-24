#pragma once
#include "Graphics.h"
namespace Sexy {
struct MemoryImage : Image {
    std::vector<uint32_t> pixels;
    int reads=0;
    uint32_t* GetBits(){++reads;return pixels.data();}
};
}
