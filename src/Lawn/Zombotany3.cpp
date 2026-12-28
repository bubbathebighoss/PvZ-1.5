// PvZ 1.5 (v2.76): Zombotany 3 and its zombies. See Zombotany3.h.
#include "Zombotany3.h"
#include "ZombotanyDeluxe.h"   // PvZ 1.5 (v3.41): ZTD_SEASHROOM
#include "Board.h"
#include "Plant.h"
#include "Zombie.h"
#include "Projectile.h"
#include "Cheats.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/Reanimator.h"
#include "../PvzpLib/Attachment.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpParticle.h"
#include "System/ReanimationLawn.h"
#include "graphics/Graphics.h"
#include <algorithm>
#include <cstring>

using namespace Sexy;

static bool gZombotany3 = false;

static const int IMITATER_FIRST_TICKS = 500;    // the first plant 5 s after he steps onto the lawn
static const int IMITATER_EVERY_TICKS = 4500;   // then one every 45 s
static const int LEGENDARY_HEALTH = 1800;
static const float LEGENDARY_SCALE = 1.25f;

void Zombotany3_Start(LawnApp* theApp)
{
    Cheats_ClearModeVariants();
    gZombotany3 = true;
    // Zombotany 2's game mode (the day pool) with its own zombies, name, save file and trophy
    theApp->PreNewGame(GameMode::GAMEMODE_CHALLENGE_WAR_AND_PEAS_2, true);
}

bool Zombotany3_Active()
{
    LawnApp* aApp = static_cast<LawnApp*>(gSexyAppBase);
    return gZombotany3 && aApp && aApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_WAR_AND_PEAS_2;
}

void Zombotany3_ClearFlag()
{
    gZombotany3 = false;
}

const char* Zombotany3_Name(int theKind)
{
    switch (theKind)
    {
    case ZT3_UMBRELLA:  return "Umbrella Leaf Zombie";
    case ZT3_PUFF:      return "Puff-shroom Zombie";
    case ZT3_LEGENDARY: return "Legendary Umbrella Puff-shroom Zombie";
    case ZT3_IMITATER:  return "Imitater Zombie";
    default:            return "";
    }
}

static void PlayIdle(Reanimation* theReanim)
{
    if (theReanim->TrackExists("anim_idle"))
        theReanim->PlayReanim("anim_idle", ReanimLoopType::REANIM_LOOP, 0, 12.0f);
}

// Swap the Peashooter head for another plant. Where the plant sits on the neck is a guess until a screenshot.
static void ReplaceHead(Zombie* theZombie, ReanimationType theType, float theX, float theY, float theScale)
{
    LawnApp* aApp = theZombie->mApp;
    Reanimation* aBodyReanim = aApp->ReanimationTryToGet(theZombie->mBodyReanimID);
    if (aBodyReanim == nullptr || !aBodyReanim->TrackExists("anim_head1"))
        return;
    ReanimatorTrackInstance* aTrack = aBodyReanim->GetTrackInstanceByName("anim_head1");
    Reanimation* aOld = aApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID);
    if (aOld)
    {
        AttachmentReanimTypeDie(aTrack->mAttachmentID, aOld->mReanimationType);
        aOld->ReanimationDie();
    }
    aTrack->mImageOverride = IMAGE_BLANK;
    Reanimation* aHead = aApp->AddReanimation(0.0f, 0.0f, 0, theType);
    PlayIdle(aHead);
    theZombie->mSpecialHeadReanimID = aApp->ReanimationGetID(aHead);
    AttachEffect* aEffect = AttachReanim(aTrack->mAttachmentID, aHead, 0.0f, 0.0f);
    if (aEffect)
        PvzpScaleRotateTransformMatrix(aEffect->mOffset, theX, theY, 0.2f, -theScale, theScale);
}

// v2.78: attachment offsets are in the body reanim's frame-0 pose (that's why v2.76-2.77 floated: they were treated
// as if they were relative to the track). This finds where a point of a track's picture is in that pose.
static void TrackBasePoint(Reanimation* theReanim, int theTrack, float theLocalX, float theLocalY, float& theX, float& theY)
{
    theReanim->mFrameBasePose = 0;   // like the Flag and Peashooter Zombies
    SexyTransform2D aBase;
    theReanim->GetTrackBasePoseMatrix(theTrack, aBase);
    SexyVector2 aPoint = aBase * SexyVector2(theLocalX, theLocalY);
    theX = aPoint.x;
    theY = aPoint.y;
}

