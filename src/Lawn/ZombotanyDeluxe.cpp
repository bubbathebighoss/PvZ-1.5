// PvZ 1.5 (v3.32): Zombotany Deluxe and its plant zombies. See ZombotanyDeluxe.h.
#include "ZombotanyDeluxe.h"
#include "Board.h"
#include "Challenge.h"
#include "Plant.h"
#include "Zombie.h"
#include "Projectile.h"
#include "Coin.h"
#include "Blizzard.h"
#include "Cheats.h"
#include "DeepSea.h"
#include "System/ReanimationLawn.h"
#include "graphics/Graphics.h"
#include "Zombotany3.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/Reanimator.h"
#include "../PvzpLib/Attachment.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpParticle.h"
#include "System/ReanimationLawn.h"
#include <algorithm>
#include <cstring>

using namespace Sexy;

static bool gZTDActive = false;
static int gSunflowersSent = 0;     // Sunflower Zombies made this game (a Twin needs 2 first)
static bool gMakingChild = false;   // zombies a Sunflower Zombie makes stay plain

static const int SUN_FIRST_TICKS = 600;      // a Sunflower Zombie's first zombie, 6 s after he's on the lawn
static const int SUN_EVERY_TICKS = 1800;     // then one every 18 s (Twin: the same)
static const int CHEW_TICKS = 2500;          // a Chomper Zombie chews 25 s
static const float CHEW_SPEED = 0.35f;       // and walks at about a third of his speed meanwhile
static const int POTATO_ARM_TICKS = 150;     // a Potato Mine Zombie arms 1.5 s after he's on the lawn
static const int SHROOM_IMPS = 3;            // a Sun-shroom Zombie makes 3 Imps, then grows up and makes Basic Zombies
static const int FUME_EVERY_TICKS = 150;     // a Fume-shroom Zombie fumes as often as a Fume-shroom
static const int FUME_RANGE = 340;           // and as far (the Fume-shroom's 4 tiles)
static const int FUME_DAMAGE = 20;
static const int BUSTER_CHEW_TICKS = 100;    // a Grave Buster Zombie takes a second to break a plant
static const float BUSTER_SPEED = 0.8f;      // he runs (a Basic walks 0.23-0.37)
static const int SCAREDY_RANGE = 200;        // a Scaredy-shroom Zombie hides once a plant is this close ahead
static const float FAR_IN_X = 380.0f;        // an Ice-shroom / Doom-shroom Zombie goes off once he's this far in (about column 5)
static const int ICE_FREEZE_TICKS = 600;     // your plants are frozen 6 s...
static const int ICE_SLOW_TICKS = 1500;      // ...then slowed
static const float DOOM_RADIUS = 250.0f;     // the Doom-shroom's
static const int SPIKE_EVERY_TICKS = 20;     // a Spikeweed Zombie hurts the plants right in front of him every 0.2 s...
static const int SPIKE_DAMAGE = 50;          // ...for 50 (a Basic's bite is about 100 a second; this is 250)
static const float SEA_BUFF_HEALTH = 2.0f;   // v3.39: sea plant zombies in the Deep Sea: twice the health...
static const float SEA_BUFF_SPEED = 1.4f;    // ...and faster
static const int SNOW_SLOW_TICKS = 1000;     // a Snow Pea Zombie's pea slows a plant 10 s
static const int SPORE_EVERY_TICKS = 150;    // v3.41: Puff-shroom / Sea-shroom Zombies puff a spore like a Puff-shroom (every 1.5 s)...
static const int SPORE_RANGE = 240;          // ...at the nearest plant up to 3 tiles ahead...
static const int SPORE_DAMAGE = 20;          // ...for a Puff-shroom's 20
static const int CACTUS_SPIKE_DAMAGE = 30;   // v3.42: a Cactus Zombie's spike (a zombie pea is 20)
static const float PLANTERN_PUSH = 0.12f;    // v3.42: extra steps a tick for zombies near a Plantern Zombie (a Basic walks 0.23-0.37)
static const int PUMPKIN_HEALTH = 1370;      // v3.42: a Wall-nut Zombie's 270 + 1100
static const int MAGNET_EVERY_TICKS = 300;   // v3.42: a Magnet-shroom Zombie takes a falling sun every 3 s
// (all the numbers are guesses)

struct ZTDKind
{
    const char*     mName;
    ZombieType      mBody;          // what he's built on
    ReanimationType mHead;          // his plant (on the neck, or the Jack's box for the Cherry Bomb)
    const char*     mIdle;          // the plant's idle animation
    float           mX, mY, mScale; // where the plant sits (v3.33: Y moved down from Bubba's screenshot, the heads floated above the neck)
};

static const ZTDKind kKinds[NUM_ZTD_KINDS] = {
    { "",                       ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_NONE,           "",              0, 0, 0 },
    { "Sunflower Zombie",       ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_SUNFLOWER,      "anim_idle",     62.0f, 18.0f, 0.75f },
    { "Twin Sunflower Zombie",  ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_TWIN_SUNFLOWER, "anim_idle",     62.0f, 20.0f, 0.75f },
    { "Cherry Bomb Zombie",     ZombieType::ZOMBIE_JACK_IN_THE_BOX, ReanimationType::REANIM_CHERRYBOMB,     "anim_idle",     62.0f, 18.0f, 0.75f },
    { "Snow Pea Zombie",        ZombieType::ZOMBIE_PEA_HEAD,        ReanimationType::REANIM_SNOWPEA,        "anim_head_idle", 65.0f, -5.0f, 1.0f },
    { "Repeater Zombie",        ZombieType::ZOMBIE_PEA_HEAD,        ReanimationType::REANIM_REPEATER,       "anim_head_idle", 65.0f, -5.0f, 1.0f },
    { "Chomper Zombie",         ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_CHOMPER,        "anim_idle",     66.0f, 24.0f, 0.65f },
    { "Potato Mine Zombie",     ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_POTATOMINE,     "anim_idle",     60.0f, -8.0f, 0.8f },
    { "Sun-shroom Zombie",      ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_SUNSHROOM,      "anim_idle",     62.0f, 12.0f, 0.8f },
    { "Fume-shroom Zombie",     ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_FUMESHROOM,     "anim_idle",     62.0f, 14.0f, 0.75f },
    { "Grave Buster Zombie",    ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_GRAVE_BUSTER,   "anim_idle",     62.0f, 16.0f, 0.7f },
    { "Hypno-shroom Zombie",    ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_HYPNOSHROOM,    "anim_idle",     62.0f, 14.0f, 0.75f },
    { "Scaredy-shroom Zombie",  ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_SCRAREYSHROOM,  "anim_idle",     62.0f, 16.0f, 0.75f },
    { "Ice-shroom Zombie",      ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_ICESHROOM,      "anim_idle",     62.0f, 14.0f, 0.75f },
    { "Doom-shroom Zombie",     ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_DOOMSHROOM,     "anim_idle",     62.0f, 16.0f, 0.75f },
    { "Lily Pad Zombie",        ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_LILYPAD,        "anim_idle",     62.0f, 30.0f, 0.75f },
    { "Threepeater Zombie",     ZombieType::ZOMBIE_PEA_HEAD,        ReanimationType::REANIM_THREEPEATER,    "anim_idle",     62.0f, 18.0f, 0.7f },
    { "Torchwood Zombie",       ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_TORCHWOOD,      "anim_idle",     62.0f, 16.0f, 0.75f },
    { "Tangle Kelp Zombie",     ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_TANGLEKELP,     "anim_idle",     62.0f, 16.0f, 0.75f },
    { "Spikeweed Zombie",       ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_SPIKEWEED,      "anim_idle",     62.0f, 4.0f, 0.75f },
    { "Sea-shroom Zombie",      ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_SEASHROOM,      "anim_idle",     62.0f, 14.0f, 0.75f },
    { "Plantern Zombie",        ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_PLANTERN,       "anim_idle",     62.0f, 16.0f, 0.75f },
    { "Cactus Zombie",          ZombieType::ZOMBIE_PEA_HEAD,        ReanimationType::REANIM_CACTUS,         "anim_idle",     62.0f, 20.0f, 0.7f },
    { "Blover Zombie",          ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_BLOVER,         "anim_idle",     62.0f, 16.0f, 0.75f },
    { "Split Pea Zombie",       ZombieType::ZOMBIE_PEA_HEAD,        ReanimationType::REANIM_SPLITPEA,       "anim_head_idle", 65.0f, -5.0f, 1.0f },
    { "Starfruit Zombie",       ZombieType::ZOMBIE_PEA_HEAD,        ReanimationType::REANIM_STARFRUIT,      "anim_idle",     62.0f, 16.0f, 0.75f },
    { "Pumpkin Zombie",         ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_PUMPKIN,        "anim_idle",     62.0f, 26.0f, 0.75f },
    { "Magnet-shroom Zombie",   ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_MAGNETSHROOM,   "anim_idle",     62.0f, 16.0f, 0.75f },
};

// v3.39: for the Sandbox bar: a short label and the plant drawn on the icon
static const char* kShort[NUM_ZTD_KINDS] = {
    "", "SUNFLWR", "TWIN", "CHERRY", "SNOWPEA", "REPEATR", "CHOMPER", "POTATO", "SUNSHRM", "FUME", "GRAVE", "HYPNO",
    "SCAREDY", "ICE", "DOOM", "LILY", "THREE", "TORCH", "KELP", "SPIKE", "SEASHRM", "PLANTRN", "CACTUS", "BLOVER", "SPLIT", "STAR", "PUMPKIN", "MAGNET",
};
static const SeedType kIconSeed[NUM_ZTD_KINDS] = {
    SeedType::SEED_NONE, SeedType::SEED_SUNFLOWER, SeedType::SEED_TWINSUNFLOWER, SeedType::SEED_CHERRYBOMB, SeedType::SEED_SNOWPEA,
    SeedType::SEED_REPEATER, SeedType::SEED_CHOMPER, SeedType::SEED_POTATOMINE, SeedType::SEED_SUNSHROOM, SeedType::SEED_FUMESHROOM,
    SeedType::SEED_GRAVEBUSTER, SeedType::SEED_HYPNOSHROOM, SeedType::SEED_SCAREDYSHROOM, SeedType::SEED_ICESHROOM,
    SeedType::SEED_DOOMSHROOM, SeedType::SEED_LILYPAD, SeedType::SEED_THREEPEATER, SeedType::SEED_TORCHWOOD,
    SeedType::SEED_TANGLEKELP, SeedType::SEED_SPIKEWEED, SeedType::SEED_SEASHROOM,
    SeedType::SEED_PLANTERN, SeedType::SEED_CACTUS, SeedType::SEED_BLOVER, SeedType::SEED_SPLITPEA, SeedType::SEED_STARFRUIT,
    SeedType::SEED_PUMPKINSHELL, SeedType::SEED_MAGNETSHROOM,};

