#include "Primal.h"
#include "ArmorTitans.h"   // PvZ 1.5 (v5.58)
#include "ArmorPumpkin.h"   // PvZ 1.5 (v5.45)
#include "AcidShroom.h"
#include "GooShroom.h"
#include "CousinPults.h"
#include "ElectricCurrant.h"
#include "Iceberg.h"
#include "CopperReed.h"
#include "ElectricPea.h"
#include "Forest.h"   // PvZ 1.5 (v4.36)
#include "BloomORang.h"
#include "BowlingBulb.h"
#include "VoltShroom.h"
#include "BirdFeeder.h"   // v4.62
#include "ChardGuard.h"   // PvZ 1.5 (v4.39)
#include "Gods.h"
#include "../PvzpLib/Reanimator.h"
#include "Board.h"
#include "Plant.h"
#include "Projectile.h"
#include "Zombie.h"
#include "DinoMarsh.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "graphics/Graphics.h"
#include "ModArt.h"
#include "DeepSea.h"   // v3.52: DeepSea_Shock
#include "Coin.h"      // v3.56: the Moon-bath-shroom's suns
#include "Cheats.h"
#include "Football.h"   // v3.69: FB_MECH
#include "Chrono.h"     // v4.21
#include "KernelTitans.h"
#include "JuggerNut.h"
#include "MelonCannon.h"
#include "CabbageCannon.h"
#include "CobTitans.h"
#include "NutTitans.h"
#include "ShroomTitans.h"   // PvZ 1.5 (v5.40)
#include "BroodShroom.h"
#include "TankMaw.h"
#include "GatlingTurret.h"
#include "TitanChomper.h"
#include "DebugPlants.h"
#include "../PvzpLib/PvzpCommon.h"
#include <cmath>
#include <cstdio>
#include <algorithm>
#include <cstdlib>
#include <vector>

using namespace Sexy;

SeedType Primal_BaseSeed(SeedType theSeedType)
{
    switch (theSeedType)
    {
    case SeedType::SEED_PRIMAL_SUNFLOWER:   return SeedType::SEED_SUNFLOWER;
    case SeedType::SEED_PRIMAL_PEASHOOTER:  return SeedType::SEED_PEASHOOTER;
    case SeedType::SEED_PRIMAL_POTATOMINE:  return SeedType::SEED_POTATOMINE;
    case SeedType::SEED_PERFUME_SHROOM:     return SeedType::SEED_HYPNOSHROOM;
    case SeedType::SEED_MEGA_CHOMPER:       return SeedType::SEED_CHOMPER;
    case SeedType::SEED_CORNUCOPIA_PULT:    return SeedType::SEED_CABBAGEPULT;
    case SeedType::SEED_EARTH_PAD:          return SeedType::SEED_LILYPAD;      // v3.10: a Lily Pad made of earth
    case SeedType::SEED_WATER_POT:          return SeedType::SEED_FLOWERPOT;    // v3.15: a Flower Pot full of water
    case SeedType::SEED_LEAF_MASK:          return SeedType::SEED_INSTANT_COFFEE; // v3.21: used up like a Coffee Bean, but masks a Scaredy-shroom
    case SeedType::SEED_ELECTRIC_CATTAIL:   return SeedType::SEED_CATTAIL;      // v3.24: a Cattail with electric spikes
    case SeedType::SEED_GIGA_CATTAIL:       return SeedType::SEED_CATTAIL;      // v3.28: an Electric Cattail you feed
    case SeedType::SEED_SCYLLA:             return SeedType::SEED_CATTAIL;      // v3.67: Scylla Leviathan, homing spores you feed
    case SeedType::SEED_MOON_BATH_SHROOM:   return SeedType::SEED_SUNSHROOM;    // v3.56: a sea Sun-shroom
    case SeedType::SEED_SEASHOOTER:         return SeedType::SEED_PEASHOOTER;   // v3.57: a Peashooter that swims
    case SeedType::SEED_METAL_POT:          return SeedType::SEED_FLOWERPOT;    // v3.62: a Flower Pot that floats
    case SeedType::SEED_GLUE_LILY:          return SeedType::SEED_LILYPAD;      // v3.62: a sticky Lily Pad
    case SeedType::SEED_BEESHOOTER:         return SeedType::SEED_PEASHOOTER;   // v4.36: a Peashooter that shoots bees
    case SeedType::SEED_CHARD_GUARD:        return SeedType::SEED_WALLNUT;      // v4.39: a wall with 3 leaves to throw zombies with
    case SeedType::SEED_BONK_CHOY:          return SeedType::SEED_CHOMPER;      // v4.43: punches instead of biting
    case SeedType::SEED_LUME_SHROOM:        return SeedType::SEED_SUNSHROOM;    // v4.46: light instead of sun
    case SeedType::SEED_ACID_SHROOM:        return SeedType::SEED_SUNSHROOM;    // v5.09: acid instead of sun
    case SeedType::SEED_MEGA_JALAPENO:      return SeedType::SEED_JALAPENO;     // v4.48: burns his column too
    case SeedType::SEED_BLOOM_O_RANG:       return SeedType::SEED_PEASHOOTER;   // v4.51: a Peashooter that throws boomerangs
    case SeedType::SEED_PULT_SHROOM:        return SeedType::SEED_PUFFSHROOM;   // v4.55: a Puff-shroom that lobs
    case SeedType::SEED_MORTAR_SHROOM:      return SeedType::SEED_PUFFSHROOM;   // v4.56: a Puff-shroom that lobs splashing spores
    case SeedType::SEED_ZAPTAIL:            return SeedType::SEED_PEASHOOTER;   // v4.65: a mini Lightning Reed
    case SeedType::SEED_BOWLING_BULB:       return SeedType::SEED_PEASHOOTER;   // v4.66: rolls balls instead of shooting peas
    case SeedType::SEED_MEGA_BOWLING_BULB:  return SeedType::SEED_PEASHOOTER;   // v4.68: seven kinds of balls
    case SeedType::SEED_UNROOTED_SHROOM:    return SeedType::SEED_PUFFSHROOM;   // v4.65: a Puff-shroom that lobs down his whole lane
    case SeedType::SEED_SPORE_SHOOTER:      return SeedType::SEED_PUFFSHROOM;   // v4.77: a Puff-shroom that never sleeps
    case SeedType::SEED_COCOON_SHROOM:      return SeedType::SEED_PUFFSHROOM;   // v4.77: only in the Almanac; Board::NewPlant turns him into something
    case SeedType::SEED_BLOVEPEATER:        return SeedType::SEED_REPEATER;     // v4.94: a Repeater with two Blovers
    case SeedType::SEED_STAR_SHROOM:        return SeedType::SEED_STARFRUIT;    // v4.87: a short range Starfruit
    case SeedType::SEED_MORTAR_ZAPPER:      return SeedType::SEED_MELONPULT;    // v4.93: a Melon-pult that zaps too
    case SeedType::SEED_LIGHTNING_REED:     return SeedType::SEED_PEASHOOTER;   // v4.62: zaps instead of peas
    case SeedType::SEED_COPPER_REED:        return SeedType::SEED_PEASHOOTER;   // v5.11: grabs lightning and rusts, no peas
    case SeedType::SEED_BIRD_FEEDER:        return SeedType::SEED_WALLNUT;      // v4.62: stands there and gets pecked
    case SeedType::SEED_VOLT_SHROOM:        return SeedType::SEED_FUMESHROOM;   // v4.63: shocks instead of fumes
    case SeedType::SEED_MEGA_MAGNET:        return SeedType::SEED_MAGNETSHROOM; // v4.63: takes 5 things, and more kinds of them
    case SeedType::SEED_BLOOD_ORANGE:       return SeedType::SEED_CHERRYBOMB;   // v4.60: half a Cherry Bomb, flying
    case SeedType::SEED_FIRE_PEA:           return SeedType::SEED_PEASHOOTER;   // v4.01: a Peashooter whose peas are on fire
    case SeedType::SEED_ROOTED_PUMPKIN:     return SeedType::SEED_PUMPKINSHELL; // v4.25: a Pumpkin with roots
    case SeedType::SEED_SOLAR_PEA:          return SeedType::SEED_PEASHOOTER;   // v4.01: a god with a beam instead of peas
    case SeedType::SEED_CHRONO_ORB:         return SeedType::SEED_INSTANT_COFFEE; // v4.21: used up like a Coffee Bean
    case SeedType::SEED_CHRONO_PEA:         return SeedType::SEED_PEASHOOTER;   // v4.21: a Peashooter a Chrono Orb went on
    case SeedType::SEED_LUMOS_PEA:          return SeedType::SEED_SPLITPEA;     // v4.21: a Split Pea of chrono peas, with a beam
    case SeedType::SEED_JACK_BOX:           return SeedType::SEED_INSTANT_COFFEE; // v4.30: used up like a Coffee Bean
    case SeedType::SEED_GATLING_TURRET:     return SeedType::SEED_COBCANNON;    // v5.21: two tiles wide
    case SeedType::SEED_TITAN_CHOMPER:      return SeedType::SEED_COBCANNON;    // v5.24: him too
    case SeedType::SEED_TANK_MAW:           return SeedType::SEED_COBCANNON;    // v5.25: and him
    case SeedType::SEED_JUGGER_NUT:         return SeedType::SEED_COBCANNON;    // v5.28: and him
    case SeedType::SEED_BROOD_SHROOM:       return SeedType::SEED_COBCANNON;    // v5.34: and him
    case SeedType::SEED_PEANUT_TITAN:       // v5.38
    case SeedType::SEED_CHOMPIZILLA:
    case SeedType::SEED_JUGGERBOARD:        // v5.39
    case SeedType::SEED_FORCE_SHROOM:       // v5.40
    case SeedType::SEED_ANGLER_SHROOM:
    case SeedType::SEED_MELON_CANNON:       // v5.42
    case SeedType::SEED_MELON_TANK:
    case SeedType::SEED_GATLING_CANNON:
    case SeedType::SEED_CHOMPOMELON:
    case SeedType::SEED_BROAD_CANNON:
    case SeedType::SEED_GATLING_PUMPKIN:    // v5.58
    case SeedType::SEED_CHOMP_O_LANTERN:
    case SeedType::SEED_JUGGER_PUMPKIN:
    case SeedType::SEED_BROODKIN:
    case SeedType::SEED_PUMPKIN_CANNON:
    case SeedType::SEED_CABBAGE_PUMPKIN:    // v5.83
    case SeedType::SEED_CABBAGE_CANNON:
    case SeedType::SEED_CABBAGE_BARRAGE:
    case SeedType::SEED_CABBAGE_TANK:
    case SeedType::SEED_BROOD_CANNON:
    case SeedType::SEED_SALAD_CANNON:
    case SeedType::SEED_CABBAGE_MAW:
    case SeedType::SEED_CRYO_CANNON:
    case SeedType::SEED_BUTTER_PUMPKIN:     // v5.84
    case SeedType::SEED_KERNEL_PEA:         // v5.85
    case SeedType::SEED_KERNEL_NUT:         // v5.94
    case SeedType::SEED_KERNEL_MAW:
    case SeedType::SEED_BRUTTER_SHROOM:     // v5.97
    case SeedType::SEED_CABBAGE_KERNEL:
    case SeedType::SEED_KERNEL_CANNON:
    case SeedType::SEED_PYRO_CANNON:        return SeedType::SEED_COBCANNON;
    case SeedType::SEED_CROWN_PUMPKIN:   // v5.96
    case SeedType::SEED_ARMOR_PUMPKIN:      return SeedType::SEED_PUMPKINSHELL; // v5.45: a Pumpkin around two tiles
    case SeedType::SEED_MARIGOLD_SPROUT:    return SeedType::SEED_SPROUT;       // v5.31: the Zen Garden's Sprout, with coins
    case SeedType::SEED_GOO_SHROOM:         return SeedType::SEED_SCAREDYSHROOM; // v5.32: a Scaredy-shroom that shoots goo
    case SeedType::SEED_GOO_PEASHOOTER:     return SeedType::SEED_PEASHOOTER;   // v5.33: a Peashooter that shoots goo
    case SeedType::SEED_POPCORN_PULT:       return SeedType::SEED_KERNELPULT;   // v5.35: the cousin pults
    case SeedType::SEED_PUMPKIN_PULT:       return SeedType::SEED_CABBAGEPULT;
    case SeedType::SEED_CANTALOUPE_PULT:    return SeedType::SEED_MELONPULT;
    case SeedType::SEED_ICEBERG:            return SeedType::SEED_SPROUT;       // v5.37: just stands there until a zombie touches him
    case SeedType::SEED_ELECTRIC_CURRANT:   return SeedType::SEED_SPROUT;       // v5.56: his fences are all in ElectricCurrant.cpp
    case SeedType::SEED_ELECTRIC_PEA:       return SeedType::SEED_PEASHOOTER;   // v5.64: a Peashooter that shoots electric orbs
    case SeedType::SEED_JICAMAGICKER:       return SeedType::SEED_WALLNUT;      // v5.21: spins and goes away
    case SeedType::SEED_JACK_UMBRELLA:      return SeedType::SEED_UMBRELLA;     // v4.30: an Umbrella Leaf a Jack in the Box went on
    case SeedType::SEED_APPLEJACK_SHOOTER:  return SeedType::SEED_PEASHOOTER;   // v2.64: just a Peashooter   // v2.32: not Jurassic, but built the same way
    default:                                return SeedType::SEED_NONE;
    }
}

