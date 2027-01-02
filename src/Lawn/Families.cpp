#include "Board.h"
#include "Plant.h"
#include "Zombie.h"
#include "Families.h"
#include "ElectricCurrant.h"   // PvZ 1.5 (v5.56)
#include "Forest.h"   // PvZ 1.5 (v4.36)
#include "Gods.h"
#include "Purgatory.h"   // v4.18
#include "Projectile.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "graphics/Graphics.h"
#include <algorithm>
#include <string>
#include <vector>
#include "ModArt.h"
#include "PhantomKnight.h"
#include "Primal.h"   // PvZ 1.5

using namespace Sexy;

// ---- Families ------------------------------------------------------------------------

PlantFamily Family_Of(SeedType theSeedType)
{
    switch (theSeedType)
    {
    case SeedType::SEED_PEASHOOTER:
    case SeedType::SEED_APPLEJACK_SHOOTER:   // PvZ 1.5 (v2.64)
    case SeedType::SEED_REPEATER:
    case SeedType::SEED_THREEPEATER:
    case SeedType::SEED_SPLITPEA:
    case SeedType::SEED_GATLINGPEA:
    case SeedType::SEED_LEFTPEATER:
    case SeedType::SEED_STARFRUIT:
    case SeedType::SEED_STAR_SHROOM:   // PvZ 1.5 (v4.87)
    case SeedType::SEED_BLOVEPEATER:   // PvZ 1.5 (v4.94)
    case SeedType::SEED_TORCHWOOD:
    case SeedType::SEED_SKYSHOOTER:
    case SeedType::SEED_MEGA_GATLING:
    case SeedType::SEED_MEGA_THREEPEATER:
    case SeedType::SEED_PRIMAL_PEASHOOTER:
    case SeedType::SEED_SEASHOOTER:   // PvZ 1.5 (v3.57)
    case SeedType::SEED_GOO_PEASHOOTER:   // PvZ 1.5 (v5.33)
    case SeedType::SEED_BEESHOOTER:   // PvZ 1.5 (v4.36)
    case SeedType::SEED_GATLING_TURRET:   // PvZ 1.5 (v5.21)
    case SeedType::SEED_KERNEL_PEA:       // PvZ 1.5 (v5.85)
    case SeedType::SEED_CABBAGE_BARRAGE:   // PvZ 1.5 (v5.83)
    case SeedType::SEED_PEANUT_TITAN:     // PvZ 1.5 (v5.38)
    case SeedType::SEED_GATLING_PUMPKIN:  // PvZ 1.5 (v5.58)
    case SeedType::SEED_BOWLING_BULB:   // PvZ 1.5 (v4.66)
    case SeedType::SEED_MEGA_BOWLING_BULB:   // PvZ 1.5 (v4.68)
        return FAMILY_APPEASE;
    case SeedType::SEED_PRIMAL_SUNFLOWER:
    case SeedType::SEED_SUNFLOWER:
    case SeedType::SEED_TWINSUNFLOWER:
    case SeedType::SEED_SUNSHROOM:
    case SeedType::SEED_MOON_BATH_SHROOM:   // PvZ 1.5 (v3.56)
    case SeedType::SEED_LUME_SHROOM:        // PvZ 1.5 (v4.46)
    case SeedType::SEED_MOON_BEAN:
        return FAMILY_ENLIGHTEN;
    case SeedType::SEED_CHERRYBOMB:
    case SeedType::SEED_BLOOD_ORANGE:   // PvZ 1.5 (v4.60)
    case SeedType::SEED_POTATOMINE:
    case SeedType::SEED_DOOMSHROOM:
    case SeedType::SEED_MEGA_DOOM:
    case SeedType::SEED_PRIMAL_POTATOMINE:
        return FAMILY_BOMBARD;
    case SeedType::SEED_CHARD_GUARD:   // PvZ 1.5 (v4.39)
    case SeedType::SEED_BIRD_FEEDER:   // PvZ 1.5 (v4.62)
    case SeedType::SEED_JUGGER_NUT:    // PvZ 1.5 (v5.28)
    case SeedType::SEED_WALLNUT:
    case SeedType::SEED_TALLNUT:
    case SeedType::SEED_PUMPKINSHELL:
    case SeedType::SEED_ARMOR_PUMPKIN:   // PvZ 1.5 (v5.45)
    case SeedType::SEED_CROWN_PUMPKIN:   // PvZ 1.5 (v5.96)
    case SeedType::SEED_JUGGER_PUMPKIN:  // PvZ 1.5 (v5.58)
    case SeedType::SEED_CABBAGE_TANK:   // PvZ 1.5 (v5.83)
    case SeedType::SEED_KERNEL_NUT:     // PvZ 1.5 (v5.94)
    case SeedType::SEED_CABBAGE_PUMPKIN:   // PvZ 1.5 (v5.83)
    case SeedType::SEED_BUTTER_PUMPKIN:   // PvZ 1.5 (v5.84)
    case SeedType::SEED_GARLIC:
    case SeedType::SEED_MACADAMIA:
    case SeedType::SEED_SPINAPPLE:
        return FAMILY_REINFORCE;
    case SeedType::SEED_SNOWPEA:
    case SeedType::SEED_ICESHROOM:
    case SeedType::SEED_WINTERMELON:
    case SeedType::SEED_COLDSLAW_PULT:
    case SeedType::SEED_ICEBERG:   // PvZ 1.5 (v5.37)
    case SeedType::SEED_CRYO_CANNON:   // PvZ 1.5 (v5.83)
    case SeedType::SEED_HURRIKALE:
        return FAMILY_WINTER;
    case SeedType::SEED_BONK_CHOY:   // PvZ 1.5 (v4.43)
    case SeedType::SEED_CHOMPER:
    case SeedType::SEED_MEGA_CHOMPER:
    case SeedType::SEED_TITAN_CHOMPER:   // PvZ 1.5 (v5.24)
    case SeedType::SEED_TANK_MAW:        // PvZ 1.5 (v5.25)
    case SeedType::SEED_CHOMPIZILLA:     // PvZ 1.5 (v5.38)
    case SeedType::SEED_CHOMPOMELON:     // PvZ 1.5 (v5.42)
    case SeedType::SEED_CHOMP_O_LANTERN: // PvZ 1.5 (v5.58)
    case SeedType::SEED_CABBAGE_MAW:   // PvZ 1.5 (v5.83)
    case SeedType::SEED_KERNEL_MAW:    // PvZ 1.5 (v5.94)
    case SeedType::SEED_SQUASH:
    case SeedType::SEED_TANGLEKELP:
        return FAMILY_ENFORCE;
    case SeedType::SEED_PUFFSHROOM:
    case SeedType::SEED_PULT_SHROOM:   // PvZ 1.5 (v4.55)
    case SeedType::SEED_MORTAR_SHROOM:   // PvZ 1.5 (v4.56)
    case SeedType::SEED_UNROOTED_SHROOM:   // PvZ 1.5 (v4.65)
    case SeedType::SEED_SPORE_SHOOTER:   // PvZ 1.5 (v4.77)
    case SeedType::SEED_COCOON_SHROOM:   // PvZ 1.5 (v4.77)
    case SeedType::SEED_ACID_SHROOM:   // PvZ 1.5 (v5.09)
    case SeedType::SEED_GOO_SHROOM:    // PvZ 1.5 (v5.32)
    case SeedType::SEED_BROOD_SHROOM:  // PvZ 1.5 (v5.34)
    case SeedType::SEED_BROAD_CANNON:  // PvZ 1.5 (v5.42)
    case SeedType::SEED_BROODKIN:      // PvZ 1.5 (v5.58)
    case SeedType::SEED_BROOD_CANNON:   // PvZ 1.5 (v5.83)
    case SeedType::SEED_BRUTTER_SHROOM: // PvZ 1.5 (v5.97)
    case SeedType::SEED_JUGGERBOARD:   // PvZ 1.5 (v5.39)
    case SeedType::SEED_FORCE_SHROOM:  // PvZ 1.5 (v5.40)
    case SeedType::SEED_ANGLER_SHROOM:
    case SeedType::SEED_FUMESHROOM:
    case SeedType::SEED_SCAREDYSHROOM:
    case SeedType::SEED_SEASHROOM:
    case SeedType::SEED_GLOOMSHROOM:
        return FAMILY_AIL;
    case SeedType::SEED_GRAVEBUSTER:
    case SeedType::SEED_LILYPAD:
    case SeedType::SEED_BLOVER:
    case SeedType::SEED_MAGNETSHROOM:
    case SeedType::SEED_MEGA_MAGNET:   // PvZ 1.5 (v4.63)
        return FAMILY_CONTAIN;
    case SeedType::SEED_HYPNOSHROOM:
    case SeedType::SEED_PERFUME_SHROOM:
    case SeedType::SEED_IMITATER:
    case SeedType::SEED_JICAMAGICKER:   // PvZ 1.5 (v5.21): magic
        return FAMILY_ENCHANT;
    case SeedType::SEED_SPIKEWEED:
    case SeedType::SEED_SPIKEROCK:
    case SeedType::SEED_CACTUS:
    case SeedType::SEED_CATTAIL:
    case SeedType::SEED_BLOOM_O_RANG:   // PvZ 1.5 (v4.51)
        return FAMILY_SPEAR;
    case SeedType::SEED_JALAPENO:
    case SeedType::SEED_PYRO_CANNON:   // PvZ 1.5 (v5.83)
    case SeedType::SEED_MEGA_JALAPENO:  // PvZ 1.5 (v4.48)
    case SeedType::SEED_GHOST_PEPPER:   // PvZ 1.5 (v2.28)
        return FAMILY_PEPPER;
    case SeedType::SEED_CABBAGEPULT:
    case SeedType::SEED_CABBAGE_CANNON:   // PvZ 1.5 (v5.83)
    case SeedType::SEED_SALAD_CANNON:   // PvZ 1.5 (v5.83)
    case SeedType::SEED_CABBAGE_KERNEL: // PvZ 1.5 (v5.97)
    case SeedType::SEED_KERNEL_CANNON:
    case SeedType::SEED_KERNELPULT:
    case SeedType::SEED_CORNUCOPIA_PULT:   // PvZ 1.5 (v2.32)
    case SeedType::SEED_POPCORN_PULT:      // PvZ 1.5 (v5.35)
    case SeedType::SEED_PUMPKIN_PULT:
    case SeedType::SEED_CANTALOUPE_PULT:
    case SeedType::SEED_MELONPULT:
    case SeedType::SEED_COBCANNON:
        return FAMILY_ARMA;
    case SeedType::SEED_ELECTRIC_CURRANT:   // PvZ 1.5 (v5.56): on the lawn, ask Family_OfPlant
    case SeedType::SEED_ELECTRIC_PEA:       // v5.64
    case SeedType::SEED_LIGHTNING_REED:
    case SeedType::SEED_ZAPTAIL:
    case SeedType::SEED_VOLT_SHROOM:
    case SeedType::SEED_COPPER_REED:
    case SeedType::SEED_MORTAR_ZAPPER:
    case SeedType::SEED_ELECTRIC_CATTAIL:
    case SeedType::SEED_GIGA_CATTAIL:
        return FAMILY_FILA;
    default:
        return FAMILY_NONE;   // Plantern, Flower Pot, Coffee Bean, Umbrella Leaf, Marigold, Gold Magnet
    }
}

PlantFamily Family_OfPlant(const Plant* thePlant)
{
    return Electric_Is(thePlant) ? FAMILY_FILA : Family_Of(thePlant->mSeedType);
}

bool Family_IsMint(SeedType theSeedType)
{
    return (theSeedType >= SeedType::SEED_MINT_APPEASE && theSeedType <= SeedType::SEED_MINT_ARMA) || theSeedType == SeedType::SEED_MINT_FILA;
}

PlantFamily Family_OfMint(SeedType theMint)
{
    if (!Family_IsMint(theMint))
        return FAMILY_NONE;
    if (theMint == SeedType::SEED_MINT_FILA)
        return FAMILY_FILA;
    return static_cast<PlantFamily>(FAMILY_APPEASE + (theMint - SeedType::SEED_MINT_APPEASE));
}

const char* Family_Name(PlantFamily theFamily)
{
    static const char* kNames[NUM_FAMILIES] = {
        "", "Appease-mint", "Enlighten-mint", "Bombard-mint", "Reinforce-mint", "Winter-mint", "Enforce-mint",
        "Ail-mint", "Contain-mint", "Enchant-mint", "Spear-mint", "Pepper-mint", "Arma-mint",
        "Fila-mint"
    };
    return theFamily > FAMILY_NONE && theFamily < NUM_FAMILIES ? kNames[theFamily] : "";
}

Color Family_Color(PlantFamily theFamily)
{
    switch (theFamily)
    {
    case FAMILY_APPEASE:    return Color(120, 230, 90);
    case FAMILY_ENLIGHTEN:  return Color(255, 225, 60);
    case FAMILY_BOMBARD:    return Color(255, 110, 70);
    case FAMILY_REINFORCE:  return Color(200, 150, 90);
    case FAMILY_WINTER:     return Color(120, 200, 255);
    case FAMILY_ENFORCE:    return Color(90, 190, 90);
    case FAMILY_AIL:        return Color(200, 130, 255);
    case FAMILY_CONTAIN:    return Color(110, 220, 200);
    case FAMILY_ENCHANT:    return Color(255, 130, 220);
    case FAMILY_SPEAR:      return Color(170, 255, 160);
    case FAMILY_PEPPER:     return Color(255, 80, 40);
    case FAMILY_ARMA:       return Color(180, 220, 80);
    case FAMILY_FILA:       return Color(110, 120, 255);
    default:                return Color(255, 255, 255);
    }
}

// ---- New plants ------------------------------------------------------------------------

bool Family_IsNewPlant(SeedType theSeedType)
{
    return (theSeedType >= SeedType::SEED_COLDSLAW_PULT && theSeedType <= SeedType::SEED_PEA_VINE) || theSeedType == SeedType::SEED_ROOTED_PUMPKIN || theSeedType == SeedType::SEED_BEESHOOTER ||
        theSeedType == SeedType::SEED_CHARD_GUARD || theSeedType == SeedType::SEED_BONK_CHOY || theSeedType == SeedType::SEED_LUME_SHROOM || theSeedType == SeedType::SEED_MEGA_JALAPENO ||
        theSeedType == SeedType::SEED_BLOOM_O_RANG || theSeedType == SeedType::SEED_PULT_SHROOM || theSeedType == SeedType::SEED_MORTAR_SHROOM ||
        theSeedType == SeedType::SEED_BLOOD_ORANGE || theSeedType == SeedType::SEED_LIGHTNING_REED || theSeedType == SeedType::SEED_BIRD_FEEDER ||
        theSeedType == SeedType::SEED_VOLT_SHROOM || theSeedType == SeedType::SEED_MEGA_MAGNET ||
        theSeedType == SeedType::SEED_UNROOTED_SHROOM || theSeedType == SeedType::SEED_ZAPTAIL || theSeedType == SeedType::SEED_BOWLING_BULB || theSeedType == SeedType::SEED_MEGA_BOWLING_BULB ||
        theSeedType == SeedType::SEED_SPORE_SHOOTER || theSeedType == SeedType::SEED_COCOON_SHROOM ||
        theSeedType == SeedType::SEED_ACID_SHROOM ||   // v5.09
        theSeedType == SeedType::SEED_BLOVEPEATER ||   // v4.94
        theSeedType == SeedType::SEED_COPPER_REED ||   // v5.11
        theSeedType == SeedType::SEED_JICAMAGICKER ||   // v5.21
        theSeedType == SeedType::SEED_MARIGOLD_SPROUT ||   // v5.31
        theSeedType == SeedType::SEED_GOO_SHROOM ||   // v5.32
        theSeedType == SeedType::SEED_GOO_PEASHOOTER ||   // v5.33
        theSeedType == SeedType::SEED_POPCORN_PULT || theSeedType == SeedType::SEED_PUMPKIN_PULT || theSeedType == SeedType::SEED_CANTALOUPE_PULT ||   // v5.35
        theSeedType == SeedType::SEED_ICEBERG ||   // v5.37
        theSeedType == SeedType::SEED_ELECTRIC_CURRANT || theSeedType == SeedType::SEED_MINT_FILA ||   // v5.56
        theSeedType == SeedType::SEED_ELECTRIC_PEA ||   // v5.64
        theSeedType == SeedType::SEED_STAR_SHROOM || theSeedType == SeedType::SEED_MORTAR_ZAPPER;   // v4.93, v4.87, v4.77, v4.68, v4.66, v4.65, v4.63, v4.62, v4.60, v4.25, v4.36, v4.39, v4.43, v4.46   // PvZ 1.5 (v4.06 Pea Vine; v3.63; v3.67 Scylla; v4.01 Fire Pea, the gods aren't 'new plants'): was Seashooter, which hid the Metal Pot and Glue Lily
}