static LawnApp* App() { return static_cast<LawnApp*>(gSexyAppBase); }

static int gZTDWorld = ZTD_WORLD_DAY;

static GameMode WorldMode(int theWorld)
{
    switch (theWorld)
    {
    case ZTD_WORLD_NIGHT:    return GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_2;
    case ZTD_WORLD_POOL:
    case ZTD_WORLD_DEEP_SEA: return GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_3;
    case ZTD_WORLD_FOG:      return GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_4;
    case ZTD_WORLD_BLIZZARD: return GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_5;
    default:                 return GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_1;
    }
}

bool ZombotanyDeluxe_Active()
{
    LawnApp* aApp = App();
    return gZTDActive && aApp && aApp->mGameMode == WorldMode(gZTDWorld);
}

int ZombotanyDeluxe_World()
{
    return ZombotanyDeluxe_Active() ? gZTDWorld : -1;
}

const char* ZombotanyDeluxe_WorldName(int theWorld)
{
    static const char* kNames[NUM_ZTD_WORLDS] = { "DAY", "NIGHT", "POOL", "FOG", "BLIZZARD", "DEEP SEA" };
    return theWorld >= 0 && theWorld < NUM_ZTD_WORLDS ? kNames[theWorld] : "";
}

const char* ZombotanyDeluxe_SaveTag()
{
    static const char* kTags[NUM_ZTD_WORLDS] = { "_ztdeluxe", "_ztdnight", "_ztdpool", "_ztdfog", "_ztdblizzard", "_ztdsea" };
    return ZombotanyDeluxe_Active() ? kTags[gZTDWorld] : "";
}

const char* ZombotanyDeluxe_BoardName()
{
    static const char* kNames[NUM_ZTD_WORLDS] = { "Zombotany Deluxe", "Zombotany Deluxe: Night", "Zombotany Deluxe: Pool",
        "Zombotany Deluxe: Fog", "Zombotany Deluxe: Blizzard", "Zombotany Deluxe: Deep Sea" };
    return kNames[ZombotanyDeluxe_Active() ? gZTDWorld : 0];
}

bool ZombotanyDeluxe_Blizzard() { return ZombotanyDeluxe_World() == ZTD_WORLD_BLIZZARD; }
bool ZombotanyDeluxe_DeepSea()  { return ZombotanyDeluxe_World() == ZTD_WORLD_DEEP_SEA; }

const char* ZombotanyDeluxe_Short(int theKind)
{
    return theKind > ZTD_NONE && theKind < NUM_ZTD_KINDS ? kShort[theKind] : "";
}

int ZombotanyDeluxe_BaseType(int theKind)
{
    return static_cast<int>(theKind > ZTD_NONE && theKind < NUM_ZTD_KINDS ? kKinds[theKind].mBody : ZombieType::ZOMBIE_NORMAL);
}

void ZombotanyDeluxe_DrawIcon(Graphics* g, LawnApp* theApp, int theKind, float x, float y, float theScale)
{
    // like the Zombotany 3 icons: the zombie, then his plant where his head is
    if (theKind <= ZTD_NONE || theKind >= NUM_ZTD_KINDS)
        return;
    Graphics aG(*g);
    aG.mScaleX = 0.3f * theScale;
    aG.mScaleY = 0.3f * theScale;
    ZombieType aBody = kKinds[theKind].mBody == ZombieType::ZOMBIE_PEA_HEAD ? ZombieType::ZOMBIE_NORMAL : kKinds[theKind].mBody;
    theApp->mReanimatorCache->DrawCachedZombie(&aG, x - 6 * theScale, y + 4 * theScale, aBody);
    Graphics aPG(*g);
    float aSize = 0.24f;
    aPG.mScaleX = -aSize * theScale;
    aPG.mScaleY = aSize * theScale;
    theApp->mReanimatorCache->DrawCachedPlant(&aPG, x + (4.0f + aSize * 80.0f) * theScale, y - 2.0f * theScale, kIconSeed[theKind], DrawVariation::VARIATION_NORMAL);
}

bool ZombotanyDeluxe_Open(LawnApp* theApp, bool theCheat)
{
    return theCheat || theApp->HasBeatenChallenge(GameMode::GAMEMODE_CHALLENGE_WAR_AND_PEAS_2);
}

void ZombotanyDeluxe_Start(LawnApp* theApp, int theWorld)
{
    Cheats_ClearModeVariants();
    gZTDActive = true;
    gZTDWorld = std::clamp(theWorld, 0, NUM_ZTD_WORLDS - 1);
    gSunflowersSent = 0;
    theApp->PreNewGame(WorldMode(gZTDWorld), true);
}

void ZombotanyDeluxe_ClearFlag()
{
    gZTDActive = false;
}

const char* ZombotanyDeluxe_Name(int theKind)
{
    return theKind > ZTD_NONE && theKind < NUM_ZTD_KINDS ? kKinds[theKind].mName : "";
}

static int Round(Board* theBoard)
{
    return theBoard && theBoard->mChallenge ? theBoard->mChallenge->mSurvivalStage : 0;
}

// ---- looks ---------------------------------------------------------------------------------------------------------
static void PlayAnim(Reanimation* theReanim, const char* theAnim, ReanimLoopType theLoop, float theRate)
{
    if (theReanim && theReanim->TrackExists(theAnim))
        theReanim->PlayReanim(theAnim, theLoop, 10, theRate);
}

// the plant on his neck, where a Peashooter Zombie's head goes
static void PlantHead(Zombie* theZombie, const ZTDKind& theKind)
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
    theZombie->ReanimShowPrefix("anim_hair", RENDER_GROUP_HIDDEN);
    theZombie->ReanimShowPrefix("anim_head2", RENDER_GROUP_HIDDEN);
    aTrack->mImageOverride = IMAGE_BLANK;
    aBodyReanim->mFrameBasePose = 0;   // offsets are in the frame-0 pose, like the Peashooter Zombie's
    Reanimation* aHead = aApp->AddReanimation(0.0f, 0.0f, 0, theKind.mHead);
    PlayAnim(aHead, theKind.mIdle, ReanimLoopType::REANIM_LOOP, 15.0f);
    theZombie->mSpecialHeadReanimID = aApp->ReanimationGetID(aHead);
    AttachEffect* aEffect = AttachReanim(aTrack->mAttachmentID, aHead, 0.0f, 0.0f);
    if (aEffect)
        PvzpScaleRotateTransformMatrix(aEffect->mOffset, theKind.mX, theKind.mY, 0.2f, -theKind.mScale, theKind.mScale);
}

// the Cherry Bomb Zombie: the Jack's box and handle are hidden and a Cherry Bomb rides where the box was
static void CherryBox(Zombie* theZombie, const ZTDKind& theKind)
{
    LawnApp* aApp = theZombie->mApp;
    Reanimation* aBodyReanim = aApp->ReanimationTryToGet(theZombie->mBodyReanimID);
    if (aBodyReanim == nullptr || !aBodyReanim->TrackExists("Zombie_jackbox_box"))
        return;
    int aBoxTrack = aBodyReanim->FindTrackIndex("Zombie_jackbox_box");
    theZombie->ReanimShowPrefix("Zombie_jackbox_box", RENDER_GROUP_HIDDEN);
    theZombie->ReanimShowPrefix("Zombie_jackbox_handle", RENDER_GROUP_HIDDEN);
    aBodyReanim->mFrameBasePose = 0;
    SexyTransform2D aBase;
    aBodyReanim->GetTrackBasePoseMatrix(aBoxTrack, aBase);
    SexyVector2 aPoint = aBase * SexyVector2(30.0f, 30.0f);   // about the middle of the box picture (a guess)
    Reanimation* aCherry = aApp->AddReanimation(0.0f, 0.0f, 0, theKind.mHead);
    PlayAnim(aCherry, theKind.mIdle, ReanimLoopType::REANIM_LOOP, 15.0f);
    theZombie->mZombotany3HeldID = aApp->ReanimationGetID(aCherry);   // the held-plant slot: dies with the body
    AttachEffect* aEffect = AttachReanim(aBodyReanim->mTrackInstances[aBoxTrack].mAttachmentID, aCherry, 0.0f, 0.0f);
    if (aEffect)
        PvzpScaleRotateTransformMatrix(aEffect->mOffset, aPoint.x - 40.0f * theKind.mScale, aPoint.y - 50.0f * theKind.mScale, 0.0f,
            theKind.mScale, theKind.mScale);
}

// v3.37: the Threepeater Zombie's head is the whole Threepeater, with its three heads on it like the plant's
static Reanimation* AddPart(LawnApp* theApp, ReanimationType theType, const char* theAnim, Reanimation* theOn, const char* theTrack)
{
    if (theOn == nullptr || !theOn->TrackExists(theTrack))
        return nullptr;
    Reanimation* aPart = theApp->AddReanimation(0.0f, 0.0f, 0, theType);
    aPart->mLoopType = ReanimLoopType::REANIM_LOOP;
    aPart->mAnimRate = 15.0f;
    aPart->SetFramesForLayer(theAnim);
    aPart->AttachToAnotherReanimation(theOn, theTrack);   // dies with the head
    return aPart;
}

static void ThreeHeads(Zombie* theZombie)
{
    LawnApp* aApp = theZombie->mApp;
    Reanimation* aBody = aApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID);
    AddPart(aApp, ReanimationType::REANIM_THREEPEATER, "anim_head_idle1", aBody, "anim_head1");
    AddPart(aApp, ReanimationType::REANIM_THREEPEATER, "anim_head_idle2", aBody, "anim_head2");
    AddPart(aApp, ReanimationType::REANIM_THREEPEATER, "anim_head_idle3", aBody, "anim_head3");
}

