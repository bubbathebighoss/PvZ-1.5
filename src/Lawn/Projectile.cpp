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

#include "MelonCannon.h"
#include "CobTitans.h"
#include "Gods.h"   // PvZ 1.5 (v4.06)
#include "OddHats.h"
#include "Zombotany3.h"   // PvZ 1.5 (v2.76)
#include "CustomMaps.h"   // PvZ 1.5 (v2.69): custom map game modes
#include "Board.h"
#include "Plant.h"
#include "Zombie.h"
#include "Cutscene.h"
#include "Projectile.h"
#include "TankMaw.h"
#include "GatlingTurret.h"
#include "StarShroom.h"   // PvZ 1.5 (v4.87)
#include "MortarZapper.h" // PvZ 1.5 (v4.93)
#include "LongLawn.h"
#include "BloomORang.h"   // PvZ 1.5 (v4.51)
#include "ElectricPea.h"
#include "BowlingBulb.h"  // PvZ 1.5 (v4.66)
#include "PultShroom.h"   // PvZ 1.5 (v4.55)
#include "GooShroom.h"
#include "CousinPults.h"   // PvZ 1.5 (v5.35)
#include "MortarShroom.h"   // PvZ 1.5 (v4.56)
#include "Lumberjack.h"   // PvZ 1.5 (v4.42)
#include "Forest.h"   // PvZ 1.5 (v4.36)
#include "Primal.h"   // PvZ 1.5 (v3.69)
#include "ZombotanyDeluxe.h"   // PvZ 1.5 (v3.32)
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/PvzpDebug.h"
#include "../PvzpLib/Reanimator.h"
#include "../PvzpLib/Attachment.h"
#include "Widget/AchievementsScreen.h"
#include <algorithm>
#include "../PvzpLib/PvzpCommon.h"
#include "graphics/Graphics.h"
#include "ModArt.h"
#include "MegaDoom.h"
#include "SandboxTiles.h"   // PvZ 1.5 (v2.33): lava tiles
#include "DeepSea.h"   // PvZ 1.5 (v3.09)
#include "Chrono.h"    // PvZ 1.5 (v3.91)
#include "JackBalloon.h"   // PvZ 1.5 (v4.30)

constinit const ProjectileDefinition gProjectileDefinition[] = {
	{ .mProjectileType = ProjectileType::PROJECTILE_PEA, .mImageRow = 0, .mDamage = 20 },
	{ .mProjectileType = ProjectileType::PROJECTILE_SNOWPEA, .mImageRow = 0, .mDamage = 20 },
	{ .mProjectileType = ProjectileType::PROJECTILE_CABBAGE, .mImageRow = 0, .mDamage = 40 },
	{ .mProjectileType = ProjectileType::PROJECTILE_MELON, .mImageRow = 0, .mDamage = 80 },
	{ .mProjectileType = ProjectileType::PROJECTILE_PUFF, .mImageRow = 0, .mDamage = 20 },
	{ .mProjectileType = ProjectileType::PROJECTILE_WINTERMELON, .mImageRow = 0, .mDamage = 80 },
	{ .mProjectileType = ProjectileType::PROJECTILE_FIREBALL, .mImageRow = 0, .mDamage = 40 },
	{ .mProjectileType = ProjectileType::PROJECTILE_STAR, .mImageRow = 0, .mDamage = 20 },
	{ .mProjectileType = ProjectileType::PROJECTILE_SPIKE, .mImageRow = 0, .mDamage = 20 },
	{ .mProjectileType = ProjectileType::PROJECTILE_BASKETBALL, .mImageRow = 0, .mDamage = 75 },
	{ .mProjectileType = ProjectileType::PROJECTILE_KERNEL, .mImageRow = 0, .mDamage = 20 },
	{ .mProjectileType = ProjectileType::PROJECTILE_COBBIG, .mImageRow = 0, .mDamage = 300 },
	{ .mProjectileType = ProjectileType::PROJECTILE_BUTTER, .mImageRow = 0, .mDamage = 40 },
	{ .mProjectileType = ProjectileType::PROJECTILE_ZOMBIE_PEA, .mImageRow = 0, .mDamage = 20 }
};

Projectile::Projectile()
{
}

Projectile::~Projectile()
{
	AttachmentDie(mAttachmentID);
}

void Projectile::ProjectileInitialize(int theX, int theY, int theRenderOrder, int theRow, ProjectileType theProjectileType)
{
	int aGridX = mBoard->PixelToGridXKeepOnBoard(theX, theY);
	mCheatReversed = false;
	mDamageMult = 1;
	mLettuce = false;
	mKnockback = false;
	mShortKnockback = false;
	mCereal = 0;
	mTrident = 0;   // PvZ 1.5 (v3.23)
	mZombieSnow = 0;   // PvZ 1.5 (v3.32)
	mElectric = 0;  // PvZ 1.5 (v3.24)
	mScyllaFx = 0;  // PvZ 1.5 (v3.69)
	mPierced = 0;   // PvZ 1.5 (v3.76)
	mBee = 0;       // PvZ 1.5 (v4.36)
	mBeeBonus = 0;
	mBeeCol = -1;
	mBoom = BOOM_NONE;   // PvZ 1.5 (v4.51)
	mBoomGiant = false;
	mMortar = false;     // PvZ 1.5 (v4.56)
	mGoo = false;        // PvZ 1.5 (v5.32)
	mOrb = ORB_NONE;     // PvZ 1.5 (v5.64)
	mCobKind = COB_PLAIN;   // PvZ 1.5 (v5.83)
	mCousin = COUSIN_NONE;   // PvZ 1.5 (v5.35)
	mPoppedFrom = ZombieID::ZOMBIEID_NULL;   // PvZ 1.5 (v5.36)
	mMelonRain = 0;      // PvZ 1.5 (v5.42)
	mHighPea = false;    // PvZ 1.5 (v5.21)
	mHitsTiny = false;   // PvZ 1.5 (v5.68)
	mHeadDamage = 0;     // PvZ 1.5 (v5.25)
	mHeadType = ZombieType::ZOMBIE_NORMAL;
	mShortStar = false;  // PvZ 1.5 (v4.87)
	mShootingStar = false;
	mBowlBall = 0;       // PvZ 1.5 (v4.66)
	mBowlRow = 0.0f;
	mBowlDir = 0;
	mBowlSpeed = 0.0f;
	mBoomHits = 0;
	mBoomHome = PlantID::PLANTID_NULL;
	std::fill(std::begin(mBoomSeen), std::end(mBoomSeen), ZombieID::ZOMBIEID_NULL);
	mPierceLastID = ZombieID::ZOMBIEID_NULL;
	mImpShot = false;
	mShooterCol = -1;
	mProjectileType = theProjectileType;
	mPosX = theX;
	mStartX = theX;   // PvZ 1.5 (v4.69)
	mPosY = theY;
	mPosZ = 0.0f;
	mVelX = 0.0f;
	mVelY = 0.0f;
	mVelZ = 0.0f;
	mAccZ = 0.0f;
	mShadowY = mBoard->GridToPixelY(aGridX, theRow) + 67.0f;
	mHitTorchwoodGridX = -1;
	mMotionType = ProjectileMotion::MOTION_STRAIGHT;
	mFrame = 0;
	mNumFrames = 1;
	mRow = theRow;
	mCobTargetX = 0.0f;
	mPitShot = SandboxTiles_IsPit(mBoard, mBoard->PixelToGridX(static_cast<int>(theX) + 14, static_cast<int>(theY)), theRow);   // PvZ 1.5 (v5.05)
	if (mPitShot)
		mShadowY += SandboxTiles_PitShadowDrop(mBoard, mBoard->PixelToGridX(static_cast<int>(theX) + 14, static_cast<int>(theY)), theRow);
	mDamageRangeFlags = 0;
	mDead = false;
	mAttachmentID = AttachmentID::ATTACHMENTID_NULL;
	mCobTargetRow = 0;
	mTargetZombieID = ZombieID::ZOMBIEID_NULL;
	mOnHighGround = mBoard->mGridSquareType[aGridX][theRow] == GridSquareType::GRIDSQUARE_HIGH_GROUND;
	if (mBoard->StageHasRoof() && theX < 480)
	{
		mShadowY -= 12.0f;
	}
	mRenderOrder = theRenderOrder;
	mRotation = 0.0f;
	mRotationSpeed = 0.0f;
	mWidth = 40;
	mHeight = 40;
	mProjectileAge = 0;
	mClickBackoffCounter = 0;
	mAnimTicksPerFrame = 0;

	switch (mProjectileType)
	{
	case ProjectileType::PROJECTILE_CABBAGE:
	case ProjectileType::PROJECTILE_BUTTER:
		mRotation = -7 * PI / 25;  // DEG_TO_RAD(-50.4f);
		mRotationSpeed = RandRangeFloat(-0.08f, -0.02f);
		break;
	case ProjectileType::PROJECTILE_MELON:
	case ProjectileType::PROJECTILE_WINTERMELON:
		mRotation = -2 * PI / 5;  // DEG_TO_RAD(-72.0f);
		mRotationSpeed = RandRangeFloat(-0.08f, -0.02f);
		break;
	case ProjectileType::PROJECTILE_KERNEL:
		mRotation = 0.0f;
		mRotationSpeed = RandRangeFloat(-0.2f, -0.08f);
		break;
	case ProjectileType::PROJECTILE_SNOWPEA:
	{
		PvzpParticleSystem* aParticle = mApp->AddPvzpParticle(mPosX + 8.0f, mPosY + 13.0f, RENDER_LAYER_TOP, ParticleEffect::PARTICLE_SNOWPEA_TRAIL);
		AttachParticle(mAttachmentID, aParticle, 8.0f, 13.0f);
		break;
	}
	case ProjectileType::PROJECTILE_FIREBALL:
		PVZP_ASSERT(false);
		break;
	case ProjectileType::PROJECTILE_COBBIG:
		mWidth = IMAGE_REANIM_COBCANNON_COB->GetWidth();
		mHeight = IMAGE_REANIM_COBCANNON_COB->GetHeight();
		mRotation = PI / 2;
		break;
	case ProjectileType::PROJECTILE_PUFF:
	{
		PvzpParticleSystem* aParticle = mApp->AddPvzpParticle(mPosX + 13.0f, mPosY + 13.0f, RENDER_LAYER_TOP, ParticleEffect::PARTICLE_PUFFSHROOM_TRAIL);
		AttachParticle(mAttachmentID, aParticle, 13.0f, 13.0f);
		break;
	}
	case ProjectileType::PROJECTILE_BASKETBALL:
		mRotation = RandRangeFloat(0.0f, 2 * PI);
		mRotationSpeed = RandRangeFloat(0.05f, 0.1f);
		break;
	case ProjectileType::PROJECTILE_STAR:
		mShadowY += 15.0f;
		mRotationSpeed = RandRangeFloat(0.05f, 0.1f);
		if (Rand(2) == 0)
		{
			mRotationSpeed = -mRotationSpeed;
		}
		break;
	default:
		break;
	}

	mAnimCounter = 0;
	mX = static_cast<int>(mPosX);
	mY = static_cast<int>(mPosY);
}