const char* Family_NewPlantName(SeedType theSeedType)
{
    if (theSeedType == SeedType::SEED_COLDSLAW_PULT)
        return "Coldslaw-pult";   // v5.37 (Bubba): was Iceberg Lettuce
    if (theSeedType == SeedType::SEED_MACADAMIA)
        return "Macadamia Nut";
    if (theSeedType == SeedType::SEED_HURRIKALE)
        return "Hurrikale";
    if (theSeedType == SeedType::SEED_SKYSHOOTER)
        return "Skyshooter";
    if (theSeedType == SeedType::SEED_SPINAPPLE)
        return "Spinapple";
    if (theSeedType == SeedType::SEED_MOON_BEAN)
        return "Moon Bean";
    if (theSeedType == SeedType::SEED_SKY_POT)
        return "Sky Pot";
    if (theSeedType == SeedType::SEED_MEGA_GATLING)
        return "Mega Gatling Pea";
    if (theSeedType == SeedType::SEED_MEGA_DOOM)
        return "Mega Doom-shroom";
    if (theSeedType == SeedType::SEED_MEGA_THREEPEATER)
        return "Mega Threepeater";
    if (theSeedType == SeedType::SEED_PRIMAL_SUNFLOWER)
        return "Primal Sunflower";
    if (theSeedType == SeedType::SEED_PRIMAL_PEASHOOTER)
        return "Primal Peashooter";
    if (theSeedType == SeedType::SEED_PRIMAL_POTATOMINE)
        return "Primal Potato Mine";
    if (theSeedType == SeedType::SEED_PERFUME_SHROOM)
        return "Perfume-shroom";
    if (theSeedType == SeedType::SEED_MEGA_CHOMPER)
        return "Mega Chomper";
    if (theSeedType == SeedType::SEED_GHOST_PEPPER)
        return "Ghost Pepper";
    if (theSeedType == SeedType::SEED_CORNUCOPIA_PULT)
        return "Cornucopia-pult";
    if (theSeedType == SeedType::SEED_APPLEJACK_SHOOTER)
        return "Applejack Shooter";
    if (theSeedType == SeedType::SEED_EARTH_PAD)
        return "Earth Pad";   // v3.10
    if (theSeedType == SeedType::SEED_WATER_POT)
        return "Water Pot";   // v3.15
    if (theSeedType == SeedType::SEED_LEAF_MASK)
        return "Leaf Mask";   // v3.21
    if (theSeedType == SeedType::SEED_CHRONO_ORB)
        return "Chrono Orb";   // v4.21
    if (theSeedType == SeedType::SEED_CHRONO_PEA)
        return "Chrono Pea";
    if (theSeedType == SeedType::SEED_LUMOS_PEA)
        return "Lumos Pea";
    if (theSeedType == SeedType::SEED_JACK_BOX)
        return "Jack in the Box";   // v4.30
    if (theSeedType == SeedType::SEED_JACK_UMBRELLA)
        return "Jack Umbrella Leaf";
    if (theSeedType == SeedType::SEED_ELECTRIC_CATTAIL)
        return "Electric Cattail";   // v3.24
    if (theSeedType == SeedType::SEED_SCYLLA)
        return "Scylla Leviathan";   // v3.67
    if (theSeedType == SeedType::SEED_GIGA_CATTAIL)
        return "Giga Cattail";       // v3.28
    if (theSeedType == SeedType::SEED_SEASHOOTER)
        return "Seashooter";   // v3.57
    if (theSeedType == SeedType::SEED_BEESHOOTER)
        return "Beeshooter";   // v4.36
    if (theSeedType == SeedType::SEED_CHARD_GUARD)
        return "Chard Guard";   // v4.39
    if (theSeedType == SeedType::SEED_BONK_CHOY)
        return "Bonk Choy";   // v4.43
    if (theSeedType == SeedType::SEED_LUME_SHROOM)
        return "Lume-shroom";   // v4.46
    if (theSeedType == SeedType::SEED_BLOOM_O_RANG)
        return "Bloom-o-rang";   // v4.51
    if (theSeedType == SeedType::SEED_PULT_SHROOM)
        return "Pult-shroom";   // v4.55
    if (theSeedType == SeedType::SEED_MORTAR_SHROOM)
        return "Mortar-shroom";   // v4.56
    if (theSeedType == SeedType::SEED_UNROOTED_SHROOM)
        return "Unrooted-shroom";   // v4.65
    if (theSeedType == SeedType::SEED_SPORE_SHOOTER)
        return "Spore Shooter";   // v4.77
    if (theSeedType == SeedType::SEED_COCOON_SHROOM)
        return "Cocoon-shroom";   // v4.77
    if (theSeedType == SeedType::SEED_ACID_SHROOM)
        return "Acid-shroom";   // v5.09
    if (theSeedType == SeedType::SEED_BLOVEPEATER)
        return "Blovepeater";   // v4.94
    if (theSeedType == SeedType::SEED_COPPER_REED)
        return "Copper Reed";   // v5.11
    if (theSeedType == SeedType::SEED_MARIGOLD_SPROUT)
        return "Marigold Sprout";   // v5.31
    if (theSeedType == SeedType::SEED_GOO_SHROOM)
        return "Goo-shroom";   // v5.32
    if (theSeedType == SeedType::SEED_ICEBERG)
        return "Iceberg Lettuce";   // v5.37
    if (theSeedType == SeedType::SEED_ELECTRIC_CURRANT)
        return "Electric Currant";   // v5.56
    if (theSeedType == SeedType::SEED_ELECTRIC_PEA)
        return "Electric Pea";   // v5.64
    if (theSeedType == SeedType::SEED_POPCORN_PULT)
        return "Popcorn-pult";   // v5.35
    if (theSeedType == SeedType::SEED_PUMPKIN_PULT)
        return "Pumpkin-pult";
    if (theSeedType == SeedType::SEED_CANTALOUPE_PULT)
        return "Cantaloupe-pult";
    if (theSeedType == SeedType::SEED_GOO_PEASHOOTER)
        return "Goo Peashooter";   // v5.33
    if (theSeedType == SeedType::SEED_JICAMAGICKER)
        return "Jicamagicker";   // v5.21
    if (theSeedType == SeedType::SEED_GATLING_TURRET)
        return "Gatling Pea Turret";
    if (theSeedType == SeedType::SEED_TITAN_CHOMPER)
        return "Titan Chomper Maw";   // v5.24
    if (theSeedType == SeedType::SEED_TANK_MAW)
        return "Tank Maw";   // v5.25
    if (theSeedType == SeedType::SEED_PEANUT_TITAN)
        return "Peanut Titan";   // v5.38
    if (theSeedType == SeedType::SEED_CHOMPIZILLA)
        return "Chompizilla";
    if (theSeedType == SeedType::SEED_MELON_CANNON)
        return "Melon Cannon";   // v5.42
    if (theSeedType == SeedType::SEED_MELON_TANK)
        return "Melon Tank";
    if (theSeedType == SeedType::SEED_GATLING_CANNON)
        return "Gatling Cannon";
    if (theSeedType == SeedType::SEED_CHOMPOMELON)
        return "Chompomelon";
    if (theSeedType == SeedType::SEED_BROAD_CANNON)
        return "Broad Cannon";
    if (theSeedType == SeedType::SEED_JUGGERBOARD)
        return "Juggerboard";   // v5.39
    if (theSeedType == SeedType::SEED_GATLING_PUMPKIN)
        return "Gatling Pumpkin";   // v5.58
    if (theSeedType == SeedType::SEED_CHOMP_O_LANTERN)
        return "Chomp-o'-lantern";
    if (theSeedType == SeedType::SEED_JUGGER_PUMPKIN)
        return "Jugger-pumpkin";
    if (theSeedType == SeedType::SEED_BROODKIN)
        return "Broodkin";
    if (theSeedType == SeedType::SEED_PUMPKIN_CANNON)
        return "Pumpkin Cannon";
    if (theSeedType == SeedType::SEED_KERNEL_PEA)
        return "Kernel Pea";   // v5.85
    if (theSeedType == SeedType::SEED_KERNEL_NUT)
        return "Kernel Nut";   // v5.94
    if (theSeedType == SeedType::SEED_KERNEL_MAW)
        return "Kernel Maw";
    if (theSeedType == SeedType::SEED_BRUTTER_SHROOM)
        return "Brutter-shroom";   // v5.97
    if (theSeedType == SeedType::SEED_CABBAGE_KERNEL)
        return "Cabbage Kernel";
    if (theSeedType == SeedType::SEED_KERNEL_CANNON)
        return "Kernel Cannon";
    if (theSeedType == SeedType::SEED_BUTTER_PUMPKIN)
        return "Butter Pumpkin";
    if (theSeedType == SeedType::SEED_CABBAGE_PUMPKIN)
        return "Cabbage Pumpkin";
    if (theSeedType == SeedType::SEED_CABBAGE_CANNON)
        return "Cabbage Cannon";
    if (theSeedType == SeedType::SEED_CABBAGE_BARRAGE)
        return "Cabbage Barrage";
    if (theSeedType == SeedType::SEED_CABBAGE_TANK)
        return "Cabbage Tank";
    if (theSeedType == SeedType::SEED_BROOD_CANNON)
        return "Brood Cannon";
    if (theSeedType == SeedType::SEED_SALAD_CANNON)
        return "Salad Cannon";
    if (theSeedType == SeedType::SEED_CABBAGE_MAW)
        return "Cabbage Maw";
    if (theSeedType == SeedType::SEED_CRYO_CANNON)
        return "Cryo Cannon";
    if (theSeedType == SeedType::SEED_PYRO_CANNON)
        return "Pyro Cannon";
    if (theSeedType == SeedType::SEED_CROWN_PUMPKIN)
        return "Crown Pumpkin";   // v5.96
    if (theSeedType == SeedType::SEED_ARMOR_PUMPKIN)
        return "Armor Pumpkin";   // v5.45
    if (theSeedType == SeedType::SEED_JUGGER_NUT)
        return "Jugger-nut";   // v5.28
    if (theSeedType == SeedType::SEED_FORCE_SHROOM)
        return "Force-shroom";   // PvZ 1.5 (v5.40)
    if (theSeedType == SeedType::SEED_ANGLER_SHROOM)
        return "Angler-shroom";
    if (theSeedType == SeedType::SEED_BROOD_SHROOM)
        return "Brood-shroom";   // v5.34
    if (theSeedType == SeedType::SEED_STAR_SHROOM)
        return "Star-shroom";   // v4.87
    if (theSeedType == SeedType::SEED_MORTAR_ZAPPER)
        return "Mortar Zapper-pult";   // v4.93
    if (theSeedType == SeedType::SEED_MEGA_BOWLING_BULB)
        return "Mega Bowling Bulb";   // v4.68
    if (theSeedType == SeedType::SEED_BOWLING_BULB)
        return "Bowling Bulb";   // v4.66
    if (theSeedType == SeedType::SEED_ZAPTAIL)
        return "Zaptail";   // v4.65
    if (theSeedType == SeedType::SEED_BLOOD_ORANGE)
        return "Blood Orange";   // v4.60
    if (theSeedType == SeedType::SEED_LIGHTNING_REED)
        return "Lightning Reed";   // v4.62
    if (theSeedType == SeedType::SEED_BIRD_FEEDER)
        return "Bird Feeder";   // v4.62
    if (theSeedType == SeedType::SEED_VOLT_SHROOM)
        return "Volt-shroom";   // v4.63
    if (theSeedType == SeedType::SEED_MEGA_MAGNET)
        return "Mega Magnet-shroom";   // v4.63
    if (theSeedType == SeedType::SEED_MEGA_JALAPENO)
        return "Mega Jalapeno";   // v4.48
    if (theSeedType == SeedType::SEED_METAL_POT)
        return "Metal Pot";    // v3.62
    if (theSeedType == SeedType::SEED_GLUE_LILY)
        return "Glue Lily";    // v3.62
    if (theSeedType == SeedType::SEED_MOON_BATH_SHROOM)
        return "Moon-bath-shroom";   // v3.56
    if (theSeedType == SeedType::SEED_FIRE_PEA)
        return "Fire Pea";     // v4.01
    if (theSeedType == SeedType::SEED_SOLAR_PEA)
        return "Solar Pea";    // v4.01
    if (theSeedType == SeedType::SEED_ROOTED_PUMPKIN)
        return "Rooted Pumpkin";   // v4.25
    if (theSeedType == SeedType::SEED_PEA_VINE)
        return "Pea Vine";     // v4.06
    if (theSeedType == SeedType::SEED_HOLY_VINE)
        return "Holy Vine";    // v4.06
    if (theSeedType == SeedType::SEED_LUNAR_SHROOM)
        return "Lunar-shroom"; // v4.06
    if (Family_IsMint(theSeedType))
        return Family_Name(Family_OfMint(theSeedType));
    return nullptr;
}

StoreItem Family_StoreItemForSeed(SeedType theSeedType)
{
    if (theSeedType == SeedType::SEED_COLDSLAW_PULT)
        return StoreItem::STORE_ITEM_PLANT_COLDSLAW_PULT;
    if (theSeedType == SeedType::SEED_MACADAMIA)
        return StoreItem::STORE_ITEM_PLANT_MACADAMIA;
    if (theSeedType == SeedType::SEED_HURRIKALE)
        return StoreItem::STORE_ITEM_PLANT_HURRIKALE;
    if (theSeedType == SeedType::SEED_SKYSHOOTER)
        return StoreItem::STORE_ITEM_PLANT_SKYSHOOTER;   // won, not bought
    if (theSeedType == SeedType::SEED_SPINAPPLE)
        return StoreItem::STORE_ITEM_PLANT_SPINAPPLE;    // won, not bought
    if (theSeedType == SeedType::SEED_MOON_BEAN)
        return StoreItem::STORE_ITEM_PLANT_MOON_BEAN;    // won, not bought
    if (theSeedType == SeedType::SEED_SKY_POT)
        return StoreItem::STORE_ITEM_PLANT_SKY_POT;      // won, not bought
    if (theSeedType == SeedType::SEED_MEGA_GATLING)
        return StoreItem::STORE_ITEM_PLANT_MEGA_GATLING;
    if (theSeedType == SeedType::SEED_MEGA_DOOM)
        return StoreItem::STORE_ITEM_PLANT_MEGA_DOOM;
    if (theSeedType == SeedType::SEED_MEGA_THREEPEATER)
        return StoreItem::STORE_ITEM_PLANT_MEGA_THREEPEATER;
    if (theSeedType == SeedType::SEED_MEGA_CHOMPER)
        return StoreItem::STORE_ITEM_PLANT_MEGA_CHOMPER;
    if (theSeedType == SeedType::SEED_MINT_FILA)
        return StoreItem::STORE_ITEM_INVALID;   // v5.56: his shop number is no save slot, see Cheats_FilaMintUnlocked
    if (Family_IsMint(theSeedType))
        return static_cast<StoreItem>(StoreItem::STORE_ITEM_MINT_APPEASE + (theSeedType - SeedType::SEED_MINT_APPEASE));
    return StoreItem::STORE_ITEM_INVALID;
}

SeedType Family_SeedForStoreItem(StoreItem theItem)
{
    if (theItem == StoreItem::STORE_ITEM_PLANT_COLDSLAW_PULT)
        return SeedType::SEED_COLDSLAW_PULT;
    if (theItem == StoreItem::STORE_ITEM_PLANT_MACADAMIA)
        return SeedType::SEED_MACADAMIA;
    if (theItem == StoreItem::STORE_ITEM_PLANT_HURRIKALE)
        return SeedType::SEED_HURRIKALE;
    if (theItem == StoreItem::STORE_ITEM_PLANT_MEGA_GATLING)
        return SeedType::SEED_MEGA_GATLING;
    if (theItem == StoreItem::STORE_ITEM_PLANT_MEGA_DOOM)
        return SeedType::SEED_MEGA_DOOM;
    if (theItem == StoreItem::STORE_ITEM_PLANT_MEGA_THREEPEATER)
        return SeedType::SEED_MEGA_THREEPEATER;
    if (theItem == StoreItem::STORE_ITEM_PLANT_MEGA_CHOMPER)
        return SeedType::SEED_MEGA_CHOMPER;
    if (theItem == StoreItem::STORE_ITEM_PLANT_MEGA_MAGNET)
        return SeedType::SEED_MEGA_MAGNET;   // v4.63
    if (theItem == StoreItem::STORE_ITEM_PLANT_MEGA_BOWLING)
        return SeedType::SEED_MEGA_BOWLING_BULB;   // v4.68
    if (theItem == StoreItem::STORE_ITEM_PLANT_MORTAR_ZAPPER)
        return SeedType::SEED_MORTAR_ZAPPER;   // v4.93
    if (theItem == StoreItem::STORE_ITEM_MINT_FILA)
        return SeedType::SEED_MINT_FILA;   // v5.56
    if (theItem >= StoreItem::STORE_ITEM_MINT_APPEASE && theItem <= StoreItem::STORE_ITEM_MINT_ARMA)
        return static_cast<SeedType>(SeedType::SEED_MINT_APPEASE + (theItem - StoreItem::STORE_ITEM_MINT_APPEASE));
    return SeedType::SEED_NONE;
}

std::string Family_StoreDaveText(StoreItem theItem)
{
    SeedType aSeed = Family_SeedForStoreItem(theItem);
    if (aSeed == SeedType::SEED_COLDSLAW_PULT)
        return "COLDSLAW-PULT! Plant it on a Cabbage-pult. It lobs frozen lettuce that SLOWS zombies and hits harder than cabbage!";
    if (aSeed == SeedType::SEED_MACADAMIA)
        return "MACADAMIA NUT! Plant it on a Puff-shroom. It's tiny and cheap, but give it Plant Food and it gets a GIANT shield!";
    if (aSeed == SeedType::SEED_HURRIKALE)
        return "HURRIKALE! It blows the zombies in its lane WAY back and freezes them solid. Brrr!";
    if (aSeed == SeedType::SEED_MEGA_GATLING)
        return "MEGA GATLING PEA! No Repeater needed. Sometimes he eats his OWN Plant Food! Plant a Snow Pea, Repeater, Threepeater, "
               "Split Pea, Gatling Pea or Skyshooter on him to FUSE them!";
    if (aSeed == SeedType::SEED_MEGA_DOOM)
        return "MEGA DOOM-SHROOM! He grows and grows until he goes KABOOM, then he shrinks and does it AGAIN! "
               "He leaves LAVA behind, and Puff-shroom spores catch fire over it!";
    if (aSeed == SeedType::SEED_MEGA_CHOMPER)
        return "MEGA CHOMPER! He chews FOUR times as fast, and zombies too big to swallow, like Gargantuars, "
               "get bitten for TEN times the damage! CHOMP CHOMP!";
    if (aSeed == SeedType::SEED_MEGA_MAGNET)
        return "MEGA MAGNET-SHROOM! He takes FIVE things before he needs a nap! Buckets, cones, newspapers, GHOSTS, a pile of TWENTY buckets, "
               "and even the Imp right off a Gargantuar's back!";   // v4.63
    if (aSeed == SeedType::SEED_MEGA_BOWLING_BULB)
        return "MEGA BOWLING BULB! SEVEN kinds of balls, from a tiny teal one to a GIGANTIC pink one! They bounce from lane to lane, "
               "and the longer they roll, the HARDER they hit! STEEEERIKE!";   // v4.68
    if (aSeed == SeedType::SEED_MORTAR_ZAPPER)
        return "MORTAR ZAPPER-PULT! He's a Mortar-shroom! He's a Melon-pult! He's FIVE Zaptails! He lobs ELECTRIC melons far away "
               "and ZAPS whoever gets close! I tried to pet him! BZZZZT!";   // v4.93
    if (aSeed == SeedType::SEED_MEGA_THREEPEATER)
        return "MEGA THREEPEATER! Three heads, three kinds of peas! The top one KNOCKS zombies back, the middle one FREEZES them "
               "and the bottom one sets them on FIRE!";

    static const char* kFamilyPlants[NUM_FAMILIES] = {
        "",
        "Peashooter, Repeater, Threepeater, Split Pea, Gatling Pea, Starfruit and Torchwood",
        "Sunflower, Twin Sunflower and Sun-shroom",
        "Cherry Bomb, Potato Mine and Doom-shroom",
        "Wall-nut, Tall-nut, Pumpkin, Garlic and Macadamia Nut",
        "Snow Pea, Ice-shroom, Winter Melon, Coldslaw-pult, Iceberg Lettuce and Hurrikale",
        "Chomper, Squash and Tangle Kelp",
        "Puff-shroom, Fume-shroom, Scaredy-shroom, Sea-shroom and Gloom-shroom",
        "Grave Buster, Lily Pad, Blover and Magnet-shroom",
        "Hypno-shroom and Imitater",
        "Spikeweed, Spikerock, Cactus and Cattail",
        "Jalapeno and Ghost Pepper",
        "Cabbage-pult, Kernel-pult, Melon-pult and Cob Cannon",
        "electric plants, like Lightning Reed, Volt-shroom, Electric Pea and Electric Currant,",
    };
    PlantFamily aFamily = Family_OfMint(aSeed);
    if (aFamily == FAMILY_NONE)
        return "";
    return std::string(Family_Name(aFamily)) + "! Plant it and your " + kFamilyPlants[aFamily] +
        " get SUPER STRONG for 20 seconds!";
}