// v3.37: the plant a Lily Pad Zombie carries (mZTDState), drawn sitting on his Lily Pad
static const int kLilyPicks[] = {
    SeedType::SEED_PEASHOOTER, SeedType::SEED_SNOWPEA, SeedType::SEED_REPEATER, SeedType::SEED_WALLNUT,
    SeedType::SEED_CABBAGEPULT, SeedType::SEED_KERNELPULT, SeedType::SEED_MELONPULT, SeedType::SEED_SQUASH,
    SeedType::SEED_THREEPEATER, SeedType::SEED_TALLNUT, SeedType::SEED_SPIKEWEED, SeedType::SEED_TORCHWOOD,
};

static void LilyRider(Zombie* theZombie)
{
    LawnApp* aApp = theZombie->mApp;
    Reanimation* aLily = aApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID);
    if (aLily == nullptr || aLily->mDefinition == nullptr || aLily->mDefinition->mTracks.count <= 0)
        return;
    SeedType aSeed = static_cast<SeedType>(theZombie->mZTDState);
    ReanimationType aType = GetPlantDefinition(aSeed).mReanimationType;
    Reanimation* aPlant = aApp->AddReanimation(0.0f, 0.0f, 0, aType);
    aPlant->mLoopType = ReanimLoopType::REANIM_LOOP;
    aPlant->mAnimRate = 15.0f;
    if (aPlant->TrackExists("anim_idle"))
        aPlant->SetFramesForLayer("anim_idle");
    // the peashooters' heads are a second copy on the stem, like the plants
    if (aPlant->TrackExists("anim_head_idle"))
        AddPart(aApp, aType, "anim_head_idle", aPlant, aPlant->TrackExists("anim_stem") ? "anim_stem" : "anim_idle");
    else if (aSeed == SeedType::SEED_THREEPEATER)
    {
        AddPart(aApp, aType, "anim_head_idle1", aPlant, "anim_head1");
        AddPart(aApp, aType, "anim_head_idle2", aPlant, "anim_head2");
        AddPart(aApp, aType, "anim_head_idle3", aPlant, "anim_head3");
    }
    aLily->mFrameBasePose = 0;
    AttachEffect* aEffect = AttachReanim(aLily->mTrackInstances[0].mAttachmentID, aPlant, 0.0f, 0.0f);   // (v3.42: or on the Pumpkin)
    if (aEffect)
        PvzpScaleRotateTransformMatrix(aEffect->mOffset, 0.0f, -45.0f, 0.0f, 0.9f, 0.9f);   // on top of the pad (a guess)
}

void ZombotanyDeluxe_Make(Zombie* theZombie, int theKind)
{
    if (theZombie == nullptr || theKind <= ZTD_NONE || theKind >= NUM_ZTD_KINDS)
        return;
    const ZTDKind& aKind = kKinds[theKind];
    if (theZombie->mZombieType != aKind.mBody)
        return;
    theZombie->mZTDeluxe = theKind;
    theZombie->mZTDState = 0;
    theZombie->mZTDTimer = 0;
    PlantHead(theZombie, aKind);
    if (theKind == ZTD_CHERRY)
    {
        // v3.38 (Bubba): the Cherry Bomb is his head now; the Jack's box and handle stay hidden (he still goes off like a Jack).
        // If his body has no head track, the v3.32 look (a Cherry Bomb where the box was) is the fallback.
        if (theZombie->mSpecialHeadReanimID == ReanimationID::REANIMATIONID_NULL)
            CherryBox(theZombie, aKind);
        else
        {
            theZombie->ReanimShowPrefix("Zombie_jackbox_box", RENDER_GROUP_HIDDEN);
            theZombie->ReanimShowPrefix("Zombie_jackbox_handle", RENDER_GROUP_HIDDEN);
        }
    }
    if (theKind == ZTD_THREEPEATER)
        ThreeHeads(theZombie);
    else if (theKind == ZTD_SPLITPEA)
    {
        // v3.42: the Split Pea's back head, a second copy on his neck (kept in the held-plant slot, so it goes with him)
        Reanimation* aBodyReanim = theZombie->mApp->ReanimationTryToGet(theZombie->mBodyReanimID);
        if (aBodyReanim && aBodyReanim->TrackExists("anim_head1") && theZombie->mSpecialHeadReanimID != ReanimationID::REANIMATIONID_NULL)
        {
            ReanimatorTrackInstance* aTrack = aBodyReanim->GetTrackInstanceByName("anim_head1");
            Reanimation* aBack = theZombie->mApp->AddReanimation(0.0f, 0.0f, 0, ReanimationType::REANIM_SPLITPEA);
            PlayAnim(aBack, "anim_splitpea_idle", ReanimLoopType::REANIM_LOOP, 15.0f);
            theZombie->mZombotany3HeldID = theZombie->mApp->ReanimationGetID(aBack);
            AttachEffect* aEffect = AttachReanim(aTrack->mAttachmentID, aBack, 0.0f, 0.0f);
            if (aEffect)
                PvzpScaleRotateTransformMatrix(aEffect->mOffset, aKind.mX, aKind.mY, 0.2f, -aKind.mScale, aKind.mScale);
        }
    }
    else if (theKind == ZTD_LILYPAD || theKind == ZTD_PUMPKIN)
    {
        theZombie->mZTDState = kLilyPicks[Sexy::Rand(static_cast<int>(sizeof(kLilyPicks) / sizeof(kLilyPicks[0])))];
        LilyRider(theZombie);
    }

    if ((theKind == ZTD_LILYPAD || theKind == ZTD_TANGLEKELP || theKind == ZTD_SEASHROOM) && DeepSea_Active())
    {
        // v3.39 (Bubba): sea plant zombies are buffed in the Deep Sea
        theZombie->mBodyHealth = static_cast<int>(theZombie->mBodyHealth * SEA_BUFF_HEALTH);
        theZombie->mBodyMaxHealth = static_cast<int>(theZombie->mBodyMaxHealth * SEA_BUFF_HEALTH);
        theZombie->PickRandomSpeed();   // ZombotanyDeluxe_Speed makes him faster
    }
    switch (theKind)
    {
    case ZTD_SUNFLOWER:
        if (theZombie->mFromWave >= 0)
            gSunflowersSent++;   // the ones on the street before a round don't count
        theZombie->mZTDTimer = SUN_FIRST_TICKS;
        break;
    case ZTD_TWIN_SUNFLOWER:
    case ZTD_SUNSHROOM:
        theZombie->mZTDTimer = SUN_FIRST_TICKS;
        break;
    case ZTD_FUME:
        theZombie->mZTDTimer = FUME_EVERY_TICKS;
        break;
    case ZTD_SPIKEWEED:
        theZombie->mZTDTimer = SPIKE_EVERY_TICKS;
        break;
    case ZTD_SEASHROOM:
        theZombie->mZTDTimer = SPORE_EVERY_TICKS;
        break;
    case ZTD_PUMPKIN:
        theZombie->mBodyHealth = theZombie->mBodyMaxHealth = PUMPKIN_HEALTH;   // v3.42: a Wall-nut Zombie's health
        break;
    case ZTD_MAGNET:
        theZombie->mZTDTimer = MAGNET_EVERY_TICKS;
        break;
    case ZTD_CACTUS:
    case ZTD_SPLITPEA:
    case ZTD_STARFRUIT:
        theZombie->mPhaseCounter = std::max(theZombie->mPhaseCounter, 150);
        break;
    case ZTD_GRAVEBUSTER:
        theZombie->PickRandomSpeed();   // now with his running speed (ZombotanyDeluxe_Speed)
        break;
    case ZTD_POTATO:
        theZombie->mZTDTimer = POTATO_ARM_TICKS;   // counts down once he's on the lawn; armed at 0 (mZTDState 1)
        break;
    case ZTD_SNOWPEA:
    case ZTD_REPEATER:
        theZombie->mPhaseCounter = std::max(theZombie->mPhaseCounter, 150);
        break;
    case ZTD_THREEPEATER:
        theZombie->mPhaseCounter = std::max(theZombie->mPhaseCounter, 150);
        break;
    default:
        break;
    }
}

Zombie* ZombotanyDeluxe_Spawn(Board* theBoard, int theKind, int theRow, int theFromWave)
{
    if (theKind <= ZTD_NONE || theKind >= NUM_ZTD_KINDS)
        return nullptr;
    ZombieType aType = kKinds[theKind].mBody;
    if (theKind == ZTD_SEASHROOM && (theRow < 0 || theBoard->mPlantRow[theRow] != PlantRowType::PLANTROW_POOL))
        return nullptr;   // v3.41: the Sea-shroom Zombie only goes in the water
    gMakingChild = true;   // no second roll in OnZombieInit
    Zombie* aZombie = theRow < 0 ? theBoard->AddZombie(aType, theFromWave) : theBoard->AddZombieInRow(aType, theRow, theFromWave);
    gMakingChild = false;
    if (aZombie)
        ZombotanyDeluxe_Make(aZombie, theKind);
    return aZombie;
}