Plant* Projectile::FindCollisionTargetPlant()
{
	Rect aProjectileRect = GetProjectileRect();

	for (Plant* aPlant : mBoard->mPlants)
	{
		if (aPlant->mDead)
			continue;
		if (aPlant->mRow != mRow)
			continue;

		if (mProjectileType == ProjectileType::PROJECTILE_ZOMBIE_PEA)
		{
			if ((aPlant->mSeedType == SeedType::SEED_PUFFSHROOM && !PultShroom_Lobs(aPlant)) ||   // (PvZ 1.5 v4.55: he's taller)
				aPlant->mSeedType == SeedType::SEED_SUNSHROOM ||
				aPlant->mSeedType == SeedType::SEED_POTATOMINE ||
				aPlant->mSeedType == SeedType::SEED_SPIKEWEED ||
				aPlant->mSeedType == SeedType::SEED_SPIKEROCK ||
				aPlant->mSeedType == SeedType::SEED_LILYPAD)  // zombie peas cannot hit low plants
				continue;
			if (aPlant->mSeedType == SeedType::SEED_TORCHWOOD)
				continue;   // PvZ 1.5 (v3.37): a zombie's pea goes through a Torchwood and catches fire
		}

		if (mPitShot && mMotionType != ProjectileMotion::MOTION_LOBBED && !SandboxTiles_IsPit(mBoard, aPlant->mPlantCol, aPlant->mRow))
			continue;   // PvZ 1.5 (v5.05): a zombie's shot down in a Concrete Pit

		Rect aPlantRect = aPlant->GetPlantRect();
		if (GetRectOverlap(aProjectileRect, aPlantRect) > 8)
		{
			if (mProjectileType == ProjectileType::PROJECTILE_ZOMBIE_PEA)
			{
				return mBoard->GetTopPlantAt(aPlant->mPlantCol, aPlant->mRow, PlantPriority::TOPPLANT_EATING_ORDER);
			}
			else
			{
				return mBoard->GetTopPlantAt(aPlant->mPlantCol, aPlant->mRow, PlantPriority::TOPPLANT_CATAPULT_ORDER);
			}
		}
	}

	return nullptr;
}

bool Projectile::PeaAboutToHitTorchwood()
{
	if (mMotionType != ProjectileMotion::MOTION_STRAIGHT || mBee > 0 || mHeadDamage > 0)   // PvZ 1.5 (v4.36): a bee doesn't catch fire
		return false;

	if (mProjectileType != ProjectileType::PROJECTILE_PEA && mProjectileType != ProjectileType::PROJECTILE_SNOWPEA)
		return false;

	for (Plant* aPlant : mBoard->mPlants)
	{
		if (aPlant->mDead)
			continue;
		if (aPlant->mSeedType == SeedType::SEED_TORCHWOOD && aPlant->mRow == mRow && !aPlant->NotOnGround() && mHitTorchwoodGridX != aPlant->mPlantCol && !Gods_IsWet(aPlant))   // PvZ 1.5 (v4.25): not wet
		{
			Rect aPlantAttackRect = aPlant->GetPlantAttackRect(PlantWeapon::WEAPON_PRIMARY);
			Rect aProjectileRect = GetProjectileRect();
			aProjectileRect.mX += 40;

			if (GetRectOverlap(aPlantAttackRect, aProjectileRect) > 10)
			{
				return true;
			}
		}
	}

	return false;
}

Zombie* Projectile::FindCollisionTarget()
{
	if (PeaAboutToHitTorchwood())  // a pea about to hit a torchwood skips zombie collision ("torchwood clip" trick)
		return nullptr;

	Rect aProjectileRect = GetProjectileRect();
	Zombie* aBestZombie = nullptr;
	int aMinX = 0;

	// PvZ 1.5: the Dark Dragon doesn't soak up shots meant for the zombies in this lane
	bool aZombieAhead = false;
	for (Zombie* aZombie : mBoard->mZombies)
	{
		if (!aZombie->mDead && !aZombie->mSkyDragon && aZombie->mRow == mRow && !aZombie->IsDeadOrDying() &&
			!aZombie->mMindControlled && aZombie->mX < LawnRight() && aZombie->mX + 60 >= mX &&
			aZombie->EffectedByDamage(static_cast<unsigned int>(mDamageRangeFlags)))
		{
			aZombieAhead = true;
			break;
		}
	}

	for (Zombie* aZombie : mBoard->mZombies)
	{
		if (aZombie->mDead)
			continue;
		if (aZombie->mSkyDragon && aZombieAhead)
			continue;
		if ((aZombie->CoversRow(mRow) || aZombie->mRow == mRow) && aZombie->EffectedByDamage(static_cast<unsigned int>(mDamageRangeFlags)))
		{
			if (GatlingTurret_FliesOver(this, aZombie))
				continue;   // PvZ 1.5 (v5.21)
			if (Zombotany3_FliesOver(this, aZombie))
				continue;   // PvZ 1.5 (v5.68): over a Puff-shroom Zombie's head, on to the next zombie
			if (mPoppedFrom != ZombieID::ZOMBIEID_NULL && aZombie == mBoard->ZombieTryToGet(mPoppedFrom))
				continue;   // PvZ 1.5 (v5.36): the popcorn already hit him, its kernel doesn't
			if (SandboxTiles_PitShotMisses(this, aZombie))
				continue;   // PvZ 1.5 (v5.05): he's up on the lawn, the shot is down in the pit

			if (aZombie->mZombiePhase == ZombiePhase::PHASE_SNORKEL_WALKING_IN_POOL && mPosZ <= 45.0f)
			{
				continue;
			}

			if (mProjectileType == ProjectileType::PROJECTILE_STAR && mProjectileAge < 25 && mVelX >= 0.0f && aZombie->mZombieType == ZombieType::ZOMBIE_DIGGER)
			{
				continue;
			}

			Rect aZombieRect = aZombie->GetZombieRect();
			if (GetRectOverlap(aProjectileRect, aZombieRect) >= 0)
			{
				if (aBestZombie == nullptr || aZombie->mX < aMinX)
				{
					aBestZombie = aZombie;
					aMinX = aZombie->mX;
				}
			}
		}
	}

	return aBestZombie;
}