bool Primal_Is(const Plant* thePlant, SeedType theSpecial)
{
    return thePlant && thePlant->mMegaFusion == theSpecial && thePlant->mSeedType == Primal_BaseSeed(theSpecial);
}

void Primal_Setup(Plant* thePlant)
{
    if (Primal_Is(thePlant, SeedType::SEED_WATER_POT))
    {
        // v3.17 (Bubba): the Water Pot uses the Zen Garden's sea plant pot art
        if (Reanimation* aPotReanim = thePlant->mApp->ReanimationTryToGet(thePlant->mBodyReanimID))
            aPotReanim->SetFramesForLayer("anim_waterplants");
    }
    if (Primal_Is(thePlant, SeedType::SEED_SCYLLA))
    {
        thePlant->mPlantHealth = 1500;   // v3.67: a big plant (a guess)
        // v3.68 (Bubba: "he only shoots 1"): she's made as a Cattail, so she had the Cattail's 150-tick rate, not her own 12
        thePlant->mLaunchRate = 12;
        thePlant->mLaunchCounter = Sexy::Rand(12) + 1;
    }
    if (Primal_Is(thePlant, SeedType::SEED_ROOTED_PUMPKIN))
        thePlant->mPlantHealth = thePlant->mPlantMaxHealth = 8000;   // v4.25 (Bubba): "it has tall nut hp"
    if (BloomORang_Is(thePlant))
        thePlant->mLaunchRate = BLOOM_LAUNCH_RATE;   // v4.51 (made as a Peashooter, she had its 150)
    if (BowlingBulb_Any(thePlant))
        thePlant->mLaunchRate = BowlingBulb_Is(thePlant) ? BOWLING_LAUNCH_RATE : MEGA_BOWLING_LAUNCH_RATE;   // v4.66, v4.68
    if (VoltShroom_Is(thePlant))
        thePlant->mLaunchRate = 50;   // v4.63 (made as a Fume-shroom, he had its 150)
    if (BirdFeeder_Is(thePlant))
        thePlant->mPlantHealth = thePlant->mPlantMaxHealth = BIRD_FEEDER_HEALTH;   // v4.62
    if (GatlingTurret_Is(thePlant))
        GatlingTurret_Setup(thePlant);   // v5.21
    if (TitanChomper_Is(thePlant))
        TitanChomper_Setup(thePlant);    // v5.24
    if (TankMaw_Is(thePlant))
        TankMaw_Setup(thePlant);         // v5.25
    if (BroodShroom_Is(thePlant))
        BroodShroom_Setup(thePlant);     // v5.34
    if (JuggerNut_Is(thePlant))
        JuggerNut_Setup(thePlant);       // v5.28
    if (ArmorPumpkin_Is(thePlant))
        ArmorPumpkin_Setup(thePlant);    // v5.45
    if (NutTitans_Is(thePlant))
        NutTitans_Setup(thePlant);       // v5.38
    if (ShroomTitans_Is(thePlant))
        ShroomTitans_Setup(thePlant);    // v5.40
    if (ArmorTitans_Is(thePlant))
        ArmorTitans_Setup(thePlant);     // v5.58
    else if (CabbageCannon_Any(thePlant))
        CabbageCannon_Setup(thePlant);   // v5.83 (the Salad Cannon is a MelonCannon_Any too)
    else if (MelonCannon_Any(thePlant))
        MelonCannon_Setup(thePlant);     // v5.42
    if (CobTitans_Is(thePlant))
        CobTitans_Setup(thePlant);       // v5.83
    if (KernelPea_Is(thePlant))
        GatlingTurret_Setup(thePlant);   // v5.85
    if (KernelNut_Is(thePlant) || KernelMaw_Is(thePlant) || BrutterShroom_Is(thePlant))
        KernelTitans_Setup(thePlant);    // v5.94
    if (MarigoldSprout_Is(thePlant))
        MarigoldSprout_Setup(thePlant);  // v5.31
    if (Jicamagicker_Is(thePlant))
        Jicamagicker_Setup(thePlant);    // v5.21
    if (CousinPults_Kind(thePlant) == COUSIN_CANTALOUPE)
        thePlant->mLaunchRate = CANTALOUPE_LAUNCH_RATE;   // v5.35 (made as a Melon-pult, he had its 300)
    if (CopperReed_Is(thePlant))
        CopperReed_Setup(thePlant);   // v5.11
    if (ElectricCurrant_Is(thePlant))
        ElectricCurrant_Setup(thePlant);   // v5.56
    if (ElectricPea_Is(thePlant))
        thePlant->mLaunchRate = ELECTRIC_PEA_LAUNCH_RATE;   // v5.64 (made as a Peashooter, he had its 150)
    if (ChardGuard_Is(thePlant))
        thePlant->mPlantHealth = thePlant->mPlantMaxHealth = CHARD_HEALTH;   // v4.39 (Bubba)
    if (Primal_Is(thePlant, SeedType::SEED_PRIMAL_POTATOMINE) && thePlant->IsInPlay())
        thePlant->mStateCountdown = 500;   // 5 seconds instead of 15
}