// ---- which zombies come ----------------------------------------------------------------------------------------------
void ZombotanyDeluxe_OverrideWaves(Board* theBoard)
{
    if (!ZombotanyDeluxe_Active())
        return;
    // Most wave zombies become plant zombies, a few more each round. Peashooter, Jack and Basic zombies are turned into the
    // new plant zombies as they are made (OnZombieInit); the vanilla Zombotany heads come as they are.
    struct Pick { ZombieType mType; int mWeight; int mFromRound; };
    static const Pick kPicks[] = {
        { ZombieType::ZOMBIE_PEA_HEAD,      30, 0 },   // Peashooter / Snow Pea / Repeater Zombies
        { ZombieType::ZOMBIE_NORMAL,        24, 0 },   // Sunflower / Twin / Chomper / Potato Mine Zombies
        { ZombieType::ZOMBIE_WALLNUT_HEAD,  14, 0 },
        { ZombieType::ZOMBIE_SQUASH_HEAD,    8, 1 },
        { ZombieType::ZOMBIE_JACK_IN_THE_BOX, 8, 1 },  // Cherry Bomb Zombies
        { ZombieType::ZOMBIE_JALAPENO_HEAD,  5, 2 },
        { ZombieType::ZOMBIE_GATLING_HEAD,   7, 2 },
        { ZombieType::ZOMBIE_TALLNUT_HEAD,   6, 3 },
        { ZombieType::ZOMBIE_IMP,            7, 1 },   // v3.36: Puff-shroom Zombies (Zombotany 3)
    };
    int aRound = Round(theBoard);
    int aTotal = 0;
    for (const Pick& aPick : kPicks)
        if (aRound >= aPick.mFromRound)
            aTotal += aPick.mWeight;
    for (int w = 0; w < theBoard->mNumWaves && w < MAX_ZOMBIE_WAVES; w++)
    {
        for (int i = 0; i < MAX_ZOMBIES_IN_WAVE && theBoard->mZombiesInWave[w][i] != ZombieType::ZOMBIE_INVALID; i++)
        {
            ZombieType& aType = theBoard->mZombiesInWave[w][i];
            if (aType == ZombieType::ZOMBIE_FLAG || aType == ZombieType::ZOMBIE_BOSS)
                continue;   // v3.34 (Bubba): every other zombie is a plant zombie, no regular ones
            int aRoll = Sexy::Rand(aTotal);
            for (const Pick& aPick : kPicks)
            {
                if (aRound < aPick.mFromRound)
                    continue;
                if (aRoll < aPick.mWeight)
                {
                    aType = aPick.mType;
                    break;
                }
                aRoll -= aPick.mWeight;
            }
            if (ZombotanyDeluxe_DeepSea() && !Zombie::ZombieTypeCanGoInPool(aType))
                aType = aType == ZombieType::ZOMBIE_SQUASH_HEAD ? ZombieType::ZOMBIE_WALLNUT_HEAD : ZombieType::ZOMBIE_NORMAL;   // v3.39: all water
            theBoard->mZombieAllowed[aType] = true;   // so they show on the street before the round too
        }
    }
}

void ZombotanyDeluxe_OnZombieInit(Zombie* theZombie)
{
    if (!ZombotanyDeluxe_Active() || gMakingChild || theZombie->mBoard == nullptr || theZombie->mZTDeluxe != ZTD_NONE ||
        theZombie->mZombotany3 != 0 || (theZombie->mFromWave < 0 && theZombie->mFromWave != Zombie::ZOMBIE_WAVE_CUTSCENE))
        return;
    int aRound = Round(theZombie->mBoard);
    int aRoll = Sexy::Rand(100);
    switch (theZombie->mZombieType)
    {
    case ZombieType::ZOMBIE_PEA_HEAD:
        if (aRoll < 30)
            ZombotanyDeluxe_Make(theZombie, ZTD_SNOWPEA);
        else if (aRoll < 60)
            ZombotanyDeluxe_Make(theZombie, ZTD_REPEATER);
        else if (aRoll < 72)
            Zombotany3_Make(theZombie, ZT3_UMBRELLA);   // v3.36: Zombotany 3's Umbrella Leaf Zombie
        else if (aRoll < 80 && aRound >= 1)
            ZombotanyDeluxe_Make(theZombie, ZTD_THREEPEATER);   // v3.37
        else if (aRoll < 87)
            ZombotanyDeluxe_Make(theZombie, ZTD_CACTUS);       // v3.42
        else if (aRoll < 93)
            ZombotanyDeluxe_Make(theZombie, ZTD_SPLITPEA);
        else if (aRoll < 98)
            ZombotanyDeluxe_Make(theZombie, ZTD_STARFRUIT);
        break;   // the rest stay Peashooter Zombies
    case ZombieType::ZOMBIE_IMP:
        Zombotany3_Make(theZombie, ZT3_PUFF);   // v3.36: every wave Imp is Zombotany 3's Puff-shroom Zombie
        break;
    case ZombieType::ZOMBIE_JACK_IN_THE_BOX:
        ZombotanyDeluxe_Make(theZombie, ZTD_CHERRY);
        break;
    case ZombieType::ZOMBIE_NORMAL:
    {
        // v3.37: a weighted pick of every plant zombie on a Basic Zombie's body (the big ones from round 2)
        struct NPick { int mKind; int mWeight; int mFromRound; };
        static const NPick kNormal[] = {
            { ZTD_SUNFLOWER, 12, 0 }, { ZTD_TWIN_SUNFLOWER, 6, 0 }, { ZTD_SUNSHROOM, 10, 0 }, { ZTD_CHOMPER, 9, 0 },
            { ZTD_POTATO, 8, 0 }, { ZTD_FUME, 8, 0 }, { ZTD_GRAVEBUSTER, 7, 0 }, { ZTD_HYPNO, 6, 0 },
            { ZTD_SCAREDY, 8, 0 }, { ZTD_LILYPAD, 7, 0 }, { ZTD_TORCHWOOD, 6, 0 }, { ZTD_TANGLEKELP, 6, 0 }, { ZTD_SPIKEWEED, 6, 0 },
            { ZTD_ICE, 4, 1 }, { ZTD_DOOM, 3, 1 }, { -1, 6, 0 },   // -1: Zombotany 3's Imitater Zombie
            { ZTD_SEASHROOM, 10, 0 },   // v3.41: only in a water lane
            { ZTD_PLANTERN, 6, 0 }, { ZTD_BLOVER, 4, 1 }, { ZTD_PUMPKIN, 6, 0 }, { ZTD_MAGNET, 6, 0 },   // v3.42
        };
        bool aWaterLane = theZombie->mRow >= 0 && theZombie->mRow < MAX_GRID_SIZE_Y &&
            theZombie->mBoard->mPlantRow[theZombie->mRow] == PlantRowType::PLANTROW_POOL;
        bool aTwin = gSunflowersSent >= 2;
        int aTotal = 0;
        for (const NPick& aP : kNormal)
            if (aRound >= aP.mFromRound && (aP.mKind != ZTD_TWIN_SUNFLOWER || aTwin) && (aP.mKind != ZTD_SEASHROOM || aWaterLane))
                aTotal += aP.mWeight;
        int aPick = Sexy::Rand(aTotal);
        for (const NPick& aP : kNormal)
        {
            if (aRound < aP.mFromRound || (aP.mKind == ZTD_TWIN_SUNFLOWER && !aTwin) || (aP.mKind == ZTD_SEASHROOM && !aWaterLane))
                continue;
            if (aPick < aP.mWeight)
            {
                if (aP.mKind < 0)
                    Zombotany3_Make(theZombie, ZT3_IMITATER);
                else
                    ZombotanyDeluxe_Make(theZombie, aP.mKind);
                break;
            }
            aPick -= aP.mWeight;
        }
        break;
    }
    default:
        break;
    }
}

// ---- what they do ----------------------------------------------------------------------------------------------------
static void MakeChild(Zombie* theZombie, ZombieType theType)
{
    Board* aBoard = theZombie->mBoard;
    int aCol = std::clamp(aBoard->PixelToGridXKeepOnBoard(static_cast<int>(theZombie->mPosX) + 80, static_cast<int>(theZombie->mPosY)) + 1, 1, 8);
    bool aWater = aBoard->mPlantRow[theZombie->mRow] == PlantRowType::PLANTROW_POOL;
    if (aWater && !Zombie::ZombieTypeCanGoInPool(theType))
        theType = ZombieType::ZOMBIE_NORMAL;   // v3.39: no Imps in the water
    gMakingChild = true;
    Zombie* aNew = aBoard->AddZombieInRow(theType, theZombie->mRow, Zombie::ZOMBIE_WAVE_DEBUG);
    gMakingChild = false;
    if (aNew == nullptr)
        return;
    aNew->RiseFromGrave(aCol, theZombie->mRow);   // climbs out of the lawn just behind him (out of the water on a pool lane)
    if (theZombie->mMindControlled)
        aNew->StartMindControlled();   // a hypnotized Sunflower Zombie makes zombies for you
}

static void Shoot(Zombie* theZombie, bool theSnow, int theRow = -1)
{
    LawnApp* aApp = theZombie->mApp;
    Board* aBoard = theZombie->mBoard;
    aApp->PlayFoley(FoleyType::FOLEY_THROW);
    Reanimation* aBodyReanim = aApp->ReanimationTryToGet(theZombie->mBodyReanimID);
    if (aBodyReanim == nullptr)
        return;
    int aTrackIndex = aBodyReanim->FindTrackIndex("anim_head1");
    ReanimatorTransform aTransform;
    aBodyReanim->GetCurrentTransform(aTrackIndex, &aTransform);
    float aOriginX = theZombie->mPosX + aTransform.mTransX - 9.0f;
    float aOriginY = theZombie->mPosY + aTransform.mTransY + 6.0f - theZombie->mAltitude;
    int aRow = theRow < 0 ? theZombie->mRow : theRow;
    if (aRow != theZombie->mRow)   // v3.37: a Threepeater Zombie's side heads shoot straight down the next lanes
        aOriginY += aBoard->GetPosYBasedOnRow(theZombie->mPosX, aRow) - aBoard->GetPosYBasedOnRow(theZombie->mPosX, theZombie->mRow);
    if (theZombie->mMindControlled)
    {
        aOriginX += 90.0f * theZombie->mScaleZombie;
        Projectile* aProjectile = aBoard->AddProjectile(aOriginX, aOriginY, theZombie->mRenderOrder, aRow,
            theSnow ? ProjectileType::PROJECTILE_SNOWPEA : ProjectileType::PROJECTILE_PEA);
        aProjectile->mDamageRangeFlags = 1;
    }
    else
    {
        Projectile* aProjectile = aBoard->AddProjectile(aOriginX, aOriginY, theZombie->mRenderOrder, aRow, ProjectileType::PROJECTILE_ZOMBIE_PEA);
        aProjectile->mMotionType = ProjectileMotion::MOTION_BACKWARDS;
        aProjectile->mZombieSnow = theSnow ? 1 : 0;
    }
}

