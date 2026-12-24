// PvZ 1.5 (v5.06, Bubba): the Metal Conehead and the Rubber Buckethead. See OddHats.h.
#include "OddHats.h"
#include "Board.h"
#include "Cheats.h"
#include "Plant.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/Reanimator.h"
#include "graphics/Graphics.h"
#include "graphics/MemoryImage.h"
#include <algorithm>
#include <cstring>
#include <memory>

using namespace Sexy;

static constexpr int WAVE_CHANCE = 20;   // % of the waves' Coneheads and Bucketheads, once you own the Magnet-shroom

int OddHats_BaseType(int theKind)
{
    return static_cast<int>(theKind == ODD_HAT_METAL_CONE ? ZombieType::ZOMBIE_TRAFFIC_CONE : ZombieType::ZOMBIE_PAIL);
}

void OddHats_Make(Zombie* theZombie, int theKind)
{
    if (theZombie && static_cast<int>(theZombie->mZombieType) == OddHats_BaseType(theKind))
        theZombie->mOddHat = theKind;
}

void OddHats_OnWaveZombie(Zombie* theZombie)
{
    if (theZombie == nullptr || theZombie->mAprilStack > 0 || Cheats_IsCustomMap() ||   // a custom map's waves are just what its maker picked
        (theZombie->mZombieType != ZombieType::ZOMBIE_TRAFFIC_CONE && theZombie->mZombieType != ZombieType::ZOMBIE_PAIL) ||
        !theZombie->mApp->HasSeedType(SeedType::SEED_MAGNETSHROOM))
        return;
    if (Sexy::Rand(100) < WAVE_CHANCE)
        theZombie->mOddHat = theZombie->mZombieType == ZombieType::ZOMBIE_TRAFFIC_CONE ? ODD_HAT_METAL_CONE : ODD_HAT_RUBBER_BUCKET;
}

bool OddHats_IsMetalCone(const Zombie* theZombie)
{
    return theZombie->mOddHat == ODD_HAT_METAL_CONE && theZombie->mHelmType == HelmType::HELMTYPE_TRAFFIC_CONE;
}

bool OddHats_IsRubberBucket(const Zombie* theZombie)
{
    return theZombie->mOddHat == ODD_HAT_RUBBER_BUCKET && theZombie->mHelmType == HelmType::HELMTYPE_PAIL;
}

// The game's own picture of the hat in another material: only the color changes, so the shape and the dents stay
static std::unique_ptr<MemoryImage> Recolor(Image* theImage, bool theMetal)
{
    auto* aSource = static_cast<MemoryImage*>(theImage);
    uint32_t* aSrc = aSource->GetBits();
    int aCount = aSource->mWidth * aSource->mHeight;
    auto aImage = std::make_unique<MemoryImage>();
    aImage->mBits = std::make_unique<uint32_t[]>(aCount + 1);
    aImage->mWidth = aSource->mWidth;
    aImage->mHeight = aSource->mHeight;
    aImage->mHasTrans = true;
    aImage->mHasAlpha = true;
    for (int i = 0; i < aCount; i++)
    {
        uint32_t p = aSrc[i];
        int r = (p >> 16) & 255, g = (p >> 8) & 255, b = p & 255;
        int aLum = (r * 3 + g * 5 + b) / 9;
        if (theMetal)
        {
            // steel: gray with a little blue, and more contrast than the plastic
            int v = std::clamp((aLum - 128) * 5 / 4 + 148, 0, 255);
            r = v * 92 / 100; g = v * 96 / 100; b = std::min(255, v * 106 / 100);
        }
        else
        {
            // red rubber, the brightest spots a bit pink
            int aShine = std::max(0, aLum - 170);
            r = std::min(255, aLum * 13 / 10);
            g = std::min(255, aLum * 3 / 10 + aShine);
            b = std::min(255, aLum * 3 / 10 + aShine);
        }
        aImage->mBits[i] = (p & 0xFF000000u) | (r << 16) | (g << 8) | b;
    }
    aImage->mBits[aCount] = Sexy::MEMORYCHECK_ID;
    aImage->mBitsChangedCount++;
    return aImage;
}

