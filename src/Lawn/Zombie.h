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

#ifndef PVZP_LAWN_ZOMBIE_H
#define PVZP_LAWN_ZOMBIE_H

#include <cstdint>
#include "GameObject.h"
#include "../GameConstants.h"
#include "../ConstEnums.h"
#include "misc/Rect.h"

namespace Sexy
{
class Image;
class Color;
}

constexpr const int MAX_ZOMBIE_FOLLOWERS = 4;
constexpr const int NUM_BOBSLED_FOLLOWERS = 3;
constexpr const int NUM_BACKUP_DANCERS = 4;
constexpr const int GIGA_DANCER_CORNERS = 4;   // PvZ 1.5 (Bubba): the Giga Dancer has this many more
constexpr const int NUM_BOSS_BUNGEES = 3;

enum ZombieAttackType : int32_t
{
	ATTACKTYPE_CHEW,
	ATTACKTYPE_DRIVE_OVER,
	ATTACKTYPE_VAULT,
	ATTACKTYPE_LADDER
};

enum ZombieParts : int32_t
{
	PART_BODY,
	PART_HEAD,
	PART_HEAD_EATING,
	PART_TONGUE,
	PART_ARM,
	PART_HAIR,
	PART_HEAD_YUCKY,
	PART_ARM_PICKAXE,
	PART_ARM_POLEVAULT,
	PART_ARM_LEASH,
	PART_ARM_FLAG,
	PART_POGO,
	PART_DIGGER
};

class ZombieDrawPosition
{
public:
	int                             mHeadX;
	int                             mHeadY;
	int                             mArmY;
	float                           mBodyY;
	float                           mImageOffsetX;
	float                           mImageOffsetY;
	float                           mClipHeight;
};

