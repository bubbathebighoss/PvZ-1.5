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
#include <memory>
#include <iterator>

#include "../Plant.h"
#include "../AcidShroom.h"   // PvZ 1.5 (v5.09)
#include "../Zombie.h"
#include "../../LawnApp.h"
#include "ReanimationLawn.h"
#include "../GatlingTurret.h"
#include "../Cheats.h"   // PvZ 1.5 (v4.55)
#include "../../PvzpLib/PvzpDebug.h"
#include "graphics/Color.h"
#include "../../PvzpLib/Reanimator.h"
#include "graphics/Graphics.h"
#include "graphics/MemoryImage.h"
#include "../MegaGatling.h"
#include "../MegaDoom.h"
#include "../Primal.h"
#include "../NewLooks.h"   // PvZ 1.5 (v5.00)
#include "../ModArt.h"   // PvZ 1.5 (v2.32)
#include "../MegaMagnet.h"
#include "../MegaJalapeno.h"   // PvZ 1.5 (v4.48)

void ReanimatorCache::UpdateReanimationForVariation(Reanimation* theReanim, DrawVariation theDrawVariation)
{
	if (theDrawVariation >= DrawVariation::VARIATION_MARIGOLD_WHITE && theDrawVariation <= DrawVariation::VARIATION_MARIGOLD_LIGHT_GREEN)
	{
		size_t aVariationIndex = static_cast<size_t>(theDrawVariation) - static_cast<size_t>(DrawVariation::VARIATION_MARIGOLD_WHITE);
		Color MARIGOLD_VARIATIONS[] = {
			Color(255, 255, 255),
			Color(230, 30, 195),
			Color(250, 125, 5),
			Color(255, 145, 215),
			Color(160, 255, 245),
			Color(230, 30, 30),
			Color(5, 130, 255),
			Color(195, 55, 235),
			Color(235, 210, 255),
			Color(255, 245, 55),
			Color(180, 255, 105)
		};

		PVZP_ASSERT(aVariationIndex < std::size(MARIGOLD_VARIATIONS));
		theReanim->GetTrackInstanceByName("Marigold_petals")->mTrackColor = MARIGOLD_VARIATIONS[aVariationIndex];
	}
	else
	{
		switch (theDrawVariation)
		{
		case DrawVariation::VARIATION_IMITATER:
			theReanim->mFilterEffect = FilterEffect::FILTER_EFFECT_WASHED_OUT;
			break;
		case DrawVariation::VARIATION_IMITATER_LESS:
			theReanim->mFilterEffect = FilterEffect::FILTER_EFFECT_LESS_WASHED_OUT;
			break;
		case DrawVariation::VARIATION_ZEN_GARDEN:
			theReanim->SetFramesForLayer("anim_zengarden");
			break;
		case DrawVariation::VARIATION_ZEN_GARDEN_WATER:
			theReanim->SetFramesForLayer("anim_waterplants");
			break;
		case DrawVariation::VARIATION_AQUARIUM:
			theReanim->SetFramesForLayer("anim_idle_aquarium");
			break;
		case DrawVariation::VARIATION_SPROUT_NO_FLOWER:
			theReanim->SetFramesForLayer("anim_idle_noflower");
			break;
		default:
			PVZP_ASSERT(false);
			break;
		}
	}
}

void ReanimatorCache::DrawReanimatorFrame(Graphics* g, float thePosX, float thePosY, ReanimationType theReanimationType, const char* theTrackName, DrawVariation theDrawVariation)
{
	Reanimation aReanim;
	aReanim.ReanimationInitializeType(thePosX, thePosY, theReanimationType);

	if (theTrackName != nullptr && aReanim.TrackExists(theTrackName))
	{
		aReanim.SetFramesForLayer(theTrackName);
	}
	if (theReanimationType == ReanimationType::REANIM_KERNELPULT)
	{
		aReanim.AssignRenderGroupToTrack("Cornpult_butter", RENDER_GROUP_HIDDEN);
	}
	else if (theReanimationType == ReanimationType::REANIM_SUNFLOWER)
	{
		aReanim.mAnimTime = 0.15f;
	}
	aReanim.AssignRenderGroupToTrack("anim_waterline", RENDER_GROUP_HIDDEN);
	if (gMegaGatlingTintCachedFrame)
		MegaGatling_TintHelmet(&aReanim);   // PvZ 1.5: the Mega Gatling Pea's black helmet

	if (g->GetColorizeImages())
	{
		aReanim.mColorOverride = g->GetColor();
	}
	aReanim.OverrideScale(g->mScaleX, g->mScaleY);

	if (theDrawVariation != DrawVariation::VARIATION_NORMAL)
	{
		UpdateReanimationForVariation(&aReanim, theDrawVariation);
	}

	aReanim.Draw(g);
}

std::unique_ptr<MemoryImage> ReanimatorCache::MakeBlankMemoryImage(int theWidth, int theHeight)
{
	auto aImage = std::make_unique<MemoryImage>();

	int aBitsCount = theWidth * theHeight;
	aImage->mBits = std::make_unique<uint32_t[]>(aBitsCount + 1);
	aImage->mWidth = theWidth;
	aImage->mHeight = theHeight;
	aImage->mHasTrans = true;
	aImage->mHasAlpha = true;
	memset(aImage->mBits.get(), 0, aBitsCount * 4);
	aImage->mBits[aBitsCount] = Sexy::MEMORYCHECK_ID;
	return aImage;
}