bool ZombotanyDeluxe_OwnShooter(Zombie* theZombie)
{
    int aKind = theZombie->mZTDeluxe;
    return aKind == ZTD_SNOWPEA || aKind == ZTD_REPEATER || aKind == ZTD_THREEPEATER || aKind == ZTD_CACTUS ||
           aKind == ZTD_SPLITPEA || aKind == ZTD_STARFRUIT;
}

// v3.42: a shot with its own direction and look (mZombieSnow 3 = a Cactus spike, 4 = a star)
static Projectile* ShootLike(Zombie* theZombie, int theLook, float theVelX, float theVelY)
{
    LawnApp* aApp = theZombie->mApp;
    Board* aBoard = theZombie->mBoard;
    float aOriginX = theZombie->mPosX + 30.0f;
    float aOriginY = theZombie->mPosY + 10.0f - theZombie->mAltitude;
    if (Reanimation* aBodyReanim = aApp->ReanimationTryToGet(theZombie->mBodyReanimID))
    {
        int aTrackIndex = aBodyReanim->FindTrackIndex("anim_head1");
        ReanimatorTransform aTransform;
        aBodyReanim->GetCurrentTransform(aTrackIndex, &aTransform);
        aOriginX = theZombie->mPosX + aTransform.mTransX - 9.0f;
        aOriginY = theZombie->mPosY + aTransform.mTransY + 6.0f - theZombie->mAltitude;
    }
    if (theZombie->mMindControlled)
        theVelX = -theVelX;   // a hypnotized one shoots the other way
    Projectile* aProjectile = aBoard->AddProjectile(aOriginX, aOriginY, theZombie->mRenderOrder, theZombie->mRow, ProjectileType::PROJECTILE_ZOMBIE_PEA);
    if (theZombie->mMindControlled)
    {
        aProjectile->mProjectileType = theLook == 4 ? ProjectileType::PROJECTILE_STAR : ProjectileType::PROJECTILE_PEA;
        aProjectile->mDamageRangeFlags = 1;
    }
    else
        aProjectile->mZombieSnow = theLook;
    if (theVelY == 0.0f)
        aProjectile->mMotionType = theVelX < 0.0f ? ProjectileMotion::MOTION_BACKWARDS : ProjectileMotion::MOTION_STRAIGHT;
    else
    {
        aProjectile->mMotionType = ProjectileMotion::MOTION_STAR;
        aProjectile->mVelX = theVelX;
        aProjectile->mVelY = theVelY;
    }
    aApp->PlayFoley(FoleyType::FOLEY_THROW);
    return aProjectile;
}

int ZombotanyDeluxe_ShotDamage(Projectile* theProjectile, int theDamage)
{
    if (theProjectile->mProjectileType == ProjectileType::PROJECTILE_ZOMBIE_PEA && theProjectile->mZombieSnow == 3)
        return CACTUS_SPIKE_DAMAGE;
    return theDamage;
}

static void UpdateShooter(Zombie* theZombie)
{
    // like the Peashooter Zombie (UpdateZombiePeaHead): a shot every 150 ticks; the Repeater's second pea 15 ticks later
    Reanimation* aHead = theZombie->mApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID);
    if (theZombie->mPhaseCounter == 35)
        PlayAnim(aHead, "anim_shooting", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 35.0f);
    else if (theZombie->mPhaseCounter == 0)
    {
        int aKind = theZombie->mZTDeluxe;
        PlayAnim(aHead, kKinds[aKind].mIdle, aKind == ZTD_CACTUS || aKind == ZTD_STARFRUIT ? ReanimLoopType::REANIM_LOOP :
            ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 15.0f);
        if (aKind == ZTD_CACTUS)
            ShootLike(theZombie, 3, -3.33f, 0.0f);   // v3.42: a spike
        else if (aKind == ZTD_SPLITPEA)
        {
            Shoot(theZombie, false);                  // v3.42: in front...
            ShootLike(theZombie, 0, 3.33f, 0.0f);     // ...and behind
            if (Reanimation* aBack = theZombie->mApp->ReanimationTryToGet(theZombie->mZombotany3HeldID))
                PlayAnim(aBack, "anim_splitpea_idle", ReanimLoopType::REANIM_LOOP, 15.0f);
        }
        else if (aKind == ZTD_STARFRUIT)
        {
            // v3.42: five stars like a Starfruit, turned around: one behind him, up, down and two ahead at an angle
            ShootLike(theZombie, 4, 3.33f, 0.0f);
            ShootLike(theZombie, 4, 0.0f, -3.33f);
            ShootLike(theZombie, 4, 0.0f, 3.33f);
            ShootLike(theZombie, 4, -2.88f, -1.66f);
            ShootLike(theZombie, 4, -2.88f, 1.66f);
        }
        else if (theZombie->mZTDeluxe == ZTD_THREEPEATER)
        {
            for (int aRow = theZombie->mRow - 1; aRow <= theZombie->mRow + 1; aRow++)
                if (aRow >= 0 && aRow < MAX_GRID_SIZE_Y && theZombie->mBoard->mPlantRow[aRow] != PlantRowType::PLANTROW_DIRT)
                    Shoot(theZombie, false, aRow);
        }
        else
            Shoot(theZombie, theZombie->mZTDeluxe == ZTD_SNOWPEA);
        theZombie->mPhaseCounter = 150;
    }
    else if (theZombie->mZTDeluxe == ZTD_REPEATER && theZombie->mPhaseCounter == 135)
        Shoot(theZombie, false);
}

// v3.36: the Fume-shroom Zombie. Like a Fume-shroom: when a plant is within 4 tiles ahead, a puff of fumes that goes
// through and hurts every plant there (your side's, or the zombies' side's if he's hypnotized)
static bool FumeTarget(Zombie* theZombie, Plant* thePlant)
{
    if (thePlant->mDead || thePlant->mRow != theZombie->mRow || thePlant->NotOnGround() || thePlant->mSandboxHypno != theZombie->mMindControlled)
        return false;
    if (thePlant->mSeedType == SeedType::SEED_LILYPAD || thePlant->mSeedType == SeedType::SEED_FLOWERPOT)
        return false;   // like zombie bites: the pads and pots under plants aren't hit
    int aHead = static_cast<int>(theZombie->mPosX) + 30;
    int aPlantX = thePlant->mX + 40;
    return theZombie->mMindControlled ? aPlantX >= aHead && aPlantX <= aHead + FUME_RANGE + 40 :
                                        aPlantX <= aHead && aPlantX >= aHead - FUME_RANGE;
}

static void UpdateFume(Zombie* theZombie, bool theOnLawn)
{
    if (!theOnLawn || theZombie->mIsEating || --theZombie->mZTDTimer > 0)
        return;
    theZombie->mZTDTimer = FUME_EVERY_TICKS;
    Board* aBoard = theZombie->mBoard;
    bool aAny = false;
    for (Plant* aPlant : aBoard->mPlants)
        if (FumeTarget(theZombie, aPlant))
            aAny = true;
    if (!aAny)
    {
        theZombie->mZTDTimer = 20;   // look again soon
        return;
    }
    LawnApp* aApp = theZombie->mApp;
    PlayAnim(aApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID), "anim_shooting", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 24.0f);
    theZombie->mZTDState = 40;   // back to idle after the shot
    aApp->PlayFoley(FoleyType::FOLEY_FUME);
    for (Plant* aPlant : aBoard->mPlants)
    {
        if (!FumeTarget(theZombie, aPlant))
            continue;
        aPlant->mPlantHealth -= FUME_DAMAGE;
        aPlant->mEatenFlashCountdown = std::max(aPlant->mEatenFlashCountdown, 25);
    }
    // the Fume-shroom's cloud only blows right, so the fumes are a row of puffs going his way
    int aDir = theZombie->mMindControlled ? 1 : -1;
    int aRender = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, theZombie->mRow, 0);
    for (int i = 1; i <= 4; i++)
        aApp->AddPvzpParticle(theZombie->mPosX + 40.0f + aDir * (i * 80.0f - 20.0f), theZombie->mPosY + 40.0f, aRender, ParticleEffect::PARTICLE_PUFF_SPLAT);
}

// v3.37: the Scaredy-shroom Zombie ducks down (mZTDState 1) once one of your plants is close ahead, and can't be hit
// until he's biting it, like a Snorkel Zombie in the pool
static void UpdateScaredy(Zombie* theZombie)
{
    bool aHide = false;
    if (!theZombie->mIsEating && !theZombie->mMindControlled && theZombie->mZombiePhase == ZombiePhase::PHASE_ZOMBIE_NORMAL)
    {
        int aFront = static_cast<int>(theZombie->mPosX) + 20;
        for (Plant* aPlant : theZombie->mBoard->mPlants)
        {
            if (aPlant->mDead || aPlant->mRow != theZombie->mRow || aPlant->mSandboxHypno || aPlant->NotOnGround())
                continue;
            int aPlantX = aPlant->mX + 40;
            if (aPlantX <= aFront + 20 && aPlantX >= aFront - SCAREDY_RANGE)
            {
                aHide = true;
                break;
            }
        }
    }
    if ((theZombie->mZTDState != 0) == aHide)
        return;
    theZombie->mZTDState = aHide ? 1 : 0;
    Reanimation* aHead = theZombie->mApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID);
    if (aHide)
        PlayAnim(aHead, "anim_scaredidle", ReanimLoopType::REANIM_LOOP, 15.0f);
    else
        PlayAnim(aHead, "anim_idle", ReanimLoopType::REANIM_LOOP, 15.0f);
}

bool ZombotanyDeluxe_Hidden(Zombie* theZombie)
{
    return theZombie->mZTDeluxe == ZTD_SCAREDY && theZombie->mZTDState != 0 && !theZombie->mIsEating && !theZombie->IsDeadOrDying();
}

int ZombotanyDeluxe_DrawAlpha(Zombie* theZombie, int theAlpha)
{
    return ZombotanyDeluxe_Hidden(theZombie) ? std::min(theAlpha, 80) : theAlpha;   // drawn faint while hiding
}

