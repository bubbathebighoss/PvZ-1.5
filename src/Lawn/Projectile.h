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

#ifndef PVZP_LAWN_PROJECTILE_H
#define PVZP_LAWN_PROJECTILE_H

#include <cstdint>
#include "../ConstEnums.h"
#include "misc/Rect.h"
#include "GameObject.h"

class Plant;
class Zombie;
namespace Sexy
{
class Graphics;
};
using namespace Sexy;

class ProjectileDefinition
{
public:
	ProjectileType          mProjectileType;
	int32_t                 mImageRow;
	int32_t                 mDamage;
};
extern const ProjectileDefinition gProjectileDefinition[NUM_PROJECTILES];

class Projectile : public GameObject
{
public:
	int32_t                 mFrame;
	int32_t                 mNumFrames;
	int32_t                 mAnimCounter;
	float                   mPosX;
	float                   mPosY;
	float                   mPosZ;
	float                   mVelX;
	float                   mVelY;
	float                   mVelZ;
	float                   mAccZ;
	float                   mShadowY;
	bool                    mDead;
	int32_t                 mAnimTicksPerFrame;
	ProjectileMotion        mMotionType;
	ProjectileType          mProjectileType;
	int32_t                 mProjectileAge;
	int32_t                 mClickBackoffCounter;
	float                   mRotation;
	float                   mRotationSpeed;
	bool                    mOnHighGround;
	int32_t                 mDamageRangeFlags;
	int32_t                 mHitTorchwoodGridX;
	AttachmentID            mAttachmentID;
	float                   mCobTargetX;
	int32_t                 mCobTargetRow;
	bool                    mCheatReversed;     // Cheats sandbox: fired by a backward plant
	int32_t                 mDamageMult;
	bool                    mLettuce;           // PvZ 1.5: a Coldslaw-pult's (chills, +20 damage, blue)
	bool                    mKnockback;         // PvZ 1.5: Skyshooter pea that pushes the zombie back
	int                     mElectric;          // PvZ 1.5 (v3.24): Electric Cattail: 1 = paralyzing spike, 2 = spike missile
	int                     mScyllaFx;          // PvZ 1.5 (v3.69): Scylla Leviathan spore fused with 1 Ice-shroom, 2 Jalapeno, 3 Doom-shroom (v3.76: 4 Tangle Kelp, 5 Cattail)
	int                     mPierced = 0;       // PvZ 1.5 (v3.76): zombies a Cattail-fused spore went through (not saved)
	ZombieID                mPierceLastID = ZombieID::ZOMBIEID_NULL;
	int                     mBee;               // PvZ 1.5 (v4.36): a Beeshooter's bee: 1 + how many flower plants it flew through (up to 4)
	float                   mStartX;            // PvZ 1.5 (v4.69): where it was fired from (not saved, 19 Columns has no mid-level save)
	int                     mBeeBonus;          // the damage they added
	int                     mBeeCol;            // the last column it was in (each tile counts once)
	int                     mBoom;              // PvZ 1.5 (v4.51): a Bloom-o-rang's boomerang, BoomPhase (BloomORang.h)
	bool                    mBoomGiant;         // her Plant Food's
	int                     mBoomHits;          // zombies hit this way
	bool                    mGoo = false;       // PvZ 1.5 (v5.32): a Goo-shroom's (GooShroom.h)
	int                     mOrb = 0;           // PvZ 1.5 (v5.64): an Electric Pea's, ElectricOrb (ElectricPea.h)
	int                     mCobKind = 0;       // PvZ 1.5 (v5.83): a Cryo or Pyro Cannon's cob, CobKind (CobTitans.h)
	int                     mCousin = 0;        // PvZ 1.5 (v5.35): a Popcorn-, Pumpkin- or Cantaloupe-pult's, CousinShot (CousinPults.h)
	ZombieID                mPoppedFrom = ZombieID::ZOMBIEID_NULL;  // PvZ 1.5 (v5.36): a Popcorn-pult's popped kernel: the zombie the popcorn hit, which it can't hit
	int                     mMelonRain = 0;     // PvZ 1.5 (v5.42): a Melon Cannon's: 1 going up, 2 coming down (MelonCannon.cpp)
	bool                    mMortar;            // PvZ 1.5 (v4.56): a Mortar-shroom's spore: bigger, splashes (MortarShroom.h). On a melon (v4.93): a Mortar Zapper-pult's, it zaps
	PlantID                 mBoomHome;          // who threw it
	bool                    mShortStar;         // PvZ 1.5 (v4.87): a Star-shroom's star, gone after STAR_SHROOM_TICKS (StarShroom.h)
	bool                    mShootingStar;      // PvZ 1.5 (v4.87): his Plant Food's, flies its own way
	int                     mBowlBall;          // PvZ 1.5 (v4.66): a Bowling Bulb's ball: 1 red, 2 blue, 3 yellow (BowlingBulb.h)
	float                   mBowlRow;           // its lane, with the part between two lanes
	int                     mBowlDir;           // -1 rolling up a lane, 1 down, 0 straight
	float                   mBowlSpeed;
	static constexpr int    BOOM_SEEN_MAX = 16;
	ZombieID                mBoomSeen[BOOM_SEEN_MAX];   // hit already this way (not saved)
	bool                    mPitShot;           // PvZ 1.5 (v5.05): fired inside a Concrete Pit (its wall stops it)
	bool                    mHighPea;           // PvZ 1.5 (v5.21): the top pea of a Gatling Pea Turret: flies over Imps
	bool                    mHitsTiny = false;  // PvZ 1.5 (v5.68): a titan's shot or a Goo-shroom's low goo: reaches a Puff-shroom Zombie (Zombotany3_FliesOver, not saved)
	int                     mHeadDamage;        // PvZ 1.5 (v5.25): > 0 = a zombie head shot by a Tank Maw, and what it does (TankMaw.h)
	ZombieType              mHeadType;          // whose head
	int                     mTrident;           // PvZ 1.5 (v3.23): a Trident Cart Zombie's trident (450 to a plant)
	int                     mZombieSnow;        // PvZ 1.5 (v3.32): a Snow Pea Zombie's frozen pea (slows the plant it hits)
	int                     mLunar = 0;         // PvZ 1.5 (v4.06): Lunar-shroom big spore, 1 Puff-shroom / 2 Sea-shroom look (not saved)
	int                     mCereal;            // PvZ 1.5 (v2.64): Applejack Shooter ring, 1 orange / 2 green (looks only)
	bool                    mShortKnockback;    // PvZ 1.5: only a small push (Primal Peashooter, Mega Threepeater)
	bool                    mImpShot;           // PvZ 1.5: an Imp Attacker's blaster shot (keeps its look when bounced back)
	int                     GetDamage();
	int32_t                 mShooterCol;        // column of the plant that fired it (Friendly Fire), -1 if unknown        // Plant Food: blue Torchwood (x3), electric Cactus (x2)
	ZombieID                mTargetZombieID;
	int32_t                 mLastPortalX;

public:
	Projectile();
	~Projectile();

	void                    ProjectileInitialize(int theX, int theY, int theRenderOrder, int theRow, ProjectileType theProjectileType);
	void                    Update();
	void                    Draw(Graphics* g);
	void                    DrawShadow(Graphics* g);
	void                    Die();
	void                    DoImpact(Zombie* theZombie);
	void                    UpdateMotion();
	void                    CheckForCollision();
	Zombie*                 FindCollisionTarget();
	void                    UpdateLobMotion();
	void                    CheckForHighGround();
	bool                    CantHitHighGround();
	void                    DoSplashDamage(Zombie* theZombie);
	const ProjectileDefinition&   GetProjectileDef();
	unsigned int            GetDamageFlags(Zombie* theZombie/* = nullptr*/);
	Rect                    GetProjectileRect();
	void                    UpdateNormalMotion();
	Plant*                  FindCollisionTargetPlant();
	void                    ConvertToFireball(int theGridX);
	void                    ConvertToPea(int theGridX);
	bool                    IsSplashDamage(Zombie* theZombie/* = nullptr*/);
	void                    PlayImpactSound(Zombie* theZombie);
	bool                    IsZombieHitBySplash(Zombie* theZombie);
	bool                    PeaAboutToHitTorchwood();

};

#endif