void ReanimatorCache::GetPlantImageSize(SeedType theSeedType, int& theOffsetX, int& theOffsetY, int& theWidth, int& theHeight)
{
	theOffsetX = -20;
	theOffsetY = -20;
	theWidth = 120;
	theHeight = 120;

	if (theSeedType == SeedType::SEED_TALLNUT)
	{
		theOffsetY = -40;
		theHeight += 40;
	}
	else if (theSeedType == SeedType::SEED_MELONPULT || theSeedType == SeedType::SEED_WINTERMELON)
	{
		theOffsetX = -40;
		theWidth += 40;
	}
	else if (theSeedType == SeedType::SEED_COBCANNON)
	{
		theWidth += 80;
	}
	else if (theSeedType != SeedType::SEED_GATLING_TURRET && Titan_IsSeed(theSeedType))   // PvZ 1.5 (v5.24)
	{
		theWidth += 100;
		theOffsetX = -10;
		theOffsetY = -60;
		theHeight += 60;
	}
	else if (theSeedType == SeedType::SEED_GATLING_TURRET)   // PvZ 1.5 (v5.21)
	{
		theWidth += 80;
		theOffsetY = -40;
		theHeight += 40;
	}
}

std::unique_ptr<MemoryImage> ReanimatorCache::MakeCachedMowerFrame(LawnMowerType theMowerType)
{
	std::unique_ptr<MemoryImage> aImage;

	switch (theMowerType)
	{
	case LawnMowerType::LAWNMOWER_LAWN:
	{
		aImage = MakeBlankMemoryImage(90, 100);
		Graphics aMemoryGraphics(aImage.get());
		aMemoryGraphics.SetLinearBlend(true);
		aMemoryGraphics.mScaleX = 0.85f;
		aMemoryGraphics.mScaleY = 0.85f;
		DrawReanimatorFrame(&aMemoryGraphics, 10.0f, 0.0f, ReanimationType::REANIM_LAWNMOWER, "anim_normal", DrawVariation::VARIATION_NORMAL);
		break;
	}
	case LawnMowerType::LAWNMOWER_POOL:
	{
		aImage = MakeBlankMemoryImage(90, 100);
		Graphics aMemoryGraphics(aImage.get());
		aMemoryGraphics.SetLinearBlend(true);
		aMemoryGraphics.mScaleX = 0.8f;
		aMemoryGraphics.mScaleY = 0.8f;
		DrawReanimatorFrame(&aMemoryGraphics, 10.0f, 25.0f, ReanimationType::REANIM_POOL_CLEANER, nullptr, DrawVariation::VARIATION_NORMAL);
		break;
	}
	case LawnMowerType::LAWNMOWER_ROOF:
	{
		aImage = MakeBlankMemoryImage(90, 100);
		Graphics aMemoryGraphics(aImage.get());
		aMemoryGraphics.SetLinearBlend(true);
		aMemoryGraphics.mScaleX = 0.85f;
		aMemoryGraphics.mScaleY = 0.85f;
		DrawReanimatorFrame(&aMemoryGraphics, 10.0f, 0.0f, ReanimationType::REANIM_ROOF_CLEANER, nullptr, DrawVariation::VARIATION_NORMAL);
		break;
	}
	case LawnMowerType::LAWNMOWER_SUPER_MOWER:
	{
		aImage = MakeBlankMemoryImage(90, 100);
		Graphics aMemoryGraphics(aImage.get());
		aMemoryGraphics.SetLinearBlend(true);
		aMemoryGraphics.mScaleX = 0.85f;
		aMemoryGraphics.mScaleY = 0.85f;
		DrawReanimatorFrame(&aMemoryGraphics, 10.0f, 0.0f, ReanimationType::REANIM_LAWNMOWER, "anim_tricked", DrawVariation::VARIATION_NORMAL);
		break;
	}
	default:
		PVZP_ASSERT(false);
		break;
	}

	return aImage;
}

void Skyshooter_DrawScarf(Graphics* g, float theX, float theY, int theCounter);   // PvZ 1.5, Plant.cpp
extern const float MACADAMIA_SCALE;   // PvZ 1.5, Plant.cpp
bool MoonBean_DrawArt(Graphics* g, float theX, float theY, int theGlow);   // PvZ 1.5, Plant.cpp
bool GhostPepper_DrawArt(Plant* thePlant, Graphics* g, float theX, float theY);   // PvZ 1.5 (v2.28), Plant.cpp
bool LeafMask_DrawArt(Graphics* g, float theX, float theY);   // PvZ 1.5 (v3.21), Plant.cpp
void SkyPot_DrawWings(Graphics* g, float theX, float theY, int theCounter);   // PvZ 1.5, Plant.cpp
void Spinapple_DrawStem(Graphics* g, float theX, float theY);                    // PvZ 1.5, Plant.cpp
bool Hurrikale_DrawArt(Graphics* g, float theX, float theY, int theCounter, bool theBlowing);   // PvZ 1.5, Plant.cpp
bool Spinapple_DrawArt(Graphics* g, float theX, float theY, int theCounter, bool theHurt, bool theFlying);   // PvZ 1.5, Plant.cpp