// v2.77: the Puff-shroom Zombie is an Imp. His head tracks are found by name (anim_head1, else the first anim_head...),
// blanked, and the Puff-shroom rides on that track. Placement is a guess until a screenshot.
static void ImpPuffHead(Zombie* theZombie)
{
    LawnApp* aApp = theZombie->mApp;
    Reanimation* aBodyReanim = aApp->ReanimationTryToGet(theZombie->mBodyReanimID);
    if (aBodyReanim == nullptr || aBodyReanim->mDefinition == nullptr)
        return;
    int aHeadTrack = -1;
    for (int i = 0; i < aBodyReanim->mDefinition->mTracks.count; i++)
    {
        const char* aName = aBodyReanim->mDefinition->mTracks.tracks[i].mName;
        if (aName == nullptr || strncmp(aName, "anim_head", 9) != 0)
            continue;
        aBodyReanim->mTrackInstances[i].mImageOverride = IMAGE_BLANK;   // hide the Imp's own head
        if (aHeadTrack < 0 || strcmp(aName, "anim_head1") == 0)
            aHeadTrack = i;
    }
    theZombie->ReanimShowPrefix("anim_hair", RENDER_GROUP_HIDDEN);
    if (aHeadTrack < 0)
        return;
    Reanimation* aOld = aApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID);
    if (aOld)
        aOld->ReanimationDie();
    ReanimatorTrackInstance* aTrack = &aBodyReanim->mTrackInstances[aHeadTrack];
    Reanimation* aHead = aApp->AddReanimation(0.0f, 0.0f, 0, ReanimationType::REANIM_PUFFSHROOM);
    PlayIdle(aHead);
    theZombie->mSpecialHeadReanimID = aApp->ReanimationGetID(aHead);
    // the Puff-shroom sits where the Imp's head was: centered on it, its foot a little below the head's middle
    const float aScale = 0.85f;
    float aHeadX, aHeadY;
    TrackBasePoint(aBodyReanim, aHeadTrack, 25.0f, 22.0f, aHeadX, aHeadY);   // middle of the head picture (a guess)
    AttachEffect* aEffect = AttachReanim(aTrack->mAttachmentID, aHead, 0.0f, 0.0f);
    if (aEffect)
        PvzpScaleRotateTransformMatrix(aEffect->mOffset, aHeadX + 40.0f * aScale, aHeadY + 18.0f - 78.0f * aScale, 0.0f, -aScale, aScale);
}

// A plant held up in the flag hand, like the Flag Zombie's flag. Placement is a guess too.
static void HoldPlant(Zombie* theZombie, ReanimationType theType, float theX, float theY, float theScale)   // theX/Y: grip point in the hand picture
{
    LawnApp* aApp = theZombie->mApp;
    Reanimation* aBodyReanim = aApp->ReanimationTryToGet(theZombie->mBodyReanimID);
    if (aBodyReanim == nullptr || !aBodyReanim->TrackExists("Zombie_flaghand"))
        return;
    Reanimation* aOld = aApp->ReanimationTryToGet(theZombie->mZombotany3HeldID);
    if (aOld)
        aOld->ReanimationDie();
    theZombie->ReanimShowPrefix("anim_innerarm", RENDER_GROUP_HIDDEN);
    theZombie->ReanimShowTrack("Zombie_flaghand", RENDER_GROUP_NORMAL);
    theZombie->ReanimShowTrack("Zombie_innerarm_screendoor", RENDER_GROUP_NORMAL);
    ReanimatorTrackInstance* aTrack = aBodyReanim->GetTrackInstanceByName("Zombie_flaghand");
    Reanimation* aHeld = aApp->AddReanimation(0.0f, 0.0f, 0, theType);
    PlayIdle(aHeld);
    theZombie->mZombotany3HeldID = aApp->ReanimationGetID(aHeld);
    // the plant stands on his fist: centered over the hand, its bottom theY px into the hand picture
    float aHandX, aHandY;
    TrackBasePoint(aBodyReanim, aBodyReanim->FindTrackIndex("Zombie_flaghand"), theX, theY, aHandX, aHandY);
    AttachEffect* aEffect = AttachReanim(aTrack->mAttachmentID, aHeld, 0.0f, 0.0f);
    if (aEffect)
        PvzpScaleRotateTransformMatrix(aEffect->mOffset, aHandX + 40.0f * theScale, aHandY - 78.0f * theScale, 0.0f, -theScale, theScale);
}