// v3.37: the Ice-shroom and Doom-shroom Zombies go off once they've got far into your lawn, and are used up
static bool YourPlant(Zombie* theZombie, Plant* thePlant)
{
    return !thePlant->mDead && thePlant->mSandboxHypno == theZombie->mMindControlled;
}

static void GoOff(Zombie* theZombie)
{
    LawnApp* aApp = theZombie->mApp;
    Board* aBoard = theZombie->mBoard;
    float aX = theZombie->mPosX + 40.0f, aY = theZombie->mPosY + 60.0f;
    if (theZombie->mZTDeluxe == ZTD_ICE)
    {
        aApp->PlayFoley(FoleyType::FOLEY_FROZEN);
        aApp->AddPvzpParticle(aX, aY, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_TOP, 0, 0), ParticleEffect::PARTICLE_ICE_TRAP);
        for (Plant* aPlant : aBoard->mPlants)
        {
            if (!YourPlant(theZombie, aPlant))
                continue;
            aPlant->mJellyFreeze = std::max(aPlant->mJellyFreeze, ICE_FREEZE_TICKS);   // frozen solid (Plant::Update skips it)...
            Blizzard_SlowPlant(aPlant, ICE_FREEZE_TICKS + ICE_SLOW_TICKS);           // ...and slow after
            aApp->AddPvzpParticle(aPlant->mX + 40.0f, aPlant->mY + 40.0f, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_TOP, 0, 0),
                ParticleEffect::PARTICLE_ICE_SPARKLE);
        }
    }
    else
    {
        aApp->PlaySample(Sexy::SOUND_DOOMSHROOM);
        aApp->AddPvzpParticle(aX, aY, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_TOP, 0, 0), ParticleEffect::PARTICLE_DOOM);
        aBoard->ShakeBoard(3, -4);
        for (Plant* aPlant : aBoard->mPlants)
        {
            if (!YourPlant(theZombie, aPlant))
                continue;
            float aDX = aPlant->mX + 40.0f - aX, aDY = aPlant->mY + 40.0f - aY;
            if (aDX * aDX + aDY * aDY <= DOOM_RADIUS * DOOM_RADIUS)
                aPlant->Die();
        }
        int aCol = aBoard->PixelToGridXKeepOnBoard(static_cast<int>(aX), static_cast<int>(aY));
        if (aBoard->mGridSquareType[aCol][theZombie->mRow] != GridSquareType::GRIDSQUARE_POOL)
            aBoard->AddACrater(aCol, theZombie->mRow);
    }
    theZombie->DieWithLoot();
}

// v3.37: Torchwoods (and Torchwood Zombies) light the peas going through them. A zombie's pea goes through a Torchwood
// instead of hitting it and flies on as a fire pea (mZombieSnow 2, double damage); your peas going through a Torchwood
// Zombie catch fire too (and hit him first).
static void LightZombiePea(Projectile* theProjectile)
{
    if (theProjectile->mZombieSnow == 2)
        return;
    theProjectile->mZombieSnow = 2;
    theProjectile->mDamageMult = std::max(theProjectile->mDamageMult, 1) * 2;
    theProjectile->mApp->PlayFoley(FoleyType::FOLEY_FIREPEA);
    Reanimation* aFire = theProjectile->mApp->AddReanimation(0.0f, 0.0f, 0, ReanimationType::REANIM_FIRE_PEA);
    float aOffsetX = -25.0f, aOffsetY = -25.0f;
    if (theProjectile->mMotionType == ProjectileMotion::MOTION_BACKWARDS)
    {
        aFire->OverrideScale(-1.0f, 1.0f);
        aOffsetX += 80.0f;
    }
    aFire->SetPosition(theProjectile->mPosX + aOffsetX, theProjectile->mPosY + aOffsetY);
    aFire->mLoopType = ReanimLoopType::REANIM_LOOP;
    aFire->mAnimRate = RandRangeFloat(50.0f, 80.0f);
    AttachReanim(theProjectile->mAttachmentID, aFire, aOffsetX, aOffsetY);
}

void ZombotanyDeluxe_ProjectileUpdate(Projectile* theProjectile)
{
    if (theProjectile->mDead || theProjectile->mImpShot || theProjectile->mBoard == nullptr)
        return;
    Board* aBoard = theProjectile->mBoard;
    if (theProjectile->mProjectileType == ProjectileType::PROJECTILE_ZOMBIE_PEA && theProjectile->mMotionType == ProjectileMotion::MOTION_STAR &&
        (theProjectile->mPosY > 600.0f || theProjectile->mPosY < 40.0f || theProjectile->mPosX < -100.0f || theProjectile->mPosX > 900.0f))
    {
        theProjectile->Die();   // v3.42: a Starfruit Zombie's star leaving the lawn
        return;
    }
    Rect aRect = theProjectile->GetProjectileRect();
    if (theProjectile->mProjectileType == ProjectileType::PROJECTILE_ZOMBIE_PEA)
    {
        if (theProjectile->mZombieSnow == 2)
            return;
        for (Plant* aPlant : aBoard->mPlants)
        {
            if (aPlant->mDead || aPlant->mSeedType != SeedType::SEED_TORCHWOOD || aPlant->mRow != theProjectile->mRow || aPlant->NotOnGround())
                continue;
            if (GetRectOverlap(aPlant->GetPlantRect(), aRect) > 10)
            {
                LightZombiePea(theProjectile);
                return;
            }
        }
    }
    else if ((theProjectile->mProjectileType != ProjectileType::PROJECTILE_PEA && theProjectile->mProjectileType != ProjectileType::PROJECTILE_SNOWPEA) ||
        theProjectile->mMotionType != ProjectileMotion::MOTION_STRAIGHT)
        return;
    for (Zombie* aZombie : aBoard->mZombies)
    {
        if (aZombie->mDead || aZombie->mZTDeluxe != ZTD_TORCHWOOD || !aZombie->mHasHead || aZombie->IsDeadOrDying() || aZombie->mRow != theProjectile->mRow)
            continue;
        Rect aZombieRect = aZombie->GetZombieRect();
        aZombieRect.mX -= 20;   // a little ahead of him, so your pea is lit before it splats on him
        aZombieRect.mWidth += 20;
        if (GetRectOverlap(aZombieRect, aRect) <= 0)
            continue;
        if (theProjectile->mProjectileType == ProjectileType::PROJECTILE_ZOMBIE_PEA)
            LightZombiePea(theProjectile);
        else
            theProjectile->ConvertToFireball(aBoard->PixelToGridXKeepOnBoard(static_cast<int>(aZombie->mPosX) + 40, static_cast<int>(aZombie->mPosY)));
        return;
    }
}

float ZombotanyDeluxe_Speed(Zombie* theZombie, float theVelX)
{
    if (theZombie->mZTDeluxe == ZTD_GRAVEBUSTER && theZombie->mHasHead && theZombie->mZombiePhase == ZombiePhase::PHASE_ZOMBIE_NORMAL)
        return BUSTER_SPEED;
    if ((theZombie->mZTDeluxe == ZTD_LILYPAD || theZombie->mZTDeluxe == ZTD_TANGLEKELP) && theZombie->mHasHead && DeepSea_Active())
        return theVelX * SEA_BUFF_SPEED;   // v3.39: sea plant zombies in the Deep Sea
    return theVelX;
}

// v3.39: the Spikeweed Zombie hurts every plant of yours right in front of him (about one tile), eating or not
static void UpdateSpikeweed(Zombie* theZombie, bool theOnLawn)
{
    if (!theOnLawn || --theZombie->mZTDTimer > 0)
        return;
    theZombie->mZTDTimer = SPIKE_EVERY_TICKS;
    int aFront = static_cast<int>(theZombie->mPosX) + 30;
    bool aHit = false;
    for (Plant* aPlant : theZombie->mBoard->mPlants)
    {
        if (aPlant->mDead || aPlant->mRow != theZombie->mRow || aPlant->NotOnGround() || aPlant->mSandboxHypno != theZombie->mMindControlled)
            continue;
        int aPlantX = aPlant->mX + 40;
        bool aClose = theZombie->mMindControlled ? aPlantX >= aFront && aPlantX <= aFront + 100 : aPlantX <= aFront + 20 && aPlantX >= aFront - 80;
        if (!aClose)
            continue;
        aPlant->mPlantHealth -= SPIKE_DAMAGE;
        aPlant->mEatenFlashCountdown = std::max(aPlant->mEatenFlashCountdown, 25);
        if (aPlant->mPlantHealth <= 0)
            aPlant->Die();
        aHit = true;
    }
    if (aHit && Sexy::Rand(3) == 0)
        theZombie->mApp->PlayFoley(FoleyType::FOLEY_SPLAT);
}

// ---- v3.42 (Bubba) --------------------------------------------------------------------------------------------------
// Plantern Zombie: zombies in the 3x3 around him walk faster (his side's: hypnotized ones if he is)
static void UpdatePlantern(Zombie* theZombie, bool theOnLawn)
{
    if (!theOnLawn)
        return;
    for (Zombie* aZombie : theZombie->mBoard->mZombies)
    {
        if (aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mMindControlled != theZombie->mMindControlled || aZombie->mIsEating)
            continue;
        if (aZombie->mZombiePhase != ZombiePhase::PHASE_ZOMBIE_NORMAL || aZombie->mZombieType == ZombieType::ZOMBIE_BOSS ||
            aZombie->IsImmobilizied() || std::abs(aZombie->mRow - theZombie->mRow) > 1 || std::abs(aZombie->mPosX - theZombie->mPosX) > 80.0f)
            continue;
        aZombie->mPosX += aZombie->mMindControlled ? PLANTERN_PUSH : -PLANTERN_PUSH;
    }
}