class Plant;
class Reanimation;
class PvzpParticleSystem;
class Zombie : public GameObject
{
public:
	enum
	{
		ZOMBIE_WAVE_DEBUG = -1,
		ZOMBIE_WAVE_CUTSCENE = -2,
		ZOMBIE_WAVE_UI = -3,
		ZOMBIE_WAVE_WINNER = -4
	};

public:
	ZombieType			            mZombieType;
	ZombiePhase			            mZombiePhase;
	float				            mPosX;
	float				            mPosY;
	float				            mVelX;
	int32_t                         mAnimCounter;
	int32_t                         mGroanCounter;
	int32_t                         mAnimTicksPerFrame;
	int32_t                         mAnimFrames;
	int32_t                         mFrame;
	int32_t                         mPrevFrame;
	bool                            mVariant;
	bool                            mIsEating;
	int32_t                         mJustGotShotCounter;
	int32_t                         mShieldJustGotShotCounter;
	int32_t                         mShieldRecoilCounter;
	int32_t                         mZombieAge;
	ZombieHeight                    mZombieHeight;
	int32_t                         mPhaseCounter;
	int32_t                         mFromWave;
	bool                            mDroppedLoot;
	int32_t                         mZombieFade;
	bool                            mFlatTires;
	int32_t                         mUseLadderCol;
	int32_t                         mTargetCol;
	float                           mAltitude;
	bool                            mHitUmbrella;
	Rect                            mZombieRect;
	Rect                            mZombieAttackRect;
	int32_t                         mChilledCounter;
	int32_t                         mButteredCounter;
	int32_t                         mIceTrapCounter;
	bool                            mMindControlled;
	bool                            mBlowingAway;
	bool                            mHasHead;
	bool                            mHasArm;
	bool                            mHasObject;
	bool                            mInPool;
	bool                            mOnHighGround;
	bool                            mYuckyFace;
	int32_t                         mYuckyFaceCounter;
	HelmType                        mHelmType;
	int32_t                         mBodyHealth;
	int32_t                         mBodyMaxHealth;
	int32_t                         mHelmHealth;
	int32_t                         mHelmMaxHealth;
	ShieldType                      mShieldType;
	int32_t                         mShieldHealth;
	int32_t                         mShieldMaxHealth;
	int32_t                         mFlyingHealth;
	int32_t                         mFlyingMaxHealth;
	bool                            mDead;
	ZombieID                        mRelatedZombieID;
	ZombieID                        mFollowerZombieID[MAX_ZOMBIE_FOLLOWERS];
	bool                            mPlayingSong;
	int32_t                         mParticleOffsetX;
	int32_t                         mParticleOffsetY;
	AttachmentID                    mAttachmentID;
	int32_t                         mSummonCounter;
	ReanimationID                   mBodyReanimID;
	float                           mScaleZombie;
	float                           mVelZ;
	float                           mOriginalAnimRate;
	PlantID                         mTargetPlantID;
	int32_t                         mBossMode;
	int32_t                         mTargetRow;
	int32_t                         mBossBungeeCounter;
	int32_t                         mBossStompCounter;
	int32_t                         mBossHeadCounter;
	ReanimationID                   mBossFireBallReanimID;
	ReanimationID                   mSpecialHeadReanimID;
	int32_t                         mFireballRow;
	bool                            mIsFireBall;
	ReanimationID                   mMoweredReanimID;
	ReanimationID                   mZombatarHeadReanimID;
	int32_t                         mLastPortalX;
    bool                            mHasPlantFood;                              // Plant Food mod: glowing zombie
    bool                            mSandboxFlip;                               // Cheats sandbox: walk the other way
    bool                            mSandboxInvisible;                          // Cheats sandbox: Invisi-ghoul status
    bool                            mSandboxJetpack;                            // flies on a jetpack (Sky City, or the sandbox modifier)
    int                             mSkyCloakHP;                                // PvZ 1.5 Cloak Zombie: shield that hides the jetpack from magnets
    bool                            mSkyAttacker;                               // PvZ 1.5 Imp Attacker: hovers and shoots at plants
    bool                            mSkyCarrier;                                // PvZ 1.5 Imp Carrier: a flying cannon that fires imps onto the back of the deck
    bool                            mSkyCarrierImp;                             // an imp it fired: walks right, toward the zombie side
    bool                            mSkyDragon;                                 // PvZ 1.5 Sky 5 boss: the Zombot Dark Dragon
    int                             mDragonHP;
    int                             mDragonFireTimer;                           // counts down to the next fire breath
    int                             mDragonFireRow;
    int                             mDragonFirePhase;                           // >0 warning, <0 lightning striking
    int                             mDragonSummonTimer;
    int                             mDragonDying;                               // counts up while it falls out of the sky
    int                             mDragonBoltCol[6];                          // tiles its next lightning strike will hit
    int                             mDragonBoltRow[6];
    int                             mDragonBoltCount;
    int                             mDragonDiveRow;                             // lane it dives to and drops zombies in
    int                             mSkyShots;
    int                             mSkyShotTimer;
    int32_t                         mSkyConfused;                               // jetpack just got pulled off: counts down, then it falls
    int32_t                         mSkyFall;                                   // falling out of the sky: counts up
    float                           mSkyFallScale;
    bool                            mSkyParachute;                              // a carrier imp floating down out of the sky
    int                             mAprilStack;
    int                             mAprilPull, mAprilFly, mAprilFlyPieces, mAprilCrushCol, mAprilCrushRow;   // PvZ 1.5 (v2.68): a Magnet-shroom tugging the 20-bucket pile, then the pile flying at it
    float                           mAprilFlyDX, mAprilFlyDY;
    PlantID                         mAprilPullPlant;                                // PvZ 1.5 (v2.63) April Fools: how many cones / buckets are piled on his head (0 = normal)
    bool                            mJurassicBully;                             // PvZ 1.5 Bully Zombie (Dino Marsh): 1100 health, can't be knocked back
    int                             mZombotany3;                                // PvZ 1.5 (v2.76): ZT3_* kind (Zombotany3.h), 0 = none
    int                             mZombotany3Timer;                           // Imitater Zombie: ticks to its next hypnotized plant
    ReanimationID                   mZombotany3HeldID;                          // the plant held in the flag hand (Imitater, or the Legendary's Umbrella Leaf)
    int                             mGladiantuar;                               // PvZ 1.5 (v2.84): GLAD_* (Gladiantuar.h), 0 = none
    int                             mGladPhase;                                 // the boss: 1, then 2 after half health
    int                             mGladAction;                                // the boss: what he's doing
    int                             mGladTimer;                                 // ticks in that action (a hand: its age)
    int                             mGladCount;                                 // the boss: slams done / target lane; a hand: its column
    float                           mGladFromY;                                 // the boss: where a lane jump started
    int                             mRally;                                     // PvZ 1.5 (v2.94): Rally Zombie: 1 = still to call his wave, 2 = called it
    int                             mFootball;                                  // PvZ 1.5 (v2.99): FB_* (Football.h)
    int                             mFootballState;                             // charging / walking / knocked out; the Football Gargantuar's throws
    int                             mFootballTimer;                             // knock-out ticks; an Imp's no-kick time
    int                             mSurfer;                                    // PvZ 1.5 (v3.11): Deep Sea Surfboard Zombie: 1 = on his board
    int                             mSurfs;                                     // surfs over plants left (starts at 2)
    int                             mSurfJump;                                  // ticks left in a surf over a plant
    int                             mSeaweed;                                   // PvZ 1.5 (v3.14): 1 = Seaweed Zombie, 2 = one of his Kelp Zombies
    int                             mSeaweedTimer;                              // the Seaweed Zombie: ticks to his next dance call
    ZombieID                        mSeaweedLeaderID;                           // a Kelp Zombie: his Seaweed Zombie
    int                             mJelly;                                     // PvZ 1.5 (v3.15): 1 = Jellyfish Zombie
    int                             mJellyTimer;                                // ticks to his next zap
    int                             mJellyZap;                                  // ticks left to draw the zap
    int                             mJellyZapX;                                 // where the zap hit (board pixels)
    int                             mJellyZapY;
    int                             mShock;                                     // PvZ 1.5 (v3.24): ticks left paralyzed by an Electric Cattail
    int                             mSickLevel;                                 // PvZ 1.5 (v5.11): the rust level of the Copper Reed he ate
    int                             mSickTicks;                                 // ticks left being green from it (CopperReed.cpp)
    int                             mPoseidon;                                  // PvZ 1.5 (v3.22): 1 = Poseidon, the sea Gargantuar (Deep Sea 4)
    int                             mTridentOn;                                 // 1 = his thrown trident is flying
    int                             mTridentX;                                  // where its tip is (board pixels)
    int                             mGigaTimer;                                 // PvZ 1.5 (v3.26): Giga Poseidon: ticks to his next trident throw
    int                             mGigaSpawn;                                 // ticks to his next zombie call
    PlantID                         mGigaTarget;                                // the plant his flying trident is aimed at
    int                             mGigaFly;                                   // ticks his trident has flown
    int                             mGigaFromY;                                 // where it was thrown from (mTridentX, this)
    int                             mGigaToX;                                   // where it lands (board pixels)
    int                             mGigaToY;
    int                             mZTDeluxe;                                  // PvZ 1.5 (v3.32): ZTD_* plant zombie of Zombotany Deluxe (ZombotanyDeluxe.h), 0 = none
    int                             mZTDTimer;                                  // its timer (next zombie, chewing, arming)
    int                             mZTDState;                                  // Chomper: chewing; Potato Mine: armed
    int                             mSwan;                                      // PvZ 1.5 (v3.58): 1 = Swan Tube Zombie, 2 = his swan tube broke, he runs
    int                             mSwanHP;
    int                             mLifeguard;                                 // PvZ 1.5 (v3.60): 1 = Lifeguard Zombie
    int                             mFisher;                                    // PvZ 1.5 (v3.62): 1 = Fisherman Zombie
    int                             mFisherTimer;                               // ticks to his next cast
    int                             mFisherCast;                                // ticks left showing his line
    int                             mFisherToX, mFisherToY;                     // where the line goes (board pixels)
    int                             mLifeguardTimer;                            // ticks to his next whistle                                    // the swan tube's health
    int                             mJackBalloon = 0;                           // PvZ 1.5 (v3.89): 1 = the Jack in the Ball-oon Zombie (a Catapult Zombie)
    int                             mChrono = 0;                                // PvZ 1.5 (v3.91): 1 = the Chrono Zombie (a Basic Zombie)
    int                             mChronoShot = 0, mChronoCall = 0;           // ticks to his next chrono pea / portal zombie
    int                             mAllOut = 0;       // PvZ 1.5 (v4.81): All Out Attack, the side he came from (AllOut.h; not saved)
    int                             mAllOutCol = 0;    // ...and the column he walks up or down
    int                             mMadeZombie = 0;   // PvZ 1.5 (v3.96): a Zombie Maker zombie's id (not saved; Lab Sandbox only)
    // PvZ 1.5 (v3.97): a made zombie's abilities (ZombieMaker.cpp, not saved)
    int                             mMadeAngry = 0, mMadeHadShield = 0, mMadeJack = 0, mMadeJackPop = 0, mMadeShot = 0, mMadeCall = 0;
    int                             mMadeJump = 0, mMadeVaults = -1, mMadeSmash = 0, mMadeImp = 0;
    float                           mMadeHoldX = 0.0f;
    int                             mLumberjack = 0, mLumberTimer = 0;         // PvZ 1.5 (v4.42): the Lumberjack Zombie (a Basic Zombie): what he's up to (Lumberjack.cpp), ticks left of it
    int                             mLeafBlower = 0, mLeafTimer = 0;            // PvZ 1.5 (v4.40): 1 = the Leaf Blower Zombie (a Basic Zombie), ticks to his next blast
    bool                            mLumeShine = false, mLumeMarked = false;    // PvZ 1.5 (v4.51): the light itself is on him (not saved); a fed Lume-shroom shone on him: no buffs for good (saved)
    bool                            mLumeLit = false, mLumeSun = false;         // PvZ 1.5 (v4.46, not saved): in a Lume-shroom's light now; has dropped the sun for it
    int                             mGooTicks = 0;                              // PvZ 1.5 (v5.32): ticks left of a Goo-shroom's goo (GooShroom.h)
    bool                            mAcid = false;                              // PvZ 1.5 (v5.09, not saved): stands in an Acid-shroom's acid, takes 1.5x damage (AcidShroom.h)
    int                             mBigfoot = 0, mBigfootTimer = 0;            // PvZ 1.5 (v4.45): 1 = the Bigfoot Zombie (a Zombie Yeti), ticks to his next lane change
    int                             mHunter = 0, mHunterTimer = 0;              // PvZ 1.5 (v4.47): the Hunter Zombie (a Basic Zombie): 1 rifle, 2 without it (Hunter.cpp), ticks to his next shot
    int                             mHunterAim = 0, mHunterHitX = 0;            // ticks left of aiming and shooting, where the last bullet hit (for drawing only)
    int                             mVampire = 0, mVampireTimer = 0;            // PvZ 1.5 (v4.50): 1 = the Vampire Zombie (a Basic Zombie), ticks he has burned in the light
    int                             mSkeleton = 0, mSkeletonTimer = 0, mSkeletonPile = 0;   // PvZ 1.5 (v4.58): the Skeleton Zombie (a Basic Zombie), SkeletonState (Skeleton.h), ticks until he gets up (walking: still getting up), health his bones have left
    int                             mScarecrow = 0;                             // PvZ 1.5 (v4.61): ScarecrowKind (Scarecrow.h): the Scarecrow Zombie or a crow (Basic Zombies)
    int                             mCrowState = 0, mCrowTimer = 0, mCrowRight = 0;   // a crow: what it's up to, ticks to its next peck, facing right (his: ticks to his next crow)
    int                             mCrowCount = 0;                             // his crows still to come; a crow: its place in the flock
    float                           mCrowY = 0.0f;                              // the middle of a crow on the board
    ZombieID                        mCrowLeaderID = ZombieID::ZOMBIEID_NULL;    // its Scarecrow Zombie (none: on its own)
    int                             mBloodRage = 0;                             // PvZ 1.5 (v4.60): ticks left of the blood moon effect a Blood Orange gave him (BloodOrange.h)
    int                             mPhantom = 0, mPhantomTimer = 0, mPhantomStand = 0;   // PvZ 1.5 (v4.63): the Phantom Knight (a Basic Zombie) and his ghost, PhantomState (PhantomKnight.h), ticks until his next punch (or how old the ghost is), ticks he still stands at a plant
    bool                            mPossessed = false;                         // PvZ 1.5 (v4.63): a Phantom Knight's ghost is in him: double health
    int                             mChardFling = 0;                            // PvZ 1.5 (v4.39): ticks left in the air, thrown by a Chard Guard
    float                           mChardSpeed = 0.0f, mChardLift = 0.0f;      // how far a tick, and how high he is now
    int                             mBlowPush = 0;                              // PvZ 1.5 (v4.94): ticks left sliding back, blown by a Blovepeater (below 0: to the left)
    int                             mOddHat = 0;                                // PvZ 1.5 (v5.06): OddHatKind (OddHats.h): a Metal Conehead or a Rubber Buckethead
    int                             mGigaDancer = 0;                            // PvZ 1.5 (Bubba): GIGA_DANCER_*: 1 = the Giga Dancer (a Dancing Zombie, GigaDancer.h), 2 = a Dancing Zombie he called
    int                             mTreeState = 0;                             // PvZ 1.5 (v5.93): TREE_ZOMBIE_*, he comes for the Tree of Wisdom (NotZenTree.h; not saved, like the mini-game)
    int                             mTreeCost = 0;
    int                             mTreeBelly = 0;                             // how much he still eats before he leaves
    int                             mTreeSpot = 0;                              // how far from the trunk he stands
    bool                            mTestZombie = false;                        // PvZ 1.5 (v5.69): the Test Zombie (TestZombie.h)
    float                           mTestX = 0.0f;                              // PvZ 1.5 (v5.72): where he stands
    int                             mTestDamage = 0, mTestLastHit = 0, mTestHitTicks = 0, mTestKilledAt = -1;   // all he took, the last hit, ticks it still shows, his age when something last tried to take him whole
    ZombieID                        mGigaFollowerID[GIGA_DANCER_CORNERS] = {};  // his 4 dancers on the corners of the square; the other 4 are in mFollowerZombieID
    int                             mGargCarry = 0;                             // PvZ 1.5 (v5.81): what a Gargantuar picked up, PoleKind (ElectricPosts.h)
    int                             mKelpPull = 0;                              // PvZ 1.5 (v3.76): ticks left being pulled under by a Kelp-fused Scylla spore
    int                             mZTDBoost;                                  // PvZ 1.5 (v3.43): 1 = boosted by a Coffee Bean Zombie, 2 = moved by a Garlic Zombie

public:
	Zombie();
	~Zombie();