void Zombotany3_Make(Zombie* theZombie, int theKind)
{
    if (theZombie == nullptr || theKind <= ZT3_NONE || theKind >= NUM_ZT3_KINDS)
        return;
    bool aHeadKind = theKind == ZT3_UMBRELLA || theKind == ZT3_LEGENDARY;
    if (aHeadKind && theZombie->mZombieType != ZombieType::ZOMBIE_PEA_HEAD)
        return;
    if (theKind == ZT3_PUFF && theZombie->mZombieType != ZombieType::ZOMBIE_IMP)
        return;
    theZombie->mZombotany3 = theKind;

    if (theKind == ZT3_UMBRELLA)
        ReplaceHead(theZombie, ReanimationType::REANIM_UMBRELLALEAF, 66.0f, -14.0f, 0.9f);
    else if (theKind == ZT3_PUFF)
        ImpPuffHead(theZombie);
    else if (theKind == ZT3_LEGENDARY)
        ReplaceHead(theZombie, ReanimationType::REANIM_PUFFSHROOM, 64.0f, -46.0f, 1.1f);

    if (theKind == ZT3_LEGENDARY)
    {
        HoldPlant(theZombie, ReanimationType::REANIM_UMBRELLALEAF, 10.0f, 8.0f, 0.85f);   // and an Umbrella Leaf over him
        theZombie->mScaleZombie = LEGENDARY_SCALE;
        theZombie->mBodyHealth = LEGENDARY_HEALTH;
        theZombie->mBodyMaxHealth = LEGENDARY_HEALTH;
    }
    else if (theKind == ZT3_IMITATER)
    {
        HoldPlant(theZombie, ReanimationType::REANIM_IMITATER, 10.0f, 8.0f, 0.6f);
        theZombie->mZombotany3Timer = IMITATER_FIRST_TICKS;
    }
    // v2.77: a held plant needs the walk that moves the flag hand (the other walk left it floating)
    if ((theKind == ZT3_IMITATER || theKind == ZT3_LEGENDARY) && theZombie->mBoard && theZombie->IsOnBoard() &&
        theZombie->mZombiePhase == ZombiePhase::PHASE_ZOMBIE_NORMAL && !theZombie->mIsEating)
        theZombie->StartWalkAnim(0);
}

Zombie* Zombotany3_Spawn(Board* theBoard, int theKind, int theRow, int theFromWave)
{
    ZombieType aType = theKind == ZT3_IMITATER ? ZombieType::ZOMBIE_NORMAL : theKind == ZT3_PUFF ? ZombieType::ZOMBIE_IMP : ZombieType::ZOMBIE_PEA_HEAD;
    Zombie* aZombie = theRow < 0 ? theBoard->AddZombie(aType, theFromWave) : theBoard->AddZombieInRow(aType, theRow, theFromWave);
    if (aZombie)
        Zombotany3_Make(aZombie, theKind);
    return aZombie;
}

void Zombotany3_OverrideWaves(Board* theBoard)
{
    // 40% of the waves' Peashooter Zombies become Imps, which turn into Puff-shroom Zombies as they're made
    if (!Zombotany3_Active())
        return;
    for (int w = 0; w < theBoard->mNumWaves && w < MAX_ZOMBIE_WAVES; w++)
        for (int i = 0; i < MAX_ZOMBIES_IN_WAVE && theBoard->mZombiesInWave[w][i] != ZombieType::ZOMBIE_INVALID; i++)
            if (theBoard->mZombiesInWave[w][i] == ZombieType::ZOMBIE_PEA_HEAD && Rand(100) < 40)
                theBoard->mZombiesInWave[w][i] = ZombieType::ZOMBIE_IMP;
}

void Zombotany3_OnZombieInit(Zombie* theZombie)
{
    // In Zombotany 3 every Imp is a Puff-shroom Zombie, and half the Peashooter Zombies left are Umbrella Leaf Zombies
    if (!Zombotany3_Active() || theZombie->mZombotany3 != ZT3_NONE || theZombie->mBoard == nullptr)
        return;
    if (theZombie->mZombieType == ZombieType::ZOMBIE_IMP)
        Zombotany3_Make(theZombie, ZT3_PUFF);
    else if (theZombie->mZombieType == ZombieType::ZOMBIE_PEA_HEAD && Rand(2) == 0)
        Zombotany3_Make(theZombie, ZT3_UMBRELLA);
}

