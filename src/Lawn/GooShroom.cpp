// PvZ 1.5 (v5.32): the Goo-shroom. See GooShroom.h.
#include "GooShroom.h"
#include "AcidShroom.h"
#include "Board.h"
#include "Gladiantuar.h"
#include "MegaGatling.h"
#include "ModArt.h"
#include "PhantomKnight.h"
#include "Plant.h"
#include "Primal.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/Reanimator.h"
#include "graphics/Graphics.h"
#include <algorithm>

using namespace Sexy;

bool GooShroom_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_GOO_SHROOM);
}

bool GooPeashooter_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_GOO_PEASHOOTER);
}

// Ducked down behind his "scare" costume? From halfway through the Scaredy-shroom's own animations
static bool Ducked(Plant* thePlant)
{
    if (thePlant->mState == PlantState::STATE_SCAREDYSHROOM_SCARED)
        return true;
    Reanimation* aReanim = thePlant->mApp->ReanimationTryToGet(thePlant->mBodyReanimID);
    if (aReanim == nullptr)
        return false;
    return (thePlant->mState == PlantState::STATE_SCAREDYSHROOM_LOWERING && aReanim->mAnimTime > 0.5f) ||
        (thePlant->mState == PlantState::STATE_SCAREDYSHROOM_RAISING && aReanim->mAnimTime < 0.5f);
}

bool GooShroom_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    if (thePlant->mIsAsleep)
        return MegaGatling_DrawPlantPicture(thePlant, g, theX, theY, "goo_shroom_sleep", true);
    return MegaGatling_DrawPlantPicture(thePlant, g, theX, theY, Ducked(thePlant) ? "goo_shroom_scared" : "goo_shroom");
}

bool GooShroom_DrawGoo(Graphics* g)
{
    Image* aGoo = ModArt_Get("goo_ball");
    if (aGoo == nullptr)
        return false;
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    aG.DrawImage(aGoo, 14 - aGoo->GetWidth() / 2, 14 - aGoo->GetHeight() / 2);
    return true;
}

void GooShroom_Hit(Zombie* theZombie)
{
    if (theZombie->mDead || theZombie->IsDeadOrDying() || PhantomKnight_IsGhost(theZombie))
        return;
    // the 5 seconds start again, but the next bit of damage comes when it was going to: lots of goo can't put it off
    int aNext = theZombie->mGooTicks > 0 ? (theZombie->mGooTicks - 1) % GOO_EVERY + 1 : GOO_EVERY;
    theZombie->mGooTicks = GOO_TICKS - GOO_EVERY + aNext;
}

void GooShroom_UpdateZombie(Zombie* theZombie)
{
    if (theZombie->mGooTicks <= 0)
        return;
    if (theZombie->IsDeadOrDying() || theZombie->mZombiePhase == ZombiePhase::PHASE_JACK_IN_THE_BOX_POPPING || PhantomKnight_IsGhost(theZombie))
    {
        theZombie->mGooTicks = 0;
        return;
    }
    theZombie->mGooTicks--;
    if (theZombie->mGooTicks % GOO_EVERY != 0)
        return;
    // bosses and flyers that keep their health somewhere else take it the normal way; everybody else past cone, bucket, door...
    if (theZombie->mSkyDragon || theZombie->mSkyCarrier || theZombie->IsFlying() ||
        (theZombie->mGladiantuar != GLAD_NONE && theZombie->mGladiantuar != GLAD_PLAIN))
        theZombie->TakeDamage(GOO_DAMAGE, 0U);
    else
        theZombie->TakeBodyDamage(AcidShroom_Damage(theZombie, GOO_DAMAGE), 0U);
}

void GooShroom_PlantFood(Plant* thePlant)
{
    for (Zombie* aZombie : thePlant->mBoard->mZombies)
    {
        if (!aZombie->mDead && aZombie->mMindControlled == thePlant->mSandboxHypno && aZombie->IsOnBoard() && aZombie->mPosX < BOARD_WIDTH)
            GooShroom_Hit(aZombie);
    }
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_FUME);
}

void GooShroom_Tint(const Zombie* theZombie, Color& theColor)
{
    if (theZombie->mGooTicks > 0 && theColor.mRed == 255 && theColor.mGreen == 255 && theColor.mBlue == 255)
        theColor = Color(185, 120, 235, theColor.mAlpha);
}