	void                            ZombieInitialize(int theRow, ZombieType theType, bool theVariant, Zombie* theParentZombie, int theFromWave);
	void                            Animate();
	void                            CheckIfPreyCaught();
	void                            EatZombie(Zombie* theZombie);
	void                            EatPlant(Plant* thePlant);
	void                            Update();
	void                            DieNoLoot();
	void                 DieWithLoot();
	void                            Draw(Graphics* g);
	bool                            IsStrandedInWater();   // PvZ 1.5 sandbox: a non-swimmer standing on a pool tile
//  void                            DrawZombie(Graphics* g, const ZombieDrawPosition& theDrawPos);
//  void                            DrawZombieWithParts(Graphics* g, const ZombieDrawPosition& theDrawPos);
	void                            DrawZombiePart(Graphics* g, Image* theImage, int theFrame, int theRow, const ZombieDrawPosition& theDrawPos);
	void                            DrawBungeeCord(Graphics* g, int theOffsetX);
	void                            TakeDamage(int theDamage, unsigned int theDamageFlags);
	void                 SetRow(int theRow);
	float                           GetPosYBasedOnRow(int theRow);
	void                            ApplyChill(bool theIsIceTrap);
	void                            UpdateZombieBungee();
	void                            BungeeLanding();
	bool                            EffectedByDamage(unsigned int theDamageRangeFlags);
	void                            PickRandomSpeed();
	void                            UpdateZombiePolevaulter();
	void                            UpdateZombieDolphinRider();
	void                            PickBungeeZombieTarget(int theColumn, int theFirstRow = 0, int theLastRow = MAX_LAWN_ROWS - 1);
	int                             CountBungeesTargetingSunFlowers();
	Plant*                          FindPlantTarget(ZombieAttackType theAttackType);
	void                            CheckSquish(ZombieAttackType theAttackType);
	void                            RiseFromGrave(int theCol, int theRow);
	void                            UpdateZombieRiseFromGrave();
	void                            UpdateDamageStates(unsigned int theDamageFlags);
	void                            UpdateZombiePool();
	void                            CheckForPool();
	void                            GetDrawPos(ZombieDrawPosition& theDrawPos);
	void                            GetDrawPosBase(ZombieDrawPosition& theDrawPos);
	void                            UpdateZombieHighGround();
	void                            CheckForHighGround();
	bool                            IsOnHighGround();
	void                            DropLoot();
	bool                            TrySpawnLevelAward();
	void                 StartZombieSound();
	void                            StopZombieSound();
	void                            UpdateZombieJackInTheBox();
	void                            DrawZombieHead(Graphics* g, const ZombieDrawPosition& theDrawPos, int theFrame);
	void                            UpdateZombiePosition();
	Rect                            GetZombieRect();
	Rect                            GetZombieAttackRect();
	void                            UpdateZombieWalking();
	void                            UpdateZombieWalkingSideways();   // PvZ 1.5 (v4.81)
	void                            UpdateZombieBobsled();
	void                            BobsledCrash();
	Plant*                          IsStandingOnSpikeweed();
	void                            CheckForZombieStep();
	void                            CountExpectedMowers() { ; }
	void                 OverrideParticleColor(PvzpParticleSystem* aParticle);
	void                 OverrideParticleScale(PvzpParticleSystem* aParticle);
	void                            PoolSplash(bool theInToPoolSound);
	void                            UpdateZombieFlyer();
	void                            UpdateZombiePogo();
	void                            UpdateZombieNewspaper();
	void                            LandFlyer(unsigned int theDamageFlags);
	void                            UpdateZombieDigger();
	bool                            IsWalkingBackwards();
	bool                            IsWalkingBackwardsBase();
	PvzpParticleSystem*              AddAttachedParticle(int thePosX, int thePosY, ParticleEffect theEffect);
	void                            PogoBreak(unsigned int theDamageFlags);
	void                            UpdateZombieFalling();
	void                            UpdateZombieDancer();
	ZombieID                        SummonBackupDancer(int theRow, int thePosX);
	void                            SummonBackupDancers();
	int                             GetDancerFrame();
	void                            BungeeStealTarget();
	void                            BungeeLiftTarget();
	void                            UpdateYuckyFace();
	void                            DrawIceTrap(Graphics* g, const ZombieDrawPosition& theDrawPos, bool theFront);
	void                            HitIceTrap(int theTicks = 0);   // PvZ 1.5 (v5.37): theTicks > 0 freezes for that long and does no damage
	int                             GetHelmDamageIndex();
	int                             GetShieldDamageIndex();
	void                            DrawReanim(Graphics* g, const ZombieDrawPosition& theDrawPos, int theBaseRenderGroup);
	void                            UpdatePlaying();
	bool                            NeedsMoreBackupDancers();
    int                             NumBackupDancers() const { return mGigaDancer == 1 ? NUM_BACKUP_DANCERS + GIGA_DANCER_CORNERS : NUM_BACKUP_DANCERS; }   // PvZ 1.5 (Bubba): 8 for the Giga Dancer
    ZombieID&                       BackupDancerID(int theIndex) { return theIndex < NUM_BACKUP_DANCERS ? mFollowerZombieID[theIndex] : mGigaFollowerID[theIndex - NUM_BACKUP_DANCERS]; }
    bool                            GetDancerSpotlight(Sexy::Color& theColor);
	void                            ConvertToNormalZombie();
	void                            UpdateDancerWalking() { ; }
	void                            StartEating();
	void                            StopEating();
	void                            UpdateAnimSpeed();
	void                 ReanimShowPrefix(const char* theTrackPrefix, int theRenderGroup);
	void                            PlayDeathAnim(unsigned int theDamageFlags);
	void                            UpdateDeath();
	void                            DrawShadow(Graphics* g);
	bool                            HasShadow();
	Reanimation*                    LoadReanim(ReanimationType theReanimationType);
	int                  TakeFlyingDamage(int theDamage, unsigned int theDamageFlags);
	int                             TakeShieldDamage(int theDamage, unsigned int theDamageFlags);
	int                             TakeHelmDamage(int theDamage, unsigned int theDamageFlags);
	void                            TakeBodyDamage(int theDamage, unsigned int theDamageFlags);
	void                            AttachShield();
	void                            DetachShield();
	void                            UpdateReanim();
	void                            GetTrackPosition(const char* theTrackName, float& thePosX, float& thePosY);
	void                            LoadPlainZombieReanim();
	void                            ShowDoorArms(bool theShow);
	void                 ReanimShowTrack(const char* theTrackName, int theRenderGroup);
	void                 PlayZombieAppearSound();
	void                            StartMindControlled();
	bool                            IsFlying();
	void                            DropHead(unsigned int theDamageFlags);
	bool                            CanTargetPlant(Plant* thePlant, ZombieAttackType theAttackType);
	void                            UpdateZombieCatapult();
	Plant*                          FindCatapultTarget();
	void                            ZombieCatapultFire(Plant* thePlant);
	void                            UpdateClimbingLadder();
	void                            UpdateZombieGargantuar();
	int                             GetBodyDamageIndex();
	void                            ApplyBurn();
	void                            UpdateBurn();
	bool                            ZombieNotWalking();
	Zombie*                         FindZombieTarget();
	void                 PlayZombieReanim(const char* theTrackName, ReanimLoopType theLoopType, int theBlendTime, float theAnimRate);
	void                            UpdateZombieBackupDancer();
	ZombiePhase                     GetDancerPhase();
	bool                            IsMovingAtChilledSpeed();
	void                            StartWalkAnim(int theBlendTime);
	Reanimation*                    AddAttachedReanim(int thePosX, int thePosY, ReanimationType theReanimType);
	void                            DragUnder();
	static void          SetupDoorArms(Reanimation* aReanim, bool theShow);
	static void                     SetupReanimLayers(Reanimation* aReanim, ZombieType theZombieType);
	bool                 IsOnBoard();
	void                            DrawButter(Graphics* g, const ZombieDrawPosition& theDrawPos);
	bool                            IsImmobilizied();
	void                            ApplyButter();
	float                           ZombieTargetLeadX(float theTime);
	void                            UpdateZombieImp();
	void                            SquishAllInSquare(int theX, int theY, ZombieAttackType theAttackType);
	void                            RemoveIceTrap();
	bool                            IsBouncingPogo();
	int                             GetBobsledPosition();
	void                            DrawBobsledReanim(Graphics* g, const ZombieDrawPosition& theDrawPos, bool theBeforeZombie);
	void                            BobsledDie();
	void                            BobsledBurn();
	bool                            IsBobsledTeamWithSled();
	bool                            CanBeFrozen();
	bool                            CanBeChilled();
	void                            UpdateZombieSnorkel();
	void                            ReanimIgnoreClipRect(const char* theTrackName, bool theIgnoreClipRect);
	void                            SetAnimRate(float theAnimRate);
	void                            ApplyAnimRate(float theAnimRate);
	bool                 IsDeadOrDying();
	void                            DrawDancerReanim(Graphics* g);
	void                            DrawBungeeReanim(Graphics* g);
	void                            DrawBungeeTarget(Graphics* g);
	void                            BungeeDie();
	void                            ZamboniDeath(unsigned int theDamageFlags);
	void                            CatapultDeath(unsigned int theDamageFlags);
	bool                            SetupDrawZombieWon(Graphics* g);
	void                            WalkIntoHouse();
	void                            UpdateZamboni();
	void                            UpdateZombieChimney();
	void                            UpdateLadder();
	void                            DropArm(unsigned int theDamageFlags);
	bool                            CanLoseBodyParts();
	void                            DropHelm(unsigned int theDamageFlags);
	void                            DropShield(unsigned int theDamageFlags);
	void                            ReanimReenableClipping();
	void                            UpdateBoss();
	void                            BossPlayIdle();
	void                            BossRVLanding();
	void                            BossStompContact();
	bool                            BossAreBungeesDone();
	void                            BossBungeeSpawn();
	void                            BossSpawnAttack();
	void                            BossBungeeAttack();
	void                            BossRVAttack();
	void                            BossSpawnContact();
	void                            BossBungeeLeave();
	void                            BossStompAttack();
	bool                            BossCanStompRow(int theRow);
	bool                            CoversRow(int theRow);      // PvZ 1.5 (v5.49): a boss that stands in more lanes than his own
	int                             BossTopLane();              // the first of the 5 lanes he is at
	void                            BossPickLane();
	bool                            BossWalk();
	Plant*                          BossPickPlant(bool theNearHim);
	void                            BossDie();
	void                            BossHeadAttack();
	void                            BossHeadSpitContact();
	void                            BossHeadSpit();
	void                            UpdateBossFireball();
	void                            BossDestroyFireball();
	void                            BossDestroyIceballInRow();
	void                            DiggerLoseAxe();
	void                            BungeeDropZombie(Zombie* theDroppedZombie, int theGridX, int theGridY);
	void                            ShowYuckyFace(bool theShow);
	void                            AnimateChewSound();
	void                            AnimateChewEffect();
	void                            UpdateActions();
	void                            CheckForBoardEdge();
	void                            UpdateYeti();
	void                            DrawBossPart(Graphics* g, BossPart theBossPart);
	void                            BossSetupReanim();
	void                            MowDown();
	void                            UpdateMowered();
	void                            DropFlag();
	void                            SetupZombatarFlagReanim(int theRecordIndex);
	void                            ApplyZombatarHead(const uint8_t* theRecord);
	void                            DropPole();
	void                            DrawBossBackArm(Graphics* g, const ZombieDrawPosition& theDrawPos);
	static void                     PreloadZombieResources(ZombieType theZombieType);
	void                            BossStartDeath();
	void                            RemoveColdEffects();
	void                            BossHeadSpitEffect();
	void                            DrawBossFireBall(Graphics* g);
	void                            UpdateZombiePeaHead();
	void                            FireZombotanyPea(float theX, float theY);   // PvZ 1.5
	int                             SquashHeadDestX();   // PvZ 1.5
	void                            UpdateZombieJalapenoHead();
	void                            ApplyBossSmokeParticles(bool theEnable);
	void                            UpdateZombiquarium();
	bool                            ZombiquariumFindClosestBrain();
	void                            UpdateZombieGatlingHead();
	void                            UpdateZombieSquashHead();
	bool                            IsTanglekelpTarget();
	bool                            HasYuckyFaceImage();
	bool                            IsTangleKelpTarget();
	bool                            IsFireResistant();
	void                 EnableMustache(bool theEnableMustache);
	void                 EnableFuture(bool theEnableFuture);
	void                 EnableDance();
	void                            BungeeDropPlant();
	void                            RemoveButter();
	void                            BalloonPropellerHatSpin(bool theSpinning);
	void                            DoDaisies();
	static bool          ZombieTypeCanGoOnHighGround(ZombieType theZombieType);
	static bool          ZombieTypeCanGoInPool(ZombieType theZombieType);
	void                            SetupWaterTrack(const char* theTrackName);
	void                            BurnRow(int theRow);
	void                            SetupReanimForLostHead();
	void                            SetupReanimForLostArm(unsigned int theDamageFlags);
	bool                            IsSquashTarget(Plant* theExcept);
	static bool			IsZombotany(ZombieType theZombieType);
};

class ZombieDefinition
{
public:
	ZombieType                      mZombieType;
	ReanimationType                 mReanimationType;
	int                             mZombieValue;
	int                             mStartingLevel;
	int                             mFirstAllowedWave;
	int                             mPickWeight;
	const char*                 mZombieName;
};
extern const ZombieDefinition gZombieDefs[NUM_ZOMBIE_TYPES];

const ZombieDefinition&            GetZombieDefinition(ZombieType theZombieType);

#endif