void Projectile::CheckForCollision()
{
	if (mMotionType == ProjectileMotion::MOTION_PUFF && mProjectileAge >= 75)
	{
		Die();
		return;
	}

	if (mShortStar && mProjectileAge >= STAR_SHROOM_TICKS)
	{
		Die();   // PvZ 1.5 (v4.87): a Star-shroom's star doesn't fly far
		return;
	}

	if (mPosX > LawnRight() || mPosX + mWidth < 0.0f)
	{
		Cheats_ProjectileLeftLawn(this);   // Rebellion: shots that get through hurt the other side
		Die();
		return;
	}

	if (mMotionType == ProjectileMotion::MOTION_HOMING)
	{
		Zombie* aZombie = mBoard->ZombieTryToGet(mTargetZombieID);
		if (aZombie && aZombie->EffectedByDamage(static_cast<unsigned int>(mDamageRangeFlags)))
		{
			Rect aProjectileRect = GetProjectileRect();
			Rect aZombieRect = aZombie->GetZombieRect();
			if (GetRectOverlap(aProjectileRect, aZombieRect) >= 0 && mPosY > aZombieRect.mY&& mPosY < aZombieRect.mY + aZombieRect.mHeight)
			{
				DoImpact(aZombie);
			}
		}
		return;
	}

	bool aFliesLikeStar = mProjectileType == ProjectileType::PROJECTILE_STAR || ((mProjectileType == ProjectileType::PROJECTILE_PUFF || mProjectileType == ProjectileType::PROJECTILE_CABBAGE || mProjectileType == ProjectileType::PROJECTILE_KERNEL ||
		mProjectileType == ProjectileType::PROJECTILE_BUTTER || mHeadDamage) && mMotionType == ProjectileMotion::MOTION_STAR);   // PvZ 1.5 (v5.34): the Brood-shroom's spores; v5.40: the Angler-shroom's heads; v5.83: the Brood Cannon's cabbages; v5.97: the Brutter-shroom's corn
	if (aFliesLikeStar && (mPosY > LawnBottom() || mPosY < 40.0f))
	{
		Die();
		return;
	}

	if ((mProjectileType == ProjectileType::PROJECTILE_PEA || mProjectileType == ProjectileType::PROJECTILE_STAR) && mShadowY - mPosY > 90.0f && !mImpShot && !mHighPea && !mHeadDamage)
	{
		return;   // (PvZ 1.5: a batted-back Imp Attacker shot flies high but still hits zombies in its lane; v5.21: so does the Gatling Pea Turret's top pea)
	}

	if (mMotionType == ProjectileMotion::MOTION_FLOAT_OVER)
	{
		return;
	}

	if (mProjectileType == ProjectileType::PROJECTILE_ZOMBIE_PEA)
	{
		Plant* aPlant = FindCollisionTargetPlant();
		if (aPlant && aPlant->mSeedType == SeedType::SEED_SPINAPPLE)
		{
			// PvZ 1.5 Spinapple: bats the shot straight back where it came from, harder, into the first zombie in its lane
			mProjectileType = ProjectileType::PROJECTILE_PEA;
			mMotionType = ProjectileMotion::MOTION_STRAIGHT;
			mCheatReversed = false;
			mDamageMult = 3;
			mDamageRangeFlags = 1;   // like a Peashooter's pea: hits zombies (the imp's shot had none, so it passed through)
			mShooterCol = -1;
			mPosX = aPlant->mX + 62.0f;
			mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);
			return;
		}
		if (mImpShot && Cheats_SkyShipActive(mBoard))
		{
			// PvZ 1.5: Imp Attackers shoot at the airship. The shot flies over your plants (only a Spinapple stops it)
			// and hits the ship right where the zombies park and burn it.
			if (mPosX + 14.0f <= SKY_SHIP_HIT_X)
			{
				Cheats_SkyShotHitShip(mBoard, SKY_IMP_SHOT_SHIP_DAMAGE);
				mApp->PlayFoley(FoleyType::FOLEY_SPLAT);
				mApp->AddPvzpParticle(mPosX + 10.0f, mPosY + 17.0f, mRenderOrder + 1, ParticleEffect::PARTICLE_PEA_SPLAT);
				Die();
			}
			return;
		}
		if (aPlant)
		{
			const ProjectileDefinition& aProjectileDef = GetProjectileDef();
			aPlant->mPlantHealth -= GetDamage();
			aPlant->mEatenFlashCountdown = std::max(aPlant->mEatenFlashCountdown, 25);
			ZombotanyDeluxe_PeaHitPlant(this, aPlant);   // PvZ 1.5 (v3.32): a Snow Pea Zombie's pea slows it
			Chrono_PeaHitPlant(this, aPlant);            // PvZ 1.5 (v3.91): a Chrono Zombie's pea slows it too

			mApp->PlayFoley(FoleyType::FOLEY_SPLAT);
			mApp->AddPvzpParticle(mPosX - 3.0f, mPosY + 17.0f, mRenderOrder + 1, ParticleEffect::PARTICLE_PEA_SPLAT);
			Die();
		}
		return;
	}

	Zombie* aZombie = FindCollisionTarget();
	if (aZombie == nullptr)
	{
		Plant* aEnemyPlant = Cheats_ProjectileEnemyPlant(this);
		if (aEnemyPlant)
		{
			Cheats_HitPlant(this, aEnemyPlant);
			return;
		}
	}
	if (aZombie)
	{
		if (aZombie->mOnHighGround && CantHitHighGround())
		{
			return;
		}

		DoImpact(aZombie);
	}
}

bool Projectile::CantHitHighGround()
{
	if (mMotionType == ProjectileMotion::MOTION_BACKWARDS || mMotionType == ProjectileMotion::MOTION_HOMING)
		return false;

	return (
		mProjectileType == ProjectileType::PROJECTILE_PEA ||
		mProjectileType == ProjectileType::PROJECTILE_SNOWPEA ||
		mProjectileType == ProjectileType::PROJECTILE_STAR ||
		mProjectileType == ProjectileType::PROJECTILE_PUFF ||
		mProjectileType == ProjectileType::PROJECTILE_FIREBALL
		) && !mOnHighGround;
}

void Projectile::CheckForHighGround()
{
	if (mImpShot)
		return;   // PvZ 1.5: an Imp Attacker's shot flies low, close to its shadow. Batted back by a Spinapple it's a pea,
		          // and the "too close to the ground" check below used to pop it the moment it turned around.
	float aShadowDelta = mShadowY - mPosY;

	if (mProjectileType == ProjectileType::PROJECTILE_PEA ||
		mProjectileType == ProjectileType::PROJECTILE_SNOWPEA ||
		mProjectileType == ProjectileType::PROJECTILE_FIREBALL ||
		mProjectileType == ProjectileType::PROJECTILE_SPIKE ||
		mProjectileType == ProjectileType::PROJECTILE_COBBIG)
	{
		if (aShadowDelta < 28.0f)
		{
			DoImpact(nullptr);
			return;
		}
	}

	if (mProjectileType == ProjectileType::PROJECTILE_PUFF && aShadowDelta < 0.0f)
	{
		DoImpact(nullptr);
		return;
	}

	if (mProjectileType == ProjectileType::PROJECTILE_STAR && aShadowDelta < 23.0f)
	{
		DoImpact(nullptr);
		return;
	}

	if (CantHitHighGround())
	{
		int aGridX = mBoard->PixelToGridXKeepOnBoard(mPosX + 30, mPosY);
		if (mBoard->mGridSquareType[aGridX][mRow] == GridSquareType::GRIDSQUARE_HIGH_GROUND)
		{
			DoImpact(nullptr);
		}
	}
}

bool Projectile::IsSplashDamage(Zombie* theZombie)
{
	if (mProjectileType == ProjectileType::PROJECTILE_FIREBALL && theZombie && theZombie->IsFireResistant())
		return false;

	return
		mMortar ||   // PvZ 1.5 (v4.56)
		mProjectileType == ProjectileType::PROJECTILE_MELON ||
		mProjectileType == ProjectileType::PROJECTILE_WINTERMELON ||
		mProjectileType == ProjectileType::PROJECTILE_FIREBALL;
}

unsigned int Projectile::GetDamageFlags(Zombie* theZombie)
{
	unsigned int aDamageFlags = 0U;

	if (IsSplashDamage(theZombie))
	{
		SetBit(aDamageFlags, static_cast<int>(DamageFlags::DAMAGE_HITS_SHIELD_AND_BODY), true);
	}
	else if (mMotionType == ProjectileMotion::MOTION_LOBBED || mMotionType == ProjectileMotion::MOTION_BACKWARDS)
	{
		SetBit(aDamageFlags, static_cast<int>(DamageFlags::DAMAGE_BYPASSES_SHIELD), true);
	}
	else if (mMotionType == ProjectileMotion::MOTION_STAR && mVelX < 0.0f)
	{
		SetBit(aDamageFlags, static_cast<int>(DamageFlags::DAMAGE_BYPASSES_SHIELD), true);
	}

	if (mProjectileType == ProjectileType::PROJECTILE_SNOWPEA || mProjectileType == ProjectileType::PROJECTILE_WINTERMELON || mLettuce)
	{
		SetBit(aDamageFlags, static_cast<int>(DamageFlags::DAMAGE_FREEZE), true);
	}

	return aDamageFlags;
}

bool Projectile::IsZombieHitBySplash(Zombie* theZombie)
{
	Rect aProjectileRect = GetProjectileRect();
	if (mProjectileType == ProjectileType::PROJECTILE_FIREBALL)
	{
		aProjectileRect.mWidth = 100;
	}

	int aRowDeviation = theZombie->mRow - mRow;
	Rect aZombieRect = theZombie->GetZombieRect();
	if (theZombie->IsFireResistant() && mProjectileType == ProjectileType::PROJECTILE_FIREBALL)
	{
		return false;
	}

	if (theZombie->CoversRow(mRow))
	{
		aRowDeviation = 0;
	}
	if (mProjectileType == ProjectileType::PROJECTILE_FIREBALL)
	{
		if (aRowDeviation != 0)
		{
			return false;
		}
	}
	else if (aRowDeviation > 1 || aRowDeviation < -1)
	{
		return false;
	}

	return theZombie->EffectedByDamage(static_cast<unsigned int>(mDamageRangeFlags)) && GetRectOverlap(aProjectileRect, aZombieRect) >= 0 &&
		!Zombotany3_Immune(theZombie, this);   // PvZ 1.5 (v2.76): no splash on an Umbrella Leaf Zombie
}