Image* OddHats_Image(int theKind, int theDamageIndex)
{
    static std::unique_ptr<MemoryImage> sImages[2][3];
    int aIndex = std::clamp(theDamageIndex, 0, 2);
    bool aMetal = theKind == ODD_HAT_METAL_CONE;
    std::unique_ptr<MemoryImage>& aImage = sImages[aMetal ? 0 : 1][aIndex];
    if (!aImage)
    {
        Image* aCones[3] = { IMAGE_REANIM_ZOMBIE_CONE1, IMAGE_REANIM_ZOMBIE_CONE2, IMAGE_REANIM_ZOMBIE_CONE3 };
        Image* aBuckets[3] = { IMAGE_REANIM_ZOMBIE_BUCKET1, IMAGE_REANIM_ZOMBIE_BUCKET2, IMAGE_REANIM_ZOMBIE_BUCKET3 };
        Image* aSource = aMetal ? aCones[aIndex] : aBuckets[aIndex];
        if (aSource == nullptr)
            return nullptr;
        aImage = Recolor(aSource, aMetal);
    }
    return aImage.get();
}

void OddHats_Dress(Zombie* theZombie)
{
    bool aMetal = OddHats_IsMetalCone(theZombie);
    if (!aMetal && !OddHats_IsRubberBucket(theZombie))
        return;
    Reanimation* aBody = theZombie->mApp->ReanimationTryToGet(theZombie->mBodyReanimID);
    if (aBody == nullptr)
        return;
    // done at every draw, so damage and loading a saved level both keep the look
    if (Image* aImage = OddHats_Image(theZombie->mOddHat, theZombie->GetHelmDamageIndex()))
        aBody->SetImageOverride(aMetal ? "anim_cone" : "anim_bucket", aImage);
}

void OddHats_MagnetTake(Zombie* theZombie, MagnetItem* theItem)
{
    int aDamageIndex = theZombie->GetHelmDamageIndex();
    theZombie->mHelmHealth = 0;
    theZombie->mHelmType = HelmType::HELMTYPE_NONE;
    theZombie->GetTrackPosition("anim_cone", theItem->mPosX, theItem->mPosY);
    theZombie->ReanimShowPrefix("anim_cone", RENDER_GROUP_HIDDEN);
    theZombie->ReanimShowPrefix("anim_hair", RENDER_GROUP_NORMAL);
    theItem->mPosX -= IMAGE_REANIM_ZOMBIE_CONE1->GetWidth() / 2;
    theItem->mPosY -= IMAGE_REANIM_ZOMBIE_CONE1->GetHeight() / 2;
    theItem->mDestOffsetX = RandRangeFloat(-10.0f, 10.0f) + 25.0f;
    theItem->mDestOffsetY = RandRangeFloat(-10.0f, 10.0f) + 20.0f;
    theItem->mItemType = static_cast<MagnetItemType>(static_cast<int>(MagnetItemType::MAGNET_ITEM_METAL_CONE_1) + aDamageIndex);
}

void OddHats_DrawIcon(Graphics* g, int theKind, float x, float y)
{
    // made once, the way ReanimatorCache::MakeCachedZombieFrame makes the others
    static std::unique_ptr<MemoryImage> sIcons[2];
    std::unique_ptr<MemoryImage>& aIcon = sIcons[theKind == ODD_HAT_METAL_CONE ? 0 : 1];
    if (!aIcon)
    {
        constexpr int W = 200, H = 210;
        aIcon = std::make_unique<MemoryImage>();
        aIcon->mBits = std::make_unique<uint32_t[]>(W * H + 1);
        aIcon->mWidth = W;
        aIcon->mHeight = H;
        aIcon->mHasTrans = true;
        aIcon->mHasAlpha = true;
        memset(aIcon->mBits.get(), 0, W * H * 4);
        aIcon->mBits[W * H] = Sexy::MEMORYCHECK_ID;
        Graphics aG(aIcon.get());
        aG.SetLinearBlend(true);
        Reanimation aReanim;
        aReanim.ReanimationInitializeType(40.0f, 40.0f, ReanimationType::REANIM_ZOMBIE);
        aReanim.SetFramesForLayer("anim_idle");
        Zombie::SetupReanimLayers(&aReanim, static_cast<ZombieType>(OddHats_BaseType(theKind)));
        if (Image* aHat = OddHats_Image(theKind, 0))
            aReanim.SetImageOverride(theKind == ODD_HAT_METAL_CONE ? "anim_cone" : "anim_bucket", aHat);
        aReanim.Draw(&aG);
    }
    PvzpDrawImageScaledF(g, aIcon.get(), x, y, g->mScaleX, g->mScaleY);
}