std::string Family_AlmanacDescription(SeedType theSeedType)
{
    // PvZ 1.5: the Jurassic Marsh plants
    if (theSeedType == SeedType::SEED_PRIMAL_SUNFLOWER)
        return "Primal Sunflowers make big suns worth 50.\n{SHORTLINE}\n"
               "{KEYWORD}Sun production:{STAT} 50 sun at a time\n"
               "{KEYWORD}Won:{STAT} beat Jurassic Marsh 1\n{SHORTLINE}\n"
               "{FLAVOR}She's been soaking up sunshine for 65 million years. She's not about to stop now.";
    if (theSeedType == SeedType::SEED_PRIMAL_PEASHOOTER)
        return "Primal Peashooters fire heavy peas that knock zombies back.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} double\n"
               "{KEYWORD}Special:{STAT} every pea knocks zombies back\n"
               "{KEYWORD}Won:{STAT} beat Jurassic Marsh 2\n{SHORTLINE}\n"
               "{FLAVOR}His peas are made of solid rock. \"Prehistoric rock,\" he says. Nobody knows if that's different.";
    if (theSeedType == SeedType::SEED_PRIMAL_POTATOMINE)
        return "Primal Potato Mines arm fast and blow up bigger.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} massive\n"
               "{KEYWORD}Range:{STAT} a bigger blast that reaches the lanes next to it\n"
               "{KEYWORD}Usage:{STAT} arms in about 5 seconds\n"
               "{KEYWORD}Special:{STAT} a new Potato Mine pops up where it blew\n"
               "{KEYWORD}Won:{STAT} beat Jurassic Marsh 3\n{SHORTLINE}\n"
               "{FLAVOR}Spudow's great-great-great (and so on) grandpa. He taught the family everything.";
    if (theSeedType == SeedType::SEED_PERFUME_SHROOM)
        return "Perfume-shrooms hypnotize everything in their lane.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} single use, goes off as soon as it's planted\n"
               "{KEYWORD}Range:{STAT} every zombie and dinosaur in its lane\n"
               "{KEYWORD}Special:{STAT} hypnotized dinosaurs stampede down the lane, trampling zombies\n"
               "{KEYWORD}Won:{STAT} beat Jurassic Marsh 4\n{SHORTLINE}\n"
               "{FLAVOR}\"It's called Eau de Swamp,\" says Perfume-shroom. \"The dinosaurs LOVE it.\"";
    if (theSeedType == SeedType::SEED_METAL_POT)
        return "Metal Pots let you plant anything anywhere, even on water.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} goes on land, water or roof; any land plant can go in it\n"
               "{KEYWORD}Won:{STAT} beat Deep Dark Sea 3\n{SHORTLINE}\n"
               "{FLAVOR}\"Everybody said a metal pot would sink,\" says Metal Pot. \"Everybody was wrong.\"";
    if (theSeedType == SeedType::SEED_GLUE_LILY)
        return "Glue Lilies hold on to the plant on top of them.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} goes on water, like a Lily Pad\n"
               "{KEYWORD}Special:{STAT} Fisherman Zombies can't reel in its plant, and their line stops at it\n"
               "{KEYWORD}Won:{STAT} beat Deep Dark Sea 4\n{SHORTLINE}\n"
               "{FLAVOR}Glue Lily never lets go. Of anything. Ever. Her friends have stopped shaking her hand.";
    if (theSeedType == SeedType::SEED_LIGHTNING_REED)
        return "Lightning Reeds zap zombies in three lanes, and the zap jumps on.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} light\n"
               "{KEYWORD}Range:{STAT} his lane and the lanes beside it\n"
               "{KEYWORD}Special:{STAT} each zap jumps on to up to 4 zombies near the first one\n"
               "{KEYWORD}Crows:{STAT} one zap is enough for a Zombie Crow\n"
               "{KEYWORD}Thunderstrike:{STAT} real lightning doesn't hurt him or any other electric plant. It makes him zap twice as fast, and after that he sends each bolt on to a zombie\n"
               "{KEYWORD}Won:{STAT} beat Moon 4 (he helps out in Plant-o-ween too)\n{SHORTLINE}\n"
               "{FLAVOR}Nobody shakes hands with Lightning Reed twice. He keeps forgetting to say sorry, because everyone is lying down by then.";   // v4.62
    if (theSeedType == SeedType::SEED_VOLT_SHROOM)
        return "Volt-shrooms shock every zombie near them, all the time.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} heavy, shared evenly between the zombies he shocks\n"
               "{KEYWORD}Range:{STAT} the 3x5 around him\n"
               "{KEYWORD}Special:{STAT} best against one tough zombie\n"
               "{KEYWORD}Sleeps during the day\n"
               "{KEYWORD}Won:{STAT} beat Moon 5\n{SHORTLINE}\n"
               "{FLAVOR}Volt-shroom believes in sharing. \"Everybody gets some,\" he says, \"and nobody gets to say no.\"";   // v4.63
    if (theSeedType == SeedType::SEED_MEGA_MAGNET)
        return "Mega Magnet-shrooms take 5 things before they have to rest.\n{SHORTLINE}\n"
               "{KEYWORD}Range:{STAT} a bit more than a Magnet-shroom\n"
               "{KEYWORD}Takes:{STAT} everything a Magnet-shroom takes, plus cones, newspapers and ghosts\n"
               "{KEYWORD}Special:{STAT} takes a whole pile of 10 cones or 20 buckets, and the Imp off a Gargantuar\n"
               "{KEYWORD}Sleeps during the day\n"
               "{KEYWORD}Sold:{STAT} in Crazy Dave's shop, once Moon 5 is beaten\n{SHORTLINE}\n"
               "{FLAVOR}\"Cones aren't magnetic,\" said the Magnet-shroom. \"Not with that attitude,\" said Mega Magnet-shroom.";   // v4.63
    if (theSeedType == SeedType::SEED_BIRD_FEEDER)
        return "Bird Feeders keep Zombie Crows away from your other plants.\n{SHORTLINE}\n"
               "{KEYWORD}Range:{STAT} all crows in the 5x5 around it\n"
               "{KEYWORD}Special:{STAT} crows that come close peck it and nothing else, and that can't hurt it\n"
               "{KEYWORD}Scarecrow Zombie:{STAT} loses his crows to it, and shooting them there doesn't bring new ones\n"
               "{KEYWORD}Watch out:{STAT} other zombies can still eat it\n"
               "{KEYWORD}Won:{STAT} survive huge waves in Zombie Lab Endless\n{SHORTLINE}\n"
               "{FLAVOR}Bird Feeder has the best reviews on the lawn. \"Five stars, would peck again,\" said a crow, and then it pecked again.";   // v4.62
    if (theSeedType == SeedType::SEED_BLOOD_ORANGE)
        return "Blood Oranges blow up the zombies around them, for half the price of a Cherry Bomb.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} half of a Cherry Bomb\n"
               "{KEYWORD}Range:{STAT} all zombies in a medium area\n"
               "{KEYWORD}Usage:{STAT} single use, instant\n"
               "{KEYWORD}Special:{STAT} he flies, so he needs no Flower Pot or Lily Pad\n"
               "{KEYWORD}Watch out:{STAT} zombies that live through it get the blood moon's speed and strong bites for 5 seconds\n"
               "{KEYWORD}Won:{STAT} beat Moon 3\n{SHORTLINE}\n"
               "{FLAVOR}\"I'm not angry,\" says Blood Orange through his teeth. He has been saying it for years. Everybody takes one step back anyway.";   // v4.60
    if (theSeedType == SeedType::SEED_MEGA_BOWLING_BULB)
        return "Mega Bowling Bulb rolls seven balls in turn, from a tiny teal one to a giant pink one.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} teal, blue, orange, red, purple, green, pink: each one heavier than the last\n"
               "{KEYWORD}Special:{STAT} a ball gets stronger the longer it rolls, and bounces off every zombie into another lane\n"
               "{KEYWORD}On a roof:{STAT} half damage while it rolls up the slanted part, but it speeds up on the flat part\n"
               "{KEYWORD}Sold:{STAT} in Crazy Dave's shop, once Moon 10 is beaten\n{SHORTLINE}\n"
               "{FLAVOR}Pink says size doesn't matter. Pink says it a lot. Teal has started rolling away whenever Pink begins to talk.";   // v4.68
    if (theSeedType == SeedType::SEED_MORTAR_ZAPPER)
        return "Mortar Zapper-pults are a Mortar-shroom, a Melon-pult and 5 Zaptails in one.\n{SHORTLINE}\n"
               "{KEYWORD}Melons:{STAT} heavy, with a splash. They fly over zombies close to him\n"
               "{KEYWORD}Zaps:{STAT} light but fast, in his lane and the lanes beside it, close zombies too\n"
               "{KEYWORD}Special:{STAT} his melons are electric: when one hits, a zap jumps on to up to 4 zombies nearby. He never sleeps\n"
               "{KEYWORD}Sold:{STAT} in Crazy Dave's shop, once Moon 7 is beaten\n{SHORTLINE}\n"
               "{FLAVOR}The mushroom wants to aim. The melon wants to fly. The Zaptails want to zap everything. They hold a vote before every shot, and the Zaptails always win, 5 to 2.";   // v4.93
    if (theSeedType == SeedType::SEED_BOWLING_BULB)
        return "Bowling Bulb rolls three balls in turn: red, blue, yellow.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} red light, blue normal, yellow heavy\n"
               "{KEYWORD}Special:{STAT} a ball gets stronger the longer it rolls. It bounces off every zombie into another lane, like in Wall-nut Bowling\n"
               "{KEYWORD}On a roof:{STAT} half damage while it rolls up the slanted part, but it speeds up on the flat part\n"
               "{KEYWORD}Won:{STAT} beat Moon 8\n{SHORTLINE}\n"
               "{FLAVOR}The three of them can never agree on whose turn it is. It's always red's, then blue's, then yellow's. They still argue.";   // v4.66
    if (theSeedType == SeedType::SEED_ZAPTAIL)
        return "Zaptails are mini Lightning Reeds. Up to 5 of them fit on one tile.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} light, more with every Zaptail on the tile\n"
               "{KEYWORD}Range:{STAT} their lane and the lanes beside it\n"
               "{KEYWORD}Special:{STAT} each zap jumps on to up to 2 zombies near the first one. A new Zaptail heals the ones already there. Plant Food on all 5 makes a storm cloud. Lightning clones them\n"
               "{KEYWORD}Won:{STAT} beat Moon 7\n{SHORTLINE}\n"
               "{FLAVOR}\"There's always room for one more,\" say the Zaptails. The sixth one is still waiting for an apology.";   // v4.65
    if (theSeedType == SeedType::SEED_SPORE_SHOOTER)
        return "Spore Shooters shoot short-range spores, day and night.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} normal\n"
               "{KEYWORD}Range:{STAT} short, like a Puff-shroom\n"
               "{KEYWORD}Special:{STAT} he never sleeps\n"
               "{KEYWORD}Won:{STAT} survive huge waves in Zombie Lab Endless\n{SHORTLINE}\n"
               "{FLAVOR}Spore Shooter tried sleeping once, to see what the other mushrooms like about it. \"Dark,\" he says. \"Nothing happens. Two out of ten.\"";   // v4.77
    if (theSeedType == SeedType::SEED_ACID_SHROOM)
        return "Acid-shrooms cover the ground around them in acid, then they're gone.\n{SHORTLINE}\n"
               "{KEYWORD}Acid:{STAT} every tile around him, for 6 seconds\n"
               "{KEYWORD}Special:{STAT} zombies in the acid take half again as much damage from everything\n"
               "{STAT}Sleeps during the day\n"
               "{KEYWORD}Won:{STAT} survive huge waves in Zombie Lab Endless\n{SHORTLINE}\n"
               "{FLAVOR}Everybody says Acid-shroom has a sour personality. He says it's just chemistry.";   // v5.09
    if (theSeedType == SeedType::SEED_GOO_SHROOM)
        return "Goo-shrooms shoot goo that sticks to zombies and keeps hurting them, right through their armor.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} light, then goo for 5 seconds\n"
               "{KEYWORD}Goo:{STAT} goes past cones, buckets, helmets and doors\n"
               "{KEYWORD}Range:{STAT} far\n"
               "{KEYWORD}Special:{STAT} stops shooting when enemy is close\n"
               "{STAT}Sleeps during the day\n"
               "{KEYWORD}Won:{STAT} survive huge waves in Zombie Lab Endless\n{SHORTLINE}\n"
               "{FLAVOR}Goo-shroom never gets invited to help with the dishes. He's fine with that.";   // v5.32
    if (theSeedType == SeedType::SEED_ICEBERG)
        return "Iceberg Lettuce freezes the first zombie that touches him.\n{SHORTLINE}\n"
               "{KEYWORD}Freeze:{STAT} 10 seconds, then the zombie is slow for a while\n"
               "{KEYWORD}Usage:{STAT} single use, on contact\n"
               "{KEYWORD}Range:{STAT} touch\n"
               "{KEYWORD}Won:{STAT} survive huge waves in Zombie Lab Endless\n{SHORTLINE}\n"
               "{FLAVOR}Iceberg Lettuce says he works for free because he loves the job. He also loves the look on their faces, which stays there for ten whole seconds.";   // v5.37
    if (theSeedType == SeedType::SEED_ELECTRIC_CURRANT)
        return "Two Electric Currants in the same row or column make an electric fence.\n{SHORTLINE}\n"
               "{KEYWORD}Fence:{STAT} 40 damage a second to every zombie in it, gone when one of the two is\n"
               "{KEYWORD}Burst:{STAT} 48 damage every 1.5 seconds to zombies on his tile\n"
               "{KEYWORD}Special:{STAT} both can push zombies back or into the next lane\n"
               "{KEYWORD}Taste:{STAT} zombies that bite him go to another lane\n"
               "{KEYWORD}Friends:{STAT} electric plants next to him or his fence work 1.5x as fast\n"
               "{KEYWORD}Won:{STAT} survive huge waves in Zombie Lab Endless\n{SHORTLINE}\n"
               "{FLAVOR}Electric Currant says good fences make good neighbors. His neighbors agree, from very far away.";   // v5.56
    if (theSeedType == SeedType::SEED_ELECTRIC_PEA)
        return "Electric Peas shoot crackling orbs that nothing stops, not even a roof.\n{SHORTLINE}\n"
               "{KEYWORD}Orb:{STAT} 5 damage to every zombie in the lane\n"
               "{KEYWORD}Lightning:{STAT} 20 damage to 2 zombies near the orb, every half second\n"
               "{KEYWORD}Range:{STAT} his lane, and the lightning reaches the lanes beside it\n"
               "{KEYWORD}Firing speed:{STAT} slow\n"
               "{KEYWORD}Special:{STAT} his orbs go up the slope of a roof\n"
               "{KEYWORD}Won:{STAT} survive huge waves in Zombie Lab Endless\n{SHORTLINE}\n"
               "{FLAVOR}Electric Pea has never needed a night light. His roommates have asked him many times to turn himself off.";   // v5.64
    if (theSeedType == SeedType::SEED_POPCORN_PULT)
        return "Popcorn-pults lob popcorn that isn't done popping.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} 70, and 20 for the kernel\n"
               "{KEYWORD}Special:{STAT} when the popcorn lands, a kernel pops out onto the tile behind the zombie it hit\n"
               "{KEYWORD}Cousin:{STAT} Kernel-pult\n"
               "{KEYWORD}Won:{STAT} survive huge waves in Zombie Lab Endless\n{SHORTLINE}\n"
               "{FLAVOR}Popcorn-pult always sits in the front row, and he always brings enough for the row behind him.";   // v5.35
    if (theSeedType == SeedType::SEED_PUMPKIN_PULT)
        return "Pumpkin-pults lob heavy pumpkins at zombies.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} 150, almost four cabbages\n"
               "{KEYWORD}Special:{STAT} goes over screen doors and newspapers\n"
               "{KEYWORD}Cousin:{STAT} Cabbage-pult\n"
               "{KEYWORD}Won:{STAT} survive huge waves in Zombie Lab Endless\n{SHORTLINE}\n"
               "{FLAVOR}Pumpkin-pult carves a new face every October. This one is from three Octobers ago, and he likes it.";   // v5.35
    if (theSeedType == SeedType::SEED_CANTALOUPE_PULT)
        return "Cantaloupe-pults lob cantaloupes that burst in the air.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} 120 to every zombie in the area\n"
               "{KEYWORD}Area:{STAT} 3x3, from over their heads\n"
               "{KEYWORD}Firing speed:{STAT} 1/2x\n"
               "{KEYWORD}Recharge:{STAT} 5 seconds\n"
               "{KEYWORD}Cousin:{STAT} Melon-pult\n"
               "{KEYWORD}Won:{STAT} survive huge waves in Zombie Lab Endless\n{SHORTLINE}\n"
               "{FLAVOR}Everybody calls him a honeydew. He has stopped correcting them.";   // v5.35
    if (theSeedType == SeedType::SEED_GOO_PEASHOOTER)
        return "Goo Peashooters shoot the same goo as a Goo-shroom, and they never hide.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} light, then goo for 5 seconds\n"
               "{KEYWORD}Goo:{STAT} goes past cones, buckets, helmets and doors\n"
               "{KEYWORD}Range:{STAT} the whole lane\n"
               "{STAT}Awake day and night\n"
               "{KEYWORD}Won:{STAT} survive huge waves in Zombie Lab Endless\n{SHORTLINE}\n"
               "{FLAVOR}Goo Peashooter asked Goo-shroom to teach him everything. He skipped the lesson on hiding.";   // v5.33
    if (theSeedType == SeedType::SEED_MARIGOLD_SPROUT)
        return "Marigold Sprouts give you silver coins, but they take their time.\n{SHORTLINE}\n"
               "{KEYWORD}Coins:{STAT} silver only\n"
               "{KEYWORD}Speed:{STAT} slower than a Marigold\n"
               "{KEYWORD}Plant Food:{STAT} 3 Marigold seed packets\n"
               "{KEYWORD}Won:{STAT} survive huge waves in Zombie Lab Endless\n{SHORTLINE}\n"
               "{FLAVOR}Marigold Sprout is saving up for a flower pot of his own. He's 40 silver coins short, and he keeps giving them all to you.";   // v5.31
    if (theSeedType == SeedType::SEED_JICAMAGICKER)
        return "Jicamagicker makes titans. He goes on the middle plant of a titan recipe, or on a sleeping titan to wake it up like a Coffee Bean.\n{SHORTLINE}\n"
               "{KEYWORD}Sleeping titans:{STAT} put him on one and it wakes up\n"
               "{KEYWORD}The trick:{STAT} plant a Repeater, a Threepeater and a Repeater side by side, then put him on the Threepeater\n"
               "{KEYWORD}Trick two:{STAT} plant 3 Chompers side by side, then put him on the middle one\n"
               "{KEYWORD}Trick three:{STAT} plant a Wall-nut, a Tall-nut and a Wall-nut side by side, then put him on the Tall-nut\n"
               "{KEYWORD}Trick four:{STAT} plant a Puff-shroom, a Gloom-shroom and a Puff-shroom side by side, then put him on the Gloom-shroom\n"
               "{KEYWORD}Trick five:{STAT} plant a Melon-pult, a Kernel-pult and a Melon-pult side by side, then put him on the Kernel-pult\n"
               "{KEYWORD}Won:{STAT} survive huge waves in Zombie Lab Endless\n{SHORTLINE}\n"
               "{FLAVOR}Jicamagicker has a rabbit in his hat, a dove in his sleeve and no idea how either of them got there.";   // v5.21
    if (theSeedType == SeedType::SEED_BROOD_SHROOM)
        return "Brood-shrooms fill everything around them with fumes, and send spores flying off in every direction at once.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 1000\n"
               "{KEYWORD}Fumes:{STAT} 4 bursts of 20 every 1.9 seconds, to all zombies in 3 lanes and 5 tiles around him. They go right through screen doors\n"
               "{KEYWORD}Spores:{STAT} each burst also shoots a spore in all 8 directions. They fly as far as the lawn goes and do 20 each\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 6 attacks right next to him, or 17 from far away\n"
               "{STAT}Sleeps during the day\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} Jicamagicker, from a Puff-shroom, a Gloom-shroom and a Puff-shroom side by side\n{SHORTLINE}\n"
               "{FLAVOR}Brood-shroom isn't sad. That's just what his eyebrows do when he's counting all the little ones, and he always comes up one short.";   // v5.34
    if (theSeedType == SeedType::SEED_FORCE_SHROOM)
        return "Force-shrooms shoot like a Gatling Pea Turret, but with spores, and three times as many.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 1000\n"
               "{KEYWORD}Damage:{STAT} normal, 9 spores\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 8 shots\n"
               "{KEYWORD}Rapid Charge:{STAT} after 100 shots without stopping he shoots twice as fast, until he stops\n"
               "{KEYWORD}Weakness:{STAT} the top spores fly over Imps\n"
               "{STAT}Sleeps during the day\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Gatling Pea Turret on a Brood-shroom, or a Brood-shroom on a Gatling Pea Turret\n{SHORTLINE}\n"
               "{FLAVOR}\"I don't force anybody to do anything,\" says Force-shroom. \"I just ask nine times, very quickly.\"";   // v5.40
    if (theSeedType == SeedType::SEED_ANGLER_SHROOM)
        return "Angler-shrooms spit spores down their lane, swallow whoever comes to look at the light, and then shoot their heads out in an X.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 1000\n"
               "{KEYWORD}Spores:{STAT} 5 every 1.5 seconds, 20 damage each\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 13 attacks, or 1 bite\n"
               "{KEYWORD}Bite:{STAT} when a zombie gets close he stops shooting and swallows it, and all zombies within 1.5 tiles of his mouth. Then he chews, twice as fast as a Titan Chomper Maw\n"
               "{KEYWORD}Heads:{STAT} when he is done chewing he shoots 4 heads for every zombie, one to each corner. Each one does as much damage as that zombie had health left. He keeps them until somebody is in the way of one\n"
               "{KEYWORD}Weakness:{STAT} he can't shoot while he chews, and bosses are too big to swallow\n"
               "{STAT}Sleeps during the day\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Titan Chomper Maw on a Brood-shroom, or a Brood-shroom on a Titan Chomper Maw\n{SHORTLINE}\n"
               "{FLAVOR}Every night Angler-shroom leaves a light on for his visitors. None of them ever says thank you.";
    if (theSeedType == SeedType::SEED_GATLING_PUMPKIN)
        return "Gatling Pumpkins are Gatling Pea Turrets with an Armor Pumpkin around them. The zombies get the peas, and he gets their buckets.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 8000, and up to twice that\n"
               "{KEYWORD}Damage:{STAT} normal, 3 peas\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 22 shots, or 5 once his bucket is gone\n"
               "{KEYWORD}Rapid Charge:{STAT} after 100 shots without stopping he shoots twice as fast, until he stops\n"
               "{KEYWORD}Weakness:{STAT} the top pea flies over Imps\n"
               "{KEYWORD}Jack-proof:{STAT} a Jack-in-the-Box blast can't hurt him, and gives him 2000 health\n"
               "{KEYWORD}Magnet:{STAT} pulls the metal off a zombie every 15 seconds. A Jack-in-the-Box he pulls away gives him 1000 health\n"
               "{KEYWORD}Holds plants:{STAT} his two tiles still have room for plants, or even a titan, and he keeps them safe\n"
               "{KEYWORD}Boosts:{STAT} Gatling Pea Turrets and their fusions shoot twice as many peas, spores, melons or kernels inside him or next to him\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} holding F while planting an Armor Pumpkin on a Gatling Pea Turret, or a Gatling Pea Turret on an Armor Pumpkin\n{SHORTLINE}\n"
               "{FLAVOR}Gatling Pumpkin wanted to be a lantern. He lights up the lawn all right, just not with a candle.";
    if (theSeedType == SeedType::SEED_CHOMP_O_LANTERN)
        return "Chomp-o'-lanterns are Titan Chomper Maws in armor. While he chews, the zombies can only chew on his pumpkin.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 8000, and up to twice that\n"
               "{KEYWORD}Bite:{STAT} the zombie he locks on to, and all zombies within 1.5 tiles of his mouth\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 1 bite\n"
               "{KEYWORD}Digesting:{STAT} as long as a Titan Chomper Maw, 25 seconds for a Zombie\n"
               "{KEYWORD}Jack-proof:{STAT} a Jack-in-the-Box blast can't hurt him, and gives him 2000 health\n"
               "{KEYWORD}Magnet:{STAT} pulls the metal off a zombie every 15 seconds. A Jack-in-the-Box he pulls away gives him 1000 health\n"
               "{KEYWORD}Holds plants:{STAT} his two tiles still have room for plants, or even a titan, and he keeps them safe\n"
               "{KEYWORD}Boosts:{STAT} Titan Chomper Maws and their fusions chew in half the time inside him or next to him\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} holding F while planting an Armor Pumpkin on a Titan Chomper Maw, or a Titan Chomper Maw on an Armor Pumpkin\n{SHORTLINE}\n"
               "{FLAVOR}Chomp-o'-lantern goes trick-or-treating every night of the year. He has never once picked the treat.";
    if (theSeedType == SeedType::SEED_JUGGER_PUMPKIN)
        return "Jugger-pumpkins are Jugger-nuts in an Armor Pumpkin: a wall inside a wall.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 40000, and up to twice that\n"
               "{KEYWORD}Power:{STAT} pulls the bucket off a Buckethead at once, but he doesn't attack\n"
               "{KEYWORD}Nut power:{STAT} he takes less damage for each nut on the lawn, like a Jugger-nut\n"
               "{KEYWORD}Special:{STAT} Gargantuars can't smash him, and Zombonis can't drive over him\n"
               "{KEYWORD}Jack-proof:{STAT} a Jack-in-the-Box blast can't hurt him, and gives him 2000 health\n"
               "{KEYWORD}Magnet:{STAT} pulls the metal off a zombie every 15 seconds. A Jack-in-the-Box he pulls away gives him 1000 health\n"
               "{KEYWORD}Holds plants:{STAT} his two tiles still have room for plants, or even a titan, and he keeps them safe\n"
               "{KEYWORD}Boosts:{STAT} Jugger-nuts and their fusions have half as much health again inside him or next to him\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} holding F while planting an Armor Pumpkin on a Jugger-nut, or a Jugger-nut on an Armor Pumpkin\n{SHORTLINE}\n"
               "{FLAVOR}Knock, knock. Nobody has ever heard the end of that joke, because nobody has ever gotten through to Jugger-pumpkin.";
    if (theSeedType == SeedType::SEED_BROODKIN)
        return "Broodkins are Brood-shrooms in armor. The little ones love their new house.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 8000, and up to twice that\n"
               "{KEYWORD}Fumes:{STAT} 4 bursts of 20 every 1.9 seconds, to all zombies in 3 lanes and 5 tiles around him\n"
               "{KEYWORD}Spores:{STAT} each burst also shoots a spore in all 8 directions, 20 each\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 6 attacks right next to him, or 17 from far away\n"
               "{KEYWORD}Jack-proof:{STAT} a Jack-in-the-Box blast can't hurt him, and gives him 2000 health\n"
               "{KEYWORD}Magnet:{STAT} pulls the metal off a zombie every 15 seconds. A Jack-in-the-Box he pulls away gives him 1000 health\n"
               "{STAT}Sleeps during the day, but his magnet doesn't\n"
               "{KEYWORD}Holds plants:{STAT} his two tiles still have room for plants, or even a titan, and he keeps them safe\n"
               "{KEYWORD}Boosts:{STAT} Brood-shrooms and their fusions shoot twice as many spores inside him or next to him\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} holding F while planting an Armor Pumpkin on a Brood-shroom, or a Brood-shroom on an Armor Pumpkin\n{SHORTLINE}\n"
               "{FLAVOR}Broodkin told the little ones to keep the pumpkin clean. By morning there were seventeen handprints on the inside.";
    if (theSeedType == SeedType::SEED_PUMPKIN_CANNON)
        return "Pumpkin Cannons are Melon Cannons in armor, so nobody gets to the melons.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 8000, and up to twice that\n"
               "{KEYWORD}Usage:{STAT} click him, then click where the melons should land\n"
               "{KEYWORD}Barrage:{STAT} 40 melons over 5 tiles and 3 lanes, every 30 seconds\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 1 barrage\n"
               "{KEYWORD}Jack-proof:{STAT} a Jack-in-the-Box blast can't hurt him, and gives him 2000 health\n"
               "{KEYWORD}Magnet:{STAT} pulls the metal off a zombie every 15 seconds. A Jack-in-the-Box he pulls away gives him 1000 health\n"
               "{KEYWORD}Holds plants:{STAT} his two tiles still have room for plants, or even a titan, and he keeps them safe\n"
               "{KEYWORD}Boosts:{STAT} Melon Cannons and their fusions reload in half the time inside him or next to him\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} holding F while planting an Armor Pumpkin on a Melon Cannon, or a Melon Cannon on an Armor Pumpkin\n{SHORTLINE}\n"
               "{FLAVOR}People keep asking Pumpkin Cannon why he doesn't shoot pumpkins. He finds that a very personal question.";
    if (theSeedType == SeedType::SEED_ARMOR_PUMPKIN)
        return "Armor Pumpkins go around two tiles at once and protect everything inside, even a titan. Jack-in-the-Boxes only make them stronger.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 8000\n"
               "{KEYWORD}Jack-proof:{STAT} a Jack-in-the-Box blast can't hurt him or the plants inside, and gives him 2000 health\n"
               "{KEYWORD}Magnet:{STAT} pulls the metal off a zombie every 15 seconds. A Jack-in-the-Box he pulls away gives him 1000 health\n"
               "{KEYWORD}Special:{STAT} he can go up to 16000 health, and ladders don't stay on him\n"
               "{KEYWORD}Power:{STAT} pulls the bucket off a Buckethead at once, but he doesn't attack\n"
               "{STAT}Goes around two tiles side by side. Hold F while planting to fuse him with a basic titan, or plant him on another Armor Pumpkin for a Crown Pumpkin\n"
               "{KEYWORD}Made by:{STAT} Jicamagicker, from a Pumpkin, a Magnet-shroom and a Pumpkin side by side\n{SHORTLINE}\n"
               "{FLAVOR}Armor Pumpkin loves surprises. He's the only one on the lawn who claps when the box opens.";   // v5.45
    if (theSeedType == SeedType::SEED_CROWN_PUMPKIN)
        return "Crown Pumpkins are Armor Pumpkins with a crown, and everybody who stands in one works twice as hard.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 16000\n"
               "{KEYWORD}Golden titan:{STAT} the first one. Only the Deluxe Glove can move him\n"
               "{KEYWORD}Boosts:{STAT} plants in him are twice as fast, titans shoot twice as much or have half as much health again\n"
               "{KEYWORD}Really boosts:{STAT} golden titans in him or next to him: 4 times the shots. Two Crown Pumpkins side by side have twice the health and pull metal 3 times as often\n"
               "{KEYWORD}Special:{STAT} everything an Armor Pumpkin does: pulls metal off zombies, and Jack-in-the-Boxes heal him\n"
               "{KEYWORD}Power:{STAT} pulls the bucket off a Buckethead at once, but he doesn't attack\n"
               "{STAT}Goes around two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting an Armor Pumpkin on another Armor Pumpkin\n{SHORTLINE}\n"
               "{FLAVOR}Nobody voted for Crown Pumpkin. He put the crown on himself, and it fit so well that nobody asked.";   // v5.96
    if (theSeedType == SeedType::SEED_PEANUT_TITAN)
        return "Peanut Titans are Jugger-nuts that shoot back: a huge wall with a Gatling Pea Turret's barrels.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 32000\n"
               "{KEYWORD}Damage:{STAT} normal, 3 peas\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 22 shots\n"
               "{KEYWORD}Rapid Charge:{STAT} after 100 shots without stopping he shoots twice as fast, until he stops\n"
               "{KEYWORD}Nut power:{STAT} he takes less damage for each nut on the lawn, like a Jugger-nut\n"
               "{KEYWORD}Special:{STAT} Gargantuars can't smash him, and Zombonis can't drive over him\n"
               "{KEYWORD}Weakness:{STAT} the top pea flies over Imps\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Gatling Pea Turret on a Jugger-nut, or a Jugger-nut on a Gatling Pea Turret\n{SHORTLINE}\n"
               "{FLAVOR}Peanut Titan is part pea and part nut. When he found out that's what a peanut is, he laughed until his helmet fell off.";   // v5.38
    if (theSeedType == SeedType::SEED_JUGGERBOARD)
        return "Juggerboards are Jugger-nuts with a Brood-shroom's cap and spouts. Zombies stop to chew on them, right in the middle of the fumes.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 32000\n"
               "{KEYWORD}Fumes:{STAT} 4 bursts of 20 every 1.9 seconds, to all zombies in 3 lanes and 5 tiles around him. They go right through screen doors\n"
               "{KEYWORD}Spores:{STAT} each burst also shoots a spore in all 8 directions, 20 each\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 6 attacks right next to him, or 17 from far away\n"
               "{KEYWORD}Nut power:{STAT} he takes less damage for each nut on the lawn, like a Jugger-nut\n"
               "{KEYWORD}Special:{STAT} Gargantuars can't smash him, and Zombonis can't drive over him\n"
               "{STAT}Sleeps during the day, but he's still a wall\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Brood-shroom on a Jugger-nut, or a Jugger-nut on a Brood-shroom\n{SHORTLINE}\n"
               "{FLAVOR}Juggerboard says he never gets bored. He sleeps all day, gets chewed on all night, and calls that a full schedule.";   // v5.39
    if (theSeedType == SeedType::SEED_CHOMPIZILLA)
        return "Chompizillas are Jugger-nuts with a Titan Chomper Maw's mouth. They swallow the whole crowd, then sit there and chew while everybody else breaks their teeth on them.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 32000\n"
               "{KEYWORD}Bite:{STAT} the zombie he locks on to, and all zombies within 1.5 tiles of his mouth\n"
               "{KEYWORD}Healing:{STAT} 4000 with every bite that catches something\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 1 bite\n"
               "{KEYWORD}Digesting:{STAT} as long as a Titan Chomper Maw, 25 seconds for a Zombie\n"
               "{KEYWORD}Nut power:{STAT} he takes less damage for each nut on the lawn, like a Jugger-nut\n"
               "{KEYWORD}Special:{STAT} Gargantuars can't smash him, and Zombonis can't drive over him\n"
               "{KEYWORD}Weakness:{STAT} bosses are too big to swallow, he only takes a huge bite\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Titan Chomper Maw on a Jugger-nut, or a Jugger-nut on a Titan Chomper Maw\n{SHORTLINE}\n"
               "{FLAVOR}Chompizilla came out of the sea to flatten a city. He got as far as your lawn, and the snacks here are better.";
    if (theSeedType == SeedType::SEED_BUTTER_PUMPKIN)   // v5.84
        return "Butter Pumpkins are Cob Cannons in armor, and they never skimp on the butter.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 8000, and up to twice that\n"
               "{KEYWORD}Usage:{STAT} click him, then click where the cob should land\n"
               "{KEYWORD}Damage:{STAT} massive, like a Cob Cannon, and zombies within 2.5 tiles who live through it are buttered\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 1 shot\n"
               "{KEYWORD}Butter:{STAT} when zombies destroy him, he leaves a butter tile that butters the next one to step on it\n"
               "{KEYWORD}Jack-proof:{STAT} a Jack-in-the-Box blast can't hurt him, and gives him 2000 health\n"
               "{KEYWORD}Magnet:{STAT} pulls the metal off a zombie every 15 seconds. A Jack-in-the-Box he pulls away gives him 1000 health\n"
               "{KEYWORD}Holds plants:{STAT} his two tiles still have room for plants, or even a titan, and he keeps them safe\n"
               "{KEYWORD}Boosts:{STAT} Cob, Cryo and Pyro Cannons reload in half the time inside him or next to him, Kernel Peas and Kernel Maws shoot twice as much, and Kernel Nuts have half as much health again\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} holding F while planting an Armor Pumpkin on a Cob Cannon\n{SHORTLINE}\n"
               "{FLAVOR}Butter Pumpkin slides out of every argument. His friends would hug him more often, but they can't hold on.";
    if (theSeedType == SeedType::SEED_CABBAGE_PUMPKIN)   // v5.83
        return "Cabbage Pumpkins are Cabbage Cannons in armor. Finally, a salad that comes with its own bowl.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 8000, and up to twice that\n"
               "{KEYWORD}Damage:{STAT} 40 every 0.75 seconds, in his lane and the lanes beside it\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 32 shots\n"
               "{KEYWORD}Jack-proof:{STAT} a Jack-in-the-Box blast can't hurt him, and gives him 2000 health\n"
               "{KEYWORD}Magnet:{STAT} pulls the metal off a zombie every 15 seconds. A Jack-in-the-Box he pulls away gives him 1000 health\n"
               "{KEYWORD}Holds plants:{STAT} his two tiles still have room for plants, or even a titan, and he keeps them safe\n"
               "{KEYWORD}Boosts:{STAT} Cabbage Cannons and their fusions throw twice as many cabbages inside him or next to him\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} holding F while planting an Armor Pumpkin on a Cabbage Cannon, or a Cabbage Cannon on an Armor Pumpkin\n{SHORTLINE}\n"
               "{FLAVOR}Cabbage Pumpkin was told to pick one vegetable and stick with it. He is still thinking about it.";
    if (theSeedType == SeedType::SEED_CABBAGE_CANNON)
        return "Cabbage Cannons throw cabbages into three lanes at once.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} 40 every 0.75 seconds, in his lane and the lanes beside it\n"
               "{KEYWORD}Range:{STAT} three whole lanes, over everything in the way\n"
               "{KEYWORD}Health:{STAT} 600\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 32 shots\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} Jicamagicker, from three Cabbage-pults side by side\n{SHORTLINE}\n"
               "{FLAVOR}Cabbage Cannon grew up on a farm with nine hundred brothers. \"I still write to all of them,\" he says, and loads another one.";
    if (theSeedType == SeedType::SEED_CABBAGE_BARRAGE)
        return "Cabbage Barrages throw cabbages as fast as a Gatling Pea Turret shoots peas.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} 6 cabbages a shot, 40 each, two into each of three lanes\n"
               "{KEYWORD}Health:{STAT} 600\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 16 shots, or in 6 when all the cabbages go to one lane\n"
               "{KEYWORD}Rapid Charge:{STAT} after 100 shots without stopping he shoots twice as fast, until he stops\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Cabbage Cannon on a Gatling Pea Turret, or a Gatling Pea Turret on a Cabbage Cannon\n{SHORTLINE}\n"
               "{FLAVOR}Cabbage Barrage doesn't aim. He says that with this much cabbage, aiming is just showing off.";
    if (theSeedType == SeedType::SEED_CABBAGE_TANK)
        return "Cabbage Tanks are Jugger-nuts who throw cabbages back at whoever hurts them.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 32000\n"
               "{KEYWORD}Damage:{STAT} 40 in his lane and the lanes beside it, once for every 100 damage he takes\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 32 shots, if somebody hurts him that much\n"
               "{KEYWORD}Nut power:{STAT} he takes less damage for each nut on the lawn, like a Jugger-nut\n"
               "{KEYWORD}Special:{STAT} Gargantuars can't smash him, and Zombonis can't drive over him\n"
               "{KEYWORD}Weakness:{STAT} he never shoots first\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Cabbage Cannon on a Jugger-nut, or a Jugger-nut on a Cabbage Cannon\n{SHORTLINE}\n"
               "{FLAVOR}Cabbage Tank is very polite. Every bite gets a thank-you cabbage.";
    if (theSeedType == SeedType::SEED_BROOD_CANNON)
        return "Brood Cannons are Brood-shrooms who throw cabbages instead of spores.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 1000\n"
               "{KEYWORD}Fumes:{STAT} 4 bursts of 20 every 1.9 seconds, to all zombies in 3 lanes and 5 tiles around him\n"
               "{KEYWORD}Cabbages:{STAT} each burst also throws a cabbage in all 8 directions, 40 each\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 4 attacks right next to him, or 9 from far away\n"
               "{STAT}Sleeps during the day\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Cabbage Cannon on a Brood-shroom, or a Brood-shroom on a Cabbage Cannon\n{SHORTLINE}\n"
               "{FLAVOR}The little ones were told to eat their vegetables. This is what they did instead.";
    if (theSeedType == SeedType::SEED_SALAD_CANNON)
        return "Salad Cannons throw a whole salad wherever you point.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} click him, then click where the salad should land\n"
               "{KEYWORD}Barrage:{STAT} 40 kernels, cabbages, melons and butters over 5 tiles and 3 lanes, every 30 seconds\n"
               "{KEYWORD}Health:{STAT} 600\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 2 barrages\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Cabbage Cannon on a Melon Cannon, or a Melon Cannon on a Cabbage Cannon\n{SHORTLINE}\n"
               "{FLAVOR}Everybody asks Salad Cannon about the dressing. He looks at the zombies and says, \"That comes after.\"";
    if (theSeedType == SeedType::SEED_CABBAGE_MAW)
        return "Cabbage Maws swallow whoever gets close, and throw cabbages with their mouths full.\n{SHORTLINE}\n"
               "{KEYWORD}Bite:{STAT} the zombie he locks on to, and all zombies within 1.5 tiles of his mouth\n"
               "{KEYWORD}Cabbages:{STAT} 40 damage every 0.75 seconds, in his lane and the lanes beside it, while he chews too\n"
               "{KEYWORD}Health:{STAT} 600\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 1 bite, or 32 shots\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Cabbage Cannon on a Titan Chomper Maw, or a Titan Chomper Maw on a Cabbage Cannon\n{SHORTLINE}\n"
               "{FLAVOR}Cabbage Maw's mother told him not to throw food with his mouth full. She was very specific, and he did it anyway.";
    if (theSeedType == SeedType::SEED_BRUTTER_SHROOM)   // v5.97
        return "Brutter-shrooms puff fumes like a Brood-shroom, and shoot whatever is in the kitchen.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 1000\n"
               "{KEYWORD}Fumes:{STAT} 4 bursts of 20 every 1.9 seconds, to all zombies in 3 lanes and 5 tiles around him\n"
               "{KEYWORD}Shots:{STAT} each burst also shoots in all 8 directions: 4 spores, 3 kernels and 1 butter, always in other directions\n"
               "{KEYWORD}Butter:{STAT} does 40 and stops a zombie for a while. Spores and kernels do 20\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in about 6 attacks right next to him, or 15 from far away\n"
               "{STAT}Sleeps during the day\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Brood-shroom on a Cob Cannon\n{SHORTLINE}\n"
               "{FLAVOR}The little ones wanted popcorn for movie night. Brutter-shroom said, \"Everybody pick a direction.\"";
    if (theSeedType == SeedType::SEED_CABBAGE_KERNEL)
        return "Cabbage Kernels throw cabbages, and every so often a big pat of butter.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} 40 every 0.75 seconds, cabbage or butter\n"
               "{KEYWORD}Range:{STAT} his lane and the lanes beside it, over everything in the way\n"
               "{KEYWORD}Butter:{STAT} 1 in 4 shots, and it stops a zombie for a while\n"
               "{KEYWORD}Health:{STAT} 600\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 32 shots\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Cabbage Cannon on a Cob Cannon\n{SHORTLINE}\n"
               "{FLAVOR}\"Vegetables taste better with butter,\" says Cabbage Kernel. The zombies have never said if that's true. They were busy standing still.";
    if (theSeedType == SeedType::SEED_KERNEL_CANNON)
        return "Kernel Cannons fire a storm of corn and butter wherever you point.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} click him, then click where the corn should land\n"
               "{KEYWORD}Barrage:{STAT} 80 shots over 5 tiles and 3 lanes, every 30 seconds. 3 in 4 are kernels, 1 in 4 is butter\n"
               "{KEYWORD}Damage:{STAT} 20 a kernel, 40 a butter, and butter stops a zombie for a while\n"
               "{KEYWORD}Health:{STAT} 600\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 2 barrages\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Melon Cannon on a Cob Cannon\n{SHORTLINE}\n"
               "{FLAVOR}Kernel Cannon doesn't do small bags. \"Eighty pieces,\" he says, \"and I counted the butter as pieces.\"";
    if (theSeedType == SeedType::SEED_KERNEL_NUT)   // v5.94
        return "Kernel Nuts are Jugger-nuts full of butter. Biting one is a mistake a zombie makes again and again.\n{SHORTLINE}\n"
               "{KEYWORD}Butter:{STAT} every zombie that bites him is buttered\n"
               "{KEYWORD}When he falls:{STAT} butter on the 3x3 tiles around his front. Each one stops the first zombie that steps on it\n"
               "{KEYWORD}Toughness:{STAT} 32000\n"
               "{KEYWORD}Nut power:{STAT} the more nuts on the lawn, the less every hit hurts him\n"
               "{KEYWORD}Power:{STAT} he never kills anybody\n"
               "{STAT}Nothing can crush him. Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Jugger-nut on a Cob Cannon\n{SHORTLINE}\n"
               "{FLAVOR}Kernel Nut says he's an open book. \"Go on,\" he says, \"take a bite.\" Nobody has ever finished the first chapter.";
    if (theSeedType == SeedType::SEED_KERNEL_MAW)
        return "Kernel Maws lob corn at a distance, swallow whoever gets close, and pay for every zombie in butter.\n{SHORTLINE}\n"
               "{KEYWORD}Kernels:{STAT} 3 every 0.75 seconds, 20 damage each, while he chews too\n"
               "{KEYWORD}Bite:{STAT} the zombie he locks on to, and all zombies within 1.5 tiles of his mouth. Then the 3x3 in front of him is full of butter\n"
               "{KEYWORD}Pays back:{STAT} a butter for a zombie, a kernel for an Imp, 2 butters and a kernel for a Gargantuar\n"
               "{KEYWORD}Health:{STAT} 600\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 1 bite, or 23 shots\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Titan Chomper Maw on a Cob Cannon\n{SHORTLINE}\n"
               "{FLAVOR}Kernel Maw always tips. \"Good service,\" he says with his mouth full, and throws the butter.";
    if (theSeedType == SeedType::SEED_KERNEL_PEA)   // v5.85
        return "Kernel Peas shoot corn as fast as a Gatling Pea Turret shoots peas, and some of it is butter.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} 12 kernels a shot, 20 each\n"
               "{KEYWORD}Butter:{STAT} up to 3 of them can be butter, which does 40 and stops a zombie for a while. Up to 6 when he is boosted\n"
               "{KEYWORD}Health:{STAT} 600\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 6 shots\n"
               "{KEYWORD}Rapid Charge:{STAT} after 100 shots without stopping he shoots twice as fast, until he stops\n"
               "{KEYWORD}Range:{STAT} his lane, over everything in the way\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Gatling Pea Turret on a Cob Cannon\n{SHORTLINE}\n"
               "{FLAVOR}Kernel Pea outranks everybody on the lawn. He says it's the hat. The others think it's the butter.";
    if (theSeedType == SeedType::SEED_CRYO_CANNON)
        return "Cryo Cannons are Cob Cannons that freeze the whole lawn with every shot.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} click him, then click where the cob should land\n"
               "{KEYWORD}Freeze:{STAT} every zombie on the lawn stops when he fires, and is slow after that\n"
               "{KEYWORD}Damage:{STAT} massive, like a Cob Cannon\n"
               "{KEYWORD}Health:{STAT} 600\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 1 shot\n"
               "{KEYWORD}Reload:{STAT} 35 seconds\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting an Ice-shroom on a Cob Cannon\n{SHORTLINE}\n"
               "{FLAVOR}Cryo Cannon keeps his cobs at minus forty. He says it locks in the flavor.";
    if (theSeedType == SeedType::SEED_PYRO_CANNON)
        return "Pyro Cannons are Cob Cannons with twice the blast, and they hardly ever have to wait.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} click him, then click where the cob should land\n"
               "{KEYWORD}Damage:{STAT} twice a Cob Cannon's, enough for a Gargantuar\n"
               "{KEYWORD}Health:{STAT} 600\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 1 shot\n"
               "{KEYWORD}Reload:{STAT} half a Cob Cannon's time\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Jalapeno on a Cob Cannon\n{SHORTLINE}\n"
               "{FLAVOR}Pyro Cannon isn't angry. He is just always the right temperature for popcorn.";
    if (theSeedType == SeedType::SEED_MELON_CANNON)
        return "Melon Cannons fire a barrage of melons that comes down wherever you point.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} click him, then click where the melons should land\n"
               "{KEYWORD}Barrage:{STAT} 40 melons over 5 tiles and 3 lanes. Half of them go for a zombie in there, the rest fall anywhere in it\n"
               "{KEYWORD}Damage:{STAT} heavy, and each melon splashes\n"
               "{KEYWORD}Health:{STAT} 600\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 1 barrage\n"
               "{KEYWORD}Reload:{STAT} 30 seconds\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} Jicamagicker, from a Melon-pult, a Kernel-pult and a Melon-pult side by side\n{SHORTLINE}\n"
               "{FLAVOR}Melon Cannon packs forty melons for every trip. \"You never know,\" he says. So far he has always known.";   // v5.42
    if (theSeedType == SeedType::SEED_MELON_TANK)
        return "Melon Tanks are Jugger-nuts on wheels, with a Melon Cannon's barrels. The wheels are only for show.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 32000\n"
               "{KEYWORD}Usage:{STAT} click him, then click where the melons should land\n"
               "{KEYWORD}Barrage:{STAT} 40 melons over 5 tiles and 3 lanes, every 30 seconds\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 1 barrage\n"
               "{KEYWORD}Nut power:{STAT} he takes less damage for each nut on the lawn, like a Jugger-nut\n"
               "{KEYWORD}Special:{STAT} Gargantuars can't smash him, and Zombonis can't drive over him\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Melon Cannon on a Jugger-nut, or a Jugger-nut on a Melon Cannon\n{SHORTLINE}\n"
               "{FLAVOR}Melon Tank has never lost a staring contest, a shoving contest or a melon.";
    if (theSeedType == SeedType::SEED_GATLING_CANNON)
        return "Gatling Cannons lob melons as fast as a Gatling Pea Turret shoots peas. You don't have to aim him.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} heavy, 5 melons a shot, and each one splashes\n"
               "{KEYWORD}Health:{STAT} 600\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 4 shots\n"
               "{KEYWORD}Rapid Charge:{STAT} after 100 shots without stopping he shoots twice as fast, until he stops\n"
               "{KEYWORD}Range:{STAT} his lane, over everything in the way\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Melon Cannon on a Gatling Pea Turret, or a Gatling Pea Turret on a Melon Cannon\n{SHORTLINE}\n"
               "{FLAVOR}Somebody asked Gatling Cannon if five melons at once isn't a bit much. He couldn't hear the question.";
    if (theSeedType == SeedType::SEED_CHOMPOMELON)
        return "Chompomelons swallow whoever gets close, and throw melons at everybody else.\n{SHORTLINE}\n"
               "{KEYWORD}Bite:{STAT} the zombie he locks on to, and all zombies within 1.5 tiles of his mouth\n"
               "{KEYWORD}Barrage:{STAT} click him and aim: 40 melons over 5 tiles and 3 lanes\n"
               "{KEYWORD}Health:{STAT} 600\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 1 bite or 1 barrage\n"
               "{KEYWORD}Reload:{STAT} 30 seconds, but twice as fast while a zombie is close to him\n"
               "{KEYWORD}Weakness:{STAT} he can't eat while he reloads, and he can't shoot while he eats\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Melon Cannon on a Titan Chomper Maw, or a Titan Chomper Maw on a Melon Cannon\n{SHORTLINE}\n"
               "{FLAVOR}Chompomelon spits out the seeds. That's where the melons come from, and nobody has asked him for a second helping since.";
    if (theSeedType == SeedType::SEED_BROAD_CANNON)
        return "Broad Cannons do everything a Brood-shroom does, and everything a Melon Cannon does.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 1000\n"
               "{KEYWORD}Fumes and spores:{STAT} a Brood-shroom's, by himself, all around him\n"
               "{KEYWORD}Barrage:{STAT} click him and aim: 40 melons over 5 tiles and 3 lanes, every 30 seconds\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 1 barrage, or 6 attacks right next to him\n"
               "{STAT}Sleeps during the day\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Melon Cannon on a Brood-shroom, or a Brood-shroom on a Melon Cannon\n{SHORTLINE}\n"
               "{FLAVOR}The little ones wanted to go to the fair. Broad Cannon built one: rides, fumes, and a melon for everybody.";
    if (theSeedType == SeedType::SEED_JUGGER_NUT)
        return "Jugger-nuts are huge walls that get tougher with every nut you plant, and nothing can crush them: a smash only cracks them.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 32000\n"
               "{KEYWORD}Power:{STAT} he doesn't attack, so a Buckethead is safe from him\n"
               "{KEYWORD}Nut power:{STAT} he takes less damage for each nut on the lawn, and he counts as one too. With 10 nuts he takes half, and from 20 nuts on a third\n"
               "{KEYWORD}Counts as nuts:{STAT} Wall-nuts, Tall-nuts, Macadamias, Explode-o-nuts, Giant Wall-nuts, Jugger-nuts, Peanut Titans, Chompizillas, Juggerboards, Melon Tanks, Jugger-pumpkins and Cabbage Tanks\n"
               "{KEYWORD}Special:{STAT} Gargantuars can't smash him, and Zombonis can't drive over him\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} Jicamagicker, from a Wall-nut, a Tall-nut and a Wall-nut side by side\n{SHORTLINE}\n"
               "{FLAVOR}A Gargantuar once hit Jugger-nut forty times in a row. \"Come in,\" said Jugger-nut.";   // v5.28
    if (theSeedType == SeedType::SEED_TANK_MAW)
        return "Tank Maws shoot like a Gatling Pea Turret, bite like a Titan Chomper Maw, and then shoot the heads of everybody they ate.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} normal, 3 peas\n"
               "{KEYWORD}Health:{STAT} 600\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 22 shots, or 1 bite\n"
               "{KEYWORD}Bite:{STAT} when a zombie gets close he stops shooting and swallows it, and all zombies within 1.5 tiles of his mouth. Then he chews, twice as fast as a Titan Chomper Maw\n"
               "{KEYWORD}Heads:{STAT} when he is done chewing he shoots 3 heads for every zombie. Each one does as much damage as that zombie had health left, so stronger zombies make stronger heads\n"
               "{KEYWORD}Weakness:{STAT} he can't shoot while he chews, and bosses are too big to swallow\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} planting a Gatling Pea Turret on a Titan Chomper Maw, or the other way around\n{SHORTLINE}\n"
               "{FLAVOR}Tank Maw was told never to talk with his mouth full. Nobody said anything about shooting.";   // v5.25
    if (theSeedType == SeedType::SEED_TITAN_CHOMPER)
        return "Titan Chomper Maws swallow every zombie near their mouth in one bite, even Gargantuars, then need a good long while to digest.\n{SHORTLINE}\n"
               "{KEYWORD}Bite:{STAT} the zombie he locks on to, and all zombies within 1.5 tiles of his mouth\n"
               "{KEYWORD}Health:{STAT} 600\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 1 bite\n"
               "{KEYWORD}Digesting:{STAT} 25 seconds for a Zombie, 34 for a Giga-gargantuar, 41 for ten of them\n"
               "{KEYWORD}Special:{STAT} move him with the Glove while his mouth is opening, and he still gets the zombie he locked on to, plus everybody at his new spot\n"
               "{KEYWORD}Weakness:{STAT} bosses are too big to swallow, he only takes a huge bite\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} Jicamagicker, on the middle one of 3 Chompers\n{SHORTLINE}\n"
               "{FLAVOR}Titan Chomper Maw flosses twice a day. The floss is a garden hose.";   // v5.24
    if (theSeedType == SeedType::SEED_GATLING_TURRET)
        return "Gatling Pea Turrets shoot 3 peas at a time, stacked on top of each other, and get faster the longer they shoot.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} normal, 3 peas\n"
               "{KEYWORD}Health:{STAT} 600, twice a Peashooter's\n"
               "{KEYWORD}Power:{STAT} kills a Buckethead in 22 shots\n"
               "{KEYWORD}Rapid Charge:{STAT} after 100 shots without stopping he shoots twice as fast, until he stops\n"
               "{KEYWORD}Weakness:{STAT} the top pea flies over Imps\n"
               "{STAT}Needs two tiles side by side\n"
               "{KEYWORD}Made by:{STAT} Jicamagicker, on a Threepeater with a Repeater on each side\n{SHORTLINE}\n"
               "{FLAVOR}\"I used to be three plants,\" says Gatling Pea Turret. \"We argued about where to aim. Now we argue a lot faster.\"";   // v5.21
    if (theSeedType == SeedType::SEED_COPPER_REED)
        return "Copper Reeds grab lightning out of the sky, day or night. Every strike makes them rustier, and zombies have to eat the rust first.\n{SHORTLINE}\n"
               "{KEYWORD}Lightning:{STAT} hurts zombies in the 3x3 around him and powers up the electric plants there\n"
               "{KEYWORD}Rust 1:{STAT} 50 health. Eating it does 20 damage\n"
               "{KEYWORD}Rust 2:{STAT} 150 health. Eating it does 50 damage\n"
               "{KEYWORD}Rust 3:{STAT} 450 health. Zombies that eat it die\n"
               "{KEYWORD}Thunderstrike:{STAT} all the lightning goes to him\n"
               "{KEYWORD}Won:{STAT} survive huge waves in Zombie Lab Endless\n{SHORTLINE}\n"
               "{FLAVOR}\"I'm not getting old,\" says Copper Reed. \"I'm getting crunchy.\"";   // v5.11
    if (theSeedType == SeedType::SEED_BLOVEPEATER)
        return "Blovepeaters shoot 2 peas at a time, and their Blovers blow close zombies back.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} normal, 2 peas\n"
               "{KEYWORD}Blovers:{STAT} when zombies get close, one Blover blows them back 3 tiles and gets tired. Then it's the other one's turn. Then both sleep for over a minute\n"
               "{KEYWORD}Can't push:{STAT} bosses and Bully Zombies\n"
               "{KEYWORD}Won:{STAT} beat the Fusion Lab\n{SHORTLINE}\n"
               "{FLAVOR}The Blovers take turns so nobody gets worn out. Blovepeater asked if he could have a turn resting too. They both blew him a raspberry.";   // v4.94
    if (theSeedType == SeedType::SEED_STAR_SHROOM)
        return "Star-shrooms shoot stars in 5 directions, but not very far.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} normal\n"
               "{KEYWORD}Range:{STAT} short, in 5 directions\n"
               "{KEYWORD}Special:{STAT} in All Out Attack, Cocoon-shrooms turn into him\n"
               "{KEYWORD}Sleeps during the day\n"
               "{KEYWORD}Won:{STAT} beat Moon 9\n{SHORTLINE}\n"
               "{FLAVOR}\"Reach for the stars,\" everybody told Star-shroom. He did. They were about three tiles away.";   // v4.87
    if (theSeedType == SeedType::SEED_COCOON_SHROOM)
        return "Cocoon-shrooms turn into the mushroom that fits the tile they're planted on.\n{SHORTLINE}\n"
               "{KEYWORD}Day:{STAT} Spore Shooter\n"
               "{KEYWORD}Night:{STAT} Puff-shroom\n"
               "{KEYWORD}Water, no Lily Pad:{STAT} Sea-shroom\n"
               "{KEYWORD}Roof, in a Flower Pot:{STAT} Pult-shroom\n"
               "{KEYWORD}Roof, no Flower Pot:{STAT} Unrooted-shroom\n"
               "{KEYWORD}All Out Attack:{STAT} Star-shroom\n"
               "{KEYWORD}Special:{STAT} he never sleeps, except as a Sea-shroom or Star-shroom in the day\n"
               "{KEYWORD}Won:{STAT} survive huge waves in Zombie Lab Endless\n{SHORTLINE}\n"
               "{FLAVOR}Everybody asks Cocoon-shroom what he wants to be when he grows up. \"Where am I standing?\" he asks back.";   // v4.77
    if (theSeedType == SeedType::SEED_UNROOTED_SHROOM)
        return "Unrooted-shrooms lob puffs at zombies far, far away.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} normal\n"
               "{KEYWORD}Range:{STAT} his whole lane\n"
               "{KEYWORD}Special:{STAT} he stands right on the roof, no Flower Pot needed, and a slanted roof doesn't stop his puffs\n"
               "{STAT}Sleeps during the day\n"
               "{KEYWORD}Won:{STAT} beat Moon 6\n{SHORTLINE}\n"
               "{FLAVOR}Unrooted-shroom pulled up his roots one day to see the world. He got as far as the roof. \"Nice view,\" he said, and stayed.";   // v4.65
    if (theSeedType == SeedType::SEED_MORTAR_SHROOM)
        return "Mortar-shrooms lob big spores that splash.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} moderate, splashes zombies nearby\n"
               "{KEYWORD}Range:{STAT} the whole lane, except the 1.5 tiles right by him\n"
               "{KEYWORD}Special:{STAT} he ignores zombies that are too close and shoots the ones behind them. A slanted roof doesn't stop his spores\n"
               "{STAT}Sleeps during the day\n"
               "{KEYWORD}Won:{STAT} beat Moon 2\n{SHORTLINE}\n"
               "{FLAVOR}Mortar-shroom isn't scared of zombies up close. He just can't see them over his own cap. Please don't tell him they're there.";   // v4.56
    if (theSeedType == SeedType::SEED_PULT_SHROOM)
        return "Pult-shrooms hurl puffs over whatever is in the way.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} normal\n"
               "{KEYWORD}Range:{STAT} medium, about 4 tiles\n"
               "{KEYWORD}Special:{STAT} his puffs go over screen doors, bushes and logs, and a slanted roof doesn't stop them\n"
               "{STAT}Sleeps during the day\n"
               "{KEYWORD}Won:{STAT} beat Moon 1\n{SHORTLINE}\n"
               "{FLAVOR}Pult-shroom taught himself to throw because nobody would pick him for the team. Now everybody wants him on the team. He says he'll think about it.";   // v4.55
    if (theSeedType == SeedType::SEED_BLOOM_O_RANG)
        return "Bloom-o-rangs throw boomerangs that come back.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} normal, once on the way out and once on the way back\n"
               "{KEYWORD}Range:{STAT} up to 3 zombies each way\n"
               "{KEYWORD}Roof:{STAT} on the slanted part her boomerang bounces off the roof and does 5 damage to her. Dig her up before it lands and it hits the next plant or zombie instead\n"
               "{KEYWORD}Won:{STAT} survive huge waves in Zombie Lab Endless\n{SHORTLINE}\n"
               "{FLAVOR}Bloom-o-rang has never lost anything. Hats, keys, frisbees, one very confused bird: they all come back to her.";   // v4.51
    if (theSeedType == SeedType::SEED_MEGA_JALAPENO)
        return "Mega Jalapenos burn a whole row and a whole column at once.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} massive\n"
               "{KEYWORD}Range:{STAT} every zombie in his row and in his column\n"
               "{KEYWORD}Usage:{STAT} single use, instant\n"
               "{KEYWORD}Special:{STAT} burns bushes, logs and ladders and melts ice and snow both ways\n"
               "{KEYWORD}Won:{STAT} beat Forest 5\n{SHORTLINE}\n"
               "{FLAVOR}\"Left, right, up or down?\" they asked him. Mega Jalapeno never was good at picking just one.";   // v4.48
    if (theSeedType == SeedType::SEED_LUME_SHROOM)
        return "Lume-shrooms light up a big piece of the lawn, then they're gone.\n{SHORTLINE}\n"
               "{KEYWORD}Light:{STAT} 3 tiles every way, for 6 seconds\n"
               "{KEYWORD}Special:{STAT} zombies in the light lose their buffs, and drop a small sun if they're beaten there\n"
               "{KEYWORD}Special:{STAT} clears fog, and needs no Flower Pot on the roof\n"
               "{STAT}Sleeps during the day\n"
               "{KEYWORD}Won:{STAT} beat Forest 4\n{SHORTLINE}\n"
               "{FLAVOR}Lume-shroom has one speed: ON. He'd love to stay and chat, but he only has six seconds. Hi! Bye!";   // v4.46
    if (theSeedType == SeedType::SEED_BONK_CHOY)
        return "Bonk Choys punch zombies that get close.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} normal, but he punches every 0.36 seconds\n"
               "{KEYWORD}Range:{STAT} short, in front of him and right behind him\n"
               "{KEYWORD}Special:{STAT} he always punches the closest zombie\n"
               "{KEYWORD}Won:{STAT} beat Forest 3\n{SHORTLINE}\n"
               "{FLAVOR}Bonk Choy says he only punches to say hello. He says hello a lot. He is a very friendly vegetable.";   // v4.43
    if (theSeedType == SeedType::SEED_CHARD_GUARD)
        return "Chard Guards throw zombies back with their leaves.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} 1500\n"
               "{KEYWORD}Leaves:{STAT} he has 3. Each one throws the zombies close to him 3 tiles back\n"
               "{KEYWORD}Special:{STAT} with no leaves he is just a wall. Wall-nut First Aid heals him and brings his leaves back\n"
               "{KEYWORD}Blover:{STAT} blows thrown zombies away before they land\n"
               "{KEYWORD}Weakness:{STAT} Gargantuars, machines and bosses are too heavy to throw\n"
               "{KEYWORD}Won:{STAT} beat Forest 2\n{SHORTLINE}\n"
               "{FLAVOR}Chard Guard is not grumpy. This is just his face. He has asked everyone to please step back.";   // v4.39
    if (theSeedType == SeedType::SEED_BEESHOOTER)
        return "Beeshooters shoot bees, forward and backward.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} normal\n"
               "{KEYWORD}Special:{STAT} he sees and shoots right through bushes\n"
               "{KEYWORD}Flowers:{STAT} a bee gets 5 stronger for each Sunflower, Marigold or Cactus it flies through, 10 for a Twin Sunflower, up to 4 flowers\n"
               "{KEYWORD}Won:{STAT} beat Forest 1\n{SHORTLINE}\n"
               "{FLAVOR}Beeshooter never gets lonely. \"I've got a whole hive of friends,\" he says, and then sneezes one out.";   // v4.36
    if (theSeedType == SeedType::SEED_SEASHOOTER)
        return "Seashooters shoot peas, and on water they shoot three at once.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} normal\n"
               "{KEYWORD}Usage:{STAT} goes on land or right on water, no Lily Pad needed\n"
               "{KEYWORD}Special:{STAT} on water, two more peas fly out at an angle, in a V\n"
               "{KEYWORD}Won:{STAT} beat Deep Dark Sea 2\n{SHORTLINE}\n"
               "{FLAVOR}Seashooter wears his shell like a sun hat. \"Three peas, no waiting,\" he gurgles.";
    if (theSeedType == SeedType::SEED_MOON_BATH_SHROOM)
        return "Moon-bath-shrooms make more sun the longer they live.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} goes on water, like a Sea-shroom\n"
               "{KEYWORD}Sun:{STAT} each sun is worth 5 more than the last, forever. Starts at 20, 30 in the Deep Sea, 45 in the Deep Dark Sea\n"
               "{KEYWORD}Won:{STAT} beat Deep Dark Sea 1\n{SHORTLINE}\n"
               "{FLAVOR}Every night Moon-bath-shroom floats on his back and soaks up the moonlight. \"Saving it for later,\" he says.";
    if (theSeedType == SeedType::SEED_SOLAR_PEA)
        return "Solar Pea is a god. His beam never stops.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} a beam down his lane that jumps to zombies in the lanes above and below, and hits harder with every jump. Even harder past a Plantern\n"
               "{KEYWORD}Special:{STAT} flies; now and then a sun ball (800 in a 3x3); only 1 at a time\n"
               "{KEYWORD}Plant Food:{STAT} pulls in the sun, then 8000 to every zombie, 5 plants gone, 3 fire patches\n"
               "{KEYWORD}Won:{STAT} The Gods, every 3 huge waves\n{SHORTLINE}\n"
               "{FLAVOR}Solar Pea doesn't need to blink. The sun never asks him to.";
    if (theSeedType == SeedType::SEED_ROOTED_PUMPKIN)
        return "Rooted Pumpkins have roots deep in the ground.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} as tough as a Tall-nut\n"
               "{KEYWORD}Usage:{STAT} goes around a plant, like a Pumpkin\n"
               "{KEYWORD}Special:{STAT} the tide can't wash away the plant inside. Fire plants inside still get wet and must heat up again: a wet Fire Pea shoots plain peas, a wet Torchwood does nothing, a wet Jalapeno waits\n"
               "{KEYWORD}Won:{STAT} Zombie Lab Endless, every 3 huge waves\n{SHORTLINE}\n"
               "{FLAVOR}Rooted Pumpkin was told to put down roots. He took it very seriously.";
    if (theSeedType == SeedType::SEED_PEA_VINE)
        return "Pea Vines wrap around a plant and shoot peas from the top.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} goes on another plant. Zombies can't eat it, but it falls off when that plant is gone\n"
               "{KEYWORD}Damage:{STAT} normal, like a Peashooter\n"
               "{KEYWORD}Special:{STAT} peashooters in the 3x3 around it shoot 1.5x as fast (not gods)\n"
               "{KEYWORD}Won:{STAT} Zombie Lab Endless, every 3 huge waves\n{SHORTLINE}\n"
               "{FLAVOR}Pea Vine never learned to stand up on his own. \"Why would I? Everyone gives great piggyback rides.\"";
    if (theSeedType == SeedType::SEED_HOLY_VINE)
        return "Holy Vine is a god. It makes other gods stronger.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} goes on another plant, only 1 at a time\n"
               "{KEYWORD}Damage:{STAT} zombies in the 3x3 around it take damage all the time\n"
               "{KEYWORD}Special:{STAT} gods in the 3x3 around it are stronger: Solar Pea's beam 1.5x, Lunar-shroom shoots 1.5x as fast\n"
               "{KEYWORD}Plant Food:{STAT} 1500 to every zombie in the 3x3, and every god is healed\n"
               "{KEYWORD}Won:{STAT} The Gods, every 3 huge waves\n{SHORTLINE}\n"
               "{FLAVOR}Holy Vine hums all day. Nobody knows the song, but every god knows the words.";
    if (theSeedType == SeedType::SEED_LUNAR_SHROOM)
        return "Lunar-shroom is a god of the night sky.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} tons of spores down her lane, and now and then a big spore shaped like a Puff-shroom or Sea-shroom (300)\n"
               "{KEYWORD}Special:{STAT} sleeps in the day (a Coffee Bean or Holy Vine wakes her); only 1 at a time. With a Solar Pea on the lawn they both slow down and argue sometimes, and stop shooting\n"
               "{KEYWORD}Plant Food:{STAT} a mini moon: 2500 in a plus shape, and leaves craters\n"
               "{KEYWORD}Won:{STAT} The Gods, every 3 huge waves\n{SHORTLINE}\n"
               "{FLAVOR}Lunar-shroom and Solar Pea have not spoken since the Great Eclipse. Well, they have spoken. Mostly yelling.";
    if (theSeedType == SeedType::SEED_FIRE_PEA)
        return "Fire Peas shoot peas that are on fire.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} double, fire peas\n"
               "{KEYWORD}Special:{STAT} next to a Solar Pea she shoots faster and harder\n"
               "{KEYWORD}Won:{STAT} Zombie Lab Endless, every 3 huge waves\n{SHORTLINE}\n"
               "{FLAVOR}Fire Pea isn't angry. She's just very, very warm.";
    if (theSeedType == SeedType::SEED_SCYLLA)
        return "Scylla Leviathan floods the lawn with homing spores.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} light, but about 8 spores a second\n"
               "{KEYWORD}Range:{STAT} any zombie, the spores home in\n"
               "{KEYWORD}Usage:{STAT} goes on a Lily Pad\n"
               "{KEYWORD}Special:{STAT} plant a Lily Pad or a Sea-shroom on her to feed her: each one makes her shoot faster and gives her more health, and they stack\n"
               "{KEYWORD}Won:{STAT} beat Deep Dark Sea 5\n{SHORTLINE}\n"
               "{FLAVOR}Scylla Leviathan has three mouths and is hungry in all of them.";
    if (theSeedType == SeedType::SEED_GIGA_CATTAIL)
        return "{KEYWORD}Damage:{STAT} normal, spike missiles heavy\n"
               "{KEYWORD}Range:{STAT} any zombie, like a Cattail\n"
               "{KEYWORD}Usage:{STAT} goes on a Lily Pad\n"
               "{KEYWORD}Special:{STAT} everything an Electric Cattail does. Plant a Lily Pad or a Sea-shroom on her to feed her: each one makes her shoot faster and gives her more health, and they stack. A Lily Pad gives more than a Sea-shroom.\n"
               "{KEYWORD}Won:{STAT} beat Deep Sea 5\n{SHORTLINE}\n"
               "{FLAVOR}Giga Cattail ate Giga Poseidon's lunch. Then she ate Giga Poseidon's dinner. \"Lily Pads are a snack,\" she says, \"but Sea-shrooms are dessert.\"";
    if (theSeedType == SeedType::SEED_ELECTRIC_CATTAIL)
        return "{KEYWORD}Damage:{STAT} normal, spike missiles heavy\n"
               "{KEYWORD}Range:{STAT} any zombie, like a Cattail\n"
               "{KEYWORD}Usage:{STAT} goes on a Lily Pad\n"
               "{KEYWORD}Special:{STAT} every 3rd spike paralyzes the zombie it hits for 2 seconds; every 5th shot is a spike missile (4x damage, 3 seconds)\n"
               "{KEYWORD}Won:{STAT} beat Deep Sea 4";   // v3.24: Bubba's Chinese flavor text is a picture under this (AlmanacDialog.cpp)
    if (theSeedType == SeedType::SEED_LEAF_MASK)
        return "Leaf Masks make Scaredy-shrooms brave.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} single use, planted on a Scaredy-shroom like a Coffee Bean\n"
               "{KEYWORD}Special:{STAT} that Scaredy-shroom wears the mask and never hides again, in the Deep Sea or anywhere\n"
               "{KEYWORD}Won:{STAT} beat Deep Sea 3\n{SHORTLINE}\n"
               "{FLAVOR}\"If the zombies can't see my face, they can't scare me,\" says Scaredy-shroom. Nobody has the heart to tell him that's not how it works.";
    if (theSeedType == SeedType::SEED_WATER_POT)
        return "Water Pots bring the sea to land.\n{SHORTLINE}\n"
               "{KEYWORD}Special:{STAT} goes on land or the roof. Lily Pads, Tangle Kelp and Sea-shrooms can go in it. Put a Lily Pad in it and any plant (a Cattail too) can go on top\n"
               "{KEYWORD}Can't hold:{STAT} land plants by themselves (they need a Lily Pad in it)\n"
               "{KEYWORD}Won:{STAT} beat Deep Sea 2\n{SHORTLINE}\n"
               "{FLAVOR}Water Pot is a Flower Pot with well... water in it. \"I'm basically a tiny pool,\" he says. Nobody has ever gone swimming in him.";
    if (theSeedType == SeedType::SEED_EARTH_PAD)
        return "Earth Pads let you plant anywhere: land, water or the roof.\n{SHORTLINE}\n"
               "{KEYWORD}Special:{STAT} plants on it need no Lily Pad or Flower Pot. Spikeweeds and Spikerocks can go on it too, even on water or the roof\n"
               "{KEYWORD}Can't hold:{STAT} sea plants (Lily Pad, Tangle Kelp, Sea-shroom, Cattail)\n"
               "{KEYWORD}Won:{STAT} beat Deep Sea 1\n{SHORTLINE}\n"
               "{FLAVOR}Earth Pad grew up at the bottom of the sea, where the mud is. \"The Lily Pads always called me the dirty one,\" he says.";
    if (theSeedType == SeedType::SEED_GHOST_PEPPER)
        return "Ghost Peppers haunt zombies near them, then blow up.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} about 40 a second, then 300 in the blast\n"
               "{KEYWORD}Range:{STAT} 5 tiles of its lane, then a 3x3 blast\n"
               "{KEYWORD}Usage:{STAT} blows up 10 seconds after it's planted\n"
               "{KEYWORD}Special:{STAT} floats, so zombies can't eat it, and it goes on water or the roof without a Lily Pad or Flower Pot\n"
               "{KEYWORD}Won:{STAT} beat Plant-o-ween\n{SHORTLINE}\n"
               "{FLAVOR}Ghost Pepper used to be a Jalapeno. She doesn't like to talk about it. BOO!";
    if (theSeedType == SeedType::SEED_APPLEJACK_SHOOTER)
        return "Applejack Shooters shoot cereal at zombies.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} normal, just like a pea\n"
               "{KEYWORD}Cost:{STAT} 999 sun\n"
               "{KEYWORD}Special:{STAT} none. He's just a Peashooter\n"
               "{KEYWORD}Won:{STAT} beat April Fools\n{SHORTLINE}\n"
               "{FLAVOR}Applejack Shooter says his cereal is part of a balanced breakfast. Nobody has ever seen the rest of the breakfast.";
    if (theSeedType == SeedType::SEED_CORNUCOPIA_PULT)
        return "Cornucopia-pults lob a whole feast at zombies.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} depends on the food\n"
               "{KEYWORD}Range:{STAT} lobbed\n"
               "{KEYWORD}Special:{STAT} lobs 2 foods at a time, sometimes 3: kernels, cabbages, butter, frozen lettuce, melons and winter melons (commonest first)\n"
               "{KEYWORD}Won:{STAT} beat Food Fight\n{SHORTLINE}\n"
               "{FLAVOR}Cornucopia-pult always brings enough for everyone. The zombies never say thank you.";
    if (theSeedType == SeedType::SEED_MEGA_CHOMPER)
        return "Mega Chompers chew four times as fast.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} massive\n"
               "{KEYWORD}Range:{STAT} very short\n"
               "{KEYWORD}Special:{STAT} chews 4 times as fast as a Chomper\n"
               "{KEYWORD}Special:{STAT} bites zombies he can't swallow (like Gargantuars) for 10 times the damage\n"
               "{KEYWORD}Sold:{STAT} in the shop once all of Jurassic Marsh is beaten\n{SHORTLINE}\n"
               "{FLAVOR}\"Dinner was a long time ago,\" says Mega Chomper. It was four seconds ago.";
    if (theSeedType == SeedType::SEED_MEGA_THREEPEATER)
    {
        return "Mega Threepeaters shoot a different pea from each head.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} normal, fire on the bottom lane\n"
               "{KEYWORD}Range:{STAT} three lanes\n"
               "{KEYWORD}Top:{STAT} peas that knock zombies back\n"
               "{KEYWORD}Middle:{STAT} snow peas that slow zombies\n"
               "{KEYWORD}Bottom:{STAT} fire peas that splash\n"
               "{KEYWORD}Plant Food:{STAT} rapid-fires in three lanes\n{SHORTLINE}\n"
               "{FLAVOR}The three heads never agree on anything. \"That's the point,\" says the middle one, shivering.";
    }
    if (theSeedType == SeedType::SEED_MEGA_DOOM)
    {
        return "Mega Doom-shrooms grow bigger and bigger until they explode, then shrink back and start over.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} massive, every 40 seconds\n"
               "{KEYWORD}Range:{STAT} all zombies in a very large area\n"
               "{KEYWORD}Special:{STAT} leaves lava that only Mega Doom-shrooms can be planted on\n"
               "{KEYWORD}Special:{STAT} Puff-shroom spores catch fire over lava\n"
               "{KEYWORD}Plant Food:{STAT} grows him to full size at once\n"
               "{KEYWORD}Sleeps during the day\n{SHORTLINE}\n"
               "{FLAVOR}\"I'm not angry,\" says Mega Doom-shroom. \"I'm just growing.\" Then he explodes. Then he says it again.";
    }
    if (theSeedType == SeedType::SEED_MEGA_GATLING)
    {
        return "Mega Gatling Peas shoot four peas at a time, and fuse with other peashooters.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} normal (4 peas at a time)\n"
               "{KEYWORD}Special:{STAT} planted on his own, no Repeater needed\n"
               "{KEYWORD}Special:{STAT} now and then uses Plant Food by himself\n"
               "{KEYWORD}Fusion:{STAT} plant one peashooter on him (Snow Pea, Repeater, Threepeater, Split Pea, Gatling Pea or Skyshooter). "
               "One at a time; a new one replaces the old. His Plant Food storm changes with it\n{SHORTLINE}\n"
               "{FLAVOR}The black helmet isn't for protection. \"It's for intimidation,\" he says. Nobody has the heart to tell him it isn't working.";
    }
    if (theSeedType == SeedType::SEED_COLDSLAW_PULT)
    {
        return "Coldslaw-pults lob frozen heads of lettuce that slow zombies down.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} medium\n"
               "{KEYWORD}Range:{STAT} lobbed\n"
               "{KEYWORD}Special:{STAT} slows zombies\n"
               "{KEYWORD}Must be planted on cabbage-pults\n"
               "{KEYWORD}Plant Food:{STAT} freezes every zombie\n{SHORTLINE}\n"
               "{FLAVOR}\"Everybody says I'm cold,\" says Coldslaw-pult. \"I'm not cold. I'm just crisp. There's a difference.\"";
    }
    if (theSeedType == SeedType::SEED_MACADAMIA)
    {
        return "Macadamia Nuts are small walls that go on top of Puff-shrooms.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} low\n"
               "{KEYWORD}Must be planted on puff-shrooms\n"
               "{KEYWORD}Plant Food:{STAT} a huge health shield\n"
               "{KEYWORD}Reinforce-mint:{STAT} a huge health shield\n{SHORTLINE}\n"
               "{FLAVOR}\"Small? Me?\" says Macadamia Nut. \"I'm fun-sized. Look it up.\"";
    }
    if (theSeedType == SeedType::SEED_SKY_POT)
    {
        return "Sky Pots are Flower Pots that grew wings. Put one anywhere, even out on open sky, and plant on top of it.\n{SHORTLINE}\n"
               "{KEYWORD}Special:{STAT} goes on grass, water, roof or open sky\n"
               "{KEYWORD}Special:{STAT} any plant can be planted in it\n{SHORTLINE}\n"
               "{FLAVOR}Sky Pot isn't scared of heights. It's scared of being dropped. Which is different, it insists.";
    }
    if (theSeedType == SeedType::SEED_MOON_BEAN)
    {
        return "Moon Beans glow with moonlight that stings every zombie next to them. When one gets eaten, it leaves sun behind.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} light, all around it (3x3)\n"
               "{KEYWORD}Special:{STAT} gives 15 sun when a zombie eats it\n"
               "{KEYWORD}Plant Food:{STAT} a moonburst that hits hard and drops sun\n{SHORTLINE}\n"
               "{FLAVOR}Moon Bean is not a real moon. He knows. He just doesn't like to talk about it.";
    }
    if (theSeedType == SeedType::SEED_SPINAPPLE)
    {
        return "Spinapples spin so fast they can fly. Zombies have to chew through them, and shots bounce right off.\n{SHORTLINE}\n"
               "{KEYWORD}Toughness:{STAT} high\n"
               "{KEYWORD}Special:{STAT} bats Imp Attacker shots back at them\n"
               "{KEYWORD}Special:{STAT} flies, so it can be planted on air and water\n"
               "{KEYWORD}Plant Food:{STAT} armor that doubles its health\n{SHORTLINE}\n"
               "{FLAVOR}Spinapple used to guard the airship's orchard. An apple a day keeps the zombies away, he says. Nobody has the heart to tell him that's not how it goes.";
    }
    if (theSeedType == SeedType::SEED_SKYSHOOTER)
    {
        return "Skyshooters fly over the battlefield, shooting peas twice as fast as a Peashooter.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} normal\n"
               "{KEYWORD}Firing speed:{STAT} 2x\n"
               "{KEYWORD}Special:{STAT} sometimes knocks zombies back\n"
               "{KEYWORD}Special:{STAT} flies, so it can be planted on air and water\n"
               "{KEYWORD}Plant Food:{STAT} rapid-fires peas\n{SHORTLINE}\n"
               "{FLAVOR}Skyshooter won his wings in the clouds over Sky City. He hasn't touched the ground since, and he says he never will.";
    }
    if (theSeedType == SeedType::SEED_HURRIKALE)
    {
        return "Hurrikale blows zombies in its lane back and freezes them.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} single use, instant\n"
               "{KEYWORD}Special:{STAT} pushes zombies back and freezes them\n"
               "{KEYWORD}Plant Food:{STAT} blows back every lane\n{SHORTLINE}\n"
               "{FLAVOR}Hurrikale has never once had a bad hair day. It says the secret is to just keep spinning.";
    }
    static const char* kFlavor[NUM_FAMILIES] = {
        "",
        "Appease-mint smells like fresh peas. Peashooters say it's the best thing that ever happened to them, after sunlight.",
        "Enlighten-mint glows like a tiny sun. Sunflowers have started a fan club. It meets every morning.",
        "Bombard-mint is very excited all the time. Nobody knows why. Nobody wants to ask.",
        "Reinforce-mint does a hundred push-ups a day. It says Wall-nuts could do it too if they had arms.",
        "Winter-mint is always cold to the touch. It keeps a scarf on, just in case.",
        "Enforce-mint takes its job very seriously. Too seriously, some say. It once gave a Chomper a parking ticket.",
        "Ail-mint smells terrible, and it's proud of it. The mushrooms love it.",
        "Contain-mint likes everything in its place. Its leaves are always perfectly organized.",
        "Enchant-mint stares at you. Keep looking. Keep looking. You feel like buying more mints.",
        "Spear-mint is sharp, in every sense of the word. It does crossword puzzles in pen.",
        "Pepper-mint is spicy and cool at the same time. It can't decide which, so it's both.",
        "Arma-mint once lobbed a watermelon over a house. It still talks about it.",
        "Fila-mint has never paid an electric bill. The electric company has stopped sending people over to ask.",
    };
    static const char* kFamilyPlants[NUM_FAMILIES] = {
        "", "pea plants, Starfruit and Torchwood", "sun plants", "Cherry Bomb, Potato Mine and Doom-shroom",
        "Wall-nut, Tall-nut, Pumpkin and Garlic", "Snow Pea, Ice-shroom, Winter Melon, Coldslaw-pult and Iceberg Lettuce",
        "Chomper, Squash and Tangle Kelp", "the shooting mushrooms", "Grave Buster, Lily Pad, Blover and Magnet-shroom",
        "Hypno-shroom and Imitater", "Spikeweed, Spikerock, Cactus and Cattail", "Jalapeno",
        "the pults and Cob Cannon", "Electric Currant, Electric Pea, Lightning Reed, Zaptail, Volt-shroom, Copper Reed, Mortar Zapper-pult, Electric Cattail and Giga Cattail",
    };
    static const char* kBonus[NUM_FAMILIES] = {
        "", "", "drops 3 big suns", "", "", "chills every zombie", "", "", "", "hypnotizes the closest zombie", "", "burns its lane", "", "lightning strikes up to 5 zombies",
    };
    PlantFamily aFamily = Family_OfMint(theSeedType);
    if (aFamily == FAMILY_NONE)
        return "";
    std::string aText = std::string(Family_Name(aFamily)) + " powers up its whole family for 20 seconds.\n{SHORTLINE}\n"
        "{KEYWORD}Family:{STAT} " + kFamilyPlants[aFamily] + "\n"
        "{KEYWORD}Boost:{STAT} twice as fast, twice the damage\n";
    if (kBonus[aFamily][0] != '\0')
        aText += std::string("{KEYWORD}When planted:{STAT} ") + kBonus[aFamily] + "\n";
    aText += "{KEYWORD}Plant Food:{STAT} the whole family gets Plant Food\n{SHORTLINE}\n{FLAVOR}";
    aText += kFlavor[aFamily];
    return aText;
}