// Danny: the Perfume-shroom hypnotizes every zombie and dinosaur in its lane, then it's used up
void Primal_Planted(Plant* thePlant)
{
    if (!Primal_Is(thePlant, SeedType::SEED_PERFUME_SHROOM) || thePlant->mBoard == nullptr || !thePlant->IsOnBoard())
        return;
    Board* aBoard = thePlant->mBoard;
    for (Zombie* aZombie : aBoard->mZombies)
    {
        if (aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mMindControlled || aZombie->mRow != thePlant->mRow)
            continue;
        if (aZombie->mZombieType == ZombieType::ZOMBIE_BOSS || aZombie->mSkyDragon)
            continue;
        aZombie->StartMindControlled();
    }
    DinoMarsh_HypnoLane(aBoard, thePlant->mRow);
    thePlant->mApp->PlaySample(SOUND_MINDCONTROLLED);
    thePlant->mApp->AddPvzpParticle(thePlant->mX + 40, thePlant->mY + 40, thePlant->mRenderOrder + 1, ParticleEffect::PARTICLE_FUMECLOUD);
    thePlant->Die();
}

bool Primal_SeedTint(SeedType theSeedType, Color& theColor)
{
    if (theSeedType == SeedType::SEED_CORNUCOPIA_PULT || theSeedType == SeedType::SEED_APPLEJACK_SHOOTER)
        return false;   // v2.32: drawn as Bubba's picture, no tint
    if (theSeedType == SeedType::SEED_ROOTED_PUMPKIN)
    {
        theColor = Color(205, 150, 100);   // v4.25: earthy, rooted (no picture, a guess)
        return true;
    }
    if (theSeedType == SeedType::SEED_MARIGOLD_SPROUT || theSeedType == SeedType::SEED_COCOON_SHROOM || theSeedType == SeedType::SEED_SPORE_SHOOTER || theSeedType == SeedType::SEED_STAR_SHROOM ||
        theSeedType == SeedType::SEED_MORTAR_ZAPPER || theSeedType == SeedType::SEED_BLOVEPEATER || theSeedType == SeedType::SEED_COPPER_REED ||
        Titan_IsSeed(theSeedType) || theSeedType == SeedType::SEED_JICAMAGICKER)
        return false;   // v4.93, v4.87, v4.77: Bubba's pictures
    if (theSeedType == SeedType::SEED_PERFUME_SHROOM)
    {
        theColor = Color(255, 150, 225);   // perfume pink
        return true;
    }
    if (theSeedType == SeedType::SEED_LEAF_MASK || theSeedType == SeedType::SEED_ELECTRIC_CATTAIL || theSeedType == SeedType::SEED_GIGA_CATTAIL || theSeedType == SeedType::SEED_SCYLLA ||
        theSeedType == SeedType::SEED_MOON_BATH_SHROOM || theSeedType == SeedType::SEED_SEASHOOTER || theSeedType == SeedType::SEED_BEESHOOTER ||
        theSeedType == SeedType::SEED_CHARD_GUARD || theSeedType == SeedType::SEED_BONK_CHOY || theSeedType == SeedType::SEED_LUME_SHROOM)   // v3.56, v3.57, v4.36, v4.39, v4.43, v4.46
        return false;   // v3.21: drawn as Bubba's leaf (v3.24: and his Electric Cattail)
    if (theSeedType == SeedType::SEED_BLOOM_O_RANG || theSeedType == SeedType::SEED_PULT_SHROOM || theSeedType == SeedType::SEED_MORTAR_SHROOM ||
        theSeedType == SeedType::SEED_BLOOD_ORANGE || theSeedType == SeedType::SEED_LIGHTNING_REED || theSeedType == SeedType::SEED_BIRD_FEEDER || theSeedType == SeedType::SEED_VOLT_SHROOM ||
        theSeedType == SeedType::SEED_UNROOTED_SHROOM || theSeedType == SeedType::SEED_ZAPTAIL || theSeedType == SeedType::SEED_BOWLING_BULB || theSeedType == SeedType::SEED_MEGA_BOWLING_BULB)
        return false;   // v4.51, v4.55, v4.56: Bubba's pictures
    if (theSeedType == SeedType::SEED_ACID_SHROOM)
    {
        theColor = Color(150, 255, 90);    // v5.09: acid green, for builds without his picture
        return AcidShroom_Art() == nullptr;
    }
    if (theSeedType == SeedType::SEED_GOO_SHROOM || theSeedType == SeedType::SEED_GOO_PEASHOOTER ||
        theSeedType == SeedType::SEED_POPCORN_PULT || theSeedType == SeedType::SEED_PUMPKIN_PULT || theSeedType == SeedType::SEED_CANTALOUPE_PULT || theSeedType == SeedType::SEED_ICEBERG || theSeedType == SeedType::SEED_ELECTRIC_CURRANT || theSeedType == SeedType::SEED_ELECTRIC_PEA)
        return false;   // v5.32: Bubba's picture
    if (theSeedType == SeedType::SEED_MEGA_MAGNET)
    {
        theColor = Color(255, 165, 150);   // v4.63: redder than a Magnet-shroom, until there is a picture
        return true;
    }
    if (theSeedType == SeedType::SEED_MEGA_JALAPENO)
        return false;   // v4.48: bigger, with fire behind him
    if (theSeedType == SeedType::SEED_WATER_POT)
        return false;   // v3.17: drawn as the Zen Garden's water-plant pot, no tint
    if (theSeedType == SeedType::SEED_METAL_POT || theSeedType == SeedType::SEED_GLUE_LILY)
        return false;   // v3.64: Bubba's pictures (the steel bowl; butter over a Lily Pad), no tint
    if (theSeedType == SeedType::SEED_CHRONO_ORB || theSeedType == SeedType::SEED_CHRONO_PEA)
    {
        theColor = Color(170, 225, 255);   // v4.21: pale chrono blue (the Chrono Pea is a picture when it has one)
        return true;
    }
    if (theSeedType == SeedType::SEED_LUMOS_PEA)
    {
        theColor = Color(255, 225, 90);    // v4.21: gold
        return true;
    }
    if (theSeedType == SeedType::SEED_JACK_BOX || theSeedType == SeedType::SEED_JACK_UMBRELLA)
    {
        theColor = Color(255, 190, 210);   // v4.30: a Jack-in-the-Box pinkish red (a guess; the leaf also gets a balloon)
        return true;
    }
    if (theSeedType == SeedType::SEED_SOLAR_PEA)
        return false;   // v4.01: Bubba's picture
    if (theSeedType == SeedType::SEED_FIRE_PEA)
        return false;   // v4.03: Bubba's picture (v4.01-4.02 were a fiery orange tint)
    if (theSeedType == SeedType::SEED_EARTH_PAD)
    {
        theColor = Color(165, 115, 65);   // v3.10: earthy brown
        return true;
    }
    if (theSeedType == SeedType::SEED_MEGA_CHOMPER)
    {
        theColor = Color(150, 110, 200);   // dark purple
        return true;
    }
    if (Primal_BaseSeed(theSeedType) != SeedType::SEED_NONE)
    {
        theColor = Color(225, 165, 105);  // old, sun-baked amber
        return true;
    }
    return false;
}

bool Primal_Tint(const Plant* thePlant, Color& theColor)
{
    if (thePlant == nullptr || Primal_BaseSeed(thePlant->mMegaFusion) != thePlant->mSeedType)
        return false;
    return Primal_SeedTint(thePlant->mMegaFusion, theColor);
}

// v2.32: what the Cornucopia-pult lobs, commonest first: kernel, cabbage, butter, frozen lettuce, melon, winter melon
ProjectileType Cornucopia_PickShot(bool& theLettuce)
{
    theLettuce = false;
    int aRoll = Sexy::Rand(100);
    if (aRoll < 30) return ProjectileType::PROJECTILE_KERNEL;
    if (aRoll < 55) return ProjectileType::PROJECTILE_CABBAGE;
    if (aRoll < 70) return ProjectileType::PROJECTILE_BUTTER;
    if (aRoll < 82) { theLettuce = true; return ProjectileType::PROJECTILE_CABBAGE; }   // the Coldslaw-pult's icy cabbage
    if (aRoll < 92) return ProjectileType::PROJECTILE_MELON;
    return ProjectileType::PROJECTILE_WINTERMELON;
}