void Projectile::DoSplashDamage(Zombie* theZombie)
{
	const ProjectileDefinition& aProjectileDef = GetProjectileDef();

	int aZombiesGetSplashed = 0;
	for (Zombie* aZombie : mBoard->mZombies)
	{
		if (aZombie->mDead)
			continue;
		if (aZombie != theZombie && IsZombieHitBySplash(aZombie))
		{
			aZombiesGetSplashed++;
		}
	}

	int aOriginalDamage = GetDamage();
	int aSplashDamage = aOriginalDamage / 3;
	int aMaxSplashDamageAmount = aOriginalDamage * 7;
	if (mProjectileType == ProjectileType::PROJECTILE_FIREBALL)
	{
		aMaxSplashDamageAmount = aOriginalDamage;
	}
	int aSplashDamageAmount = aSplashDamage * aZombiesGetSplashed;
	if (aSplashDamageAmount > aMaxSplashDamageAmount)
	{
		//aSplashDamage *= aMaxSplashDamageAmount / aSplashDamage;
		aSplashDamage = aOriginalDamage * aMaxSplashDamageAmount / (aSplashDamageAmount * 3);
		aSplashDamage = std::max(aSplashDamage, 1);
	}

	for (Zombie* aZombie : mBoard->mZombies)
	{
		if (aZombie->mDead)
			continue;
		if (IsZombieHitBySplash(aZombie))
		{
			unsigned int aDamageFlags = GetDamageFlags(aZombie);
			if (aZombie == theZombie)
			{
				aZombie->TakeDamage(aOriginalDamage, aDamageFlags);
			}
			else
			{
				aZombie->TakeDamage(aSplashDamage, aDamageFlags);
			}
		}
	}
}

void Projectile::UpdateLobMotion()
{
	if (mProjectileType == ProjectileType::PROJECTILE_COBBIG && mPosZ < -700.0f)
	{
		mVelZ = 8.0f;
		mRow = mCobTargetRow;
		mPosX = mCobTargetX;
		int aCobTargetCol = mBoard->PixelToGridXKeepOnBoard(mCobTargetX, 0);
		mPosY = mBoard->GridToPixelY(aCobTargetCol, mCobTargetRow);
		mShadowY = mPosY + 67.0f;
		mRotation = -PI / 2;
	}

	mVelZ += mAccZ;
	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_HIGH_GRAVITY || CustomMaps_Rule(GameMode::GAMEMODE_CHALLENGE_HIGH_GRAVITY))
	{
		mVelZ += mAccZ;
	}
	mPosX += mVelX;
	mPosY += mVelY;
	mPosZ += mVelZ;

	if (MelonCannon_ComeDown(this))
		return;   // PvZ 1.5 (v5.42): still going up
	if (CousinPults_BurstsHere(this))
	{
		DoImpact(nullptr);   // PvZ 1.5 (v5.35): a cantaloupe bursts over the zombies' heads
		return;
	}

	bool isRising = mVelZ < 0.0f;
	if (isRising && (mProjectileType == ProjectileType::PROJECTILE_BASKETBALL || mProjectileType == ProjectileType::PROJECTILE_COBBIG))
	{
		return;
	}
	if (mProjectileAge > 20)
	{
		if (isRising)
		{
			return;
		}

		float aMinCollisionZ = 0.0f;
		if (mProjectileType == ProjectileType::PROJECTILE_BUTTER)
		{
			aMinCollisionZ = -32.0f;
		}
		else if (mProjectileType == ProjectileType::PROJECTILE_BASKETBALL)
		{
			aMinCollisionZ = 60.0f;
		}
		else if (mProjectileType == ProjectileType::PROJECTILE_MELON || mProjectileType == ProjectileType::PROJECTILE_WINTERMELON)
		{
			aMinCollisionZ = -35.0f;
		}
		else if (mProjectileType == ProjectileType::PROJECTILE_CABBAGE || mProjectileType == ProjectileType::PROJECTILE_KERNEL)
		{
			aMinCollisionZ = -30.0f;
		}
		else if (mProjectileType == ProjectileType::PROJECTILE_COBBIG)
		{
			aMinCollisionZ = -60.0f;
		}
		else if (mProjectileType == ProjectileType::PROJECTILE_PUFF)
		{
			aMinCollisionZ = -40.0f;   // PvZ 1.5 (v4.55): a Pult-shroom's puff
		}
		if (mBoard->mPlantRow[mRow] == PlantRowType::PLANTROW_POOL)
		{
			aMinCollisionZ += 40.0f;
		}

		if (mPosZ <= aMinCollisionZ)
		{
			return;
		}
	}

	Plant* aPlant = nullptr;
	Zombie* aZombie = nullptr;
	if (mProjectileType == ProjectileType::PROJECTILE_BASKETBALL || mProjectileType == ProjectileType::PROJECTILE_ZOMBIE_PEA)
	{
		aPlant = FindCollisionTargetPlant();
	}
	else
	{
		aZombie = FindCollisionTarget();
		if (aZombie == nullptr)
			aPlant = Cheats_ProjectileEnemyPlant(this);  // Cheats sandbox: lobs can land on enemy plants
	}

	float aGroundZ = 80.0f;
	if (mProjectileType == ProjectileType::PROJECTILE_COBBIG)
	{
		aGroundZ = -40.0f;
	}
	bool hitGround = mPosZ > aGroundZ;
	if (aZombie == nullptr && aPlant == nullptr && !hitGround)
	{
		return;
	}

	if (aPlant)
	{
		Plant* aUmbrellaPlant = mBoard->FindUmbrellaPlant(aPlant->mPlantCol, aPlant->mRow);
		if (aUmbrellaPlant)
		{
			if (aUmbrellaPlant->mState == PlantState::STATE_UMBRELLA_REFLECTING)
			{
				mApp->PlayFoley(FoleyType::FOLEY_SPLAT);
				int aRenderPosition = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_TOP, 0, 1);
				mApp->AddPvzpParticle(mPosX + 20.0f, mPosY + 20.0f, aRenderPosition, ParticleEffect::PARTICLE_UMBRELLA_REFLECT);
				Die();
				JackBalloon_Blocked(aUmbrellaPlant);   // PvZ 1.5 (v4.30): a Jack Umbrella Leaf sends a balloon back
			}
			else if (aUmbrellaPlant->mState != PlantState::STATE_UMBRELLA_TRIGGERED)
			{
				mApp->PlayFoley(FoleyType::FOLEY_UMBRELLA);
				aUmbrellaPlant->DoSpecial();
			}
		}
		else
		{
			aPlant->mPlantHealth -= GetDamage();
			aPlant->mEatenFlashCountdown = std::max(aPlant->mEatenFlashCountdown, 25);
			mApp->PlayFoley(FoleyType::FOLEY_SPLAT);
			ZombotanyDeluxe_LobHit(this, aPlant);   // PvZ 1.5 (v3.43): splashes, butter, the cob's blast
			MelonCannon_Landed(this, aPlant);       // PvZ 1.5 (v5.63)
			Die();
		}
	}
	else if (mProjectileType == ProjectileType::PROJECTILE_COBBIG)
	{
		int aBeforeGargantuarCount = mBoard->GetLiveGargantuarCount();
		for (int i = 0; i < CobTitans_Blasts(this); i++)   // PvZ 1.5 (v5.83)
			mBoard->KillAllZombiesInRadius(mRow, mPosX + 80, mPosY + 40, 115, 1, true, mDamageRangeFlags);
		CobTitans_Butter(this);   // PvZ 1.5 (v5.84)
		int aAfterGargantuarCount = mBoard->GetLiveGargantuarCount();
		mBoard->mGargantuarsKillsByCornCob += aBeforeGargantuarCount - aAfterGargantuarCount;
		if (mBoard->mGargantuarsKillsByCornCob >= 2)
			ReportAchievement::GiveAchievement(mApp, PopcornParty, true);
		Cheats_CobLanded(this);   // PvZ 1.5 (v5.63): the other side's plants too

		DoImpact(nullptr);
	}
	else
	{
		if (mProjectileType == ProjectileType::PROJECTILE_BASKETBALL && aPlant == nullptr)
			ZombotanyDeluxe_LobHit(this, nullptr);   // PvZ 1.5 (v3.43): a cob landing on open ground still goes off
		Cheats_LobLanded(this, aZombie);
		MelonCannon_Landed(this, nullptr);   // PvZ 1.5 (v5.63)
		DoImpact(aZombie);
	}
}

void Projectile::UpdateNormalMotion()
{
	if (mMotionType == ProjectileMotion::MOTION_BACKWARDS)
	{
		mPosX -= 3.33f;
	}
	else if (mMotionType == ProjectileMotion::MOTION_HOMING)
	{
		Zombie* aZombie = mBoard->ZombieTryToGet(mTargetZombieID);
		if (aZombie && aZombie->EffectedByDamage(static_cast<unsigned int>(mDamageRangeFlags)))
		{
			Rect aZombieRect = aZombie->GetZombieRect();
			SexyVector2 aTargetCenter(aZombie->ZombieTargetLeadX(0.0f), aZombieRect.mY + aZombieRect.mHeight / 2);
			SexyVector2 aProjectileCenter(mPosX + mWidth / 2, mPosY + mHeight / 2);
			SexyVector2 aToTarget = (aTargetCenter - aProjectileCenter).Normalize();
			SexyVector2 aMotion(mVelX, mVelY);

			aMotion += aToTarget * (0.001f * mProjectileAge);
			aMotion = aMotion.Normalize();
			aMotion *= 2.0f;

			mVelX = aMotion.x;
			mVelY = aMotion.y;
			mRotation = -atan2(mVelY, mVelX);
		}

		mPosY += mVelY;
		mPosX += mVelX;
		mShadowY += mVelY;
		mRow = mBoard->PixelToGridYKeepOnBoard(mPosX, mPosY);
	}
	else if (mMotionType == ProjectileMotion::MOTION_STAR)
	{
		mPosY += mVelY;
		mPosX += mVelX;
		mShadowY += mVelY;

		if (mVelY != 0.0f)
		{
			mRow = mBoard->PixelToGridYKeepOnBoard(mPosX, mPosY);
		}
	}
	else if (mMotionType == ProjectileMotion::MOTION_BEE)
	{
		if (mProjectileAge < 60)
		{
			mPosY -= 0.5f;
		}
		mPosX += 3.33f;
	}
	else if (mMotionType == ProjectileMotion::MOTION_FLOAT_OVER)
	{
		if (mVelZ < 0.0f)
		{
			mVelZ += 0.002f;
			mVelZ = std::min(mVelZ, 0.0f);
			mPosY += mVelZ;
			mRotation = 0.3f - 0.7f * mVelZ * PI * 0.25f;
		}
		mPosX += 0.4f;
	}
	else if (mMotionType == ProjectileMotion::MOTION_BEE_BACKWARDS)
	{
		if (mProjectileAge < 60)
		{
			mPosY -= 0.5f;
		}
		mPosX -= 3.33f;
	}
	else if (mMotionType == ProjectileMotion::MOTION_THREEPEATER)
	{
		mPosX += 3.33f;
		mPosY += mVelY;
		mVelY *= 0.97f;
		mShadowY += mVelY;
	}
	else
	{
		mPosX += 3.33f;
	}

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_HIGH_GRAVITY || CustomMaps_Rule(GameMode::GAMEMODE_CHALLENGE_HIGH_GRAVITY))
	{
		if (mMotionType == ProjectileMotion::MOTION_FLOAT_OVER)
		{
			mVelZ += 0.004f;
		}
		else
		{
			mVelZ += 0.2f;
		}

		mPosY += mVelZ;
	}

	CheckForCollision();
	CheckForHighGround();
}