bool Family_GetPlantTint(SeedType theSeedType, Color& theColor)
{
    if (Primal_SeedTint(theSeedType, theColor))
        return true;   // PvZ 1.5: Primal plants and the Mega Chomper on seed packets
    if (theSeedType == SeedType::SEED_COLDSLAW_PULT)
    {
        theColor = Color(70, 150, 255);   // multiplied, plus a blue glow on top (Family_LettuceGlow)
        return true;
    }
    if (theSeedType == SeedType::SEED_HURRIKALE && !ModArt_Known("hurrikale_head"))
    {
        theColor = Color(150, 215, 255);  // an icy Blover (only if Bubba's Hurrikale art is missing)
        return true;
    }
    if (theSeedType == SeedType::SEED_SKYSHOOTER)
    {
        theColor = Color(170, 225, 255);  // a sky-blue Peashooter
        return true;
    }
    if (theSeedType == SeedType::SEED_MOON_BEAN && !ModArt_Known("moon_bean"))
    {
        theColor = Color(255, 250, 170);  // a pale moonlit Sunflower (only if Bubba's art is missing)
        return true;
    }
    if (theSeedType == SeedType::SEED_SPINAPPLE && !ModArt_Known("spinapple"))
    {
        theColor = Color(255, 90, 80);    // an apple-red Wall-nut (only if Bubba's art is missing)
        return true;
    }
    if (Family_IsMint(theSeedType))
    {
        theColor = Family_Color(Family_OfMint(theSeedType));
        return true;
    }
    return false;
}

