// PvZ 1.5 (v5.00, Bubba): see NewLooks.h.
#include "NewLooks.h"
#include "Zombie.h"
#include "Cheats.h"
#include "DeepSea.h"
#include "Football.h"
#include "ModArt.h"
#include "../LawnApp.h"
#include "../PvzpLib/Reanimator.h"
#include "graphics/Graphics.h"
#include <cmath>
#include <format>

bool DeepSea_DrawPictureZombie(Zombie* theZombie, Sexy::Graphics* g, const char* theName, float theScale);   // DeepSea.cpp

using namespace Sexy;

static constexpr int   BLITZER_FRAMES = 16;
static constexpr float BLITZER_LOOP_DISTANCE = 120.0f;   // px he runs for one loop of his picture (a guess)

bool NewLooks_HasBlitzer()
{
    return ModArt_Known("blitzer_0") && ModArt_Known("blitzer_bare_0");
}

bool NewLooks_DrawBlitzer(Zombie* theZombie, Graphics* g)
{
    if (theZombie->mFootball != FB_BLITZER || theZombie->mSandboxInvisible || !NewLooks_HasBlitzer())
        return false;
    int aFrame;
    if (!theZombie->IsOnBoard())
        aFrame = static_cast<int>(theZombie->mApp->mAppCounter / 10);   // the Almanac
    else if (theZombie->mIsEating && !theZombie->IsImmobilizied())
        aFrame = theZombie->mZombieAge / 6;
    else
        aFrame = static_cast<int>(std::floor(-theZombie->mPosX * BLITZER_FRAMES / BLITZER_LOOP_DISTANCE));   // still when he's stopped
    aFrame = ((aFrame % BLITZER_FRAMES) + BLITZER_FRAMES) % BLITZER_FRAMES;

    Graphics aG(*g);
    if (theZombie->mZombiePhase == ZombiePhase::PHASE_RISING_FROM_GRAVE)
        aG.ClipRect(-100, -200, 400, 324);   // nothing below his feet while he comes out of the ground
    bool aHelmet = theZombie->mHelmType != HelmType::HELMTYPE_NONE;
    return DeepSea_DrawPictureZombie(theZombie, &aG, std::format("{}{}", aHelmet ? "blitzer_" : "blitzer_bare_", aFrame).c_str(), 1.0f);
}

bool NewLooks_ShadesImp(const Zombie* theZombie)
{
    if (theZombie->mZombieType != ZombieType::ZOMBIE_IMP || !ModArt_Known("imp_shades_head"))
        return false;
    // Bubba: only the Blitzer Imp and the Imps in Giga Gathering, not the ones Giga-gargantuars throw anywhere else
    return theZombie->mFootball == FB_BLITZER_IMP ||
        (theZombie->mFootball == FB_NONE && theZombie->mBoard != nullptr && Cheats_IsGigaGathering());
}

static void Wear(Reanimation* theReanim, const char* theTrack, const char* thePicture)
{
    if (!ModArt_Known(thePicture))
        return;
    if (Image* aImage = ModArt_Get(thePicture))
        theReanim->SetImageOverride(theTrack, aImage);
}

void NewLooks_DressGiga(Reanimation* theReanim, int theDamageIndex)
{
    if (!ModArt_Known("giga_head"))
        return;
    Wear(theReanim, "anim_head1", theDamageIndex >= 2 ? "giga_head2" : "giga_head");
    Wear(theReanim, "Zombie_gargantua_body1", theDamageIndex >= 2 ? "giga_body_3" : theDamageIndex == 1 ? "giga_body_2" : "giga_body");
    Wear(theReanim, "Zombie_gargantua_body2", "giga_body2");
    Wear(theReanim, "Zombie_gargantuar_outerarm_upper", "giga_arm_upper");
    Wear(theReanim, "Zombie_gargantuar_outerarm_lower", theDamageIndex >= 1 ? "giga_arm_lower2" : "giga_arm_lower");
    Wear(theReanim, "Zombie_gargantuar_outerarm_hand", "giga_arm_hand");
    Wear(theReanim, "Zombie_gargantua_innerleg_foot", "giga_foot");
    Wear(theReanim, "Zombie_gargantua_innerleg_lower", "giga_innerleg_lower");
    Wear(theReanim, "Zombie_gargantua_innerleg_upper", "giga_innerleg_upper");
    Wear(theReanim, "Zombie_gargantuar_outerleg_foot", theDamageIndex >= 2 ? "giga_foot2" : "giga_foot");
    Wear(theReanim, "Zombie_gargantuar_outerleg_lower", "giga_outerleg_lower");
    Wear(theReanim, "Zombie_gargantuar_outerleg_upper", "giga_outerleg_upper");
    Wear(theReanim, "Zombie_gargantuar_trashcan", "giga_trashcan1");
    Wear(theReanim, "Zombie_gargantuar_trashcan2", "giga_trashcan2");
    Wear(theReanim, "Zombie_gargantuar_rope", "giga_rope");
    // the Imp on his back
    Wear(theReanim, "Zombie_imp_head", "imp_shades_head");
    Wear(theReanim, "Zombie_imp_body1", "imp_shades_body1");
    Wear(theReanim, "Zombie_imp_body2", "imp_shades_body2");
    Wear(theReanim, "Zombie_imp_innerarm_upper", "imp_shades_arm1");
    Wear(theReanim, "Zombie_imp_outerarm_upper", "imp_shades_arm1");
    for (const char* aLeg : { "innerleg_lower", "innerleg_upper", "outerleg_lower", "outerleg_upper" })
        Wear(theReanim, std::format("Zombie_imp_{}", aLeg).c_str(), std::format("imp_shades_{}", aLeg).c_str());
}

static void DressImp(Reanimation* theReanim, bool theHasArm)
{
    Wear(theReanim, "anim_head1", "imp_shades_head");
    Wear(theReanim, "Zombie_imp_body1", "imp_shades_body1");
    Wear(theReanim, "Zombie_imp_body2", "imp_shades_body2");
    Wear(theReanim, "Zombie_imp_innerarm_upper", "imp_shades_arm1");
    Wear(theReanim, "Zombie_imp_outerarm_upper", theHasArm ? "imp_shades_arm1" : "imp_shades_arm1_bone");
    for (const char* aLeg : { "innerleg_lower", "innerleg_upper", "outerleg_lower", "outerleg_upper" })
        Wear(theReanim, std::format("Zombie_imp_{}", aLeg).c_str(), std::format("imp_shades_{}", aLeg).c_str());
}

void NewLooks_Dress(Zombie* theZombie)
{
    bool aGiga = theZombie->mZombieType == ZombieType::ZOMBIE_REDEYE_GARGANTUAR && theZombie->mGladiantuar == 0 && theZombie->mPoseidon == 0;
    bool aImp = !aGiga && NewLooks_ShadesImp(theZombie);
    if (!aGiga && !aImp)
        return;
    Reanimation* aBody = theZombie->mApp->ReanimationTryToGet(theZombie->mBodyReanimID);
    if (aBody == nullptr)
        return;
    // done at every draw, so damage, losing an arm and loading a saved level all keep the look
    if (aGiga)
        NewLooks_DressGiga(aBody, theZombie->GetBodyDamageIndex());
    else
        DressImp(aBody, theZombie->mHasArm);
}

void NewLooks_CharredGiga(Reanimation* theReanim)
{
    // his charred head and blink pictures are only black and white, so a red tint turns just the eyes red
    for (const char* aTrack : { "head", "blink" })
        theReanim->GetTrackInstanceByName(aTrack)->mTrackColor = Color(235, 25, 20);
}