void Projectile::UpdateMotion()
{
	if (mAnimTicksPerFrame > 0)
	{
		mAnimCounter = (mAnimCounter + 1) % (mNumFrames * mAnimTicksPerFrame);
		mFrame = mAnimCounter / mAnimTicksPerFrame;
	}

	int aOldRow = mRow;
	float aOldY = mBoard->GetPosYBasedOnRow(mPosX, mRow);
	if (mMotionType == ProjectileMotion::MOTION_LOBBED)
	{
		UpdateLobMotion();
	}
	else
	{
		float aCheatStartX = mPosX;
		UpdateNormalMotion();
		if (mCheatReversed && !mDead)
			mPosX = 2.0f * aCheatStartX - mPosX;  // Cheats sandbox: mirror the horizontal motion
	}

	float aSlopeHeightChange = mBoard->GetPosYBasedOnRow(mPosX, aOldRow) - aOldY;
	if (mProjectileType == ProjectileType::PROJECTILE_COBBIG)
	{
		aSlopeHeightChange = 0.0f;  // Fix The Roof Offset Bug of Corn Cob
	}
	if (mMotionType == ProjectileMotion::MOTION_FLOAT_OVER)
	{
		mPosY += aSlopeHeightChange;
	}
	if (mMotionType == ProjectileMotion::MOTION_LOBBED)
	{
		mPosY += aSlopeHeightChange;
		mPosZ -= aSlopeHeightChange;
	}
	mShadowY += aSlopeHeightChange;
	mX = static_cast<int>(mPosX);
	mY = static_cast<int>(mPosY + mPosZ);
}

void Projectile::PlayImpactSound(Zombie* theZombie)
{
	bool aPlayHelmSound = true;
	bool aPlaySplatSound = true;
	if (mProjectileType == ProjectileType::PROJECTILE_KERNEL)
	{
		mApp->PlayFoley(FoleyType::FOLEY_KERNEL_SPLAT);
		aPlayHelmSound = false;
		aPlaySplatSound = false;
	}
	else if (mProjectileType == ProjectileType::PROJECTILE_BUTTER)
	{
		mApp->PlayFoley(FoleyType::FOLEY_BUTTER);
		aPlaySplatSound = false;
	}
	else if (mProjectileType == ProjectileType::PROJECTILE_FIREBALL && IsSplashDamage(theZombie))
	{
		mApp->PlayFoley(FoleyType::FOLEY_IGNITE);
		aPlayHelmSound = false;
		aPlaySplatSound = false;
	}
	else if (mProjectileType == ProjectileType::PROJECTILE_MELON || mProjectileType == ProjectileType::PROJECTILE_WINTERMELON)
	{
		mApp->PlayFoley(FoleyType::FOLEY_MELONIMPACT);
		aPlaySplatSound = false;
	}

	if (aPlayHelmSound && theZombie)
	{
		if (OddHats_IsMetalCone(theZombie) || (theZombie->mHelmType == HELMTYPE_PAIL && !OddHats_IsRubberBucket(theZombie)))   // PvZ 1.5 (v5.06): metal clangs, rubber doesn't
		{
			mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);
			aPlaySplatSound = false;
		}
		else if (OddHats_IsRubberBucket(theZombie) || theZombie->mHelmType == HELMTYPE_TRAFFIC_CONE || theZombie->mHelmType == HELMTYPE_DIGGER || theZombie->mHelmType == HELMTYPE_FOOTBALL)
		{
			mApp->PlayFoley(FoleyType::FOLEY_PLASTIC_HIT);
		}
	}

	if (aPlaySplatSound)
	{
		mApp->PlayFoley(FoleyType::FOLEY_SPLAT);
	}
}

void Projectile::DoImpact(Zombie* theZombie)
{
	if (!mShootingStar && Zombotany3_Immune(theZombie, this))   // (v4.87: nobody shrugs off a shooting star)
	{
		Zombotany3_Bounce(this, theZombie);   // PvZ 1.5 (v2.76): an Umbrella Leaf / Puff-shroom Zombie shrugs it off
		return;
	}
	PlayImpactSound(theZombie);

	if (mCousin == COUSIN_CANTALOUPE)
	{
		CousinPults_Burst(this);   // PvZ 1.5 (v5.35)
		Die();
		return;
	}
	if (IsSplashDamage(theZombie))
	{
		if (mProjectileType == ProjectileType::PROJECTILE_FIREBALL && theZombie)
		{
			theZombie->RemoveColdEffects();
		}

		DoSplashDamage(theZombie);
		if (mMortar && mProjectileType == ProjectileType::PROJECTILE_MELON)
			MortarZapper_MelonHit(this, theZombie);   // PvZ 1.5 (v4.93)
	}
	else if (theZombie)
	{
		unsigned int aDamageFlags = GetDamageFlags(theZombie);
		bool aWasAlive = !theZombie->IsDeadOrDying();
		theZombie->TakeDamage(GetDamage(), aDamageFlags);
		if (aWasAlive && theZombie->IsDeadOrDying() && mProjectileType == ProjectileType::PROJECTILE_SPIKE && mMotionType == ProjectileMotion::MOTION_HOMING)
			DeepSea_CattailKill(mBoard, theZombie);   // PvZ 1.5 (v3.09): a Cattail's kill (its spikes home in)
		if (mElectric)
			DeepSea_Shock(theZombie, mElectric == 2 ? 300 : 200);   // PvZ 1.5 (v3.24): the Electric Cattail paralyzes
		if (mGoo)
			GooShroom_Hit(theZombie);   // PvZ 1.5 (v5.32)
		if (mScyllaFx)
			Primal_ScyllaHit(this, theZombie);   // PvZ 1.5 (v3.69): Scylla Leviathan's fused spores
		if (mScyllaFx && Primal_ScyllaPierce(this, theZombie))
		{
			mApp->AddPvzpParticle(mPosX + 12.0f, mPosY + 12.0f, mRenderOrder + 1, ParticleEffect::PARTICLE_PUFF_SPLAT);
			return;   // PvZ 1.5 (v3.76): a Cattail-fused spore goes on through
		}
		if (mKnockback && !theZombie->IsDeadOrDying() && theZombie->mZombieType != ZombieType::ZOMBIE_BOSS && !theZombie->mSkyDragon && !theZombie->mJurassicBully && !theZombie->mGladiantuar &&
			theZombie->mZombieType != ZombieType::ZOMBIE_GARGANTUAR && theZombie->mZombieType != ZombieType::ZOMBIE_REDEYE_GARGANTUAR &&
			theZombie->mZombieHeight == ZombieHeight::HEIGHT_ZOMBIE_NORMAL)
		{
			// PvZ 1.5 Skyshooter: a lucky pea knocks the zombie back
			bool aBackward = mMotionType == ProjectileMotion::MOTION_BACKWARDS || mCheatReversed;
			float aPush = mShortKnockback ? 10.0f : 30.0f;
			theZombie->mPosX += aBackward ? -aPush : aPush;
		}
	}

	if (mCousin == COUSIN_POPCORN)
		CousinPults_PopKernel(this, theZombie);   // PvZ 1.5 (v5.35)

	float aLastPosX = mPosX - mVelX;
	float aLastPosY = mPosY + mPosZ - mVelY - mVelZ;
	ParticleEffect aEffect = ParticleEffect::PARTICLE_NONE;
	float aSplatPosX = mPosX + 12.0f;
	float aSplatPosY = mPosY + 12.0f;
	switch (mProjectileType)
	{
	case ProjectileType::PROJECTILE_MELON:
		mApp->AddPvzpParticle(aLastPosX + 30.0f, aLastPosY + 30.0f, mRenderOrder + 1, ParticleEffect::PARTICLE_MELONSPLASH);
		break;
	case ProjectileType::PROJECTILE_WINTERMELON:
		mApp->AddPvzpParticle(aLastPosX + 30.0f, aLastPosY + 30.0f, mRenderOrder + 1, ParticleEffect::PARTICLE_WINTERMELON);
		break;
	case ProjectileType::PROJECTILE_COBBIG:
	{
		int aRenderOrder = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_GROUND, mCobTargetRow, 2);
		mApp->AddPvzpParticle(mPosX + 80.0f, mPosY + 40.0f, aRenderOrder, ParticleEffect::PARTICLE_BLASTMARK);
		mApp->AddPvzpParticle(mPosX + 80.0f, mPosY + 40.0f, mRenderOrder + 1, ParticleEffect::PARTICLE_POPCORNSPLASH);
		mApp->PlaySample(SOUND_DOOMSHROOM);
		mBoard->ShakeBoard(3, -4);
		break;
	}
	case ProjectileType::PROJECTILE_PEA:
		aSplatPosX -= 15.0f;
		aEffect = mBee > 0 ? ParticleEffect::PARTICLE_STAR_SPLAT : ParticleEffect::PARTICLE_PEA_SPLAT;   // PvZ 1.5 (v4.36): a yellow puff for a bee
		break;
	case ProjectileType::PROJECTILE_SNOWPEA:
		aSplatPosX -= 15.0f;
		aEffect = ParticleEffect::PARTICLE_SNOWPEA_SPLAT;
		break;
	case ProjectileType::PROJECTILE_FIREBALL:
	{
		if (IsSplashDamage(theZombie))
		{
			Reanimation* aFireReanim = mApp->AddReanimation(mPosX + 38.0f, mPosY - 20.0f, mRenderOrder + 1, ReanimationType::REANIM_JALAPENO_FIRE);
			aFireReanim->mAnimTime = 0.25f;
			aFireReanim->mAnimRate = 24.0f;
			aFireReanim->OverrideScale(0.7f, 0.4f);
		}
		break;
	}
	case ProjectileType::PROJECTILE_STAR:
		aEffect = ParticleEffect::PARTICLE_STAR_SPLAT;
		break;
	case ProjectileType::PROJECTILE_PUFF:
		if (mMortar)
			MortarShroom_Splash(this);   // PvZ 1.5 (v4.56)
		aSplatPosX -= 20.0f;
		aEffect = ParticleEffect::PARTICLE_PUFF_SPLAT;
		break;
	case ProjectileType::PROJECTILE_CABBAGE:
		aSplatPosX = aLastPosX - 38.0f;
		aSplatPosY = aLastPosY + 23.0f;
		aEffect = ParticleEffect::PARTICLE_CABBAGE_SPLAT;
		break;
	case ProjectileType::PROJECTILE_BUTTER:
		aSplatPosX = aLastPosX - 20.0f;
		aSplatPosY = aLastPosY + 63.0f;
		aEffect = ParticleEffect::PARTICLE_BUTTER_SPLAT;

		if (theZombie)
		{
			theZombie->ApplyButter();
		}
		break;
	default:
		break;
	}

	if (aEffect != ParticleEffect::PARTICLE_NONE)
	{
		if (theZombie)
		{
			float aPosX = aSplatPosX + 52.0f - theZombie->mX;
			float aPosY = aSplatPosY - theZombie->mY;
			if (theZombie->mZombiePhase == ZombiePhase::PHASE_SNORKEL_WALKING_IN_POOL || theZombie->mZombiePhase == ZombiePhase::PHASE_DOLPHIN_WALKING_IN_POOL)
			{
				aPosY += 60.0f;
			}
			if (mMotionType == ProjectileMotion::MOTION_BACKWARDS)
			{
				aPosX -= 80.0f;
			}
			else if (mPosX > theZombie->mX + 40 && mMotionType != ProjectileMotion::MOTION_LOBBED)
			{
				aPosX -= 60.0f;
			}

			aPosY = std::clamp(aPosY, 20.0f, 100.0f);
			theZombie->AddAttachedParticle(aPosX, aPosY, aEffect);
		}
		else
		{
			mApp->AddPvzpParticle(aSplatPosX, aSplatPosY, mRenderOrder + 1, aEffect);
		}
	}

	Die();
}