// v3.70 (Bubba): "in deep sea every 25 shots a sea shroom packet is placed in a free tile". In the Deep Sea (or on a
// Sea tile) every SCYLLA_SEA_SHROOM_SHOTS spores, a Sea-shroom seed packet pops up on a random tile a Sea-shroom could go.
// Her shots are counted in mElecShots, which she doesn't use otherwise (saved).
static void ScyllaSeaShroomDrop(Plant* thePlant)
{
    Board* aBoard = thePlant->mBoard;
    if (aBoard == nullptr || !thePlant->IsOnBoard() || !DeepSea_PlantInSea(thePlant))
        return;
    if (++thePlant->mElecShots % SCYLLA_SEA_SHROOM_SHOTS != 0)
        return;
    int aFree[MAX_GRID_SIZE_X * MAX_GRID_SIZE_Y][2];
    int aCount = 0;
    for (int x = 0; x < MAX_GRID_SIZE_X; x++)
        for (int y = 0; y < MAX_GRID_SIZE_Y; y++)
            if (aBoard->CanPlantAt(x, y, SeedType::SEED_SEASHROOM) == PlantingReason::PLANTING_OK &&
                !Primal_GigaFeedTarget(aBoard, x, y, SeedType::SEED_SEASHROOM))   // v3.75: a free water tile, not food for a Scylla / Giga Cattail
            {
                aFree[aCount][0] = x;
                aFree[aCount][1] = y;
                aCount++;
            }
    // v3.75 (Bubba: "i said plant, not give a seed packet"): a real Sea-shroom is planted there (none if no tile is free)
    if (aCount == 0)
        return;
    int k = Sexy::Rand(aCount);
    if (Plant* aShroom = aBoard->AddPlant(aFree[k][0], aFree[k][1], SeedType::SEED_SEASHROOM, SeedType::SEED_NONE))
        aBoard->DoPlantingEffects(aFree[k][0], aFree[k][1], aShroom);
}

void Primal_OnFire(Plant* thePlant, Projectile* theProjectile)
{
    if (theProjectile != nullptr && CousinPults_Kind(thePlant) != COUSIN_NONE)
    {
        CousinPults_OnFire(thePlant, theProjectile);   // v5.35
        return;
    }
    if (theProjectile != nullptr && (GooShroom_Is(thePlant) || GooPeashooter_Is(thePlant)))
    {
        theProjectile->mGoo = true;   // v5.32
        theProjectile->mHitsTiny = GooShroom_Is(thePlant);   // v5.68: his mouth is low, the Goo Peashooter's is as high as any Peashooter's
        return;
    }
    if (theProjectile != nullptr && ElectricPea_Is(thePlant))
    {
        ElectricPea_Shot(theProjectile);   // v5.64
        return;
    }
    if (theProjectile != nullptr && (Primal_Is(thePlant, SeedType::SEED_CHRONO_PEA) || Primal_Is(thePlant, SeedType::SEED_LUMOS_PEA)))
    {
        Chrono_PeaShot(theProjectile);   // v4.21: chrono peas
        return;
    }
    if (theProjectile != nullptr && Primal_Is(thePlant, SeedType::SEED_FIRE_PEA) && !Gods_IsWet(thePlant))   // v4.25: a wet Fire Pea shoots plain peas
    {
        Gods_FirePeaShot(thePlant, theProjectile);   // v4.01: fire peas
        return;
    }
    if (theProjectile != nullptr && Primal_Is(thePlant, SeedType::SEED_APPLEJACK_SHOOTER) && theProjectile->mProjectileType == ProjectileType::PROJECTILE_PEA)
    {
        theProjectile->mCereal = Sexy::Rand(2) + 1;   // v2.64: an orange or a green ring, otherwise a normal pea
        return;
    }
    if (theProjectile != nullptr && Primal_Is(thePlant, SeedType::SEED_SCYLLA))
    {
        // v3.67: Scylla Leviathan's shots are spores (a Puff-shroom's, 20 each) that still home in like Cattail spikes
        theProjectile->mProjectileType = ProjectileType::PROJECTILE_PUFF;
        // v3.69 (Bubba): what's fused into her changes the spores (numbers are guesses)
        theProjectile->mScyllaFx = thePlant->mScyllaFuse;
        if (thePlant->mKraken)
            return;   // v3.79: a Kraken-shroom's Doom spores look and fly the same, without the extra damage
        ScyllaSeaShroomDrop(thePlant);   // v3.70
        if (thePlant->mScyllaFuse == SCYLLA_FUSE_FIRE)
            theProjectile->mDamageMult = std::max(theProjectile->mDamageMult, 1) * SCYLLA_FIRE_MULT;
        else if (thePlant->mScyllaFuse == SCYLLA_FUSE_DOOM)
            theProjectile->mDamageMult = std::max(theProjectile->mDamageMult, 1) * SCYLLA_DOOM_MULT;
        return;
    }
    if (theProjectile != nullptr && (Primal_Is(thePlant, SeedType::SEED_ELECTRIC_CATTAIL) || Primal_Is(thePlant, SeedType::SEED_GIGA_CATTAIL)))   // v3.28: the Giga too
    {
        // v3.24: every 5th shot a spike missile (4x damage, paralyzes 3 s), else every 3rd spike paralyzes 2 s
        Plant* aPlant = const_cast<Plant*>(thePlant);
        aPlant->mElecShots++;
        if (aPlant->mElecShots % 5 == 0)
        {
            theProjectile->mElectric = 2;
            theProjectile->mDamageMult = std::max(theProjectile->mDamageMult, 1) * 4;
        }
        else if (aPlant->mElecShots % 3 == 0)
            theProjectile->mElectric = 1;
        return;
    }
    if (theProjectile != nullptr && BowlingBulb_Any(thePlant))
    {
        BowlingBulb_Shot(thePlant, theProjectile);   // v4.66
        return;
    }
    if (theProjectile != nullptr && BloomORang_Is(thePlant))
    {
        BloomORang_Shot(thePlant, theProjectile);   // v4.51
        return;
    }
    if (theProjectile != nullptr && Primal_Is(thePlant, SeedType::SEED_BEESHOOTER))
    {
        Forest_BeeShot(thePlant, theProjectile);   // v4.36
        return;
    }
    if (theProjectile != nullptr && Primal_Is(thePlant, SeedType::SEED_SEASHOOTER))
    {
        // v3.57 (Bubba): "in water he shoots extra peas in a v shape": on a water square (or a Sea tile) two more peas
        // fly out at 20 degrees up and down from the straight one
        Board* aBoard = thePlant->mBoard;
        if (aBoard == nullptr || theProjectile->mProjectileType != ProjectileType::PROJECTILE_PEA ||
            theProjectile->mMotionType != ProjectileMotion::MOTION_STRAIGHT)
            return;
        if (!aBoard->IsPoolSquare(thePlant->mPlantCol, thePlant->mRow) && !DeepSea_PlantInSea(const_cast<Plant*>(thePlant)))
            return;
        static constexpr float kSpeed = 3.33f;
        static constexpr float kAngle = 20.0f;
        for (int aSide = -1; aSide <= 1; aSide += 2)
        {
            Projectile* aPea = aBoard->AddProjectile(static_cast<int>(theProjectile->mPosX), static_cast<int>(theProjectile->mPosY), theProjectile->mRenderOrder, thePlant->mRow, ProjectileType::PROJECTILE_PEA);
            aPea->mDamageRangeFlags = theProjectile->mDamageRangeFlags;
            aPea->mMotionType = ProjectileMotion::MOTION_STAR;
            aPea->mVelX = cos(DEG_TO_RAD(kAngle)) * kSpeed;
            aPea->mVelY = sin(DEG_TO_RAD(kAngle)) * kSpeed * aSide;
        }
        return;
    }
    if (theProjectile == nullptr || !Primal_Is(thePlant, SeedType::SEED_PRIMAL_PEASHOOTER))
        return;
    theProjectile->mKnockback = true;
    theProjectile->mShortKnockback = true;   // PvZ 1.5 v1.96: every pea, but only a small push
    theProjectile->mDamageMult = std::max(theProjectile->mDamageMult, 1) * 2;
}

bool Primal_BigSun(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_PRIMAL_SUNFLOWER);
}

int Primal_ChomperDigestTime(const Plant* thePlant, int theNormal)
{
    return Primal_Is(thePlant, SeedType::SEED_MEGA_CHOMPER) ? theNormal / 4 : theNormal;
}

int Primal_ChomperBiteDamage(const Plant* thePlant, int theNormal)
{
    return Primal_Is(thePlant, SeedType::SEED_MEGA_CHOMPER) ? theNormal * 10 : theNormal;
}

int Primal_PotatoRadius(const Plant* thePlant, int theNormal)
{
    return Primal_Is(thePlant, SeedType::SEED_PRIMAL_POTATOMINE) ? theNormal * 3 / 2 : theNormal;
}

void Primal_PotatoBlown(Plant* thePlant)
{
    if (!Primal_Is(thePlant, SeedType::SEED_PRIMAL_POTATOMINE) || thePlant->mBoard == nullptr || !thePlant->IsOnBoard())
        return;
    Board* aBoard = thePlant->mBoard;
    if (aBoard->CanPlantAt(thePlant->mPlantCol, thePlant->mRow, SeedType::SEED_POTATOMINE) == PlantingReason::PLANTING_OK)
        aBoard->AddPlant(thePlant->mPlantCol, thePlant->mRow, SeedType::SEED_POTATOMINE);
}

const char* Primal_ToolTip(SeedType theSeedType)
{
    switch (theSeedType)
    {
    case SeedType::SEED_PRIMAL_SUNFLOWER:   return "Makes big suns worth 50";
    case SeedType::SEED_PRIMAL_PEASHOOTER:  return "Heavy peas that do double damage\nand nudge zombies back";
    case SeedType::SEED_PRIMAL_POTATOMINE:  return "Arms fast, blows up bigger, and a new\nPotato Mine pops up where it blew";
    case SeedType::SEED_PERFUME_SHROOM:     return "Hypnotizes every zombie and\ndinosaur in its lane";
    case SeedType::SEED_MEGA_CHOMPER:       return "Chews 4 times as fast, and bites\nGargantuars for huge damage";
    default:                                return nullptr;
    }
}