void ZombotanyDeluxe_ClearFog(Board* theBoard)
{
    // like a Plantern (Board::ClearFogAroundPlant with size 4), around each Plantern Zombie
    if (theBoard == nullptr)
        return;
    int aLeft = theBoard->LeftFogColumn();
    int aFogOffsetX = static_cast<int>((theBoard->mFogOffset + 50) / 100);
    for (Zombie* aZombie : theBoard->mZombies)
    {
        if (aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mZTDeluxe != ZTD_PLANTERN || !aZombie->mHasHead)
            continue;
        int aCol = std::clamp(static_cast<int>((aZombie->mPosX + 40.0f - LAWN_XMIN) / 80.0f), 0, MAX_GRID_SIZE_X - 1);
        for (int x = std::max(aCol - 4 - aFogOffsetX, aLeft); x <= std::min(aCol + 4 - aFogOffsetX, MAX_GRID_SIZE_X - 1); x++)
            for (int y = std::max(aZombie->mRow - 4, 0); y <= std::min(aZombie->mRow + 4, MAX_GRID_SIZE_Y); y++)
            {
                int aDistX = std::abs(x + aFogOffsetX - aCol), aDistY = std::abs(y - aZombie->mRow);
                if (aDistX > 3 || aDistY > 2 || aDistX + aDistY == 5)
                    continue;
                theBoard->mGridCelFog[x][y] = std::max(theBoard->mGridCelFog[x][y] - 6, 0);
            }
    }
}

// Blover Zombie: once he's far in, a gust blows every plant one tile back (toward the house). A Tall-nut stops the gust
// in its lane: it and everything behind it stay; plants in front of it are blown up against it. A plant on the last
// tile is blown off the lawn. Then he's used up, like the Ice-shroom Zombie.
static void BlowPlants(Zombie* theZombie)
{
    Board* aBoard = theZombie->mBoard;
    LawnApp* aApp = theZombie->mApp;
    aApp->PlaySample(Sexy::SOUND_BLOVER);
    for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
    {
        int aShelter = -1;   // the right-most Tall-nut's column
        for (Plant* aPlant : aBoard->mPlants)
            if (YourPlant(theZombie, aPlant) && aPlant->mRow == aRow && aPlant->mSeedType == SeedType::SEED_TALLNUT)
                aShelter = std::max(aShelter, aPlant->mPlantCol);
        for (int aCol = aShelter + 1; aCol < MAX_GRID_SIZE_X; aCol++)
        {
            bool aAny = false;
            for (Plant* aPlant : aBoard->mPlants)
                if (YourPlant(theZombie, aPlant) && aPlant->mRow == aRow && aPlant->mPlantCol == aCol)
                    aAny = true;
            if (!aAny)
                continue;
            int aTo = aCol - 1;
            bool aOff = aTo < 0;
            bool aRoom = !aOff && aTo > aShelter && aBoard->GetGridItemAt(GridItemType::GRIDITEM_GRAVESTONE, aTo, aRow) == nullptr;
            if (aRoom)
                for (Plant* aPlant : aBoard->mPlants)
                    if (!aPlant->mDead && aPlant->mRow == aRow && aPlant->mPlantCol == aTo)
                        aRoom = false;
            if (!aOff && !aRoom)
                continue;   // blown up against something: stays
            for (Plant* aPlant : aBoard->mPlants)
            {
                if (!YourPlant(theZombie, aPlant) || aPlant->mRow != aRow || aPlant->mPlantCol != aCol)
                    continue;
                if (aOff)
                {
                    aApp->AddPvzpParticle(aPlant->mX + 40, aPlant->mY + 60, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_PLANTING);
                    aPlant->Die();
                    continue;
                }
                aPlant->mPlantCol = aTo;
                aPlant->mX -= 80;
                aPlant->mRenderOrder = aPlant->CalcRenderOrder();
            }
        }
    }
    theZombie->DieWithLoot();
}

// Magnet-shroom Zombie: pulls in a sun that fell from the sky, so you can't have it
static void UpdateMagnet(Zombie* theZombie, bool theOnLawn)
{
    if (!theOnLawn || theZombie->mMindControlled || --theZombie->mZTDTimer > 0)
        return;
    Coin* aBest = nullptr;
    float aBestDist = 0.0f;
    for (Coin* aCoin : theZombie->mBoard->mCoins)
    {
        if (aCoin->mDead || aCoin->mIsBeingCollected)
            continue;
        if (aCoin->mType != CoinType::COIN_SUN && aCoin->mType != CoinType::COIN_SMALLSUN && aCoin->mType != CoinType::COIN_LARGESUN)
            continue;
        if (aCoin->mCoinMotion != CoinMotion::COIN_MOTION_FROM_SKY && aCoin->mCoinMotion != CoinMotion::COIN_MOTION_FROM_SKY_SLOW)
            continue;   // only sun falling from the sky
        float aDist = std::abs(aCoin->mPosX - theZombie->mPosX) + std::abs(aCoin->mPosY - theZombie->mPosY);
        if (aBest == nullptr || aDist < aBestDist)
        {
            aBest = aCoin;
            aBestDist = aDist;
        }
    }
    if (aBest == nullptr)
    {
        theZombie->mZTDTimer = 20;
        return;
    }
    theZombie->mZTDTimer = MAGNET_EVERY_TICKS;
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_MAGNETSHROOM);
    theZombie->mApp->AddPvzpParticle(aBest->mPosX + 30.0f, aBest->mPosY + 30.0f, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_TOP, 0, 0),
        ParticleEffect::PARTICLE_PUFF_SPLAT);
    aBest->Die();
}

// v3.41 (Bubba: "make puff shroom zombie and seashroom zombie able to attack up close"): like a Puff-shroom, a spore at
// the nearest plant up to SPORE_RANGE ahead in his lane (the zombies' side's plants if he's hypnotized)
static void UpdateSpores(Zombie* theZombie, bool theOnLawn)
{
    if (!theOnLawn || theZombie->mIsEating || --theZombie->mZTDTimer > 0)
        return;
    int aHead = static_cast<int>(theZombie->mPosX) + 30;
    Plant* aBest = nullptr;
    int aBestDist = 0;
    for (Plant* aPlant : theZombie->mBoard->mPlants)
    {
        if (aPlant->mDead || aPlant->mRow != theZombie->mRow || aPlant->NotOnGround() || aPlant->mSandboxHypno != theZombie->mMindControlled)
            continue;
        if (aPlant->mSeedType == SeedType::SEED_LILYPAD || aPlant->mSeedType == SeedType::SEED_FLOWERPOT)
            continue;   // not the pads and pots under plants
        int aPlantX = aPlant->mX + 40;
        int aDist = theZombie->mMindControlled ? aPlantX - aHead : aHead - aPlantX;
        if (aDist < -40 || aDist > SPORE_RANGE)
            continue;
        if (aBest == nullptr || aDist < aBestDist)
        {
            aBest = aPlant;
            aBestDist = aDist;
        }
    }
    if (aBest == nullptr)
    {
        theZombie->mZTDTimer = 20;   // look again soon
        return;
    }
    theZombie->mZTDTimer = SPORE_EVERY_TICKS;
    LawnApp* aApp = theZombie->mApp;
    aApp->PlayFoley(FoleyType::FOLEY_PUFF);
    int aRender = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, theZombie->mRow, 0);
    aApp->AddPvzpParticle(theZombie->mPosX + 30.0f, theZombie->mPosY + 30.0f, aRender, ParticleEffect::PARTICLE_PUFFSHROOM_MUZZLE);
    aApp->AddPvzpParticle(aBest->mX + 40.0f, aBest->mY + 40.0f, aRender, ParticleEffect::PARTICLE_PUFF_SPLAT);
    aBest->mPlantHealth -= SPORE_DAMAGE;
    aBest->mEatenFlashCountdown = std::max(aBest->mEatenFlashCountdown, 25);
    if (aBest->mPlantHealth <= 0)
        aBest->Die();
}

static void SetChewing(Zombie* theZombie, bool theOn)
{
    if ((theZombie->mZTDState != 0) == theOn)
        return;
    theZombie->mZTDState = theOn ? 1 : 0;
    theZombie->mVelX = theOn ? theZombie->mVelX * CHEW_SPEED : theZombie->mVelX / CHEW_SPEED;
    theZombie->UpdateAnimSpeed();
    Reanimation* aHead = theZombie->mApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID);
    if (theOn)
        PlayAnim(aHead, "anim_chew", ReanimLoopType::REANIM_LOOP, 15.0f);
    else
        PlayAnim(aHead, "anim_idle", ReanimLoopType::REANIM_LOOP, 15.0f);
}