std::unique_ptr<MemoryImage> ReanimatorCache::MakeCachedPlantFrame(SeedType theSeedType, DrawVariation theDrawVariation)
{
	const char* aPictureArt = theSeedType == SeedType::SEED_CORNUCOPIA_PULT ? "cornucopia_pult" :
		theSeedType == SeedType::SEED_APPLEJACK_SHOOTER ? "applejack_shooter" :
		theSeedType == SeedType::SEED_ELECTRIC_CATTAIL ? "electric_cattail" :
		theSeedType == SeedType::SEED_GIGA_CATTAIL ? "giga_cattail" :
		theSeedType == SeedType::SEED_SCYLLA ? "scylla_leviathan" :
		theSeedType == SeedType::SEED_MOON_BATH_SHROOM ? "moon_bath_shroom" :
		theSeedType == SeedType::SEED_BEESHOOTER ? "beeshooter" :   // PvZ 1.5 (v4.36)
		theSeedType == SeedType::SEED_BLOOM_O_RANG ? "bloom_o_rang" :   // PvZ 1.5 (v4.51)
		theSeedType == SeedType::SEED_PULT_SHROOM ? (Cheats_PultSkinOn(mApp) ? "pult_shroom_gray" : "pult_shroom") :   // PvZ 1.5 (v4.55)
		theSeedType == SeedType::SEED_MORTAR_SHROOM ? "mortar_shroom" :   // PvZ 1.5 (v4.56)
		theSeedType == SeedType::SEED_ZAPTAIL ? "zaptail_1" :
		theSeedType == SeedType::SEED_BOWLING_BULB ? "bowling_bulb" :   // PvZ 1.5 (v4.66)
		theSeedType == SeedType::SEED_MEGA_BOWLING_BULB ? "mega_bowling_bulb" :   // PvZ 1.5 (v4.68)
		theSeedType == SeedType::SEED_SPORE_SHOOTER ? "spore_shooter" :   // PvZ 1.5 (v4.77)
		theSeedType == SeedType::SEED_MORTAR_ZAPPER ? "mortar_zapper" :   // PvZ 1.5 (v4.93)
		theSeedType == SeedType::SEED_JICAMAGICKER ? "jicamagicker" :   // PvZ 1.5 (v5.21)
		theSeedType == SeedType::SEED_GATLING_TURRET ? "gatling_turret" :
		theSeedType == SeedType::SEED_TITAN_CHOMPER ? "titan_chomper" :   // PvZ 1.5 (v5.24)
		theSeedType == SeedType::SEED_TANK_MAW ? "tank_maw" :   // PvZ 1.5 (v5.25)
		theSeedType == SeedType::SEED_BROOD_SHROOM ? "brood_shroom" :   // PvZ 1.5 (v5.34)
		theSeedType == SeedType::SEED_JUGGER_NUT ? "jugger_nut_1" :   // PvZ 1.5 (v5.28)
		theSeedType == SeedType::SEED_PEANUT_TITAN ? "peanut_titan" :   // PvZ 1.5 (v5.38)
		theSeedType == SeedType::SEED_CHOMPIZILLA ? "chompizilla" :
		theSeedType == SeedType::SEED_MELON_CANNON ? "melon_cannon" :   // PvZ 1.5 (v5.42)
		theSeedType == SeedType::SEED_MELON_TANK ? "melon_tank" :
		theSeedType == SeedType::SEED_GATLING_CANNON ? "gatling_cannon" :
		theSeedType == SeedType::SEED_CHOMPOMELON ? "chompomelon" :
		theSeedType == SeedType::SEED_BROAD_CANNON ? "broad_cannon" :
		theSeedType == SeedType::SEED_JUGGERBOARD ? "juggerboard_1" :   // PvZ 1.5 (v5.39)
		theSeedType == SeedType::SEED_FORCE_SHROOM ? "force_shroom" :   // PvZ 1.5 (v5.40)
		theSeedType == SeedType::SEED_ANGLER_SHROOM ? "angler_shroom" :
		theSeedType == SeedType::SEED_CROWN_PUMPKIN ? "pt_crown_packet" :   // PvZ 1.5 (v5.96)
		theSeedType == SeedType::SEED_ARMOR_PUMPKIN ? "armor_pumpkin" :   // PvZ 1.5 (v5.45)
		theSeedType == SeedType::SEED_GATLING_PUMPKIN ? "pt_gatling_packet" :   // PvZ 1.5 (v5.58)
		theSeedType == SeedType::SEED_CHOMP_O_LANTERN ? "pt2_chomp_packet" :
		theSeedType == SeedType::SEED_JUGGER_PUMPKIN ? "pt_jugger_packet" :
		theSeedType == SeedType::SEED_BROODKIN ? "pt2_brood_packet" :
		theSeedType == SeedType::SEED_PUMPKIN_CANNON ? "pt2_cannon_packet" :
		theSeedType == SeedType::SEED_CABBAGE_PUMPKIN ? "pt_cabbage_packet" :   // PvZ 1.5 (v5.83)
		theSeedType == SeedType::SEED_BUTTER_PUMPKIN ? "pt_butter_packet" :   // PvZ 1.5 (v5.84)
		theSeedType == SeedType::SEED_KERNEL_PEA ? "kernel_pea" :   // PvZ 1.5 (v5.85)
		theSeedType == SeedType::SEED_KERNEL_NUT ? "kernel_nut" :   // PvZ 1.5 (v5.94)
		theSeedType == SeedType::SEED_KERNEL_MAW ? "kernel_maw" :
		theSeedType == SeedType::SEED_BRUTTER_SHROOM ? "brutter_shroom" :   // PvZ 1.5 (v5.97)
		theSeedType == SeedType::SEED_CABBAGE_KERNEL ? "cabbage_kernel" :
		theSeedType == SeedType::SEED_KERNEL_CANNON ? "kernel_cannon" :
		theSeedType == SeedType::SEED_CABBAGE_CANNON ? "cabbage_cannon" :
		theSeedType == SeedType::SEED_CABBAGE_BARRAGE ? "cabbage_barrage" :
		theSeedType == SeedType::SEED_CABBAGE_TANK ? "cabbage_tank" :
		theSeedType == SeedType::SEED_BROOD_CANNON ? "brood_cannon" :
		theSeedType == SeedType::SEED_SALAD_CANNON ? "salad_cannon" :
		theSeedType == SeedType::SEED_CABBAGE_MAW ? "cabbage_maw" :
		theSeedType == SeedType::SEED_CRYO_CANNON ? "cryo_cannon" :
		theSeedType == SeedType::SEED_PYRO_CANNON ? "pyro_cannon" :
		theSeedType == SeedType::SEED_COPPER_REED ? "copper_reed_1" :   // PvZ 1.5 (v5.11)
		theSeedType == SeedType::SEED_BLOVEPEATER ? "blovepeater_rr" :   // PvZ 1.5 (v4.94)
		theSeedType == SeedType::SEED_ACID_SHROOM ? AcidShroom_Art() :   // PvZ 1.5 (v5.09)
		theSeedType == SeedType::SEED_GOO_SHROOM ? "goo_shroom" :   // PvZ 1.5 (v5.32)
		theSeedType == SeedType::SEED_GOO_PEASHOOTER ? "goo_peashooter" :   // PvZ 1.5 (v5.33)
		theSeedType == SeedType::SEED_POPCORN_PULT ? "popcorn_pult_draft" :   // PvZ 1.5 (v5.35)
		theSeedType == SeedType::SEED_PUMPKIN_PULT ? "pumpkin_pult" :
		theSeedType == SeedType::SEED_CANTALOUPE_PULT ? "cantaloupe_pult" :
		theSeedType == SeedType::SEED_ICEBERG ? "iceberg_lettuce" :   // PvZ 1.5 (v5.37)
		theSeedType == SeedType::SEED_ELECTRIC_CURRANT ? "electric_currant" :   // PvZ 1.5 (v5.56)
		theSeedType == SeedType::SEED_ELECTRIC_PEA ? "electric_pea" :   // PvZ 1.5 (v5.64)
		theSeedType == SeedType::SEED_STAR_SHROOM ? "star_shroom" :   // PvZ 1.5 (v4.87)
		theSeedType == SeedType::SEED_COCOON_SHROOM ? "cocoon_shroom" :   // PvZ 1.5 (v4.77)
		theSeedType == SeedType::SEED_UNROOTED_SHROOM ? "unrooted_shroom_draft" :   // PvZ 1.5 (v4.65)
		theSeedType == SeedType::SEED_LIGHTNING_REED ? "lightning_reed" :   // PvZ 1.5 (v4.62)
		theSeedType == SeedType::SEED_BIRD_FEEDER ? "bird_feeder_draft" :
		theSeedType == SeedType::SEED_VOLT_SHROOM ? "volt_shroom" :   // PvZ 1.5 (v4.63)
		theSeedType == SeedType::SEED_BLOOD_ORANGE ? "blood_orange" :   // PvZ 1.5 (v4.60)
		theSeedType == SeedType::SEED_CHARD_GUARD ? "chard_guard_3" :   // PvZ 1.5 (v4.39)
		theSeedType == SeedType::SEED_BONK_CHOY ? "bonk_choy_0" :   // PvZ 1.5 (v4.43)
		theSeedType == SeedType::SEED_LUME_SHROOM ? "lume_shroom_0" :   // PvZ 1.5 (v4.46)
		theSeedType == SeedType::SEED_SEASHOOTER ? "seashooter" :   // PvZ 1.5 (v3.57)
		theSeedType == SeedType::SEED_CHRONO_ORB ? "chrono_orb" :     // PvZ 1.5 (v4.21)
		theSeedType == SeedType::SEED_CHRONO_PEA ? "chrono_pea" :
		theSeedType == SeedType::SEED_LUMOS_PEA ? "lumos_pea" :
		theSeedType == SeedType::SEED_JACK_BOX ? "jack_balloon_ball" :   // PvZ 1.5 (v4.30): Bubba's balloon on the packet
		theSeedType == SeedType::SEED_SOLAR_PEA ? "solar_pea_b" :     // PvZ 1.5 (v4.01)
		theSeedType == SeedType::SEED_FIRE_PEA ? "fire_pea_b" :     // PvZ 1.5 (v4.03; v4.10 Bubba's own art)
		theSeedType == SeedType::SEED_PEA_VINE ? "pea_vine" :       // PvZ 1.5 (v4.06)
		theSeedType == SeedType::SEED_HOLY_VINE ? "holy_vine" :
		theSeedType == SeedType::SEED_LUNAR_SHROOM ? "lunar_shroom_b" :   // v4.07: Bubba's pictures
		theSeedType == SeedType::SEED_METAL_POT ? "metal_pot" :
		theSeedType == SeedType::SEED_GLUE_LILY ? "butter" : nullptr;   // PvZ 1.5 (v3.64): Bubba's pictures on the packets
		//   // PvZ 1.5 (v3.56)   // PvZ 1.5 (v3.28)   // PvZ 1.5 (v3.24)   // PvZ 1.5 (v2.65): the Applejack Shooter too
	if (aPictureArt != nullptr && ModArt_Get(aPictureArt) != nullptr)
	{
		// PvZ 1.5 (v2.32): Bubba's Cornucopia-pult on the seed packet, where the Cabbage-pult sits
		int aOffsetX, aOffsetY, aWidth, aHeight;
		GetPlantImageSize(Primal_BaseSeed(theSeedType) != SeedType::SEED_NONE && !Titan_IsSeed(theSeedType) ? Primal_BaseSeed(theSeedType) : theSeedType, aOffsetX, aOffsetY, aWidth, aHeight);   // v4.06: the gods with their own seed type
		auto aCornImage = MakeBlankMemoryImage(aWidth, aHeight);
		Graphics aCornG(aCornImage.get());
		aCornG.SetLinearBlend(true);
		Image* aArt = ModArt_Get(aPictureArt);
		aCornG.DrawImageF(aArt, -aOffsetX + (Titan_IsSeed(theSeedType) ? 80.0f : 44.0f) - aArt->GetWidth() / 2.0f, -aOffsetY + 84.0f - aArt->GetHeight());
		return aCornImage;
	}
	bool aMegaJalapeno = theSeedType == SeedType::SEED_MEGA_JALAPENO;   // PvZ 1.5 (v4.48)
	bool aMegaMagnet = theSeedType == SeedType::SEED_MEGA_MAGNET;       // PvZ 1.5 (v4.63)
	if (Primal_BaseSeed(theSeedType) != SeedType::SEED_NONE)
		theSeedType = Primal_BaseSeed(theSeedType);   // PvZ 1.5: drawn as its plain plant (tinted by Family_GetPlantTint)
	int aOffsetX, aOffsetY, aWidth, aHeight;
	GetPlantImageSize(theSeedType, aOffsetX, aOffsetY, aWidth, aHeight);
	auto aMemoryImage = MakeBlankMemoryImage(aWidth, aHeight);
	Graphics aMemoryGraphics(aMemoryImage.get());
	aMemoryGraphics.SetLinearBlend(true);

	const PlantDefinition& aPlantDef = GetPlantDefinition(theSeedType);
	//PVZP_ASSERT(aPlantDef.mReanimationType != ReanimationType::REANIM_NONE);

	if (theSeedType == SeedType::SEED_POTATOMINE)
	{
		aMemoryGraphics.mScaleX = 0.85f;
		aMemoryGraphics.mScaleY = 0.85f;
		DrawReanimatorFrame(&aMemoryGraphics, -static_cast<int>(aOffsetX - 12.0f), -static_cast<int>(aOffsetY - 12.0f), aPlantDef.mReanimationType, "anim_armed", theDrawVariation);
	}
	else if (theSeedType == SeedType::SEED_LEAF_MASK &&
		LeafMask_DrawArt(&aMemoryGraphics, static_cast<float>(-aOffsetX), static_cast<float>(-aOffsetY)))
	{
		// PvZ 1.5 (v3.21): Bubba's Leaf Mask on the seed packet
	}
	else if (theSeedType == SeedType::SEED_INSTANT_COFFEE)
	{
		aMemoryGraphics.mScaleX = 0.8f;
		aMemoryGraphics.mScaleY = 0.8f;
		DrawReanimatorFrame(&aMemoryGraphics, -static_cast<int>(aOffsetX - 12.0f), -static_cast<int>(aOffsetY - 12.0f), aPlantDef.mReanimationType, "anim_idle", theDrawVariation);
	}
	else if (theSeedType == SeedType::SEED_EXPLODE_O_NUT)
	{
		aMemoryGraphics.SetColorizeImages(true);
		aMemoryGraphics.SetColor(Color(255, 64, 64));
		DrawReanimatorFrame(&aMemoryGraphics, -aOffsetX, -aOffsetY, aPlantDef.mReanimationType, "anim_idle", theDrawVariation);
	}
	else if (theSeedType == SeedType::SEED_SPINAPPLE &&
		Spinapple_DrawArt(&aMemoryGraphics, static_cast<float>(-aOffsetX), static_cast<float>(-aOffsetY), 0, false, false))
	{
		// PvZ 1.5: Bubba's Spinapple art on the seed packet
	}
	else if (theSeedType == SeedType::SEED_HURRIKALE &&
		Hurrikale_DrawArt(&aMemoryGraphics, static_cast<float>(-aOffsetX), static_cast<float>(-aOffsetY), 0, false))
	{
		// PvZ 1.5: Bubba's Hurrikale art on the seed packet
	}
	else if (theSeedType == SeedType::SEED_GHOST_PEPPER &&
		GhostPepper_DrawArt(nullptr, &aMemoryGraphics, static_cast<float>(-aOffsetX), static_cast<float>(-aOffsetY)))
	{
		// PvZ 1.5 (v2.28): Bubba's Ghost Pepper on the seed packet
	}
	else if (theSeedType == SeedType::SEED_MOON_BEAN &&
		MoonBean_DrawArt(&aMemoryGraphics, static_cast<float>(-aOffsetX), static_cast<float>(-aOffsetY), 0))
	{
		// PvZ 1.5: Bubba's Moon Bean on the seed packet
	}
	else if (theSeedType == SeedType::SEED_MEGA_THREEPEATER &&
		MegaThreepeater_DrawPicture(&aMemoryGraphics, static_cast<float>(-aOffsetX), static_cast<float>(-aOffsetY)))
	{
		// PvZ 1.5: Danny's Mega Threepeater on the seed packet
	}
	else if (theSeedType == SeedType::SEED_MEGA_DOOM &&
		MegaDoom_DrawStage(&aMemoryGraphics, static_cast<float>(-aOffsetX), static_cast<float>(-aOffsetY), 4))
	{
		// PvZ 1.5: Bubba's Mega Doom-shroom (grown up) on the seed packet
	}
	else if (aMegaMagnet)
	{
		// PvZ 1.5 (v4.63): a bigger Magnet-shroom
		Graphics aBigG(aMemoryGraphics);
		aBigG.mScaleX = MEGA_MAGNET_SCALE;
		aBigG.mScaleY = MEGA_MAGNET_SCALE;
		DrawReanimatorFrame(&aBigG, -aOffsetX + 40.0f * (1.0f - MEGA_MAGNET_SCALE), -aOffsetY + 75.0f * (1.0f - MEGA_MAGNET_SCALE),
			aPlantDef.mReanimationType, "anim_idle", theDrawVariation);
	}
	else if (aMegaJalapeno)
	{
		// PvZ 1.5 (v4.48): a bigger Jalapeno with his fire behind him
		MegaJalapeno_DrawFire(&aMemoryGraphics, static_cast<float>(-aOffsetX), static_cast<float>(-aOffsetY), 1.0f, 0);
		Graphics aBigG(aMemoryGraphics);
		aBigG.mScaleX = MEGA_JALAPENO_SCALE;
		aBigG.mScaleY = MEGA_JALAPENO_SCALE;
		DrawReanimatorFrame(&aBigG, -aOffsetX + 40.0f * (1.0f - MEGA_JALAPENO_SCALE), -aOffsetY + 75.0f * (1.0f - MEGA_JALAPENO_SCALE),
			aPlantDef.mReanimationType, "anim_idle", theDrawVariation);
	}
	else if (theSeedType == SeedType::SEED_MACADAMIA)
	{
		// PvZ 1.5: a tiny Wall-nut on the seed packet too
		Graphics aSmallG(aMemoryGraphics);
		aSmallG.mScaleX = MACADAMIA_SCALE;
		aSmallG.mScaleY = MACADAMIA_SCALE;
		DrawReanimatorFrame(&aSmallG, -aOffsetX + 40.0f * (1.0f - MACADAMIA_SCALE), -aOffsetY + 75.0f * (1.0f - MACADAMIA_SCALE),
			aPlantDef.mReanimationType, "anim_idle", theDrawVariation);
	}
	else
	{
		gMegaGatlingTintCachedFrame = theSeedType == SeedType::SEED_MEGA_GATLING;
		DrawReanimatorFrame(&aMemoryGraphics, -aOffsetX, -aOffsetY, aPlantDef.mReanimationType, "anim_idle", theDrawVariation);
		if (theSeedType == SeedType::SEED_SKY_POT)
			SkyPot_DrawWings(&aMemoryGraphics, static_cast<float>(-aOffsetX), static_cast<float>(-aOffsetY), 0);
		if (theSeedType == SeedType::SEED_SPINAPPLE)
			Spinapple_DrawStem(&aMemoryGraphics, static_cast<float>(-aOffsetX), static_cast<float>(-aOffsetY));

		if (theSeedType == SeedType::SEED_PEASHOOTER || theSeedType == SeedType::SEED_SNOWPEA || theSeedType == SeedType::SEED_REPEATER ||
			theSeedType == SeedType::SEED_LEFTPEATER || theSeedType == SeedType::SEED_GATLINGPEA || theSeedType == SeedType::SEED_SKYSHOOTER ||
			theSeedType == SeedType::SEED_MEGA_GATLING)
		{
			DrawReanimatorFrame(&aMemoryGraphics, -aOffsetX, -aOffsetY, aPlantDef.mReanimationType, "anim_head_idle", theDrawVariation);
			if (theSeedType == SeedType::SEED_SKYSHOOTER)
				Skyshooter_DrawScarf(&aMemoryGraphics, static_cast<float>(-aOffsetX), static_cast<float>(-aOffsetY), 0);   // PvZ 1.5
		}
		else if (theSeedType == SeedType::SEED_SPLITPEA)
		{
			DrawReanimatorFrame(&aMemoryGraphics, -aOffsetX, -aOffsetY, aPlantDef.mReanimationType, "anim_head_idle", theDrawVariation);
			DrawReanimatorFrame(&aMemoryGraphics, -aOffsetX, -aOffsetY, aPlantDef.mReanimationType, "anim_splitpea_idle", theDrawVariation);
		}
		else if (theSeedType == SeedType::SEED_THREEPEATER)
		{
			DrawReanimatorFrame(&aMemoryGraphics, -aOffsetX, -aOffsetY, aPlantDef.mReanimationType, "anim_head_idle1", theDrawVariation);
			DrawReanimatorFrame(&aMemoryGraphics, -aOffsetX, -aOffsetY, aPlantDef.mReanimationType, "anim_head_idle3", theDrawVariation);
			DrawReanimatorFrame(&aMemoryGraphics, -aOffsetX, -aOffsetY, aPlantDef.mReanimationType, "anim_head_idle2", theDrawVariation);
		}
		gMegaGatlingTintCachedFrame = false;
	}

	return aMemoryImage;
}