void Projectile::Update()
{
	mProjectileAge++;
	if (mApp->mGameScene != GameScenes::SCENE_PLAYING && !mBoard->mCutScene->ShouldRunUpsellBoard())
		return;

	int aTime = 20;
	if (mProjectileType == ProjectileType::PROJECTILE_PEA ||
		mProjectileType == ProjectileType::PROJECTILE_SNOWPEA ||
		mProjectileType == ProjectileType::PROJECTILE_CABBAGE ||
		mProjectileType == ProjectileType::PROJECTILE_MELON ||
		mProjectileType == ProjectileType::PROJECTILE_WINTERMELON ||
		mProjectileType == ProjectileType::PROJECTILE_KERNEL ||
		mProjectileType == ProjectileType::PROJECTILE_BUTTER ||
		mProjectileType == ProjectileType::PROJECTILE_COBBIG ||
		mProjectileType == ProjectileType::PROJECTILE_ZOMBIE_PEA ||
		mProjectileType == ProjectileType::PROJECTILE_SPIKE)
	{
		aTime = 0;
	}
	if (mProjectileAge > aTime)
	{
		mRenderOrder = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PROJECTILE, mRow, 0);
	}

	if (mClickBackoffCounter > 0)
	{
		mClickBackoffCounter--;
	}
	mRotation += mRotationSpeed;

	ZombotanyDeluxe_ProjectileUpdate(this);   // PvZ 1.5 (v3.37): Torchwoods and Torchwood Zombies light peas
	if (mBoom)
		BloomORang_UpdateShot(this);   // PvZ 1.5 (v4.51): a boomerang flies its own way
	else if (mShootingStar)
		StarShroom_UpdateShootingStar(this);   // PvZ 1.5 (v4.87): a Star-shroom's Plant Food
	else if (mOrb)
		ElectricPea_UpdateOrb(this);   // PvZ 1.5 (v5.64): along the roof, not into it
	else if (mBowlBall)
		BowlingBulb_UpdateBall(this);   // PvZ 1.5 (v4.66): so does a bowling ball
	else
		UpdateMotion();
	if (JackBalloon_BlockShot(this))
		return;   // PvZ 1.5 (v4.30): a Jack Umbrella Leaf stopped this zombie shot
	if (Lumberjack_StopShot(this))
		return;   // PvZ 1.5 (v4.42): it hit a Lumberjack Zombie's log
	if (Forest_StopShot(this))
		return;   // PvZ 1.5 (v4.36): it hit a Forest bush
	if (SandboxTiles_PitStopShot(this))
		return;   // PvZ 1.5 (v5.05): it hit the wall of the Concrete Pit it was fired in
	Forest_UpdateBee(this);   // PvZ 1.5 (v4.36): flower plants make a Beeshooter's bee stronger

	// PvZ 1.5: a Puff-shroom spore flying over a Mega Doom-shroom's lava catches fire
	// (v2.33: a pea or spore over a Sandbox lava tile too)
	if (!mDead && (mProjectileType == ProjectileType::PROJECTILE_PUFF || mProjectileType == ProjectileType::PROJECTILE_PEA) && !mImpShot && mBee == 0 && mHeadDamage == 0 &&
		(mMotionType == ProjectileMotion::MOTION_STRAIGHT || mMotionType == ProjectileMotion::MOTION_BACKWARDS))
	{
		int aGridX = mBoard->PixelToGridX(mX + 20, mY);
		if (aGridX >= 0 && ((mProjectileType == ProjectileType::PROJECTILE_PUFF && MegaDoom_IsLavaAt(mBoard, aGridX, mRow)) || SandboxTiles_IsLava(mBoard, aGridX, mRow)))
		{
			AttachmentCrossFade(mAttachmentID, "FadeOut");   // the spore's puff trail fades out...
			AttachmentDetach(mAttachmentID);
			ConvertToFireball(aGridX);                       // ...and it flies on as a fireball
		}
	}

	AttachmentUpdateAndMove(mAttachmentID, mPosX, mPosY + mPosZ);
}