// ---- v3.28 (Bubba): the Giga Cattail, won by beating Deep Sea 5 --------------------------------------------------------
// "an electric cattail that can be fed lily pads or seashrooms to get buffed, these stack and lily pad buffs a bit more".
// Planting a Lily Pad or a Sea-shroom on her is used up as food (Board::AddPlant). Each Lily Pad: shoots
// GIGA_LILY_SPEED faster and +GIGA_LILY_HEALTH health; each Sea-shroom a bit less. Speed is capped at 3x. (Numbers are guesses.)
static constexpr float GIGA_LILY_SPEED = 0.15f, GIGA_SHROOM_SPEED = 0.10f;
static constexpr int   GIGA_LILY_HEALTH = 200, GIGA_SHROOM_HEALTH = 100;

bool Primal_IsScyllaFuse(SeedType theSeedType)
{
    // v3.69: Ice-shroom, Jalapeno, Doom-shroom; v3.76: Tangle Kelp and Cattail too
    return theSeedType == SeedType::SEED_ICESHROOM || theSeedType == SeedType::SEED_JALAPENO || theSeedType == SeedType::SEED_DOOMSHROOM ||
        theSeedType == SeedType::SEED_TANGLEKELP || theSeedType == SeedType::SEED_CATTAIL;
}

// What a Scylla (fusions, Lily Pads, Sea-shrooms) or a Giga Cattail (Lily Pads, Sea-shrooms, Cattails) takes
static bool GigaTakes(const Plant* thePlant, SeedType theSeedType)
{
    if (Primal_Is(thePlant, SeedType::SEED_SCYLLA))
    {
        if (thePlant->mKraken)
            return false;   // v3.79: a Kraken-shroom takes nothing
        return Primal_IsScyllaFuse(theSeedType) || theSeedType == SeedType::SEED_LILYPAD || theSeedType == SeedType::SEED_SEASHROOM ||
            theSeedType == SeedType::SEED_SCYLLA;   // v3.79 (Bubba): Scylla on Scylla makes 3 Kraken-shrooms
    }
    if (Primal_Is(thePlant, SeedType::SEED_GIGA_CATTAIL))
        return theSeedType == SeedType::SEED_LILYPAD || theSeedType == SeedType::SEED_SEASHROOM || theSeedType == SeedType::SEED_CATTAIL ||
            theSeedType == SeedType::SEED_ELECTRIC_CATTAIL || theSeedType == SeedType::SEED_GIGA_CATTAIL;   // v3.31 (Bubba): Cattails are food too
    return false;
}

bool Primal_GigaTakes(const Plant* thePlant, SeedType theSeedType)
{
    return thePlant != nullptr && !thePlant->mDead && thePlant->mOnBungeeState != PlantOnBungeeState::GETTING_GRABBED_BY_BUNGEE && GigaTakes(thePlant, theSeedType);
}

Plant* Primal_GigaFeedTarget(Board* theBoard, int theGridX, int theGridY, SeedType theSeedType)
{
    if (theBoard == nullptr || !Primal_IsGigaFood(theSeedType))
        return nullptr;
    // v3.73 (Bubba: "i clicked on her and it said plant a lilly pad first"): look for her by her own tile, not by
    // GetTopPlantAt's "normal plant" slot, so nothing else on the tile can hide her
    for (Plant* aP : theBoard->mPlants)
    {
        if (aP->mDead || aP->mPlantCol != theGridX || aP->mRow != theGridY)
            continue;
        if (Primal_GigaTakes(aP, theSeedType))
            return aP;
    }
    return nullptr;
}

bool Primal_IsGigaFood(SeedType theSeedType)
{
    return Primal_IsScyllaFuse(theSeedType) || theSeedType == SeedType::SEED_SCYLLA ||   // v3.79
        theSeedType == SeedType::SEED_LILYPAD || theSeedType == SeedType::SEED_SEASHROOM || theSeedType == SeedType::SEED_CATTAIL ||
        theSeedType == SeedType::SEED_ELECTRIC_CATTAIL || theSeedType == SeedType::SEED_GIGA_CATTAIL;
}

// v3.73: the Scylla / Giga Cattail whose picture is under the mouse and who would take this seed (food or a fusion)
Plant* Primal_GigaFeedAtPixel(Board* theBoard, int theX, int theY, SeedType theSeedType)
{
    if (theBoard == nullptr || !Primal_IsGigaFood(theSeedType))
        return nullptr;
    for (Plant* aP : theBoard->mPlants)
    {
        if (aP->mDead || (!Primal_Is(aP, SeedType::SEED_SCYLLA) && !Primal_Is(aP, SeedType::SEED_GIGA_CATTAIL)))
            continue;
        if (theX >= aP->mX - 15 && theX < aP->mX + 95 && theY >= aP->mY - 40 && theY < aP->mY + 100 &&
            Primal_GigaFeedTarget(theBoard, aP->mPlantCol, aP->mRow, theSeedType) == aP)
            return aP;
    }
    return nullptr;
}

// ---- v3.79 (Bubba): Kraken-shrooms ------------------------------------------------------------------------------------
// "fusing sl with itself gives you 3 karen shroom that just are just his doom shroom fusion but with not the more damage,
// and if you fuse them again he gets boosted". A Kraken-shroom is a small Scylla (mKraken) with the Doom spores (slow, big)
// but normal damage, KRAKEN_HEALTH health, that takes no food or fusions. The 3 are planted on the free water tiles
// nearest her (on a Lily Pad, a free one if the tile has none). Moving one onto a Scylla with the Glove fuses it into her:
// she gets KRAKEN_BOOST_SHROOMS Sea-shrooms' worth of speed and health.
bool Primal_IsKraken(const Plant* thePlant)
{
    return thePlant != nullptr && thePlant->mKraken != 0 && Primal_Is(thePlant, SeedType::SEED_SCYLLA);
}

static void MakeKrakens(Plant* theScylla)
{
    Board* aBoard = theScylla->mBoard;
    if (aBoard == nullptr)
        return;
    struct Spot { int x, y, d; bool lily; };
    std::vector<Spot> aSpots;
    for (int x = 0; x < MAX_GRID_SIZE_X; x++)
        for (int y = 0; y < MAX_GRID_SIZE_Y; y++)
        {
            if (x == theScylla->mPlantCol && y == theScylla->mRow)
                continue;
            int d = abs(x - theScylla->mPlantCol) + abs(y - theScylla->mRow);
            if (aBoard->CanPlantAt(x, y, SeedType::SEED_SCYLLA) == PlantingReason::PLANTING_OK)
                aSpots.push_back({ x, y, d, false });   // an empty Lily Pad there already
            else if (aBoard->CanPlantAt(x, y, SeedType::SEED_LILYPAD) == PlantingReason::PLANTING_OK)
                aSpots.push_back({ x, y, d + 1, true });   // open water: a free Lily Pad first
        }
    std::stable_sort(aSpots.begin(), aSpots.end(), [](const Spot& a, const Spot& b) { return a.d < b.d; });
    int aMade = 0;
    for (const Spot& s : aSpots)
    {
        if (aMade >= KRAKEN_COUNT)
            break;
        if (s.lily && aBoard->AddPlant(s.x, s.y, SeedType::SEED_LILYPAD, SeedType::SEED_NONE) == nullptr)
            continue;
        if (aBoard->CanPlantAt(s.x, s.y, SeedType::SEED_SCYLLA) != PlantingReason::PLANTING_OK)
            continue;
        Plant* aK = aBoard->AddPlant(s.x, s.y, SeedType::SEED_SCYLLA, SeedType::SEED_NONE);
        if (aK == nullptr || !Primal_Is(aK, SeedType::SEED_SCYLLA))
            continue;
        aK->mKraken = 1;
        aK->mScyllaFuse = SCYLLA_FUSE_DOOM;
        aK->mPlantHealth = aK->mPlantMaxHealth = KRAKEN_HEALTH;
        aMade++;
    }
    if (aMade == 0)
        aBoard->DisplayAdvice("No free water for Kraken-shrooms", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    theScylla->mEatenFlashCountdown = std::max(theScylla->mEatenFlashCountdown, 60);
    theScylla->mApp->AddPvzpParticle(theScylla->mX + 40, theScylla->mY + 40, RenderLayer::RENDER_LAYER_TOP, ParticleEffect::PARTICLE_POWIE);
    theScylla->mApp->PlayFoley(FoleyType::FOLEY_ZOMBIE_ENTERING_WATER);
    theScylla->mApp->PlaySample(Sexy::SOUND_PLANTGROW);
}

bool Primal_KrakenFuse(Board* theBoard, Plant* theKraken, int theX, int theY)
{
    if (theBoard == nullptr || !Primal_IsKraken(theKraken))
        return false;
    Plant* aScylla = nullptr;
    for (Plant* aP : theBoard->mPlants)
    {
        if (aP->mDead || aP == theKraken || !Primal_Is(aP, SeedType::SEED_SCYLLA) || aP->mKraken)
            continue;
        if (theX >= aP->mX - 15 && theX < aP->mX + 95 && theY >= aP->mY - 40 && theY < aP->mY + 100)
        {
            aScylla = aP;
            break;
        }
    }
    if (aScylla == nullptr)
        return false;
    aScylla->mGigaShroom += KRAKEN_BOOST_SHROOMS;
    aScylla->mPlantMaxHealth += GIGA_SHROOM_HEALTH * KRAKEN_BOOST_SHROOMS;
    aScylla->mPlantHealth += GIGA_SHROOM_HEALTH * KRAKEN_BOOST_SHROOMS;
    aScylla->mEatenFlashCountdown = std::max(aScylla->mEatenFlashCountdown, 90);
    theBoard->mApp->AddPvzpParticle(aScylla->mX + 40, aScylla->mY + 40, RenderLayer::RENDER_LAYER_TOP, ParticleEffect::PARTICLE_POWIE);
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_CHOMP);
    theBoard->mApp->PlaySample(Sexy::SOUND_PLANTGROW);
    theKraken->Die();
    return true;
}

