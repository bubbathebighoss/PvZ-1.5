// PvZ 1.5 (v4.63): the Mega Magnet-shroom. See MegaMagnet.h.
#include "MegaMagnet.h"
#include "OddHats.h"
#include "ModArt.h"
#include "PhantomKnight.h"
#include "Primal.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/Reanimator.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "System/ReanimationLawn.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"

using namespace Sexy;

bool MegaMagnet_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_MEGA_MAGNET);
}

static bool HasImp(Zombie* theZombie)
{
    return (theZombie->mZombieType == ZombieType::ZOMBIE_GARGANTUAR || theZombie->mZombieType == ZombieType::ZOMBIE_REDEYE_GARGANTUAR) &&
        theZombie->mHasObject && !theZombie->mPoseidon && !theZombie->mGladiantuar && !theZombie->mFootball &&
        theZombie->mZombiePhase != ZombiePhase::PHASE_GARGANTUAR_THROWING;
}

static bool HasPile(Zombie* theZombie)
{
    return theZombie->mAprilStack > 1 && theZombie->mHelmHealth > 0 &&
        (theZombie->mHelmType == HelmType::HELMTYPE_PAIL || theZombie->mHelmType == HelmType::HELMTYPE_TRAFFIC_CONE);
}

bool MegaMagnet_CanTake(Zombie* theZombie)
{
    return PhantomKnight_IsGhost(theZombie) || theZombie->mPossessed || HasPile(theZombie) ||
        (theZombie->mHelmType == HelmType::HELMTYPE_TRAFFIC_CONE && !OddHats_IsMetalCone(theZombie)) ||   // v5.06: a metal cone goes like any other metal
        theZombie->mShieldType == ShieldType::SHIELDTYPE_NEWSPAPER || HasImp(theZombie);
}

static void SetItem(MagnetItem* theItem, MagnetItemType theType, float theX, float theY)
{
    theItem->mPosX = theX;
    theItem->mPosY = theY;
    theItem->mDestOffsetX = RandRangeFloat(-10.0f, 10.0f) + 20.0f;
    theItem->mDestOffsetY = RandRangeFloat(-10.0f, 10.0f) + 15.0f;
    theItem->mItemType = theType;
}

bool MegaMagnet_Take(Zombie* theZombie, MagnetItem* theItem)
{
    if (!MegaMagnet_CanTake(theZombie))
        return false;
    float aX = theZombie->mPosX + 20.0f, aY = theZombie->mPosY + 20.0f;
    if (PhantomKnight_IsGhost(theZombie))
    {
        SetItem(theItem, MagnetItemType::MAGNET_ITEM_GHOST, aX, aY);
        theZombie->DieWithLoot();
        return true;
    }
    if (theZombie->mPossessed)
    {
        SetItem(theItem, MagnetItemType::MAGNET_ITEM_GHOST, aX, aY);
        PhantomKnight_FreePossessed(theZombie);
        return true;
    }
    bool aPile = HasPile(theZombie);
    if (aPile || theZombie->mHelmType == HelmType::HELMTYPE_TRAFFIC_CONE)
    {
        bool aCone = theZombie->mHelmType == HelmType::HELMTYPE_TRAFFIC_CONE;
        const char* aTrack = aCone ? "anim_cone" : "anim_bucket";
        theZombie->GetTrackPosition(aTrack, aX, aY);
        theZombie->mHelmHealth = 0;
        theZombie->mHelmType = HelmType::HELMTYPE_NONE;
        theZombie->ReanimShowPrefix(aTrack, RENDER_GROUP_HIDDEN);
        theZombie->ReanimShowPrefix("anim_hair", RENDER_GROUP_NORMAL);
        SetItem(theItem, !aPile ? MagnetItemType::MAGNET_ITEM_CONE : aCone ? MagnetItemType::MAGNET_ITEM_CONE_PILE : MagnetItemType::MAGNET_ITEM_BUCKET_PILE,
            aX - 30.0f, aY - 30.0f);
        return true;
    }
    if (theZombie->mShieldType == ShieldType::SHIELDTYPE_NEWSPAPER)
    {
        // gone before he knows it: he isn't angry, he just walks on with empty hands
        theZombie->GetTrackPosition("Zombie_paper_paper", aX, aY);
        theZombie->DetachShield();
        theZombie->ReanimShowPrefix("Zombie_paper_paper", RENDER_GROUP_HIDDEN);
        theZombie->mZombiePhase = ZombiePhase::PHASE_ZOMBIE_NORMAL;
        theZombie->PickRandomSpeed();
        theZombie->mApp->PlayFoley(FoleyType::FOLEY_PAPER);
        SetItem(theItem, MagnetItemType::MAGNET_ITEM_NEWSPAPER, aX - 20.0f, aY - 20.0f);
        return true;
    }
    theZombie->mHasObject = false;
    theZombie->ReanimShowPrefix("Zombie_imp", RENDER_GROUP_HIDDEN);
    theZombie->ReanimShowTrack("Zombie_gargantuar_whiterope", RENDER_GROUP_HIDDEN);
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_IMP);
    SetItem(theItem, MagnetItemType::MAGNET_ITEM_IMP, theZombie->mPosX + 60.0f, theZombie->mPosY - 30.0f);
    return true;
}