void Projectile::Draw(Graphics* g)
{
	const ProjectileDefinition& aProjectileDef = GetProjectileDef();

	if (mImpShot)
	{
		// PvZ 1.5: Bubba's blaster shot. It points left; once a Spinapple bats it back, it points right.
		Image* aShot = ModArt_Get("imp_shot");
		if (aShot)
		{
			bool aColorize = g->GetColorizeImages();
			g->SetColorizeImages(false);
			g->DrawImageMirror(aShot, 14 - aShot->GetWidth() / 2, 14 - aShot->GetHeight() / 2, mMotionType == ProjectileMotion::MOTION_STRAIGHT);
			g->SetColorizeImages(aColorize);
			return;
		}
	}

	if (mTrident)
	{
		DeepSea_DrawProjectileTrident(g);   // PvZ 1.5 (v3.23): drawn shapes
		return;
	}
	if (mHeadDamage)
	{
		TankMaw_DrawHead(this, g);   // PvZ 1.5 (v5.25)
		return;
	}
	if (mOrb)
	{
		ElectricPea_DrawOrb(this, g);   // PvZ 1.5 (v5.64)
		return;
	}
	if (mBowlBall)
	{
		BowlingBulb_DrawBall(this, g);   // PvZ 1.5 (v4.66)
		return;
	}
	if (mBoom)
	{
		BloomORang_DrawShot(this, g);   // PvZ 1.5 (v4.51)
		return;
	}
	if (mBee > 0)
	{
		Forest_DrawBee(this, g);   // PvZ 1.5 (v4.36): a Beeshooter's bee
		return;
	}
	if (mCousin && CousinPults_DrawShot(this, g))
		return;   // PvZ 1.5 (v5.35)
	if (mGoo && mProjectileType == ProjectileType::PROJECTILE_PUFF && GooShroom_DrawGoo(g))
		return;   // PvZ 1.5 (v5.32)
	if (mLunar > 0 && Gods_DrawLunarSpore(this, g))
		return;   // PvZ 1.5 (v4.06)
	if (mCereal > 0)
	{
		// PvZ 1.5 (v2.64): a cereal ring cut from Danny's photo, spinning a little
		if (Image* aRing = ModArt_Get(mCereal == 1 ? "applejack_orange" : "applejack_green"))
		{
			bool aColorize = g->GetColorizeImages();
			g->SetColorizeImages(false);
			g->DrawImageRotated(aRing, 14 - aRing->GetWidth() / 2, 14 - aRing->GetHeight() / 2, mPosX * 0.05f);   // turns as it flies
			g->SetColorizeImages(aColorize);
			return;
		}
	}

	Image* aImage = nullptr;
	float aScale = 1.0f;
	switch (mProjectileType)
	{
	case ProjectileType::PROJECTILE_COBBIG:
		aImage = IMAGE_REANIM_COBCANNON_COB;
		aScale = 0.9f;
		break;
	case ProjectileType::PROJECTILE_PEA:
	case ProjectileType::PROJECTILE_ZOMBIE_PEA:
		if (mZombieSnow == CHRONO_PEA)
			aScale = 1.15f;   // PvZ 1.5 (v3.91): a chrono pea, a bigger glowing snow pea (tinted below)
		aImage = mZombieSnow == 2 ? nullptr : mZombieSnow == 3 ? IMAGE_PROJECTILECACTUS : mZombieSnow == 4 ? IMAGE_PROJECTILE_STAR :
			mZombieSnow ? IMAGE_PROJECTILESNOWPEA : IMAGE_PROJECTILEPEA;   // (PvZ 1.5 v3.42: 3 = a Cactus Zombie's spike, 4 = a Starfruit Zombie's star)   // PvZ 1.5 (v3.32): a Snow Pea Zombie's pea (v3.37: 2 = a fire pea, drawn by its fire)
		break;
	case ProjectileType::PROJECTILE_SNOWPEA:
		aImage = IMAGE_PROJECTILESNOWPEA;
		break;
	case ProjectileType::PROJECTILE_FIREBALL:
		aImage = nullptr;
		break;
	case ProjectileType::PROJECTILE_SPIKE:
		aImage = IMAGE_PROJECTILECACTUS;
		break;
	case ProjectileType::PROJECTILE_STAR:
		aImage = IMAGE_PROJECTILE_STAR;
		if (mShootingStar)
			aScale = 2.2f;   // PvZ 1.5 (v4.87)
		break;
	case ProjectileType::PROJECTILE_PUFF:
		aImage = IMAGE_PUFFSHROOM_PUFF1;
		aScale = PvzpAnimateCurveFloat(0, 30, mProjectileAge, 0.3f, 1.0f, PvzpCurves::CURVE_LINEAR);
		if (mMortar)
			aScale = MORTAR_SPORE_SCALE;   // PvZ 1.5 (v4.56): big from the start
		break;
	case ProjectileType::PROJECTILE_BASKETBALL:
		aImage = IMAGE_REANIM_ZOMBIE_CATAPULT_BASKETBALL;
		aScale = 1.1f;
		// PvZ 1.5 (v3.43): the pult zombies' lobs and the Cob Cannon Zombie's cob
		switch (mZombieSnow)
		{
		case 5:  aImage = IMAGE_REANIM_CABBAGEPULT_CABBAGE;       aScale = 1.0f;  break;
		case 6:  aImage = IMAGE_REANIM_CORNPULT_KERNAL;           aScale = 0.95f; break;
		case 7:  aImage = IMAGE_REANIM_CORNPULT_BUTTER;           aScale = 0.8f;  break;
		case 8:  aImage = IMAGE_REANIM_MELONPULT_MELON;           aScale = 1.0f;  break;
		case 9:  aImage = IMAGE_REANIM_WINTERMELON_PROJECTILE;    aScale = 1.0f;  break;
		case 10: aImage = IMAGE_REANIM_COBCANNON_COB;             aScale = 0.9f;  break;
		default: break;
		}
		break;
	case ProjectileType::PROJECTILE_CABBAGE:
		aImage = IMAGE_REANIM_CABBAGEPULT_CABBAGE;
		aScale = 1.0f;
		break;
	case ProjectileType::PROJECTILE_KERNEL:
		aImage = IMAGE_REANIM_CORNPULT_KERNAL;
		aScale = 0.95f;
		break;
	case ProjectileType::PROJECTILE_BUTTER:
		aImage = IMAGE_REANIM_CORNPULT_BUTTER;
		aScale = 0.8f;
		break;
	case ProjectileType::PROJECTILE_MELON:
		aImage = IMAGE_REANIM_MELONPULT_MELON;
		aScale = 1.0f;
		break;
	case ProjectileType::PROJECTILE_WINTERMELON:
		aImage = IMAGE_REANIM_WINTERMELON_PROJECTILE;
		aScale = 1.0f;
		break;
	default:
		PVZP_ASSERT(false);
		break;
	}

	if ((mMelonRain || mProjectileType == ProjectileType::PROJECTILE_MELON || mProjectileType == ProjectileType::PROJECTILE_COBBIG) &&
		TestBit(mDamageRangeFlags, static_cast<int>(DamageRangeFlags::DAMAGES_ONLY_MINDCONTROLLED)))
		aImage = MelonCannon_Recolored(aImage, SHOT_HYPNO);   // PvZ 1.5 (v5.63, Bubba: "hypno melons")
	else
		aImage = CobTitans_Cob(this, aImage);   // PvZ 1.5 (v5.83)

	bool aMirror = false;
	if (mMotionType == ProjectileMotion::MOTION_BEE_BACKWARDS)
	{
		aMirror = true;
	}

	if (aImage)
	{
		PVZP_ASSERT(aProjectileDef.mImageRow < aImage->mNumRows);
		PVZP_ASSERT(mFrame < aImage->mNumCols);

		int aCelWidth = aImage->GetCelWidth();
		int aCelHeight = aImage->GetCelHeight();
		Rect aSrcRect(aCelWidth * mFrame, aCelHeight * aProjectileDef.mImageRow, aCelWidth, aCelHeight);
		if (mElectric == 2)
			aScale *= 1.8f;   // PvZ 1.5 (v3.24): a spike missile
		Color aTintColor = mLettuce ? Color(70, 150, 255) : mElectric ? Color(255, 240, 90) : Color::White;   // PvZ 1.5 (v3.24): electric yellow
		if (mZombieSnow == CHRONO_PEA && (mProjectileType == ProjectileType::PROJECTILE_ZOMBIE_PEA))
			aTintColor = Color(200, 240, 255);   // PvZ 1.5 (v3.91): chrono pea, pale white-blue
		if (mScyllaFx)
		{
			// PvZ 1.5 (v3.69): Scylla's fused spores: icy blue, fiery orange, or a big dark Doom spore
			aTintColor = mScyllaFx == 1 ? Color(110, 200, 255) : mScyllaFx == 2 ? Color(255, 120, 30) : mScyllaFx == 3 ? Color(120, 40, 160) :
				mScyllaFx == 4 ? Color(60, 170, 70) : Color(240, 220, 120);   // v3.76: kelp green, cattail yellow
			if (mScyllaFx == 3)
				aScale *= 1.7f;
		}
		if (FloatApproxEqual(mRotation, 0.0f) && FloatApproxEqual(aScale, 1.0f))
		{
			Rect aDestRect(0, 0, aCelWidth, aCelHeight);
			if (mElectric || mScyllaFx)
			{
				Graphics aZapG(*g);
				aZapG.SetColorizeImages(true);
				aZapG.SetColor(aTintColor);
				aZapG.DrawImageMirror(aImage, aDestRect, aSrcRect, aMirror);
			}
			else if (mLettuce)
			{
				Graphics aIceG(*g);
				aIceG.SetColorizeImages(true);
				aIceG.SetColor(Color(70, 150, 255));
				aIceG.DrawImageMirror(aImage, aDestRect, aSrcRect, aMirror);
				aIceG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
				aIceG.SetColor(Color(20, 80, 200));
				aIceG.DrawImageMirror(aImage, aDestRect, aSrcRect, aMirror);
			}
			else
				g->DrawImageMirror(aImage, aDestRect, aSrcRect, aMirror);
		}
		else
		{
			float aOffsetX = mPosX + aCelWidth * 0.5f;
			float aOffsetY = mPosZ + mPosY + aCelHeight * 0.5f;
			SexyTransform2D aTransform;
			for (int i = mShootingStar ? 8 : 0; i > 0; i--)   // PvZ 1.5 (v4.87): the shooting star's tail
			{
				float aTailScale = aScale * (1.0f - i * 0.09f);
				PvzpScaleRotateTransformMatrix(aTransform, aOffsetX - mVelX * i * 1.3f + mBoard->mX - LawnCam(), aOffsetY - mVelY * i * 1.3f + mBoard->mY - LawnCamY(), mRotation - i * mRotationSpeed, aTailScale, aTailScale);
				PvzpBltMatrix(g, aImage, aTransform, g->mClipRect, Color(255, 230, 120, 150 - i * 16), Graphics::DRAWMODE_ADDITIVE, aSrcRect);
			}
			PvzpScaleRotateTransformMatrix(aTransform, aOffsetX + mBoard->mX - LawnCam(), aOffsetY + mBoard->mY - LawnCamY(), mRotation, aScale, aScale);   // PvZ 1.5 (v4.70): LawnCam, 19 Columns' scrolling
			PvzpBltMatrix(g, aImage, aTransform, g->mClipRect, aTintColor, g->mDrawMode, aSrcRect);
			if (mLettuce)   // icy blue glow on top
				PvzpBltMatrix(g, aImage, aTransform, g->mClipRect, Color(20, 80, 200), Graphics::DRAWMODE_ADDITIVE, aSrcRect);
		}
	}

	if (mAttachmentID != AttachmentID::ATTACHMENTID_NULL)
	{
		Graphics theParticleGraphics(*g);
		MakeParentGraphicsFrame(&theParticleGraphics);
		AttachmentDraw(mAttachmentID, &theParticleGraphics, false);
	}
}