void Primal_GigaFeed(Plant* thePlant, SeedType theSeedType)
{
    if (theSeedType == SeedType::SEED_SCYLLA && Primal_Is(thePlant, SeedType::SEED_SCYLLA))
    {
        MakeKrakens(thePlant);   // v3.79
        return;
    }
    if (Primal_Is(thePlant, SeedType::SEED_SCYLLA) && Primal_IsScyllaFuse(theSeedType))
    {
        // v3.69 (Bubba): a fusion, not food. One at a time; a new one replaces the old.
        thePlant->mScyllaFuse = theSeedType == SeedType::SEED_ICESHROOM ? SCYLLA_FUSE_ICE : theSeedType == SeedType::SEED_JALAPENO ? SCYLLA_FUSE_FIRE :
            theSeedType == SeedType::SEED_DOOMSHROOM ? SCYLLA_FUSE_DOOM : theSeedType == SeedType::SEED_TANGLEKELP ? SCYLLA_FUSE_KELP : SCYLLA_FUSE_PIERCE;
        thePlant->mEatenFlashCountdown = std::max(thePlant->mEatenFlashCountdown, 60);
        thePlant->mApp->AddPvzpParticle(thePlant->mX + 40, thePlant->mY + 40, RenderLayer::RENDER_LAYER_TOP,
            thePlant->mScyllaFuse == SCYLLA_FUSE_KELP ? ParticleEffect::PARTICLE_PLANTING_POOL : ParticleEffect::PARTICLE_POWIE);
        FoleyType aFoley = thePlant->mScyllaFuse == SCYLLA_FUSE_ICE ? FoleyType::FOLEY_FROZEN : thePlant->mScyllaFuse == SCYLLA_FUSE_FIRE ? FoleyType::FOLEY_JALAPENO_IGNITE :
            thePlant->mScyllaFuse == SCYLLA_FUSE_DOOM ? FoleyType::FOLEY_EXPLOSION : thePlant->mScyllaFuse == SCYLLA_FUSE_KELP ? FoleyType::FOLEY_ZOMBIE_ENTERING_WATER : FoleyType::FOLEY_THROW;
        thePlant->mApp->PlayFoley(aFoley);
        thePlant->mApp->PlaySample(Sexy::SOUND_PLANTGROW);
        return;
    }
    int aHealth;
    if (theSeedType == SeedType::SEED_LILYPAD)
    {
        thePlant->mGigaLily++;
        aHealth = GIGA_LILY_HEALTH;
    }
    else if (theSeedType == SeedType::SEED_SEASHROOM)
    {
        thePlant->mGigaShroom++;
        aHealth = GIGA_SHROOM_HEALTH;
    }
    else
    {
        // v3.31 (Bubba): "make a cattail 10 and an electric cattail 12, itself is 25" (counted in Sea-shrooms)
        int aPoints = theSeedType == SeedType::SEED_GIGA_CATTAIL ? 25 : theSeedType == SeedType::SEED_ELECTRIC_CATTAIL ? 12 : 10;
        thePlant->mGigaCattail += aPoints;
        aHealth = GIGA_SHROOM_HEALTH * aPoints;
    }
    thePlant->mPlantMaxHealth += aHealth;
    thePlant->mPlantHealth += aHealth;
    thePlant->mEatenFlashCountdown = std::max(thePlant->mEatenFlashCountdown, 60);
    thePlant->mApp->AddPvzpParticle(thePlant->mX + 40, thePlant->mY + 40, RenderLayer::RENDER_LAYER_TOP, ParticleEffect::PARTICLE_PLANTING_POOL);   // v3.30
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_CHOMP);
    thePlant->mApp->PlaySample(Sexy::SOUND_PLANTGROW);
}

static float GigaSpeed(const Plant* thePlant)
{
    return std::min(3.0f, 1.0f + thePlant->mGigaLily * GIGA_LILY_SPEED + (thePlant->mGigaShroom + thePlant->mGigaCattail) * GIGA_SHROOM_SPEED);
}

static int GigaFood(const Plant* thePlant)
{
    return thePlant->mGigaLily * 2 + thePlant->mGigaShroom + thePlant->mGigaCattail;   // in Sea-shrooms (v3.31)
}

int Primal_GigaLaunch(const Plant* thePlant, int theTicks)
{
    if (!Primal_Is(thePlant, SeedType::SEED_GIGA_CATTAIL) && !Primal_Is(thePlant, SeedType::SEED_SCYLLA))
        return theTicks;
    if (thePlant->mScyllaFuse == SCYLLA_FUSE_DOOM && Primal_Is(thePlant, SeedType::SEED_SCYLLA))
        theTicks *= SCYLLA_DOOM_SLOW;   // v3.69: a Doom-shroom makes her shoot slower
    return std::max(1, static_cast<int>(theTicks / GigaSpeed(thePlant)));
}

// v3.30: a Cattail shoots 2 spikes a round; every 5 foods (a Lily Pad counts double) she shoots 1 more, up to 6
int Primal_GigaShots(const Plant* thePlant)
{
    return 2 + std::min(4, GigaFood(thePlant) / 5);
}

// v5.60: does an Electric or Giga Cattail shoot another spike of the round at this launch counter? Everything that makes
// her counter run faster has to stop at these.
bool Primal_IsSpikeMark(Plant* thePlant, int theCounter)
{
    if (!Primal_Is(thePlant, SeedType::SEED_GIGA_CATTAIL) && !Primal_Is(thePlant, SeedType::SEED_ELECTRIC_CATTAIL))
        return false;
    int aShots = Primal_GigaShots(thePlant);
    int aBase = Primal_GigaLaunch(thePlant, DeepSea_LaunchTime(thePlant, thePlant->mLaunchRate - 15));
    for (int k = 1; k < aShots; k++)
        if (theCounter == aBase * k / aShots)
            return true;
    return false;
}

// v3.30 (Bubba: "it didn't buff"): she grows with every food (up to 1.6x) and glows, so a fed one is easy to spot
// v3.52 (Bubba: "do the plant food giga cattail"): her Plant Food is a big electric burst down her lane: every zombie in
// it takes GIGA_BURST_DAMAGE (+ GIGA_BURST_PER_FOOD a point of food, up to GIGA_BURST_MAX) and is paralyzed
// GIGA_BURST_SHOCK ticks (bosses and flyers only take the damage, see DeepSea_Shock), then the Cattail's spike storm.
// The bolt is drawn for GIGA_BOLT_TICKS from her to the right edge. Numbers are guesses.
static const int GIGA_BURST_DAMAGE = 900;
static const int GIGA_BURST_PER_FOOD = 30;
static const int GIGA_BURST_MAX = 2400;
static const int GIGA_BURST_SHOCK = 400;
static const int GIGA_BOLT_TICKS = 45;
static Plant* gGigaBoltPlant = nullptr;
static int gGigaBoltStart = 0;

void Primal_GigaBurst(Plant* thePlant)
{
    Board* aBoard = thePlant->mBoard;
    if (aBoard == nullptr)
        return;
    int aDamage = std::min(GIGA_BURST_MAX, GIGA_BURST_DAMAGE + GigaFood(thePlant) * GIGA_BURST_PER_FOOD);
    std::vector<Zombie*> aHit;
    for (Zombie* aZombie : aBoard->mZombies)
    {
        if (aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mMindControlled || aZombie->mRow != thePlant->mRow)
            continue;
        if (aZombie->mPosX > LawnRight() || aZombie->mPosX + 80 < thePlant->mX - 40)
            continue;   // only from just behind her to the edge of the screen
        aHit.push_back(aZombie);
    }
    for (Zombie* aZombie : aHit)
    {
        if (aZombie->mDead || aZombie->IsDeadOrDying())
            continue;
        aZombie->TakeDamage(aDamage, 0U);
        if (!aZombie->mDead && !aZombie->IsDeadOrDying())
            DeepSea_Shock(aZombie, GIGA_BURST_SHOCK);
    }
    gGigaBoltPlant = thePlant;
    gGigaBoltStart = aBoard->mMainCounter;
    aBoard->ShakeBoard(3, -4);
    thePlant->mApp->PlaySample(Sexy::SOUND_THUNDER);
}

