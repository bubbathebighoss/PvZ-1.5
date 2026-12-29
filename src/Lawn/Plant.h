/*
 * Copyright (C) 2026 Zhou Qiankang <wszqkzqk@qq.com>
 *
 * SPDX-License-Identifier: LGPL-3.0-or-later
 *
 * This file is part of PvZ-Portable.
 *
 * PvZ-Portable is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * PvZ-Portable is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with PvZ-Portable. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef PVZP_LAWN_PLANT_H
#define PVZP_LAWN_PLANT_H

#include <cstdint>
#include <string>
#include "GameObject.h"
#include "../ConstEnums.h"
#include "misc/Rect.h"

namespace Sexy
{
class Image;
}

constexpr const int MAX_MAGNET_ITEMS = 5;

enum PlantSubClass : int32_t
{
	SUBCLASS_NORMAL = 0,
	SUBCLASS_SHOOTER = 1
};

enum PlantWeapon : int32_t
{
	WEAPON_PRIMARY,
	WEAPON_SECONDARY
};

enum PlantOnBungeeState : int32_t
{
	NOT_ON_BUNGEE,
	GETTING_GRABBED_BY_BUNGEE,
	RISING_WITH_BUNGEE
};

enum PlantState : int32_t
{
	STATE_NOTREADY,
	STATE_READY,
	STATE_DOINGSPECIAL,
	STATE_SQUASH_LOOK,
	STATE_SQUASH_PRE_LAUNCH,
	STATE_SQUASH_RISING,
	STATE_SQUASH_FALLING,
	STATE_SQUASH_DONE_FALLING,
	STATE_GRAVEBUSTER_LANDING,
	STATE_GRAVEBUSTER_EATING,
	STATE_CHOMPER_BITING,
	STATE_CHOMPER_BITING_GOT_ONE,
	STATE_CHOMPER_BITING_MISSED,
	STATE_CHOMPER_DIGESTING,
	STATE_CHOMPER_SWALLOWING,
	STATE_POTATO_RISING,
	STATE_POTATO_ARMED,
	STATE_POTATO_MASHED,
	STATE_SPIKEWEED_ATTACKING,
	STATE_SPIKEWEED_ATTACKING_2,
	STATE_SCAREDYSHROOM_LOWERING,
	STATE_SCAREDYSHROOM_SCARED,
	STATE_SCAREDYSHROOM_RAISING,
	STATE_SUNSHROOM_SMALL,
	STATE_SUNSHROOM_GROWING,
	STATE_SUNSHROOM_BIG,
	STATE_MAGNETSHROOM_SUCKING,
	STATE_MAGNETSHROOM_CHARGING,
	STATE_BOWLING_UP,
	STATE_BOWLING_DOWN,
	STATE_CACTUS_LOW,
	STATE_CACTUS_RISING,
	STATE_CACTUS_HIGH,
	STATE_CACTUS_LOWERING,
	STATE_TANGLEKELP_GRABBING,
	STATE_COBCANNON_ARMING,
	STATE_COBCANNON_LOADING,
	STATE_COBCANNON_READY,
	STATE_COBCANNON_FIRING,
	STATE_KERNELPULT_BUTTER,
	STATE_UMBRELLA_TRIGGERED,
	STATE_UMBRELLA_REFLECTING,
	STATE_IMITATER_MORPHING,
	STATE_ZEN_GARDEN_WATERED,
	STATE_ZEN_GARDEN_NEEDY,
	STATE_ZEN_GARDEN_HAPPY,
	STATE_MARIGOLD_ENDING,
	STATE_FLOWERPOT_INVULNERABLE,
	STATE_LILYPAD_INVULNERABLE
};

enum PLANT_LAYER : int32_t
{
	PLANT_LAYER_BELOW = -1,
	PLANT_LAYER_MAIN,
	PLANT_LAYER_REANIM,
	PLANT_LAYER_REANIM_HEAD,
	PLANT_LAYER_REANIM_BLINK,
	PLANT_LAYER_ON_TOP,
	NUM_PLANT_LAYERS
};

enum PLANT_ORDER : int32_t
{
	PLANT_ORDER_LILYPAD,
	PLANT_ORDER_NORMAL,
	PLANT_ORDER_PUMPKIN,
	PLANT_ORDER_FLYER,
	PLANT_ORDER_CHERRYBOMB
};

enum MagnetItemType : int32_t
{
	MAGNET_ITEM_NONE,
	MAGNET_ITEM_PAIL_1,
	MAGNET_ITEM_PAIL_2,
	MAGNET_ITEM_PAIL_3,
	MAGNET_ITEM_FOOTBALL_HELMET_1,
	MAGNET_ITEM_FOOTBALL_HELMET_2,
	MAGNET_ITEM_FOOTBALL_HELMET_3,
	MAGNET_ITEM_DOOR_1,
	MAGNET_ITEM_DOOR_2,
	MAGNET_ITEM_DOOR_3,
	//MAGNET_ITEM_PROPELLER,
	MAGNET_ITEM_POGO_1,
	MAGNET_ITEM_POGO_2,
	MAGNET_ITEM_POGO_3,
	MAGNET_ITEM_JACK_IN_THE_BOX,
	MAGNET_ITEM_LADDER_1,
	MAGNET_ITEM_LADDER_2,
	MAGNET_ITEM_LADDER_3,
	MAGNET_ITEM_LADDER_PLACED,
	MAGNET_ITEM_SILVER_COIN,
	MAGNET_ITEM_GOLD_COIN,
	MAGNET_ITEM_DIAMOND,
	MAGNET_ITEM_PICK_AXE,
	MAGNET_ITEM_RIFLE,  // PvZ 1.5 (v4.47): the Hunter Zombie's
	MAGNET_ITEM_PHANTOM_CULET,   // PvZ 1.5 (v4.63): a Phantom Knight's armor, and what only a Mega Magnet-shroom takes (drawn by MegaMagnet_DrawItem)
	MAGNET_ITEM_PHANTOM_HELMET,
	MAGNET_ITEM_PHANTOM_CUIRASS,
	MAGNET_ITEM_CONE,
	MAGNET_ITEM_CONE_PILE,
	MAGNET_ITEM_BUCKET_PILE,
	MAGNET_ITEM_NEWSPAPER,
	MAGNET_ITEM_GHOST,
	MAGNET_ITEM_IMP,
	MAGNET_ITEM_METAL_CONE_1,   // PvZ 1.5 (v5.06): a Metal Conehead's, by damage (MegaMagnet_DrawItem too)
	MAGNET_ITEM_METAL_CONE_2,
	MAGNET_ITEM_METAL_CONE_3
};

class MagnetItem
{
public:
	float                   mPosX;
	float                   mPosY;
	float                   mDestOffsetX;
	float                   mDestOffsetY;
	MagnetItemType          mItemType;
};

class Coin;
class Zombie;
class Reanimation;
class PvzpParticleSystem;

const int MOON_BEAN_PULSE_TICKS = 150;   // PvZ 1.5: Moon Bean pulses every 1.5 seconds
const int GHOST_PEPPER_FUSE_TICKS = 1000;   // PvZ 1.5 (v2.28): the Ghost Pepper blows up 10 seconds after it's planted
const int GHOST_PEPPER_HAUNT_TICKS = 50;    // and haunts its lane every half second until then

class Plant : public GameObject
{
public:
	SeedType                mSeedType;
	int32_t                 mPlantCol;
	int32_t                 mAnimCounter;
	int32_t                 mFrame;
	int32_t                 mFrameLength;
	int32_t                 mNumFrames;
	PlantState              mState;
	int32_t                 mPlantHealth;
	int32_t                 mPlantMaxHealth;
	int32_t                 mSubclass;
	int32_t                 mDisappearCountdown;
	int32_t                 mDoSpecialCountdown;
	int32_t                 mStateCountdown;
	int32_t                 mLaunchCounter;
	int32_t                 mLaunchRate;
	Rect                    mPlantRect;
	Rect                    mPlantAttackRect;
    int                     mPlantFoodCountdown;            // Plant Food mod: ticks left on the active effect / glow
    int                     mPlantFoodTimer;                // Plant Food mod: ticks since the effect started
    bool                    mPlantFoodPowered;              // Plant Food mod: next special is powered up
    bool                    mPlantFoodPending;              // Plant Food mod: Imitater passes Plant Food on when it morphs
    bool                    mSandboxBackward;               // Cheats sandbox: plant faces left
    float                   mStreetScale = 1.0f;            // PvZ 1.5 (v2.50): drawn this size on Crazy Dave's Street (1 everywhere else)
    int                     mPitDrop = 0;                       // PvZ 1.5 (v5.44): how much of mY is SandboxTiles_PitDrop (not saved: no level with a pit is)
    bool                    mLeafMask = false;              // PvZ 1.5 (v3.21): a Scaredy-shroom wearing a Leaf Mask, never scared
    int                     mGigaLily = 0;                  // PvZ 1.5 (v3.28): Lily Pads fed to a Giga Cattail
    int                     mGigaShroom = 0;                // and Sea-shrooms
    int                     mLumeTicks = 0;                 // PvZ 1.5 (v4.46): how long a Lume-shroom has been shining (LumeShroom.cpp)
    int                     mPultColor = 0;                 // PvZ 1.5 (v4.55): which color a Pult-shroom's skin has (PultShroom.cpp)
    int                     mBowlNext = 0;                  // PvZ 1.5 (v4.66): a Bowling Bulb's next ball: 0 red, 1 blue, 2 yellow
    int                     mMagnetTaken = 0;               // PvZ 1.5 (v4.63): how many things a Mega Magnet-shroom took since his last rest
    int                     mMoonBathSuns = 0;              // PvZ 1.5 (v3.56): suns a Moon-bath-shroom has made (each is bigger)
    int                     mGigaCattail = 0;               // PvZ 1.5 (v3.31): food points from Cattails fed to her (10 / 12 / 25)
    int                     mScyllaFuse = 0;                // PvZ 1.5 (v3.69): plant fused into Scylla Leviathan (SCYLLA_FUSE_*)
    int                     mKraken = 0;                    // PvZ 1.5 (v3.79): 1 = a Kraken-shroom (a small Scylla with Doom spores, no extra damage)
    int                     mElecShots = 0;                 // PvZ 1.5 (v3.24): Electric Cattail shots (every 3rd paralyzes, every 5th a missile)
    bool                    mCoffeeAwake = false;           // PvZ 1.5 (v3.06): woken by a Coffee Bean (Survival Endless Deluxe keeps it awake on every world)
    bool                    mCocoon = false;                // PvZ 1.5 (v4.77): a Cocoon-shroom turned into this, so it adapts when it is moved (CocoonShroom.cpp)
    bool                    mSkyPot;                        // PvZ 1.5: a Flower Pot with wings (Sky Pot), goes anywhere
    bool                    mMegaGatling;                   // PvZ 1.5: this Gatling Pea is a Mega Gatling Pea (black helmet)
    SeedType                mMegaFusion;                    // PvZ 1.5: the peashooter fused into the Mega Gatling (SEED_NONE: none)
    bool                    mSandboxHypno;                  // Cheats sandbox: plant fights for the zombies
    bool                    mSandboxBowling;                // Cheats sandbox: rolls down the lane like Wall-nut Bowling
    bool                    mSandboxCardboard;              // Cheats sandbox: I, Zombie cardboard cutout
    bool                    mEndangered;                    // Endangered challenge: lose if this plant dies
	int32_t                 mTargetX;
	int32_t                 mTargetY;
	int32_t                 mStartRow;
	ParticleSystemID        mParticleID;
	int32_t                 mShootingCounter;
	ReanimationID           mBodyReanimID;
	ReanimationID           mHeadReanimID;
	ReanimationID           mHeadReanimID2;
	ReanimationID           mHeadReanimID3;
	ReanimationID           mBlinkReanimID;
	ReanimationID           mLightReanimID;
	ReanimationID           mSleepingReanimID;
	int32_t                 mBlinkCountdown;
	int32_t                 mRecentlyEatenCountdown;
	int32_t                 mEatenFlashCountdown;
	int32_t                 mBeghouledFlashCountdown;
	float                   mShakeOffsetX;
	float                   mShakeOffsetY;
	MagnetItem              mMagnetItems[MAX_MAGNET_ITEMS];
	ZombieID                mTargetZombieID;
    ZombieID                mKelpSecondID = ZombieID::ZOMBIEID_NULL;   // PvZ 1.5 (v3.09): Deep Sea: the second zombie a Tangle Kelp pulls under
    int                     mKelpGrabs = 0;                 // PvZ 1.5 (v3.09): zombies this Tangle Kelp has pulled under
    int                     mPackX = 0;                     // PvZ 1.5 (v4.88): Puff-shroom Pack: how far it stands from the middle of its tile (already in mX / mY)
    int                     mPackY = 0;
    int                     mPackSlot = 0;                  // which of the pack it is (0 is the front one), for the drawing order; not saved
    float                   mPackSqueeze = 0.0f;            // 0..1: its picture shrinks to fit beside the others; not saved
    int                     mCocoonTicks = 0;               // PvZ 1.5 (v4.77): the Cocoon-shroom is still opening (ticks left): does nothing yet
    int                     mButtered = 0;                  // PvZ 1.5 (v3.65): buttered (ticks): a butter pile on its head, does nothing
    int                     mZaptails = 1;                  // PvZ 1.5 (v4.65): how many Zaptails stand here (LightningReed.cpp)
    bool                    mPowered = false;               // PvZ 1.5 (v4.92): an electric plant hit by lightning (v5.60: all of them): twice as fast (ElectricCurrant.cpp)
    int                     mPowerTicks = 0;                // PvZ 1.5 (v5.11): ticks until mPowered wears off, 0 = never (a Copper Reed's lightning)
    bool                    mElecNear = false;              // PvZ 1.5 (v5.60): an electric plant boosted by an Electric Currant or his fence; set every tick, not saved
    int                     mRustTicks = 0;                 // PvZ 1.5 (v5.11): stands for a Copper Reed's rust level, < 0 = none (CopperReed.cpp)
    int                     mCopperHealth = 0;              // PvZ 1.5 (v5.18): his own part of mPlantHealth, the rest is the rust's
    int                     mGrabWait = 0;                  // ticks until he grabs lightning again
    int                     mHeldBolts = 0;                 // PvZ 1.5 (v5.02): lightning a powered one has yet to send on to a zombie (Thunderstrike.cpp; not saved)
    bool                    mEndless = false;               // PvZ 1.5 (v4.95): Sandbox's DEBUG tab: a Lume-shroom that never runs out, a Coffee Bean that just sits there (DebugPlants.cpp)
    int                     mTurretShots = 0;               // PvZ 1.5 (v5.21): shots a Gatling Pea Turret fired without a stop (GatlingTurret.cpp)
    int                     mJicamaTicks = 0;               // PvZ 1.5 (v5.21): Jicamagicker does his trick in front of this Threepeater (ticks left)
    int                     mCrushWait = 0;                 // PvZ 1.5 (v5.74): something is still pressing on a Jugger-nut, so it only counts once (not saved)
    int                     mNutHealth = 0;                 // PvZ 1.5 (v5.28): a Jugger-nut's real health, in thousandths (JuggerNut.cpp)
    int                     mMelonLoad = 0;                 // PvZ 1.5 (v5.42): ticks until a Melon Cannon is loaded (MelonCannon.cpp)
    int                     mMelonLeft = 0;                 // melons of this barrage still in him
    int                     mMelonX = 0;                    // where they come down
    int                     mMelonRow = 0;
    int                     mArmorState = 0;                // PvZ 1.5 (v5.58): the magnet of an Armor Pumpkin's fusion, his other half has mState (ArmorTitans.cpp)
    int                     mArmorWait = 0;                 // and its mStateCountdown
    bool                    mTitanBoost = false;            // PvZ 1.5 (v5.84): a titan next to or in his own pumpkin titan (ArmorTitans.cpp); set every tick, not saved
    int                     mCrownBoost = 0;                // PvZ 1.5 (v5.96): 1 = he stands in a Crown Pumpkin, 2 = a golden titan in or next to one (ArmorTitans.cpp); set every tick, not saved
    bool                    mOgSkin = false;                // PvZ 1.5 (v5.77): a pumpkin titan with the OG skin: nothing goes on him (ArmorTitans.h)
    int32_t                 mCabbageWait = 0;               // PvZ 1.5 (v5.83): CabbageCannon.h: ticks until his next shot,
    int32_t                 mCabbageHurt = 0;               // damage the Cabbage Tank took since the last one,
    int32_t                 mCabbageQueue = 0;              // shots he still has to give back,
    int32_t                 mCabbageKick = 0;               // and the barrels' kick (a Cryo or Pyro Cannon's too)
    int                     mArmorSpark = 0;                // ticks sparks still run over his armor
    int                     mTankHeads[16] = {};            // PvZ 1.5 (v5.25): a Tank Maw's heads to shoot (TankMaw.cpp)
    int                     mLeafSlide = 0;                 // PvZ 1.5 (v4.40): px left to slide, pushed by a Leaf Blower Zombie
    int                     mChardLeaves = 3;               // PvZ 1.5 (v4.39): leaves a Chard Guard has left
    int                     mBlovers = 2, mBlowTicks = 0, mBlowRest = 0;   // PvZ 1.5 (v4.94): a Blovepeater's Blovers still awake, ticks left of a blow, ticks until both are awake again
    int                     mWet = 0;                       // PvZ 1.5 (v4.25): a fire plant soaked by the tide (ticks until it's hot again), not saved
    int                     mJellyFreeze = 0;               // PvZ 1.5 (v3.15): frozen by a Jellyfish Zombie's zap (ticks)
	int32_t                 mWakeUpCounter;
	PlantOnBungeeState      mOnBungeeState;
	SeedType                mImitaterType;
	int32_t                 mPottedPlantIndex;
	bool                    mAnimPing;
	bool                    mDead;
	bool                    mSquished;
	bool                    mIsAsleep;
	bool                    mIsOnBoard;
	bool                    mHighlighted;

public:
	Plant();

	void                    PlantInitialize(int theGridX, int theGridY, SeedType theSeedType, SeedType theImitaterType);
	void                    Update();
	void                    Animate();
	void                    Draw(Graphics* g);
	void                    MouseDown(int x, int y, int theClickCount);
	void                    DoSpecial();
	void                    Fire(Zombie* theTargetZombie, int theRow, PlantWeapon thePlantWeapon = PlantWeapon::WEAPON_PRIMARY);
	Zombie*                 FindTargetZombie(int theRow, PlantWeapon thePlantWeapon = PlantWeapon::WEAPON_PRIMARY);
	void                    Die();
	void                    UpdateProductionPlant();
	void                    UpdateShooter();
	bool                    FindTargetAndFire(int theRow, PlantWeapon thePlantWeapon = PlantWeapon::WEAPON_PRIMARY);
	void                    LaunchThreepeater();
	static Image*           GetImage(SeedType theSeedType);
	static int              GetCost(SeedType theSeedType, SeedType theImitaterType = SeedType::SEED_NONE);
	static std::string       GetNameString(SeedType theSeedType, SeedType theImitaterType = SeedType::SEED_NONE);
	static std::string       GetToolTip(SeedType theSeedType);
	static int              GetRefreshTime(SeedType theSeedType, SeedType theImitaterType = SeedType::SEED_NONE);
	static bool  IsNocturnal(SeedType theSeedtype);
	bool                    SleepsByDay() const;   // PvZ 1.5 (v4.90): IsNocturnal for a planted one, the Star-shroom too (a Starfruit underneath)
	static bool  IsFungus(SeedType theSeedType);
	static bool  IsAquatic(SeedType theSeedType);
	static bool  IsFlying(SeedType theSeedtype);
	static bool  IsUpgrade(SeedType theSeedtype);
	void                    UpdateAbilities();
	void                    Squish();
	void                    DoRowAreaDamage(int theDamage, unsigned int theDamageFlags);
	int                     GetDamageRangeFlags(PlantWeapon thePlantWeapon = PlantWeapon::WEAPON_PRIMARY);
	int                     GetDamageRangeFlagsBase(PlantWeapon thePlantWeapon);
	Rect                    GetPlantAttackRectBase(PlantWeapon thePlantWeapon);
	Rect                    GetPlantRect();
	Rect                    GetPlantAttackRect(PlantWeapon thePlantWeapon = PlantWeapon::WEAPON_PRIMARY);
	Zombie*                 FindSquashTarget();
	void                    UpdateSquash();
	bool         NotOnGround();
	void                    DoSquashDamage();
	void                    BurnRow(int theRow);
	void                    IceZombies();
	void                    BlowAwayFliers();
	void                    UpdateGraveBuster();
	PvzpParticleSystem*      AddAttachedParticle(int thePosX, int thePosY, int theRenderPosition, ParticleEffect theEffect);
	void                    GetPeaHeadOffset(int& theOffsetX, int& theOffsetY);
	bool         MakesSun();
	static void             DrawSeedType(Graphics* g, SeedType theSeedType, SeedType theImitaterType, DrawVariation theDrawVariation, float thePosX, float thePosY);
	void                    KillAllPlantsNearDoom();
	bool                    IsOnHighGround();
	void                    UpdateTorchwood();
	void                    LaunchStarFruit();
	bool                    FindStarFruitTarget();
	void                    UpdateChomper();
	void                    DoBlink();
	void                    UpdateBlink();
	void                    PlayBodyReanim(const char* theTrackName, ReanimLoopType theLoopType, int theBlendTime, float theAnimRate);
	void                    UpdateMagnetShroom();
	MagnetItem*             GetFreeMagnetItem();
	void                    DrawMagnetItems(Graphics* g);
	void                    UpdateDoomShroom();
	void                    UpdateIceShroom();
	void                    UpdatePotato();
	int                     CalcRenderOrder();
	void                    AnimateNuts();
	void                    SetSleeping(bool theIsAsleep);
    bool                    StartsAsleep();   // PvZ 1.5 (v5.39): a mushroom by day (or Sleep Deprived)
	void                    UpdateShooting();
	void                    DrawShadow(Graphics* g, float theOffsetX, float theOffsetY);
	void                    UpdateScaredyShroom();
	int                     DistanceToClosestZombie();
	void                    UpdateSpikeweed();
	void                    MagnetShroomAttactItem(Zombie* theZombie);
	void                    UpdateSunShroom();
	void                    UpdateBowling();
	void                    AnimatePumpkin();
	void                    UpdateBlover();
	void                    UpdateCactus();
	void                    StarFruitFire();
	void                    UpdateTanglekelp();
	Reanimation*            AttachBlinkAnim(Reanimation* theReanimBody);
	void                    UpdateReanimColor();
	bool                    IsUpgradableTo(SeedType theUpgradedType);
	bool                    IsPartOfUpgradableTo(SeedType theUpgradedType);
	void                    UpdateCobCannon();
	void                    CobCannonFire(int theTargetX, int theTargetY);
	void                    UpdateGoldMagnetShroom();
	bool         IsOnBoard();
	void                    RemoveEffects();
	void                    UpdateCoffeeBean();
	void                    UpdateUmbrella();
	void                    EndBlink();
	void                    AnimateGarlic();
	Coin*                   FindGoldMagnetTarget();
	void                    SpikeweedAttack();
	void                    ImitaterMorph();
	void                    UpdateImitater();
	void                    UpdateReanim();
	void                    SpikeRockTakeDamage();
	bool                    IsSpiky();
	static void  PreloadPlantResources(SeedType theSeedType);
	bool         IsInPlay();
	void                    UpdateNeedsFood() { ; }
	void                    PlayIdleAnim(float theRate);
	void                    UpdateFlowerPot();
	void                    UpdateLilypad();
	void                    GoldMagnetFindTargets();
	bool                    IsAGoldMagnetAboutToSuck();
	bool                    DrawMagnetItemsOnTop();
};

float                       PlantDrawHeightOffset(Board* theBoard, Plant* thePlant, SeedType theSeedType, int theCol, int theRow);
float                       PlantFlowerPotHeightOffset(SeedType theSeedType, float theFlowerPotScale);

class PlantDefinition
{
public:
	SeedType                mSeedType;
	Image**                 mPlantImage;
	ReanimationType         mReanimationType;
	int                     mPacketIndex;
	int                     mSeedCost;
	int                     mRefreshTime;
	PlantSubClass           mSubClass;
	int                     mLaunchRate;
	const char*         mPlantName;
};
extern const PlantDefinition gPlantDefs[SeedType::NUM_SEED_TYPES];

const PlantDefinition& GetPlantDefinition(SeedType theSeedType);

#endif