void Projectile::DrawShadow(Graphics* g)
{
	if (mOrb == ORB_BIG || mOrb == ORB_SMALL)
		return;   // PvZ 1.5 (v5.64): these fly over the lanes
	int aCelCol = 0;
	float aScale = 1.0f;
	float aStretch = 1.0f;
	float aOffsetX = mPosX - mX;
	float aOffsetY = mPosY - mY;

	int aGridX = mBoard->PixelToGridXKeepOnBoard(mX, mY);
	bool isHighGround = false;
	if (mBoard->mGridSquareType[aGridX][mRow] == GridSquareType::GRIDSQUARE_HIGH_GROUND)
	{
		isHighGround = true;
	}
	if (mOnHighGround && !isHighGround)
	{
		aOffsetY += HIGH_GROUND_HEIGHT;
	}
	else if (!mOnHighGround && isHighGround)
	{
		aOffsetY -= HIGH_GROUND_HEIGHT;
	}

	if (mBoard->StageIsNight())
	{
		aCelCol = 1;
	}

	switch (mProjectileType)
	{
	case ProjectileType::PROJECTILE_PEA:
	case ProjectileType::PROJECTILE_ZOMBIE_PEA:
		aOffsetX += 3.0f;
		break;

	case ProjectileType::PROJECTILE_SNOWPEA:
		aOffsetX += -1.0f;
		aScale = 1.3f;
		break;

	case ProjectileType::PROJECTILE_STAR:
		aOffsetX += 7.0f;
		break;

	case ProjectileType::PROJECTILE_CABBAGE:
	case ProjectileType::PROJECTILE_KERNEL:
	case ProjectileType::PROJECTILE_BUTTER:
	case ProjectileType::PROJECTILE_MELON:
	case ProjectileType::PROJECTILE_WINTERMELON:
		aOffsetX += 3.0f;
		aOffsetY += 10.0f;
		aScale = 1.6f;
		break;

	case ProjectileType::PROJECTILE_PUFF:
		return;

	case ProjectileType::PROJECTILE_COBBIG:
		aScale = 1.0f;
		aStretch = 3.0f;
		aOffsetX += 57.0f;
		break;

	case ProjectileType::PROJECTILE_FIREBALL:
		aScale = 1.4f;
		break;
	default:
		break;
	}

	if (mMotionType == ProjectileMotion::MOTION_LOBBED)
	{
		float aHeight = std::clamp(-mPosZ, 0.0f, 200.0f);
		aScale *= 200.0f / (aHeight + 200.0f);
	}

	if (!mPitShot && mX >= 0)   // PvZ 1.5 (v5.05): over a Concrete Pit the shadow is on its floor
		aOffsetY += SandboxTiles_PitShadowDrop(mBoard, mBoard->PixelToGridX(mX + 14, mY), mRow);
	PvzpDrawImageCelScaledF(g, IMAGE_PEA_SHADOWS, aOffsetX, (mShadowY - mPosY + aOffsetY), aCelCol, 0, aScale * aStretch, aScale);
}

void Projectile::Die()
{
	mDead = true;

	if (mProjectileType == ProjectileType::PROJECTILE_PUFF || mProjectileType == ProjectileType::PROJECTILE_SNOWPEA)
	{
		AttachmentCrossFade(mAttachmentID, "FadeOut");
		AttachmentDetach(mAttachmentID);
	}
	else
	{
		AttachmentDie(mAttachmentID);
	}
}

Rect Projectile::GetProjectileRect()
{
	if (mProjectileType == ProjectileType::PROJECTILE_PEA ||
		mProjectileType == ProjectileType::PROJECTILE_SNOWPEA ||
		mProjectileType == ProjectileType::PROJECTILE_ZOMBIE_PEA)
	{
		return Rect(mX - 15, mY, mWidth + 15, mHeight);
	}
	else if (mProjectileType == ProjectileType::PROJECTILE_COBBIG)
	{
		return Rect(mX + mWidth / 2 - 115, mY + mHeight / 2 - 115, 230, 230);
	}
	else if (mMortar && mProjectileType == ProjectileType::PROJECTILE_PUFF)   // (v4.93: a Mortar Zapper-pult's is a real melon)
	{
		return Rect(mX - 17, mY, 60, mHeight);   // PvZ 1.5 (v4.56): as wide as a melon
	}
	else if (mProjectileType == ProjectileType::PROJECTILE_MELON || mProjectileType == ProjectileType::PROJECTILE_WINTERMELON)
	{
		return Rect(mX + 20, mY, 60, mHeight);
	}
	else if (mProjectileType == ProjectileType::PROJECTILE_FIREBALL)
	{
		return Rect(mX, mY, mWidth - 10, mHeight);
	}
	else if (mProjectileType == ProjectileType::PROJECTILE_SPIKE)
	{
		return Rect(mX - 25, mY, mWidth + 25, mHeight);
	}
	else
	{
		return Rect(mX, mY, mWidth, mHeight);
	}
}

void Projectile::ConvertToFireball(int theGridX)
{
	if (mHitTorchwoodGridX == theGridX)
		return;

	mProjectileType = ProjectileType::PROJECTILE_FIREBALL;
	mHitTorchwoodGridX = theGridX;
	mApp->PlayFoley(FoleyType::FOLEY_FIREPEA);

	float aOffsetX = -25.0f;
	float aOffsetY = -25.0f;
	Reanimation* aFirePeaReanim = mApp->AddReanimation(0.0f, 0.0f, 0, ReanimationType::REANIM_FIRE_PEA);
	if (mMotionType == ProjectileMotion::MOTION_BACKWARDS)
	{
		aFirePeaReanim->OverrideScale(-1.0f, 1.0f);
		aOffsetX += 80.0f;
	}

	if (mDamageMult >= 3)
	{
		aFirePeaReanim->mColorOverride = Color(90, 170, 255);  // Plant Food Torchwood: blue fire
	}
	aFirePeaReanim->SetPosition(mPosX + aOffsetX, mPosY + aOffsetY);
	aFirePeaReanim->mLoopType = ReanimLoopType::REANIM_LOOP;
	aFirePeaReanim->mAnimRate = RandRangeFloat(50.0f, 80.0f);
	AttachReanim(mAttachmentID, aFirePeaReanim, aOffsetX, aOffsetY);
}

int Projectile::GetDamage()
{
	// Plant Food / Power Mint multiplier, plus the Coldslaw-pult's extra bite (40 -> 60 for a cabbage)
	if (mTrident)
		return DeepSea_TridentDamage();   // PvZ 1.5 (v3.23): Bubba's big trident damage
	if (mShootingStar)
		return SHOOTING_STAR_DAMAGE;   // PvZ 1.5 (v4.87, Bubba)
	if (mHeadDamage)
		return mHeadDamage * std::max(mDamageMult, 1);   // PvZ 1.5 (v5.25)
	if (mOrb)
		return LongLawn_ShotPercent(this) * ElectricPea_OrbDamage(this) / 100;   // PvZ 1.5 (v5.64)
	if (mBowlBall)
		return LongLawn_BallDamage(BowlingBulb_Damage(this));   // PvZ 1.5 (v4.66): stronger the longer it rolls
	return LongLawn_ShotPercent(this) * ZombotanyDeluxe_ShotDamage(this, ((mGoo && mProjectileType == ProjectileType::PROJECTILE_PUFF ? GOO_HIT_DAMAGE : mCousin ? CousinPults_Damage(this) : GetProjectileDef().mDamage) + (mLettuce ? 20 : 0) + mBeeBonus + (mMortar && mProjectileType == ProjectileType::PROJECTILE_PUFF ? MORTAR_EXTRA_DAMAGE : 0)) * std::max(mDamageMult, 1)) / 100;   // PvZ 1.5 (v3.42): Cactus Zombie spikes (v4.69: 19 Columns' buffs)
}

void Projectile::ConvertToPea(int theGridX)
{
	if (mHitTorchwoodGridX == theGridX)
		return;

	AttachmentDie(mAttachmentID);
	mProjectileType = ProjectileType::PROJECTILE_PEA;
	mHitTorchwoodGridX = theGridX;
	mApp->PlayFoley(FoleyType::FOLEY_THROW);
}

const ProjectileDefinition& Projectile::GetProjectileDef()
{
	const ProjectileDefinition& aProjectileDef = gProjectileDefinition[mProjectileType];
	PVZP_ASSERT(aProjectileDef.mProjectileType == mProjectileType);

	return aProjectileDef;
}