// ---- Seed chooser pages ---------------------------------------------------------------------

static const std::vector<SeedType>& ChooserOrder(bool theCompact)
{
    // Original chooser layout (each plant in its usual spot). The PvZ 1.5 plants
    // (Coldslaw-pult and the mints) get the second tab.
    static std::vector<SeedType> sOrder[2];
    std::vector<SeedType>& aOrder = sOrder[theCompact ? 1 : 0];
    if (aOrder.empty())
    {
        int aLast = theCompact ? static_cast<int>(SeedType::SEED_GATLINGPEA) : static_cast<int>(SeedType::SEED_IMITATER);
        for (int i = 0; i < aLast; i++)
            aOrder.push_back(static_cast<SeedType>(i));
        if (!theCompact)
        {
            // v4.53 (Bubba): page 2 fills up first (48), only what doesn't fit goes on page 3
            for (int i = SeedType::SEED_COLDSLAW_PULT; i <= SeedType::SEED_SCYLLA; i++)
                aOrder.push_back(static_cast<SeedType>(i));
            aOrder.push_back(SeedType::SEED_FIRE_PEA);   // v4.01 (the gods have their own page, GodsPage)
            aOrder.push_back(SeedType::SEED_PEA_VINE);   // v4.06
            aOrder.push_back(SeedType::SEED_ROOTED_PUMPKIN);   // v4.25
            aOrder.push_back(SeedType::SEED_BEESHOOTER);       // v4.36
            aOrder.push_back(SeedType::SEED_CHARD_GUARD);      // v4.39
            aOrder.push_back(SeedType::SEED_BONK_CHOY);        // v4.43
            aOrder.push_back(SeedType::SEED_LUME_SHROOM);      // v4.46
            aOrder.push_back(SeedType::SEED_MEGA_JALAPENO);    // v4.48
            aOrder.push_back(SeedType::SEED_BLOOM_O_RANG);     // v4.51
            aOrder.push_back(SeedType::SEED_PULT_SHROOM);      // v4.55
            aOrder.push_back(SeedType::SEED_MORTAR_SHROOM);    // v4.56
            aOrder.push_back(SeedType::SEED_BLOOD_ORANGE);     // v4.60
            aOrder.push_back(SeedType::SEED_LIGHTNING_REED);   // v4.62
            aOrder.push_back(SeedType::SEED_BIRD_FEEDER);      // v4.62
            aOrder.push_back(SeedType::SEED_VOLT_SHROOM);      // v4.63
            aOrder.push_back(SeedType::SEED_MEGA_MAGNET);      // v4.63
            aOrder.push_back(SeedType::SEED_UNROOTED_SHROOM);  // v4.65
            aOrder.push_back(SeedType::SEED_ZAPTAIL);          // v4.65
            aOrder.push_back(SeedType::SEED_BOWLING_BULB);     // v4.66
            aOrder.push_back(SeedType::SEED_MEGA_BOWLING_BULB);// v4.68
            aOrder.push_back(SeedType::SEED_SPORE_SHOOTER);    // v4.77
            aOrder.push_back(SeedType::SEED_COCOON_SHROOM);    // v4.77
            aOrder.push_back(SeedType::SEED_STAR_SHROOM);      // v4.87
            aOrder.push_back(SeedType::SEED_MORTAR_ZAPPER);    // v4.93
            aOrder.push_back(SeedType::SEED_BLOVEPEATER);      // v4.94
            aOrder.push_back(SeedType::SEED_ACID_SHROOM);      // v5.09
            aOrder.push_back(SeedType::SEED_COPPER_REED);      // v5.11
            aOrder.push_back(SeedType::SEED_JICAMAGICKER);     // v5.21
            aOrder.push_back(SeedType::SEED_MARIGOLD_SPROUT);  // v5.31
            aOrder.push_back(SeedType::SEED_GOO_SHROOM);       // v5.32
            aOrder.push_back(SeedType::SEED_GOO_PEASHOOTER);   // v5.33
            aOrder.push_back(SeedType::SEED_POPCORN_PULT);     // v5.35
            aOrder.push_back(SeedType::SEED_PUMPKIN_PULT);
            aOrder.push_back(SeedType::SEED_CANTALOUPE_PULT);
            aOrder.push_back(SeedType::SEED_ICEBERG);          // v5.37
            aOrder.push_back(SeedType::SEED_ELECTRIC_CURRANT); // v5.56
            aOrder.push_back(SeedType::SEED_MINT_FILA);
            aOrder.push_back(SeedType::SEED_ELECTRIC_PEA);     // v5.64
        }
    }
    return aOrder;
}