static void DrawScaled(Graphics* g, Image* theImage, float theX, float theY, float theScale)
{
    if (theImage)
        PvzpDrawImageCelScaledF(g, theImage, theX, theY, 0, 0, theScale, theScale);
}

bool MegaMagnet_DrawItem(Graphics* g, const MagnetItem* theItem, float theX, float theY)
{
    switch (theItem->mItemType)
    {
    case MagnetItemType::MAGNET_ITEM_PHANTOM_CULET:   DrawScaled(g, ModArt_Get("phantom_culet"), theX, theY, 0.8f);         return true;
    case MagnetItemType::MAGNET_ITEM_PHANTOM_HELMET:  DrawScaled(g, ModArt_Get("phantom_helmet"), theX, theY, 0.8f);        return true;
    case MagnetItemType::MAGNET_ITEM_PHANTOM_CUIRASS: DrawScaled(g, ModArt_Get("phantom_cuirass"), theX, theY, 0.8f);       return true;
    case MagnetItemType::MAGNET_ITEM_GHOST:           DrawScaled(g, ModArt_Get("phantom_ghost"), theX, theY, 0.45f);        return true;
    case MagnetItemType::MAGNET_ITEM_CONE:            DrawScaled(g, IMAGE_REANIM_ZOMBIE_CONE1, theX, theY, 0.8f);           return true;
    case MagnetItemType::MAGNET_ITEM_METAL_CONE_1:   // v5.06
    case MagnetItemType::MAGNET_ITEM_METAL_CONE_2:
    case MagnetItemType::MAGNET_ITEM_METAL_CONE_3:
        DrawScaled(g, OddHats_Image(ODD_HAT_METAL_CONE, static_cast<int>(theItem->mItemType) - static_cast<int>(MagnetItemType::MAGNET_ITEM_METAL_CONE_1)), theX, theY, 0.8f);
        return true;
    case MagnetItemType::MAGNET_ITEM_NEWSPAPER:       DrawScaled(g, IMAGE_REANIM_ZOMBIE_PAPER_PAPER2, theX, theY, 0.8f);    return true;
    case MagnetItemType::MAGNET_ITEM_CONE_PILE:
        for (int i = 0; i < 10; i++)
            DrawScaled(g, IMAGE_REANIM_ZOMBIE_CONE1, theX, theY - i * 6.0f, 0.55f);
        return true;
    case MagnetItemType::MAGNET_ITEM_BUCKET_PILE:
        for (int i = 0; i < 20; i++)
            DrawScaled(g, IMAGE_REANIM_ZOMBIE_BUCKET1, theX, theY - i * 5.0f, 0.5f);
        return true;
    case MagnetItemType::MAGNET_ITEM_IMP:
    {
        Graphics aImpG(*g);
        aImpG.mScaleX = aImpG.mScaleY = 0.35f;
        gLawnApp->mReanimatorCache->DrawCachedZombie(&aImpG, theX, theY, ZombieType::ZOMBIE_IMP);
        return true;
    }
    default:
        return false;
    }
}