std::unique_ptr<MemoryImage> ReanimatorCache::MakeCachedZombieFrame(ZombieType theZombieType)
{
	auto aMemoryImage = MakeBlankMemoryImage(200, 210);
	Graphics aMemoryGraphics(aMemoryImage.get());
	aMemoryGraphics.SetLinearBlend(true);

	ZombieType aUseZombieType = theZombieType;
	if (theZombieType == ZombieType::ZOMBIE_CACHED_POLEVAULTER_WITH_POLE)
	{
		aUseZombieType = ZombieType::ZOMBIE_POLEVAULTER;
	}
	const ZombieDefinition& aZombieDef = GetZombieDefinition(aUseZombieType);
	PVZP_ASSERT(aZombieDef.mReanimationType != ReanimationType::REANIM_NONE);

	float aPosX = 40.0f, aPosY = 40.0f;
	if (aZombieDef.mReanimationType == ReanimationType::REANIM_ZOMBIE)
	{
		Reanimation aReanim;
		aReanim.ReanimationInitializeType(aPosX, aPosY, aZombieDef.mReanimationType);
		aReanim.SetFramesForLayer("anim_idle");
		Zombie::SetupReanimLayers(&aReanim, aUseZombieType);

		if (theZombieType == ZombieType::ZOMBIE_DOOR)
			aReanim.AssignRenderGroupToTrack("anim_screendoor", RENDER_GROUP_NORMAL);
		else if (theZombieType == ZombieType::ZOMBIE_FLAG)
		{
			Reanimation aReanimFlag;
			aReanimFlag.ReanimationInitializeType(aPosX, aPosY, ReanimationType::REANIM_FLAG);
			aReanimFlag.SetFramesForLayer("Zombie_flag");
			aReanimFlag.Draw(&aMemoryGraphics);
		}
		aReanim.Draw(&aMemoryGraphics);
	}
	else if (aZombieDef.mReanimationType == ReanimationType::REANIM_BOSS)
	{
		Reanimation aReanim;
		aReanim.ReanimationInitializeType(-524.0f, -88.0f, aZombieDef.mReanimationType);
		aReanim.SetFramesForLayer("anim_head_idle");
		Reanimation aReanimDriver;
		aReanimDriver.ReanimationInitializeType(46.0f, 22.0f, ReanimationType::REANIM_BOSS_DRIVER);
		aReanimDriver.SetFramesForLayer("anim_idle");

		aReanim.Draw(&aMemoryGraphics);
		aReanimDriver.Draw(&aMemoryGraphics);
		aReanim.AssignRenderGroupToTrack("boss_body1", RENDER_GROUP_HIDDEN);
		aReanim.AssignRenderGroupToTrack("boss_neck", RENDER_GROUP_HIDDEN);
		aReanim.AssignRenderGroupToTrack("boss_head2", RENDER_GROUP_HIDDEN);
		aReanim.Draw(&aMemoryGraphics);
	}
	else if (theZombieType == ZombieType::ZOMBIE_REDEYE_GARGANTUAR && ModArt_Known("giga_head"))
	{
		// PvZ 1.5 (v5.00): Bubba's new look for the Giga-gargantuar
		Reanimation aReanim;
		aReanim.ReanimationInitializeType(aPosX, 60.0f, aZombieDef.mReanimationType);
		aReanim.SetFramesForLayer("anim_idle");
		NewLooks_DressGiga(&aReanim, 0);
		aReanim.Draw(&aMemoryGraphics);
	}
	else
	{
		const char* aTrackName = "anim_idle";
		if (theZombieType == ZombieType::ZOMBIE_POGO)
		{
			aTrackName = "anim_pogo";
		}
		else if (theZombieType == ZombieType::ZOMBIE_CACHED_POLEVAULTER_WITH_POLE)
		{
			aTrackName = "anim_idle";
		}
		else if (theZombieType == ZombieType::ZOMBIE_POLEVAULTER)
		{
			aTrackName = "anim_walk";
		}
		else if (theZombieType == ZombieType::ZOMBIE_GARGANTUAR)
		{
			aPosY = 60.0f;
		}

		DrawReanimatorFrame(&aMemoryGraphics, aPosX, aPosY, aZombieDef.mReanimationType, aTrackName, DrawVariation::VARIATION_NORMAL);
	}
	return aMemoryImage;
}