static void DrawGigaBolt(Plant* thePlant, Sexy::Graphics* g, float theX, float theY)
{
    if (gGigaBoltPlant != thePlant || thePlant->mBoard == nullptr)
        return;
    int aAge = thePlant->mBoard->mMainCounter - gGigaBoltStart;
    if (aAge < 0 || aAge >= GIGA_BOLT_TICKS)
    {
        gGigaBoltPlant = nullptr;
        return;
    }
    int aAlpha = 255 - aAge * 255 / GIGA_BOLT_TICKS;
    Sexy::Graphics aG(*g);
    aG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
    int aX = static_cast<int>(theX) + 50;
    int aEnd = static_cast<int>(theX) + (LawnRight() - thePlant->mX);
    int aMidY = static_cast<int>(theY) + 40;
    // a jagged bolt (it jumps every few ticks), with a wide soft glow under it
    unsigned int aSeed = static_cast<unsigned int>(gGigaBoltStart * 31 + aAge / 4 * 7);
    int aPrevX = aX, aPrevY = aMidY;
    while (aPrevX < aEnd)
    {
        aSeed = aSeed * 1103515245u + 12345u;
        int aNextX = aPrevX + 22 + static_cast<int>((aSeed >> 16) % 18);
        aSeed = aSeed * 1103515245u + 12345u;
        int aNextY = aMidY - 18 + static_cast<int>((aSeed >> 16) % 37);
        int aSteps = std::max(1, (aNextX - aPrevX) / 3);
        for (int k = 0; k <= aSteps; k++)
        {
            int px = aPrevX + (aNextX - aPrevX) * k / aSteps;
            int py = aPrevY + (aNextY - aPrevY) * k / aSteps;
            aG.SetColor(Color(255, 220, 40, aAlpha / 3));
            aG.FillRect(px - 5, py - 5, 10, 10);
            aG.SetColor(Color(255, 255, 210, aAlpha));
            aG.FillRect(px - 2, py - 2, 4, 4);
        }
        aPrevX = aNextX;
        aPrevY = aNextY;
    }
}