void Zombotany3_OnWave(Board* theBoard, int theWave)
{
    if (theBoard == nullptr)
        return;
    bool aLastWave = theWave == theBoard->mNumWaves - 1;
    if (Zombotany3_Active() && (theWave % 5 == 4 || aLastWave))
        Zombotany3_Spawn(theBoard, ZT3_IMITATER, -1, theWave);   // an Imitater Zombie every 5th wave and in the last one
    if (Cheats_IsAprilFools() && aLastWave)
        Zombotany3_Spawn(theBoard, ZT3_LEGENDARY, -1, theWave);  // the Legendary one closes April Fools
}

void Zombotany3_DropHead(Zombie* theZombie)
{
    if (theZombie->mZombotany3 == ZT3_PUFF && theZombie->mZombieType == ZombieType::ZOMBIE_IMP)
    {
        // the Imp's Puff-shroom head goes with his head (a Peashooter Zombie's is handled by the game)
        Reanimation* aHead = theZombie->mApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID);
        if (aHead)
            aHead->ReanimationDie();
        theZombie->mSpecialHeadReanimID = ReanimationID::REANIMATIONID_NULL;
    }
    Reanimation* aHeld = theZombie->mApp->ReanimationTryToGet(theZombie->mZombotany3HeldID);
    if (aHeld == nullptr)
        return;
    // the plant falls out of his hand
    theZombie->mApp->AddPvzpParticle(theZombie->mPosX + 40.0f, theZombie->mPosY + 10.0f, theZombie->mRenderOrder + 1, ParticleEffect::PARTICLE_PLANTING);
    aHeld->ReanimationDie();
    theZombie->mZombotany3HeldID = ReanimationID::REANIMATIONID_NULL;
    theZombie->ReanimShowPrefix("anim_innerarm", RENDER_GROUP_NORMAL);
    theZombie->ReanimShowTrack("Zombie_flaghand", RENDER_GROUP_HIDDEN);
    theZombie->ReanimShowTrack("Zombie_innerarm_screendoor", RENDER_GROUP_HIDDEN);
}

// PvZ 1.5 (v5.68, Bubba: "make normal projectiles fly over him... cattails titan peas bottom peas and more should be able to
// hit only"): what can reach somebody as short as a Puff-shroom Zombie. The rest (peas, bees...) goes over his head.
static bool ReachesTiny(const Projectile* theProjectile)
{
    if (theProjectile->mMotionType == ProjectileMotion::MOTION_HOMING || theProjectile->mMotionType == ProjectileMotion::MOTION_LOBBED)
        return true;   // Cattails and Scylla Leviathan aim at him, pults and the Cob Cannon come down on him
    if (theProjectile->mHitsTiny || theProjectile->mHeadDamage > 0 || theProjectile->mShootingStar || theProjectile->mImpShot)
        return true;   // titans' shots, a Star-shroom's shooting star, an Imp Attacker's shot batted back
    switch (theProjectile->mProjectileType)
    {
    case ProjectileType::PROJECTILE_PUFF:    // low little spores
        return !theProjectile->mGoo;
    case ProjectileType::PROJECTILE_SPIKE:   // a Cactus shoots low at zombies on the ground
    case ProjectileType::PROJECTILE_STAR:    // Starfruit sits low; an Electric Pea's orb zaps all around it
    case ProjectileType::PROJECTILE_COBBIG:
        return true;
    default:
        return false;
    }
}

bool Zombotany3_FliesOver(const Projectile* theProjectile, const Zombie* theZombie)
{
    return theZombie->mZombotany3 == ZT3_PUFF && !ReachesTiny(theProjectile);
}