static int PageSize(bool theCompact)
{
    return theCompact ? 40 : CHOOSER_SLOTS_PER_PAGE;
}

// v4.01 (Bubba): in The Gods the last page is GODS, with only the gods
static int BasePages(bool theCompact);
static bool HasGodsPage() { return Gods_Active() || Purgatory_HolyPower(); }   // v4.18: Zombie Purgatory's Holy Power

static int ChooserIndexOf(SeedType theSeedType, bool theCompact)
{
    const auto& aOrder = ChooserOrder(theCompact);
    auto aFound = std::find(aOrder.begin(), aOrder.end(), theSeedType);
    return aFound == aOrder.end() ? -1 : static_cast<int>(aFound - aOrder.begin());
}

int Family_ChooserPageOf(SeedType theSeedType, bool theCompact)
{
    for (int i = 0; i < Gods_NumGods(); i++)
        if (Gods_GodAt(i) == theSeedType)
            return HasGodsPage() ? BasePages(theCompact) : -1;
    int aIndex = ChooserIndexOf(theSeedType, theCompact);
    return aIndex < 0 ? -1 : aIndex / PageSize(theCompact);
}

int Family_ChooserSlotOf(SeedType theSeedType, bool theCompact)
{
    for (int i = 0; i < Gods_NumGods(); i++)
        if (Gods_GodAt(i) == theSeedType)
            return i;
    int aIndex = ChooserIndexOf(theSeedType, theCompact);
    return aIndex < 0 ? 0 : aIndex % PageSize(theCompact);
}