bool Primal_DrawGiga(Plant* thePlant, Sexy::Graphics* g, float theX, float theY)
{
    bool aScylla = Primal_Is(thePlant, SeedType::SEED_SCYLLA);   // v3.67: Scylla Leviathan is drawn the same way, glowing green
    Image* aImage = aScylla ? ModArt_Get("scylla_leviathan") : Electric_Look(thePlant, "giga_cattail");
    if (aImage == nullptr)
        return false;
    int aFood = GigaFood(thePlant);
    float aScale = std::min(aScylla ? 1.4f : 1.6f, 1.0f + aFood * (aScylla ? 0.01f : 0.015f)) * thePlant->mStreetScale;
    if (thePlant->mKraken)
        aScale = 0.6f * thePlant->mStreetScale;   // v3.79: a Kraken-shroom is a small dark purple Scylla (a guess)
    int aCounter = (thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 23 + thePlant->mRow * 41;
    float aSway = sinf(aCounter * 0.045f) * 1.5f;
    float aKick = thePlant->mShootingCounter > 0 ? -2.0f : 0.0f;
    int aW = std::max(1, static_cast<int>(aImage->GetWidth() * aScale));
    int aH = std::max(1, static_cast<int>(aImage->GetHeight() * aScale));
    // feet stay where a plain one stands (bottom middle at x+44, y+84)
    int aLeft = static_cast<int>(theX + 44.0f * thePlant->mStreetScale - aW / 2.0f + aSway + aKick);
    int aTop = static_cast<int>(theY + 84.0f * thePlant->mStreetScale - aH);

    if (aFood > 0 && !thePlant->mIsAsleep)
    {
        // an electric glow around her, brighter the more she has eaten
        int aGlow = std::min(170, 60 + aFood * 6);
        int aPulse = static_cast<int>(aGlow * (0.7f + 0.3f * sinf(aCounter * 0.12f)));
        int aPad = 4 + std::min(8, aFood / 3);
        Graphics aGlowG(*g);
        aGlowG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
        aGlowG.SetColorizeImages(true);
        aGlowG.SetColor(aScylla ? Color(90, 255, 140, aPulse) : Color(255, 230, 60, aPulse));
        aGlowG.DrawImage(aImage, aLeft - aPad, aTop - aPad, aW + aPad * 2, aH + aPad);
    }

    Graphics aG(*g);
    if (thePlant->mIsAsleep)
    {
        aG.SetColorizeImages(true);
        aG.SetColor(Color(150, 150, 170));
    }
    else if (thePlant->mSandboxHypno)
    {
        aG.SetColorizeImages(true);
        aG.SetColor(Color(235, 120, 255));
    }
    else if (thePlant->mKraken)
    {
        aG.SetColorizeImages(true);
        aG.SetColor(Color(170, 120, 230));   // v3.79
    }
    aG.DrawImage(aImage, aLeft, aTop, aW, aH);

    int aFlash = 0;
    if (thePlant->mHighlighted)
        aFlash = 196;
    else if (thePlant->mEatenFlashCountdown > 0)
        aFlash = std::clamp(thePlant->mEatenFlashCountdown * 3, 0, 255);
    if (aFlash > 0)
    {
        Graphics aFlashG(*g);
        aFlashG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
        aFlashG.SetColorizeImages(true);
        aFlashG.SetColor(Color(255, 255, 255, aFlash));
        aFlashG.DrawImage(aImage, aLeft, aTop, aW, aH);
    }
    DrawGigaBolt(thePlant, g, theX, theY);   // v3.52: her Plant Food burst
    return true;
}

void Primal_DrawGigaStacks(Plant* thePlant, Sexy::Graphics* g, float theX, float theY)
{
    if (thePlant->mScyllaFuse != 0)
    {
        // v3.69: the fusion's name above her
        static const char* kNames[] = { "", "ICE", "FIRE", "DOOM", "KELP", "PIERCE" };
        static const Sexy::Color kColors[] = { Sexy::Color(255, 255, 255), Sexy::Color(120, 210, 255), Sexy::Color(255, 130, 40), Sexy::Color(200, 110, 255),
            Sexy::Color(90, 200, 90), Sexy::Color(240, 220, 120) };
        int aFuse = std::clamp(thePlant->mScyllaFuse, 0, 5);
        const char* aName = thePlant->mKraken ? "KRAKEN" : kNames[aFuse];   // v3.79
        Sexy::Color aColor = kColors[aFuse];
        PvzpDrawString(g, aName, static_cast<int>(theX) + 40, static_cast<int>(theY) - 8, Sexy::FONT_BRIANNETOD12, aColor, DS_ALIGN_CENTER);
    }
    if (GigaFood(thePlant) == 0)
        return;
    // v3.30: a bigger label under her: Lily Pads (green), Sea-shrooms (purple), then her speed and spikes a round
    Sexy::Graphics aG(*g);
    aG.SetColorizeImages(false);
    int x = static_cast<int>(theX) - 4, y = static_cast<int>(theY) + 82;
    char aText[64];
    if (Primal_Is(thePlant, SeedType::SEED_SCYLLA))
        snprintf(aText, sizeof(aText), "x%.1f speed", GigaSpeed(thePlant));   // v3.67
    else
        snprintf(aText, sizeof(aText), "x%.1f  %d spikes", GigaSpeed(thePlant), Primal_GigaShots(thePlant));
    aG.SetColor(Sexy::Color(0, 0, 0, 170));
    aG.FillRect(x, y, 88, 30);
    aG.SetColor(Sexy::Color(70, 200, 70));
    aG.FillRect(x + 3, y + 3, 10, 10);
    PvzpDrawString(&aG, std::to_string(thePlant->mGigaLily), x + 15, y + 13, Sexy::FONT_BRIANNETOD12, Sexy::Color(255, 255, 255), DS_ALIGN_LEFT);
    aG.SetColor(Sexy::Color(170, 90, 220));
    aG.FillRect(x + 45, y + 3, 10, 10);
    PvzpDrawString(&aG, std::to_string(thePlant->mGigaShroom), x + 57, y + 13, Sexy::FONT_BRIANNETOD12, Sexy::Color(255, 255, 255), DS_ALIGN_LEFT);
    if (thePlant->mGigaCattail > 0)
    {
        // v3.31: points from Cattails (yellow), on a row above
        aG.SetColor(Sexy::Color(0, 0, 0, 170));
        aG.FillRect(x, y - 16, 88, 16);
        aG.SetColor(Sexy::Color(240, 210, 40));
        aG.FillRect(x + 3, y - 13, 10, 10);
        PvzpDrawString(&aG, "+" + std::to_string(thePlant->mGigaCattail) + " cattail", x + 15, y - 3, Sexy::FONT_BRIANNETOD12, Sexy::Color(255, 255, 255), DS_ALIGN_LEFT);
    }
    PvzpDrawString(&aG, aText, x + 3, y + 27, Sexy::FONT_BRIANNETOD12, Sexy::Color(255, 230, 60), DS_ALIGN_LEFT);
}

// ---- v3.69 (Bubba): fusing into Scylla Leviathan -----------------------------------------------------------------------
// "fusing a ice shroom with sl makes her spores freeze, jalapeno makes her do more damage and doom shroom makes her shoot
// slower but do SO MUCH DAMAGE". Ice: every spore chills, every SCYLLA_ICE_FREEZE_EVERY-th hit on a zombie freezes it.
// Fire: SCYLLA_FIRE_MULT damage and thaws. Doom: SCYLLA_DOOM_SLOW times slower, SCYLLA_DOOM_MULT damage, a little blast.
void Primal_ScyllaHit(Projectile* theProjectile, Zombie* theZombie)
{
    if (theZombie == nullptr || theZombie->IsDeadOrDying())
        return;
    if (theProjectile->mScyllaFx == SCYLLA_FUSE_ICE)
    {
        theZombie->ApplyChill(false);
        bool aBoss = theZombie->mZombieType == ZombieType::ZOMBIE_BOSS || theZombie->mSkyDragon || theZombie->mGladiantuar ||
                     theZombie->mPoseidon || theZombie->mFootball == FB_MECH || theZombie->mJurassicBully;
        static int sIceHits = 0;
        if (!aBoss && theZombie->mIceTrapCounter == 0 && ++sIceHits % SCYLLA_ICE_FREEZE_EVERY == 0)
            theZombie->HitIceTrap();
    }
    else if (theProjectile->mScyllaFx == SCYLLA_FUSE_FIRE)
        theZombie->RemoveColdEffects();
    else if (theProjectile->mScyllaFx == SCYLLA_FUSE_DOOM)
    {
        theZombie->RemoveColdEffects();
        theProjectile->mApp->AddPvzpParticle(theProjectile->mPosX + 13, theProjectile->mPosY + 13, RenderLayer::RENDER_LAYER_TOP, ParticleEffect::PARTICLE_POWIE);
    }
    else if (theProjectile->mScyllaFx == SCYLLA_FUSE_KELP)
    {
        // v3.76 (Bubba): Tangle Kelp spores: every SCYLLA_KELP_EVERY-th hit grabs the zombie and pulls it under (like a
        // Tangle Kelp, on land too). Not bosses, flyers, Gargantuars or anything already being pulled.
        static int sKelpHits = 0;
        bool aBig = theZombie->mZombieType == ZombieType::ZOMBIE_BOSS || theZombie->mSkyDragon || theZombie->mGladiantuar || theZombie->mPoseidon ||
                    theZombie->mFootball == FB_MECH || theZombie->mJurassicBully || theZombie->mZombieType == ZombieType::ZOMBIE_GARGANTUAR ||
                    theZombie->mZombieType == ZombieType::ZOMBIE_REDEYE_GARGANTUAR || theZombie->mZombieHeight != ZombieHeight::HEIGHT_ZOMBIE_NORMAL ||
                    theZombie->IsFlying() || theZombie->mKelpPull > 0;
        if (!aBig && ++sKelpHits % SCYLLA_KELP_EVERY == 0)
        {
            Reanimation* aGrab = theZombie->AddAttachedReanim(-13.0f, 15.0f, ReanimationType::REANIM_TANGLEKELP);
            if (aGrab)
            {
                aGrab->SetFramesForLayer("anim_grab");
                aGrab->mAnimRate = 24.0f;
                aGrab->mLoopType = ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD;
            }
            theZombie->PoolSplash(false);
            theZombie->DragUnder();
            theZombie->mKelpPull = SCYLLA_KELP_PULL_TICKS;   // Zombie::Update kills him when it runs out
            theProjectile->mApp->PlayFoley(FoleyType::FOLEY_ZOMBIE_ENTERING_WATER);
        }
    }
}

// v3.76 (Bubba): Cattail spores pierce: a spore goes on through up to SCYLLA_PIERCE_COUNT zombies, homing in on the next
// nearest one each time. Returns true when the spore keeps flying (no splat, no Die).
bool Primal_ScyllaPierce(Projectile* theProjectile, Zombie* theZombie)
{
    if (theProjectile->mScyllaFx != SCYLLA_FUSE_PIERCE || theProjectile->mPierced >= SCYLLA_PIERCE_COUNT - 1)
        return false;
    Board* aBoard = theProjectile->mBoard;
    theProjectile->mPierced++;
    theProjectile->mPierceLastID = aBoard->ZombieGetID(theZombie);
    Zombie* aNext = nullptr;
    float aBest = 0.0f;
    for (Zombie* aZ : aBoard->mZombies)
    {
        if (aZ->mDead || aZ == theZombie || aZ->IsDeadOrDying() || aZ->mMindControlled ||
            !aZ->EffectedByDamage(static_cast<unsigned int>(theProjectile->mDamageRangeFlags)) || aZ->mX > LawnRight())
            continue;
        float aDist = Distance2D(aZ->mPosX + 40.0f, aZ->mPosY + 60.0f, theProjectile->mPosX, theProjectile->mPosY);
        if (aNext == nullptr || aDist < aBest)
        {
            aNext = aZ;
            aBest = aDist;
        }
    }
    theProjectile->mTargetZombieID = aNext ? aBoard->ZombieGetID(aNext) : ZombieID::ZOMBIEID_NULL;
    return true;
}

// ---- v3.56 (Bubba): the Moon-bath-shroom, won by beating Deep Dark Sea 1 -------------------------------------------------
// "he gives more sun over time forever, he starts off making more sun in the sea and even more in deep dark sea".
// A Sun-shroom on water (planted like a Sea-shroom). Each sun is worth MOON_START (+ more in the sea) plus MOON_GROW for every
// sun it made before, with no cap. One coin of that value (Coin::mModSunValue), drawn bigger as it grows. Numbers are guesses.
static constexpr int MOON_START = 20, MOON_START_SEA = 30, MOON_START_DARK = 45, MOON_GROW = 5;

int Primal_MoonBathValue(const Plant* thePlant)
{
    int aStart = MOON_START;
    if (Cheats_DeepDarkSea() || DeepSea_DarkEndless())   // v3.76: and Deep Dark Sea Endless
        aStart = MOON_START_DARK;
    else if (DeepSea_Active() || DeepSea_PlantInSea(const_cast<Plant*>(thePlant)))
        aStart = MOON_START_SEA;
    return aStart + MOON_GROW * std::max(0, thePlant->mMoonBathSuns);
}

bool Primal_MoonBathSun(Plant* thePlant)
{
    if (!Primal_Is(thePlant, SeedType::SEED_MOON_BATH_SHROOM) || thePlant->mBoard == nullptr)
        return false;
    int aValue = Primal_MoonBathValue(thePlant);
    if (Coin* aCoin = thePlant->mBoard->AddCoin(thePlant->mX, thePlant->mY, CoinType::COIN_SUN, CoinMotion::COIN_MOTION_FROM_PLANT))
        aCoin->mModSunValue = aValue;
    thePlant->mMoonBathSuns++;
    return true;
}

bool Primal_DrawMoonBath(Plant* thePlant, Sexy::Graphics* g, float theX, float theY)
{
    Image* aImage = ModArt_Get("moon_bath_shroom");
    if (aImage == nullptr)
        return false;
    // small like a Sun-shroom until it grows up; bobs on the water
    float aScale = thePlant->mState == PlantState::STATE_SUNSHROOM_SMALL ? 0.7f : 1.0f;
    if (thePlant->mState == PlantState::STATE_SUNSHROOM_GROWING)
        aScale = 0.85f;
    aScale *= thePlant->mStreetScale;
    int aCounter = (thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 23 + thePlant->mRow * 41;
    float aBob = sinf(aCounter * 0.05f) * 2.0f;
    float aW = aImage->GetWidth() * aScale, aH = aImage->GetHeight() * aScale;
    float aLeft = (theX + 40.0f) * thePlant->mStreetScale - aW / 2.0f;
    float aTop = (theY + 90.0f) * thePlant->mStreetScale - aH + aBob;   // the roots hang under the water line (a guess)

    Sexy::Graphics aG(*g);
    if (thePlant->mIsAsleep)
    {
        aG.SetColorizeImages(true);
        aG.SetColor(Sexy::Color(150, 150, 170));
    }
    aG.DrawImage(aImage, static_cast<int>(aLeft), static_cast<int>(aTop), std::max(1, static_cast<int>(aW)), std::max(1, static_cast<int>(aH)));
    int aFlash = thePlant->mHighlighted ? 196 : std::clamp(thePlant->mEatenFlashCountdown * 3, 0, 255);
    if (aFlash > 0)
    {
        Sexy::Graphics aFlashG(*g);
        aFlashG.SetDrawMode(Sexy::Graphics::DRAWMODE_ADDITIVE);
        aFlashG.SetColorizeImages(true);
        aFlashG.SetColor(Sexy::Color(255, 255, 255, aFlash));
        aFlashG.DrawImage(aImage, static_cast<int>(aLeft), static_cast<int>(aTop), std::max(1, static_cast<int>(aW)), std::max(1, static_cast<int>(aH)));
    }
    if (thePlant->IsOnBoard() && thePlant->mStreetScale == 1.0f)
    {
        // what its next sun is worth, under it (spot a guess)
        Sexy::Graphics aTG(*g);
        PvzpDrawString(&aTG, "+" + std::to_string(Primal_MoonBathValue(thePlant)), static_cast<int>(theX) + 40, static_cast<int>(theY) + 96,
            Sexy::FONT_BRIANNETOD12, Sexy::Color(255, 235, 90), DS_ALIGN_CENTER);
    }
    return true;
}
