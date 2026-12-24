#include "Heroes.h"
#include "ModArt.h"
#include "graphics/Graphics.h"
#include "graphics/MemoryImage.h"
#include <algorithm>
#include <cmath>
#include <unordered_map>

using namespace Sexy;
namespace {
Rect VisibleBounds(Image* image, const std::string& art)
{
    // Default portraits are immutable. Scan once, rather than every menu frame.
    static std::unordered_map<std::string, Rect> cache;
    auto found = cache.find(art);
    if (found != cache.end()) return found->second;
    const int w = image->GetWidth(), h = image->GetHeight();
    Rect bounds(0, 0, w, h);
    auto memory = dynamic_cast<MemoryImage*>(image);
    const auto pixels = memory ? memory->GetBits() : nullptr;
    if (pixels) {
        int left = w, top = h, right = -1, bottom = -1;
        for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) {
            if ((pixels[y * w + x] >> 24) == 0) continue;
            left = std::min(left, x); right = std::max(right, x);
            top = std::min(top, y); bottom = std::max(bottom, y);
        }
        if (right >= left && bottom >= top)
            bounds = Rect(left, top, right - left + 1, bottom - top + 1);
    }
    cache.emplace(art, bounds);
    return bounds;
}
}

bool Heroes_DrawPacket(Graphics* g, SeedType seed, float x, float y)
{
    const auto hero = Heroes_Get(seed);
    if (!hero) return false;
    if (hero->idle.frames.empty() || g->mScaleX <= 0 || g->mScaleY <= 0) return true;
    const auto& frame = hero->idle.frames.front();
    auto image = ModArt_Get(frame.art.c_str());
    if (!image || image->GetWidth() <= 0 || image->GetHeight() <= 0) return true;
    const Rect source = VisibleBounds(image, frame.art);
    // A packet is 50x70. Keep art below the label and above the price strip.
    // Rect image drawing does not apply Graphics scale, so scale these bounds explicitly.
    const Rect area((int)std::lround(x + 4 * g->mScaleX),
                    (int)std::lround(y + 8 * g->mScaleY),
                    std::max(1, (int)std::lround(42 * g->mScaleX)),
                    std::max(1, (int)std::lround(44 * g->mScaleY)));
    const float fit = std::min((float)area.mWidth / source.mWidth,
                               (float)area.mHeight / source.mHeight);
    const int w = std::clamp((int)std::lround(source.mWidth * fit), 1, area.mWidth);
    const int h = std::clamp((int)std::lround(source.mHeight * fit), 1, area.mHeight);
    const Rect dest(area.mX + (area.mWidth - w) / 2,
                    area.mY + (area.mHeight - h) / 2, w, h);
    Graphics portrait(*g);
    portrait.ClipRect(area);
    // Inherit packet tint and clipping for cooldown/disabled cards.
    portrait.DrawImage(image, dest, source);
    return true;
}