// v4.53: the Almanac's plant pages follow the seed chooser's. v5.23: the gods and titans have tabs of their own there, so
// they (and Jicamagicker, who makes the titans) leave no gap on the plant pages
int Family_AlmanacIndexOf(SeedType theSeedType)
{
    int aIndex = std::max(0, ChooserIndexOf(theSeedType, false));
    int aJicamagicker = ChooserIndexOf(SeedType::SEED_JICAMAGICKER, false);
    return aJicamagicker >= 0 && aIndex > aJicamagicker ? aIndex - 1 : aIndex;
}

int Family_AlmanacNumPlants()
{
    return static_cast<int>(ChooserOrder(false).size()) - 1;   // without Jicamagicker
}

SeedType Family_SeedAtSlot(int thePage, int theSlot, bool theCompact)
{
    if (HasGodsPage() && thePage == BasePages(theCompact))
        return Gods_GodAt(theSlot);
    const auto& aOrder = ChooserOrder(theCompact);
    size_t aIndex = static_cast<size_t>(thePage * PageSize(theCompact) + theSlot);
    return aIndex < aOrder.size() ? aOrder[aIndex] : SeedType::SEED_NONE;
}

static int gChooserPage = 0;

int Family_ChooserPage()
{
    return gChooserPage;
}