bool Zombotany3_Immune(Zombie* theZombie, Projectile* theProjectile)
{
    if (theZombie == nullptr || theProjectile == nullptr || !theZombie->mHasHead)
        return false;
    if (theZombie->mZombotany3 == ZT3_PUFF)
        return !ReachesTiny(theProjectile);   // v5.68: what can hit him hurts him (this is for the splash of a fire pea that flew over)
    // PvZ 1.5 (v3.41, Bubba): the Legendary one and the Sea-shroom Zombie, both full size, take nothing from regular
    // shots; only Cattail spikes (Electric / Giga too) and the Cob Cannon get through. Explosions aren't shots, so they still hit.
    bool aOnlySpikes = theZombie->mZTDeluxe == ZTD_SEASHROOM || theZombie->mZombotany3 == ZT3_LEGENDARY;
    if (aOnlySpikes)
        return theProjectile->mProjectileType != ProjectileType::PROJECTILE_SPIKE &&
               theProjectile->mProjectileType != ProjectileType::PROJECTILE_COBBIG;
    if (theZombie->mZombotany3 == ZT3_NONE)
        return false;
    if (theZombie->mZombotany3 == ZT3_UMBRELLA && theProjectile->mMotionType == ProjectileMotion::MOTION_LOBBED &&
        theProjectile->mProjectileType != ProjectileType::PROJECTILE_COBBIG)
        return true;   // Cabbage, Kernel, Butter, Melon, Winter Melon... (not the Cob Cannon)
    return false;
}

void Zombotany3_Bounce(Projectile* theProjectile, Zombie* theZombie)
{
    LawnApp* aApp = theProjectile->mApp;
    int aRenderOrder = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_TOP, 0, 1);
    if (theProjectile->mMotionType == ProjectileMotion::MOTION_LOBBED)
    {
        aApp->PlayFoley(FoleyType::FOLEY_UMBRELLA);
        aApp->AddPvzpParticle(theProjectile->mPosX + 20.0f, theProjectile->mPosY + 20.0f, aRenderOrder, ParticleEffect::PARTICLE_UMBRELLA_REFLECT);
        Reanimation* aHead = aApp->ReanimationTryToGet(theZombie->mZombotany3 == ZT3_LEGENDARY ? theZombie->mZombotany3HeldID : theZombie->mSpecialHeadReanimID);
        if (aHead && aHead->TrackExists("anim_block"))
            aHead->PlayReanim("anim_block", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 10, 22.0f);
        theZombie->mZombotany3Timer = theZombie->mZombotany3 == ZT3_IMITATER ? theZombie->mZombotany3Timer : 60;   // back to idle after that
    }
    else
    {
        aApp->PlayFoley(FoleyType::FOLEY_SPLAT);
        aApp->AddPvzpParticle(theProjectile->mPosX - 3.0f, theProjectile->mPosY + 17.0f, aRenderOrder, ParticleEffect::PARTICLE_PUFF_SPLAT);
    }
    theProjectile->Die();
}

// What an Imitater Zombie can turn into: plants that fight from where they stand on a day lawn
static const SeedType kImitaterPicks[] = {
    SeedType::SEED_PEASHOOTER, SeedType::SEED_SNOWPEA, SeedType::SEED_REPEATER, SeedType::SEED_THREEPEATER,
    SeedType::SEED_SPLITPEA, SeedType::SEED_CACTUS, SeedType::SEED_CABBAGEPULT, SeedType::SEED_KERNELPULT,
    SeedType::SEED_MELONPULT, SeedType::SEED_WALLNUT, SeedType::SEED_TALLNUT, SeedType::SEED_CHOMPER,
};

bool Zombotany3_PlantHypno(Board* theBoard, int theSeedInt, int theCol, int theRow, bool theHypno)
{
    SeedType theSeed = static_cast<SeedType>(theSeedInt);
    if (theCol < 0 || theCol >= LawnCols() || theRow < 0 || theRow >= LawnRows())
        return false;
    if (theBoard->CanPlantAt(theCol, theRow, theSeed) != PlantingReason::PLANTING_OK)
    {
        // water or roof: a Lily Pad / Flower Pot first, which stays on nobody's side
        SeedType aBase = theBoard->mPlantRow[theRow] == PlantRowType::PLANTROW_POOL ? SeedType::SEED_LILYPAD : SeedType::SEED_FLOWERPOT;
        if (theBoard->CanPlantAt(theCol, theRow, aBase) != PlantingReason::PLANTING_OK)
            return false;
        theBoard->NewPlant(theCol, theRow, aBase, SeedType::SEED_NONE);
        if (theBoard->CanPlantAt(theCol, theRow, theSeed) != PlantingReason::PLANTING_OK)
            return false;
    }
    Plant* aPlant = theBoard->NewPlant(theCol, theRow, theSeed, SeedType::SEED_NONE);
    if (aPlant == nullptr)
        return false;
    aPlant->mSandboxHypno = theHypno;     // fights for the zombies...
    aPlant->mSandboxBackward = theHypno;  // ...facing your plants
    theBoard->DoPlantingEffects(theCol, theRow, aPlant);
    theBoard->mApp->AddPvzpParticle(aPlant->mX + 40, aPlant->mY + 40, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_IMITATER_MORPH);
    return true;
}