ReanimatorCache::~ReanimatorCache()
{
	ReanimatorCacheDispose();
}

void ReanimatorCache::ReanimatorCacheInitialize()
{
	mApp = (LawnApp*)gSexyAppBase;
}

void ReanimatorCache::ReanimatorCacheDispose()
{
	while (mImageVariationList.mSize != 0)
	{
		ReanimCacheImageVariation aImageVariation = mImageVariationList.RemoveHead();
		if (aImageVariation.mImage != nullptr)
			delete aImageVariation.mImage;
	}
}


void ReanimatorCache::DrawCachedPlant(Graphics* g, float thePosX, float thePosY, SeedType theSeedType, DrawVariation theDrawVariation)
{
	PVZP_ASSERT(theSeedType >= 0 && theSeedType < SeedType::NUM_SEED_TYPES);

	if (theSeedType == SeedType::SEED_PULT_SHROOM)
	{
		// PvZ 1.5 (v4.55): his skin was switched on or off: draw his packet pictures again
		static bool sSkin = false;
		bool aSkin = Cheats_PultSkinOn(mApp);
		if (aSkin != sSkin)
		{
			sSkin = aSkin;
			mPlantImages[theSeedType].reset();
			for (PvzpListNode<ReanimCacheImageVariation>* aNode = mImageVariationList.mHead; aNode != nullptr; aNode = aNode->mNext)
			{
				if (aNode->mValue.mSeedType != theSeedType)
					continue;
				delete aNode->mValue.mImage;
				aNode->mValue.mImage = MakeCachedPlantFrame(theSeedType, aNode->mValue.mDrawVariation).release();
			}
		}
	}

	MemoryImage* aImage = nullptr;
	if (theDrawVariation != DrawVariation::VARIATION_NORMAL)
	{
		for (PvzpListNode<ReanimCacheImageVariation>* aNode = mImageVariationList.mHead; aNode != nullptr; aNode = aNode->mNext)
		{
			ReanimCacheImageVariation& aImageVariation = aNode->mValue;
			if (aImageVariation.mSeedType == theSeedType && aImageVariation.mDrawVariation == theDrawVariation)
			{
				aImage = aImageVariation.mImage;
				break;
			}
		}

		if (aImage == nullptr)
		{
			ReanimCacheImageVariation aNewImageVariation;
			aNewImageVariation.mSeedType = theSeedType;
			aNewImageVariation.mDrawVariation = theDrawVariation;
			aNewImageVariation.mImage = MakeCachedPlantFrame(theSeedType, theDrawVariation).release();
			aImage = aNewImageVariation.mImage;
			mImageVariationList.AddHead(aNewImageVariation);
		}
	}
	else
	{
		aImage = mPlantImages[theSeedType].get();
		if (aImage == nullptr)
		{
			mPlantImages[theSeedType] = MakeCachedPlantFrame(theSeedType, DrawVariation::VARIATION_NORMAL);
			aImage = mPlantImages[theSeedType].get();
		}
	}

	int aOffsetX, aOffsetY, aWidth, aHeight;
	GetPlantImageSize(theSeedType, aOffsetX, aOffsetY, aWidth, aHeight);
	if (!mApp->Is3DAccelerated() && g->mScaleX == 1.0f && g->mScaleY == 1.0f)
		g->DrawImage(aImage, thePosX + aOffsetX, thePosY + aOffsetY);
	else
		PvzpDrawImageScaledF(g, aImage, thePosX + (aOffsetX * g->mScaleX), thePosY + (aOffsetY * g->mScaleY), g->mScaleX, g->mScaleY);
}

void ReanimatorCache::DrawCachedMower(Graphics* g, float thePosX, float thePosY, LawnMowerType theMowerType)
{
	PVZP_ASSERT(theMowerType >= 0 && theMowerType < LawnMowerType::NUM_MOWER_TYPES);

	if (mLawnMowers[theMowerType] == nullptr)
		mLawnMowers[theMowerType] = MakeCachedMowerFrame(theMowerType);
	PvzpDrawImageScaledF(g, mLawnMowers[theMowerType].get(), thePosX - 20.0f, thePosY, g->mScaleX, g->mScaleY);
}

void ReanimatorCache::DrawCachedZombie(Graphics* g, float thePosX, float thePosY, ZombieType theZombieType)
{
	PVZP_ASSERT(theZombieType >= 0 && theZombieType < ZombieType::NUM_CACHED_ZOMBIE_TYPES);

	if (mZombieImages[theZombieType] == nullptr)
		mZombieImages[theZombieType] = MakeCachedZombieFrame(theZombieType);
	PvzpDrawImageScaledF(g, mZombieImages[theZombieType].get(), thePosX, thePosY, g->mScaleX, g->mScaleY);
}