void Family_SetChooserPage(int thePage, bool theCompact)
{
    gChooserPage = std::clamp(thePage, 0, Family_NumChooserPages(theCompact) - 1);
}

static int BasePages(bool theCompact)
{
    int aSize = PageSize(theCompact);
    return (static_cast<int>(ChooserOrder(theCompact).size()) + aSize - 1) / aSize;
}

int Family_NumChooserPages(bool theCompact)
{
    return BasePages(theCompact) + (HasGodsPage() ? 1 : 0);
}

bool Family_OnGodsPage(bool theCompact)
{
    return HasGodsPage() && Family_ChooserPage() == BasePages(theCompact);
}

bool Family_OnChooserPage(SeedType theSeedType, bool theCompact)
{
    if (theSeedType == SeedType::SEED_IMITATER)
        return true;
    if (Family_ChooserPage() >= Family_NumChooserPages(theCompact))
        gChooserPage = 0;
    return Family_ChooserPageOf(theSeedType, theCompact) == Family_ChooserPage();
}

// ---- Mints ---------------------------------------------------------------------------------

static const int MINT_BOOST_TICKS = 2000;   // 20 seconds
static const int MINT_LIFETIME = 1200;      // counted down twice a tick: the mint itself stays 6 seconds

static Board* gBoostBoard = nullptr;
static int gBoost[NUM_FAMILIES] = {};

static void SyncBoostBoard(Board* theBoard)
{
    if (gBoostBoard != theBoard)
    {
        gBoostBoard = theBoard;
        std::fill(std::begin(gBoost), std::end(gBoost), 0);
    }
}

void Family_ResetBoard(Board* theBoard)
{
    gBoostBoard = theBoard;
    std::fill(std::begin(gBoost), std::end(gBoost), 0);
}

void Family_ExtendBoost(Board* theBoard, PlantFamily theFamily, int theTicks)
{
    SyncBoostBoard(theBoard);
    if (theFamily > FAMILY_NONE && theFamily < NUM_FAMILIES)
        gBoost[theFamily] = std::max(gBoost[theFamily], theTicks);
}

void Family_OnPlantAdded(Board* theBoard, Plant* thePlant)
{
    if (thePlant == nullptr || !Family_IsMint(thePlant->mSeedType) || !thePlant->IsInPlay())
        return;

    SyncBoostBoard(theBoard);
    PlantFamily aFamily = Family_OfMint(thePlant->mSeedType);
    gBoost[aFamily] = MINT_BOOST_TICKS;
    thePlant->mStateCountdown = MINT_LIFETIME;
    LawnApp* aApp = theBoard->mApp;
    aApp->PlaySample(SOUND_PLANTGROW);

    // Each mint's special effect as it comes up
    switch (aFamily)
    {
    case FAMILY_ENLIGHTEN:
        for (int i = 0; i < 3; i++)
            theBoard->AddCoin(thePlant->mX + 10 + i * 15, thePlant->mY, CoinType::COIN_LARGESUN, CoinMotion::COIN_MOTION_FROM_PLANT);
        break;
    case FAMILY_WINTER:
        for (Zombie* aZombie : theBoard->mZombies)
        {
            if (!aZombie->mDead && !aZombie->mMindControlled && !aZombie->IsDeadOrDying())
                aZombie->ApplyChill(false);
        }
        break;
    case FAMILY_PEPPER:
        for (Zombie* aZombie : theBoard->mZombies)
        {
            if (!aZombie->mDead && !aZombie->mMindControlled && !aZombie->IsDeadOrDying() && aZombie->mRow == thePlant->mRow)
                aZombie->TakeDamage(300, 0U);
        }
        aApp->PlayFoley(FoleyType::FOLEY_JUICY);
        break;
    case FAMILY_REINFORCE:
        // Macadamia Nuts get a huge health shield
        for (Plant* aPlant : theBoard->mPlants)
        {
            if (!aPlant->mDead && aPlant->mSeedType == SeedType::SEED_MACADAMIA)
                aPlant->mPlantHealth = std::max(aPlant->mPlantHealth, aPlant->mPlantMaxHealth + 8000);
        }
        break;
    case FAMILY_ENCHANT:
    {
        // Hypnotizes the closest zombie
        Zombie* aClosest = nullptr;
        for (Zombie* aZombie : theBoard->mZombies)
        {
            if (aZombie->mDead || aZombie->mMindControlled || aZombie->IsDeadOrDying() || aZombie->mZombieType == ZombieType::ZOMBIE_BOSS)
                continue;
            if (aClosest == nullptr || aZombie->mPosX < aClosest->mPosX)
                aClosest = aZombie;
        }
        if (aClosest)
            aClosest->StartMindControlled();
        break;
    }
    case FAMILY_FILA:
        Electric_MintStrikes(theBoard, thePlant);   // v5.56
        break;
    default:
        break;
    }
}

bool Family_IsBoosted(Plant* thePlant)
{
    if (thePlant->mBoard == nullptr || thePlant->mBoard != gBoostBoard)
        return false;
    PlantFamily aFamily = Family_OfPlant(thePlant);
    return aFamily != FAMILY_NONE && gBoost[aFamily] > 0;
}

static const int MOON_BEAN_DAMAGE = 20;   // a Peashooter pea's worth, every 1.5 seconds

// Hits every zombie in the 3x3 around the Moon Bean: its row and the rows next to it, one lawn square either side.
void MoonBean_Pulse(Plant* thePlant, int theDamage)
{
    Board* aBoard = thePlant->mBoard;
    if (aBoard == nullptr)
        return;
    int aCenterX = thePlant->mX + 40;
    for (Zombie* aZombie : aBoard->mZombies)
    {
        if (aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mMindControlled || !aZombie->EffectedByDamage(1U))
            continue;
        if (std::abs(aZombie->mRow - thePlant->mRow) > 1)
            continue;
        Rect aZombieRect = aZombie->GetZombieRect();
        int aZombieCenterX = aZombieRect.mX + aZombieRect.mWidth / 2;
        if (std::abs(aZombieCenterX - aCenterX) > 120)
            continue;
        aZombie->TakeDamage(theDamage, 0U);
    }
}

// ---- PvZ 1.5 (v2.28) Ghost Pepper ----------------------------------------------------------
static const int GHOST_PEPPER_HAUNT_DAMAGE = 20;    // every half second: about 40 a second, like the wiki says
static const int GHOST_PEPPER_HAUNT_REACH = 200;    // 2 tiles and a half either side: the 1x5 around it in its lane
static const int GHOST_PEPPER_BLAST_DAMAGE = 300;

// Zombies on the Ghost Pepper's side are left alone (a hypnotized one in Sandbox haunts the other side)
static bool GhostPepper_Targets(Plant* thePlant, Zombie* theZombie)
{
    return !theZombie->mDead && !theZombie->IsDeadOrDying() && (theZombie->EffectedByDamage(1U) || PhantomKnight_IsGhost(theZombie)) &&   // v4.63: ghosts too
        theZombie->mMindControlled == thePlant->mSandboxHypno;
}

static void GhostPepper_Hurt(Zombie* theZombie, int theDamage)
{
    if (PhantomKnight_IsGhost(theZombie))
        PhantomKnight_HurtGhost(theZombie, theDamage);   // v4.63: one ghost against another
    else
        theZombie->TakeDamage(theDamage, 0U);
}

static void GhostPepper_Haunt(Plant* thePlant, int theDamage)
{
    int aCenterX = thePlant->mX + 40;
    for (Zombie* aZombie : thePlant->mBoard->mZombies)
    {
        if (!GhostPepper_Targets(thePlant, aZombie) || aZombie->mRow != thePlant->mRow)
            continue;
        Rect aZombieRect = aZombie->GetZombieRect();
        if (std::abs(aZombieRect.mX + aZombieRect.mWidth / 2 - aCenterX) <= GHOST_PEPPER_HAUNT_REACH)
            GhostPepper_Hurt(aZombie, theDamage);
    }
}

void GhostPepper_Blast(Plant* thePlant, int theDamage)
{
    Board* aBoard = thePlant->mBoard;
    if (aBoard == nullptr || thePlant->mDead)
        return;
    int aCenterX = thePlant->mX + 40;
    for (Zombie* aZombie : aBoard->mZombies)
    {
        if (!GhostPepper_Targets(thePlant, aZombie) || std::abs(aZombie->mRow - thePlant->mRow) > 1)
            continue;
        Rect aZombieRect = aZombie->GetZombieRect();
        if (std::abs(aZombieRect.mX + aZombieRect.mWidth / 2 - aCenterX) <= 120)
            GhostPepper_Hurt(aZombie, theDamage);
    }
    Forest_Explosion(aBoard, aCenterX, thePlant->mY + 40, 115, thePlant->mRow, 1);   // v4.36: burns the bushes in the 3x3
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_CHERRYBOMB);
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_JUICY);
    thePlant->mApp->AddPvzpParticle(thePlant->mX + 40, thePlant->mY + 40, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_POWIE);
    aBoard->ShakeBoard(3, -4);
    thePlant->Die();
}

void Family_UpdatePlant(Plant* thePlant)
{
    Board* aBoard = thePlant->mBoard;
    if (aBoard == nullptr || !thePlant->IsInPlay() || thePlant->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;

    if (thePlant->mSeedType == SeedType::SEED_GHOST_PEPPER)
    {
        // PvZ 1.5 (v2.28) Ghost Pepper: haunts the 5 tiles around it in its lane, then blows up the 3x3 after 10 seconds
        thePlant->mLaunchCounter--;
        if (thePlant->mLaunchCounter > 0 && thePlant->mLaunchCounter % GHOST_PEPPER_HAUNT_TICKS == 0)
            GhostPepper_Haunt(thePlant, Family_IsBoosted(thePlant) ? GHOST_PEPPER_HAUNT_DAMAGE * 2 : GHOST_PEPPER_HAUNT_DAMAGE);
        if (thePlant->mLaunchCounter <= 0)
            GhostPepper_Blast(thePlant, GHOST_PEPPER_BLAST_DAMAGE);
        return;
    }

    if (thePlant->mSeedType == SeedType::SEED_MOON_BEAN)
    {
        // PvZ 1.5 Moon Bean: a little moonlight pulse that hits every zombie in the 3x3 around it
        if (--thePlant->mLaunchCounter <= 0)
        {
            thePlant->mLaunchCounter = MOON_BEAN_PULSE_TICKS;
            MoonBean_Pulse(thePlant, MOON_BEAN_DAMAGE);
        }
        if (Family_IsBoosted(thePlant) && thePlant->mLaunchCounter > 1)
            thePlant->mLaunchCounter--;   // its mint makes it pulse twice as fast
        return;
    }
    if (thePlant->mSeedType == SeedType::SEED_HURRIKALE)
    {
        // PvZ2 Hurrikale: icy wind blows zombies back toward the right and freezes them, then it's gone
        if (thePlant->mLaunchCounter == 259)
            thePlant->mApp->PlayFoley(FoleyType::FOLEY_FROZEN);
        if (thePlant->mLaunchCounter < 230)
        {
            for (Zombie* aZombie : aBoard->mZombies)
            {
                if (aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mMindControlled || aZombie->mZombieType == ZombieType::ZOMBIE_BOSS ||
                    aZombie->mSkyDragon)
                    continue;
                if (!thePlant->mPlantFoodPowered && aZombie->mRow != thePlant->mRow)
                    continue;   // Plant Food: every lane
                if (aZombie->mZombieHeight != ZombieHeight::HEIGHT_ZOMBIE_NORMAL || aZombie->mPosX > static_cast<float>(LawnRight()))
                    continue;
                if (PhantomKnight_IsGhost(aZombie))
                {
                    PhantomKnight_RemoveGhost(aZombie);   // v4.63: blown away
                    continue;
                }
                if (!aZombie->mJurassicBully && aZombie->mGladiantuar == 0)   // PvZ 1.5: Bully Zombies (v2.92: and Gladiantuars) can't be blown back
                    aZombie->mPosX = std::min(aZombie->mPosX + 4.0f, static_cast<float>(LawnRight()));
                if (thePlant->mLaunchCounter == 1)
                    aZombie->HitIceTrap();   // frozen once the wind stops
                else
                    aZombie->ApplyChill(false);
            }
        }
        if (--thePlant->mLaunchCounter <= 0)
            thePlant->Die();
        return;
    }

    if (Family_IsMint(thePlant->mSeedType))
    {
        // The board's boost timers tick on the mint that started them
        SyncBoostBoard(aBoard);
        if (--thePlant->mStateCountdown <= 0)
            thePlant->Die();
        return;
    }

    Electric_UpdateNear(thePlant);   // v5.56: beside an Electric Currant

    if (aBoard != gBoostBoard)
        return;

    // Count the boost down once per tick, on whichever plant updates first
    static int sLastCounter = -1;
    if (aBoard->mMainCounter != sLastCounter)
    {
        sLastCounter = aBoard->mMainCounter;
        for (int& aTicks : gBoost)
        {
            if (aTicks > 0)
                aTicks--;
        }
    }

    if (!Family_IsBoosted(thePlant) || thePlant->mIsAsleep)
        return;

    Family_ExtraTick(thePlant);
}

// v5.96: one more tick, so twice as fast (also for the plants in a Crown Pumpkin)
void Family_ExtraTick(Plant* thePlant)
{
    if (Electric_Is(thePlant))
    {
        Electric_ExtraTick(thePlant);   // v5.56
        return;
    }

    // Twice as fast: shooters, sun makers and anything else on a launch timer
    if (thePlant->mLaunchRate > 0 && thePlant->mLaunchCounter > 1)
        thePlant->mLaunchCounter--;

    switch (Family_OfPlant(thePlant))
    {
    case FAMILY_REINFORCE:
        // Walls heal while boosted
        if (thePlant->mPlantHealth < thePlant->mPlantMaxHealth)
            thePlant->mPlantHealth = std::min(thePlant->mPlantHealth + 4, thePlant->mPlantMaxHealth);
        break;
    case FAMILY_ENFORCE:
        // Chompers chew twice as fast
        if (thePlant->mState == PlantState::STATE_CHOMPER_DIGESTING && thePlant->mStateCountdown > 1)
            thePlant->mStateCountdown--;
        break;
    case FAMILY_BOMBARD:
        // Potato Mines arm right away
        if (thePlant->mSeedType == SeedType::SEED_POTATOMINE && thePlant->mState == PlantState::STATE_NOTREADY && thePlant->mStateCountdown > 1)
            thePlant->mStateCountdown = 1;
        break;
    case FAMILY_CONTAIN:
        // Magnet-shrooms recharge twice as fast
        if (thePlant->mSeedType == SeedType::SEED_MAGNETSHROOM && thePlant->mStateCountdown > 1)
            thePlant->mStateCountdown--;
        break;
    default:
        break;
    }
}

void Family_OnFire(Plant* thePlant, Projectile* theProjectile)
{
    if (theProjectile && Family_IsBoosted(thePlant))
        theProjectile->mDamageMult = std::max(theProjectile->mDamageMult, 1) * 2;   // twice as hard
}

bool Family_GetBoostGlow(Plant* thePlant, Color& theColor)
{
    if (!Family_IsBoosted(thePlant))
        return false;
    Color aColor = Family_Color(Family_OfPlant(thePlant));
    int aPulse = PvzpAnimateCurve(0, 39, thePlant->mBoard->mMainCounter % 40, 40, 110, PvzpCurves::CURVE_BOUNCE);
    theColor = Color(aColor.mRed * aPulse / 255, aColor.mGreen * aPulse / 255, aColor.mBlue * aPulse / 255, 255);
    return true;
}

// PvZ 1.5 (v3.25, Bubba): the English side of the Electric Cattail's Almanac page: the same stats, the English of
// Bubba's Chinese text, then a second, different blurb
const char* Family_ElectricCattailEnglish()
{
    return "{KEYWORD}Damage:{STAT} normal, spike missiles heavy\n"
           "{KEYWORD}Range:{STAT} any zombie, like a Cattail\n"
           "{KEYWORD}Usage:{STAT} goes on a Lily Pad\n"
           "{KEYWORD}Special:{STAT} every 3rd spike paralyzes the zombie it hits for 2 seconds; every 5th shot is a spike missile (4x damage, 3 seconds)\n"
           "{KEYWORD}Won:{STAT} beat Deep Sea 4\n{SHORTLINE}\n"
           "{FLAVOR}Electric Cattail's tail is a missile launcher, a spike shooter and a yarn-ball remote control all in one. "
           "If you hear a steady tapping on the roof late at night, don't worry. She's just practicing Morse code with her tail, "
           "and poking passing zombies into makeshift cat-teaser wands while she's at it.\n{SHORTLINE}\n"
           "{FLAVOR}Electric Cattail was a plain old Cattail until the night she chewed through the cord of Crazy Dave's TV. "
           "Now her fur stands straight up, her spikes crackle, and any zombie she pokes forgets how to walk for a while. "
           "Crazy Dave says she owes him a new TV. She says he owes her a ball of yarn. Neither of them is paying.";
}