void ZombotanyDeluxe_Update(Zombie* theZombie)
{
    if (theZombie->mZombotany3 == ZT3_PUFF && theZombie->mZTDeluxe == ZTD_NONE && theZombie->mBoard && !theZombie->IsDeadOrDying() &&
        theZombie->mHasHead && theZombie->mApp->mGameScene == GameScenes::SCENE_PLAYING && !Cheats_SandboxFrozen() && theZombie->IsOnBoard())
    {
        // v3.41: Zombotany 3's Puff-shroom Zombie (an Imp) puffs spores too, in every mode
        bool aOn = theZombie->mX < 720 && theZombie->mX > -40 && theZombie->mZombiePhase == ZombiePhase::PHASE_ZOMBIE_NORMAL;
        UpdateSpores(theZombie, aOn);
        return;
    }
    int aKind = theZombie->mZTDeluxe;
    if (aKind == ZTD_NONE || theZombie->mBoard == nullptr || theZombie->IsDeadOrDying() || !theZombie->mHasHead)
        return;
    LawnApp* aApp = theZombie->mApp;
    if (aApp->mGameScene != GameScenes::SCENE_PLAYING || Cheats_SandboxFrozen() || !theZombie->IsOnBoard())
        return;
    bool aOnLawn = theZombie->mX < 720 && theZombie->mX > -40 && theZombie->mZombiePhase == ZombiePhase::PHASE_ZOMBIE_NORMAL;
    if (aKind == ZTD_FUME && theZombie->mZTDState > 0 && --theZombie->mZTDState == 0)
        PlayAnim(aApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID), "anim_idle", ReanimLoopType::REANIM_LOOP, 15.0f);

    switch (aKind)
    {
    case ZTD_SUNFLOWER:
    case ZTD_TWIN_SUNFLOWER:
        if (!aOnLawn || --theZombie->mZTDTimer > 0)
            break;
        theZombie->mZTDTimer = SUN_EVERY_TICKS;
        if (aKind == ZTD_TWIN_SUNFLOWER && Sexy::Rand(2) == 0)
            MakeChild(theZombie, ZombieType::ZOMBIE_TRAFFIC_CONE);
        else
        {
            MakeChild(theZombie, ZombieType::ZOMBIE_NORMAL);
            if (aKind == ZTD_TWIN_SUNFLOWER)
                MakeChild(theZombie, ZombieType::ZOMBIE_NORMAL);
        }
        aApp->PlayFoley(FoleyType::FOLEY_SUN);
        break;
    case ZTD_SUNSHROOM:
        // mZTDState = how many he has made: Imps while he's small, then he grows and makes Basic Zombies
        if (!aOnLawn || --theZombie->mZTDTimer > 0)
            break;
        theZombie->mZTDTimer = SUN_EVERY_TICKS;
        MakeChild(theZombie, theZombie->mZTDState < SHROOM_IMPS ? ZombieType::ZOMBIE_IMP : ZombieType::ZOMBIE_NORMAL);
        theZombie->mZTDState++;
        if (theZombie->mZTDState == SHROOM_IMPS)
        {
            PlayAnim(aApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID), "anim_bigidle", ReanimLoopType::REANIM_LOOP, 15.0f);
            aApp->PlayFoley(FoleyType::FOLEY_PLANTGROW);
        }
        aApp->PlayFoley(FoleyType::FOLEY_SUN);
        break;
    case ZTD_FUME:
        UpdateFume(theZombie, aOnLawn);
        break;
    case ZTD_SPIKEWEED:
        UpdateSpikeweed(theZombie, aOnLawn);
        break;
    case ZTD_SEASHROOM:
        UpdateSpores(theZombie, aOnLawn);
        break;
    case ZTD_PLANTERN:
        UpdatePlantern(theZombie, aOnLawn);
        break;
    case ZTD_MAGNET:
        UpdateMagnet(theZombie, aOnLawn);
        break;
    case ZTD_BLOVER:
        if (aOnLawn && theZombie->mPosX < FAR_IN_X)
            BlowPlants(theZombie);
        break;
    case ZTD_CACTUS:
    case ZTD_SPLITPEA:
    case ZTD_STARFRUIT:
        UpdateShooter(theZombie);
        break;
    case ZTD_SNOWPEA:
    case ZTD_REPEATER:
    case ZTD_THREEPEATER:
        UpdateShooter(theZombie);
        break;
    case ZTD_SCAREDY:
        UpdateScaredy(theZombie);
        break;
    case ZTD_ICE:
    case ZTD_DOOM:
        if (aOnLawn && theZombie->mPosX < FAR_IN_X)
            GoOff(theZombie);
        break;
    case ZTD_CHOMPER:
        if (theZombie->mZTDState != 0 && --theZombie->mZTDTimer <= 0)
        {
            SetChewing(theZombie, false);   // done chewing: back to his speed, and hungry again
            aApp->PlayFoley(FoleyType::FOLEY_CHOMP);
        }
        break;
    case ZTD_POTATO:
        if (theZombie->mZTDState == 0 && aOnLawn && --theZombie->mZTDTimer <= 0)
        {
            theZombie->mZTDState = 1;   // armed: the mine lights up
            Reanimation* aHead = aApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID);
            PlayAnim(aHead, "anim_armed", ReanimLoopType::REANIM_LOOP, 12.0f);
            aApp->PlayFoley(FoleyType::FOLEY_DIRT_RISE);
        }
        break;
    case ZTD_CHERRY:
        if (!theZombie->mHasObject)
        {
            // a Magnet-shroom took the box: the Cherry Bomb goes with it
            if (Reanimation* aCherry = aApp->ReanimationTryToGet(theZombie->mZombotany3HeldID))
                aCherry->ReanimationDie();
            theZombie->mZombotany3HeldID = ReanimationID::REANIMATIONID_NULL;
        }
        break;
    default:
        break;
    }
}

bool ZombotanyDeluxe_EatPlant(Zombie* theZombie, Plant* thePlant)
{
    if (theZombie->mZTDeluxe == ZTD_NONE || !theZombie->mHasHead || thePlant == nullptr || theZombie->mMindControlled)
        return false;
    LawnApp* aApp = theZombie->mApp;
    if (theZombie->mZTDeluxe == ZTD_CHOMPER)
    {
        if (theZombie->mZTDState != 0)
            return true;   // still chewing: he waits in front of it
        // one bite and it's gone
        Reanimation* aHead = aApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID);
        PlayAnim(aHead, "anim_bite", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 24.0f);
        aApp->PlayFoley(FoleyType::FOLEY_BIGCHOMP);
        thePlant->Die();
        theZombie->StopEating();
        theZombie->mZTDTimer = CHEW_TICKS;
        SetChewing(theZombie, true);
        return true;
    }
    if (theZombie->mZTDeluxe == ZTD_GRAVEBUSTER)
    {
        // v3.36: he chews on it for a second like a Grave Buster on a grave, then it breaks and so does he
        if (theZombie->mZTDState == 0)
        {
            theZombie->mZTDState = 1;
            theZombie->mZTDTimer = BUSTER_CHEW_TICKS;
            aApp->PlayFoley(FoleyType::FOLEY_GRAVEBUSTERCHOMP);
            aApp->AddPvzpParticle(thePlant->mX + 40.0f, thePlant->mY + 70.0f, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_TOP, 0, 0),
                ParticleEffect::PARTICLE_GRAVE_BUSTER);
        }
        if (--theZombie->mZTDTimer > 0)
            return true;
        aApp->AddPvzpParticle(thePlant->mX + 40.0f, thePlant->mY + 70.0f, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_TOP, 0, 0),
            ParticleEffect::PARTICLE_GRAVE_BUSTER_DIE);
        aApp->PlayFoley(FoleyType::FOLEY_GRAVESTONE_RUMBLE);
        thePlant->Die();
        theZombie->StopEating();
        theZombie->DieWithLoot();
        return true;
    }
    if (theZombie->mZTDeluxe == ZTD_TANGLEKELP)
    {
        // v3.39: grabs the first plant he reaches and drags it under with him, like a Tangle Kelp (one plant only)
        aApp->PlayFoley(FoleyType::FOLEY_ZOMBIE_ENTERING_WATER);
        aApp->AddPvzpParticle(thePlant->mX + 40.0f, thePlant->mY + 60.0f, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_TOP, 0, 0),
            ParticleEffect::PARTICLE_POOL_SPLASH);
        thePlant->Die();
        theZombie->StopEating();
        theZombie->DieWithLoot();
        return true;
    }
    if (theZombie->mZTDeluxe == ZTD_HYPNO)
    {
        // v3.36: the plant he touches is hypnotized: it turns round and fights for the zombies, and he walks on
        thePlant->mSandboxHypno = true;
        thePlant->mSandboxBackward = true;
        aApp->PlaySample(Sexy::SOUND_MINDCONTROLLED);
        aApp->AddPvzpParticle(thePlant->mX + 40.0f, thePlant->mY + 40.0f, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_TOP, 0, 0),
            ParticleEffect::PARTICLE_MIND_CONTROL);
        theZombie->StopEating();
        return true;
    }
    if (theZombie->mZTDeluxe == ZTD_POTATO && theZombie->mZTDState == 1)
    {
        // armed: he and the plant go up together
        aApp->PlaySample(Sexy::SOUND_POTATO_MINE);
        aApp->AddPvzpParticle(thePlant->mX + 40.0f, thePlant->mY + 40.0f, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_TOP, 0, 0),
            ParticleEffect::PARTICLE_POTATO_MINE);
        theZombie->mBoard->ShakeBoard(3, -4);
        thePlant->Die();
        theZombie->StopEating();
        theZombie->DieWithLoot();
        return true;
    }
    return false;
}

bool ZombotanyDeluxe_DropHead(Zombie* theZombie)
{
    int aKind = theZombie->mZTDeluxe;
    if (aKind == ZTD_NONE || (aKind == ZTD_CHERRY && theZombie->mSpecialHeadReanimID == ReanimationID::REANIMATIONID_NULL))
        return false;
    if (theZombie->mZTDeluxe == ZTD_CHOMPER && theZombie->mZTDState != 0)
        SetChewing(theZombie, false);
    if (aKind == ZTD_SPLITPEA)
    {
        if (Reanimation* aBack = theZombie->mApp->ReanimationTryToGet(theZombie->mZombotany3HeldID))
            aBack->ReanimationDie();   // v3.42: the back head goes with the front one
        theZombie->mZombotany3HeldID = ReanimationID::REANIMATIONID_NULL;
    }
    if ((aKind == ZTD_LILYPAD || aKind == ZTD_PUMPKIN) && theZombie->mZTDState > 0 && theZombie->mBoard && !theZombie->mMindControlled)
    {
        // v3.37: the plant he carried drops where he fell, hypnotized: it fights for the zombies
        int aCol = theZombie->mBoard->PixelToGridXKeepOnBoard(static_cast<int>(theZombie->mPosX) + 40, static_cast<int>(theZombie->mPosY));
        Zombotany3_PlantHypno(theZombie->mBoard, theZombie->mZTDState, aCol, theZombie->mRow, true);
        theZombie->mZTDState = 0;
    }
    if (Zombie::IsZombotany(theZombie->mZombieType))
        return false;   // a Peashooter Zombie body: the game takes care of it
    if (Reanimation* aHead = theZombie->mApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID))
        aHead->ReanimationDie();
    theZombie->mSpecialHeadReanimID = ReanimationID::REANIMATIONID_NULL;
    theZombie->mApp->AddPvzpParticle(theZombie->mPosX + 60.0f, theZombie->mPosY + 10.0f, theZombie->mRenderOrder + 1, ParticleEffect::PARTICLE_PLANTING);
    return true;
}

void ZombotanyDeluxe_PeaHitPlant(Projectile* theProjectile, Plant* thePlant)
{
    if (theProjectile->mZombieSnow != 1 || thePlant == nullptr)
        return;   // (2 = a fire pea, v3.37)
    Blizzard_SlowPlant(thePlant, SNOW_SLOW_TICKS);
    theProjectile->mApp->PlayFoley(FoleyType::FOLEY_FROZEN);
}