void Zombotany3_Update(Zombie* theZombie)
{
    if (theZombie->mZombotany3 == ZT3_NONE || theZombie->mBoard == nullptr || theZombie->IsDeadOrDying() || !theZombie->mHasHead)
        return;
    LawnApp* aApp = theZombie->mApp;
    if (aApp->mGameScene != GameScenes::SCENE_PLAYING || Cheats_SandboxFrozen())
        return;

    if (theZombie->mZombotany3 != ZT3_IMITATER)
    {
        // an Umbrella Leaf that blocked a shot goes back to its idle
        if (theZombie->mZombotany3Timer > 0 && --theZombie->mZombotany3Timer == 0)
        {
            Reanimation* aHead = aApp->ReanimationTryToGet(theZombie->mZombotany3 == ZT3_LEGENDARY ? theZombie->mZombotany3HeldID : theZombie->mSpecialHeadReanimID);
            if (aHead && aHead->TrackExists("anim_idle"))
                aHead->PlayReanim("anim_idle", ReanimLoopType::REANIM_LOOP, 10, 12.0f);
        }
        return;
    }

    if (theZombie->mX > 720 + LawnExtra() || theZombie->mX < 0 || aApp->ReanimationTryToGet(theZombie->mZombotany3HeldID) == nullptr)
        return;   // only on the lawn, and only while he still has his Imitater
    if (--theZombie->mZombotany3Timer > 0)
        return;
    theZombie->mZombotany3Timer = IMITATER_EVERY_TICKS;

    Board* aBoard = theZombie->mBoard;
    SeedType aSeed = kImitaterPicks[Rand(static_cast<int>(std::size(kImitaterPicks)))];
    int aRow = theZombie->mRow;
    int aCol = aBoard->PixelToGridXKeepOnBoard(theZombie->mX + 40, theZombie->mY);
    bool aHypno = !theZombie->mMindControlled;   // a hypnotized Imitater Zombie makes plants for you
    // his own tile, or the one behind him, or the one in front
    for (int aTry : { 0, 1, -1 })
    {
        if (Zombotany3_PlantHypno(aBoard, aSeed, aCol + aTry, aRow, aHypno))
        {
            aApp->PlayFoley(FoleyType::FOLEY_PLANT);
            return;
        }
    }
}

void Zombotany3_DrawIcon(Graphics* g, LawnApp* theApp, int theKind, float x, float y, float theScale)
{
    // the zombie, then his plant on top (like the Zombotany icons on the Sandbox bar)
    Graphics aG(*g);
    aG.mScaleX = 0.3f * theScale;
    aG.mScaleY = 0.3f * theScale;
    theApp->mReanimatorCache->DrawCachedZombie(&aG, x - 6 * theScale, y + 4 * theScale, theKind == ZT3_PUFF ? ZombieType::ZOMBIE_IMP : ZombieType::ZOMBIE_NORMAL);
    auto aPlant = [&](SeedType theSeed, float theX, float theY, float theSize)
    {
        Graphics aPG(*g);
        aPG.mScaleX = -theSize * theScale;
        aPG.mScaleY = theSize * theScale;
        theApp->mReanimatorCache->DrawCachedPlant(&aPG, x + (theX + theSize * 80.0f) * theScale, y + theY * theScale, theSeed, DrawVariation::VARIATION_NORMAL);
    };
    switch (theKind)
    {
    case ZT3_UMBRELLA:  aPlant(SeedType::SEED_UMBRELLA, 4.0f, -2.0f, 0.24f); break;
    case ZT3_PUFF:      aPlant(SeedType::SEED_PUFFSHROOM, 4.0f, 2.0f, 0.22f); break;   // on the Imp's smaller head
    case ZT3_LEGENDARY: aPlant(SeedType::SEED_PUFFSHROOM, 4.0f, -6.0f, 0.26f); aPlant(SeedType::SEED_UMBRELLA, 16.0f, -12.0f, 0.2f); break;
    case ZT3_IMITATER:  aPlant(SeedType::SEED_IMITATER, 14.0f, 6.0f, 0.18f); break;
    default: break;
    }
}
