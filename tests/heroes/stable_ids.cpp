#include "ConstEnums.h"
namespace Original {
enum SeedType : int32_t
{
	SEED_PEASHOOTER = 0,
	SEED_SUNFLOWER = 1,
	SEED_CHERRYBOMB = 2,
	SEED_WALLNUT = 3,
	SEED_POTATOMINE = 4,
	SEED_SNOWPEA = 5,
	SEED_CHOMPER = 6,
	SEED_REPEATER = 7,
	SEED_PUFFSHROOM = 8,
	SEED_SUNSHROOM = 9,
	SEED_FUMESHROOM = 10,
	SEED_GRAVEBUSTER = 11,
	SEED_HYPNOSHROOM = 12,
	SEED_SCAREDYSHROOM = 13,
	SEED_ICESHROOM = 14,
	SEED_DOOMSHROOM = 15,
	SEED_LILYPAD = 16,
	SEED_SQUASH = 17,
	SEED_THREEPEATER = 18,
	SEED_TANGLEKELP = 19,
	SEED_JALAPENO = 20,
	SEED_SPIKEWEED = 21,
	SEED_TORCHWOOD = 22,
	SEED_TALLNUT = 23,
	SEED_SEASHROOM = 24,
	SEED_PLANTERN = 25,
	SEED_CACTUS = 26,
	SEED_BLOVER = 27,
	SEED_SPLITPEA = 28,
	SEED_STARFRUIT = 29,
	SEED_PUMPKINSHELL = 30,
	SEED_MAGNETSHROOM = 31,
	SEED_CABBAGEPULT = 32,
	SEED_FLOWERPOT = 33,
	SEED_KERNELPULT = 34,
	SEED_INSTANT_COFFEE = 35,
	SEED_GARLIC = 36,
	SEED_UMBRELLA = 37,
	SEED_MARIGOLD = 38,
	SEED_MELONPULT = 39,
	SEED_GATLINGPEA = 40,
	SEED_TWINSUNFLOWER = 41,
	SEED_GLOOMSHROOM = 42,
	SEED_CATTAIL = 43,
	SEED_WINTERMELON = 44,
	SEED_GOLD_MAGNET = 45,
	SEED_SPIKEROCK = 46,
	SEED_COBCANNON = 47,
	SEED_IMITATER = 48,
	// PvZ 1.5: new plants (in the seed chooser, so they come before the special seeds)
	SEED_ICEBERG_LETTUCE = 49,          // upgrade of Cabbage-pult: lobs chilling lettuce
	SEED_MINT_APPEASE,                  // Power Mints: plant one to boost its whole family for 20 seconds
	SEED_MINT_ENLIGHTEN,
	SEED_MINT_BOMBARD,
	SEED_MINT_REINFORCE,
	SEED_MINT_WINTER,
	SEED_MINT_ENFORCE,
	SEED_MINT_AIL,
	SEED_MINT_CONTAIN,
	SEED_MINT_ENCHANT,
	SEED_MINT_SPEAR,
	SEED_MINT_PEPPER,
	SEED_MINT_ARMA,
	SEED_MACADAMIA,                     // upgrade of Puff-shroom: a small, cheap wall
	SEED_HURRIKALE,                     // PvZ2: blows back and chills zombies in its lane
	SEED_SKYSHOOTER,                    // flying Peashooter: fires twice as fast, sometimes knocks zombies back
	SEED_SPINAPPLE,                     // flying wall: blocks zombies and bats Imp Attacker shots back
	SEED_MOON_BEAN,                     // cheap: low damage all around it (3x3), 15 sun when it's eaten
	SEED_SKY_POT,                       // a Flower Pot with wings: goes anywhere (sky, water, roof); becomes a Flower Pot
	SEED_MEGA_GATLING,                  // shop, after all of Sky City: a black-helmet Gatling Pea planted on its own; fuses with peashooters
	SEED_MEGA_DOOM,                     // shop, after all of Sky City: grows, explodes into lava, shrinks back and grows again
	SEED_MEGA_THREEPEATER,              // shop, after all of Sky City: knockback peas on top, snow in the middle, fire on the bottom
	SEED_PRIMAL_SUNFLOWER,              // Jurassic Marsh 1: big 50-sun suns (Primal.cpp)
	SEED_PRIMAL_PEASHOOTER,             // Jurassic Marsh 2: heavy peas that knock zombies back
	SEED_PRIMAL_POTATOMINE,             // Jurassic Marsh 3: arms fast, bigger blast, leaves a new Potato Mine
	SEED_PERFUME_SHROOM,                // Jurassic Marsh 4: hypnotizes every zombie and dinosaur in its lane
	SEED_MEGA_CHOMPER,                  // shop, after Jurassic Marsh 5: chews 4x as fast, bites Gargantuars hard
	SEED_GHOST_PEPPER,                  // PvZ 1.5 (v2.28), beat Plant-o-ween: floats, haunts 5 tiles of its lane, blows up after 10 s
	SEED_CORNUCOPIA_PULT,               // PvZ 1.5 (v2.32), beat Food Fight: a Cabbage-pult that lobs 2 or 3 random foods at a time
	SEED_APPLEJACK_SHOOTER,             // PvZ 1.5 (v2.64), beat April Fools: just a Peashooter, 999 sun, shoots cereal rings
	SEED_EARTH_PAD,                     // PvZ 1.5 (v3.10), beat Deep Sea 1: a Lily Pad of earth, goes on land, water or roof; holds any plant (and Spikeweeds) but sea plants
	SEED_WATER_POT,                     // PvZ 1.5 (v3.15), beat Deep Sea 2: a Flower Pot full of water; sea plants go in it on land or the roof
	SEED_LEAF_MASK,                     // PvZ 1.5 (v3.21), beat Deep Sea 3: planted on a Scaredy-shroom like a Coffee Bean, it is never scared again
	SEED_ELECTRIC_CATTAIL,              // PvZ 1.5 (v3.24), beat Deep Sea 4: a Cattail whose spikes paralyze, plus spike missiles
	SEED_GIGA_CATTAIL,                  // PvZ 1.5 (v3.28), beat Deep Sea 5: an Electric Cattail fed Lily Pads / Sea-shrooms for stacking buffs
	SEED_MOON_BATH_SHROOM,              // PvZ 1.5 (v3.56), beat Deep Dark Sea 1: a sea Sun-shroom whose suns keep getting bigger
	SEED_SEASHOOTER,                    // PvZ 1.5 (v3.57), beat Deep Dark Sea 2: a Peashooter that goes on water and shoots a V there
	SEED_METAL_POT,                     // PvZ 1.5 (v3.62), beat Deep Dark Sea 3: a Flower Pot that floats
	SEED_GLUE_LILY,                     // PvZ 1.5 (v3.62), beat Deep Dark Sea 4: a Lily Pad Fisherman Zombies can't pull plants off
	SEED_SCYLLA,                        // PvZ 1.5 (v3.67), beat Deep Dark Sea 5: Scylla Leviathan, a sea Cattail of homing spores you can feed
	SEED_FIRE_PEA,                      // PvZ 1.5 (v4.01), a Zombie Lab Endless plant: shoots fire peas (Gods.h)
	SEED_PEA_VINE,                      // PvZ 1.5 (v4.06), a Zombie Lab Endless plant: goes on a plant, shoots peas, speeds up peashooters near it
	SEED_SOLAR_PEA,                     // PvZ 1.5 (v4.01), the first god (The Gods): a beam down his lane, only on the GODS page
	SEED_HOLY_VINE,                     // PvZ 1.5 (v4.06), a god: goes on a plant, boosts gods near it, hurts zombies in its 3x3
	SEED_LUNAR_SHROOM,                  // PvZ 1.5 (v4.06), a god: spores, big Puff/Sea-shroom spores, a mini moon
	SEED_ROOTED_PUMPKIN,                // PvZ 1.5 (v4.25), a Zombie Lab Endless plant: a Pumpkin with Tall-nut health that holds its plant in the tide
	SEED_BEESHOOTER,                    // PvZ 1.5 (v4.36), beat Forest 1: a Peashooter whose bees go both ways, through bushes and flowers (Forest.h)
	SEED_CHARD_GUARD,                   // PvZ 1.5 (v4.39), beat Forest 2: a Wall-nut that throws zombies back with his 3 leaves (ChardGuard.h)
	SEED_BONK_CHOY,                     // PvZ 1.5 (v4.43), beat Forest 3: punches zombies in front of him and behind him (BonkChoy.h)
	SEED_LUME_SHROOM,                   // PvZ 1.5 (v4.46), beat Forest 4: lights up for 6 seconds, zombies in the light lose their buffs (LumeShroom.h)
	SEED_MEGA_JALAPENO,                 // PvZ 1.5 (v4.48), beat Forest 5: a Jalapeno that burns his row and his column (MegaJalapeno.h)
	SEED_BLOOM_O_RANG,                  // PvZ 1.5 (v4.51), beat Moon 1: boomerangs that come back, and bounce off a slanted roof (BloomORang.h)
	SEED_PULT_SHROOM,                   // PvZ 1.5 (v4.55), beat Moon 1: lobs puffs at a medium range (PultShroom.h)
	SEED_MORTAR_SHROOM,                 // PvZ 1.5 (v4.56), beat Moon 2: lobs spores that splash, but not at zombies close to him (MortarShroom.h)
	SEED_BLOOD_ORANGE,                  // PvZ 1.5 (v4.60), beat Moon 3 (Moon 8 in v4.66): half a Cherry Bomb that flies; zombies that live through it get the blood moon's rage (BloodOrange.h)
	SEED_LIGHTNING_REED,                // PvZ 1.5 (v4.62), beat Moon 4: zaps the closest zombie in 3 lanes, jumping to the ones near it (LightningReed.h)
	SEED_BIRD_FEEDER,                   // PvZ 1.5 (v4.62), a Zombie Lab Endless plant: every crow in the 5x5 around it pecks it and nothing else (BirdFeeder.h)
	SEED_VOLT_SHROOM,                   // PvZ 1.5 (v4.63), beat Moon 5: shocks every zombie in the 3x5 around him, sharing the damage (VoltShroom.h)
	SEED_MEGA_MAGNET,                   // PvZ 1.5 (v4.63), in the shop after Moon 5: takes 5 things, also cones, newspapers, ghosts and Imps (MegaMagnet.h)
	SEED_UNROOTED_SHROOM,               // PvZ 1.5 (v4.65), beat Moon 6: lobs puffs down his whole lane, stands on the roof without a pot (PultShroom.h)
	SEED_ZAPTAIL,                       // PvZ 1.5 (v4.65), beat Moon 7: a mini Lightning Reed, up to 5 on a tile (LightningReed.h)
	SEED_BOWLING_BULB,                  // PvZ 1.5 (v4.66), beat Moon 8 (v4.68, Bubba; Moon 3 in v4.66): rolls red, blue and yellow balls that get stronger as they roll (BowlingBulb.h)
	SEED_MEGA_BOWLING_BULB,             // PvZ 1.5 (v4.68), in the shop after Moon 10: seven kinds of balls (BowlingBulb.h)
	SEED_SPORE_SHOOTER,                 // PvZ 1.5 (v4.77), a Zombie Lab Endless plant: a Puff-shroom that never sleeps (CocoonShroom.h)
	SEED_COCOON_SHROOM,                 // PvZ 1.5 (v4.77), a Zombie Lab Endless plant: turns into the mushroom that suits his tile (CocoonShroom.h)
	SEED_CHRONO_ORB,                    // PvZ 1.5 (v4.21), not in the chooser: dropped by Chrono Zombies / sold by Crazy Dave, goes on a plant like a Coffee Bean
	SEED_CHRONO_PEA,                    // PvZ 1.5 (v4.21): a Peashooter a Chrono Orb went on (chrono peas: knock back, slow, 2x)
	SEED_LUMOS_PEA,                     // PvZ 1.5 (v4.21): a Split Pea of chrono peas with a beam, planted on a Chrono Pea
	SEED_JACK_BOX,                      // PvZ 1.5 (v4.30), not in the chooser: dropped by a Jack in the Ball-oon Zombie, goes on an Umbrella Leaf like a Coffee Bean
	SEED_JACK_UMBRELLA,                 // PvZ 1.5 (v4.30): an Umbrella Leaf a Jack in the Box went on (blocks zombie shots, sends balloons)
	SEED_EXPLODE_O_NUT,
	SEED_GIANT_WALLNUT,
	SEED_SPROUT,
	SEED_LEFTPEATER,
	NUM_SEED_TYPES,
	SEED_BEGHOULED_BUTTON_SHUFFLE,
	SEED_BEGHOULED_BUTTON_CRATER,
	SEED_SLOT_MACHINE_SUN,
	SEED_SLOT_MACHINE_DIAMOND,
	SEED_ZOMBIQUARIUM_SNORKLE,
	SEED_ZOMBIQUARIUM_TROPHY,
	SEED_ZOMBIE_NORMAL,
	SEED_ZOMBIE_TRAFFIC_CONE,
	SEED_ZOMBIE_POLEVAULTER,
	SEED_ZOMBIE_PAIL,
	SEED_ZOMBIE_LADDER,
	SEED_ZOMBIE_DIGGER,
	SEED_ZOMBIE_BUNGEE,
	SEED_ZOMBIE_FOOTBALL,
	SEED_ZOMBIE_BALLOON,
	SEED_ZOMBIE_SCREEN_DOOR,
	SEED_ZOMBONI,
	SEED_ZOMBIE_POGO,
	SEED_ZOMBIE_DANCER,
	SEED_ZOMBIE_GARGANTUAR,
	SEED_ZOMBIE_IMP,
	SEED_ZOMBIE_DELUXE_FIRST,                                    // PvZ 1.5 (v2.93): I, Zombie Endless Deluxe packets, + a Sandbox Zombies-tab entry (IZombieDeluxe.h)
	SEED_ZOMBIE_DELUXE_LAST = SEED_ZOMBIE_DELUXE_FIRST + 127,
	NUM_SEEDS_IN_CHOOSER = SEED_COCOON_SHROOM + 1,   // PvZ 1.5: every plant up to the last new one (was a typed-in 76, which hid the Ghost Pepper in v2.28-2.29)
	SEED_NONE = -1
};
}
static_assert((int)::SEED_PEASHOOTER==(int)Original::SEED_PEASHOOTER,"Existing plant ID changed: SEED_PEASHOOTER");
static_assert((int)::SEED_SUNFLOWER==(int)Original::SEED_SUNFLOWER,"Existing plant ID changed: SEED_SUNFLOWER");
static_assert((int)::SEED_CHERRYBOMB==(int)Original::SEED_CHERRYBOMB,"Existing plant ID changed: SEED_CHERRYBOMB");
static_assert((int)::SEED_WALLNUT==(int)Original::SEED_WALLNUT,"Existing plant ID changed: SEED_WALLNUT");
static_assert((int)::SEED_POTATOMINE==(int)Original::SEED_POTATOMINE,"Existing plant ID changed: SEED_POTATOMINE");
static_assert((int)::SEED_SNOWPEA==(int)Original::SEED_SNOWPEA,"Existing plant ID changed: SEED_SNOWPEA");
static_assert((int)::SEED_CHOMPER==(int)Original::SEED_CHOMPER,"Existing plant ID changed: SEED_CHOMPER");
static_assert((int)::SEED_REPEATER==(int)Original::SEED_REPEATER,"Existing plant ID changed: SEED_REPEATER");
static_assert((int)::SEED_PUFFSHROOM==(int)Original::SEED_PUFFSHROOM,"Existing plant ID changed: SEED_PUFFSHROOM");
static_assert((int)::SEED_SUNSHROOM==(int)Original::SEED_SUNSHROOM,"Existing plant ID changed: SEED_SUNSHROOM");
static_assert((int)::SEED_FUMESHROOM==(int)Original::SEED_FUMESHROOM,"Existing plant ID changed: SEED_FUMESHROOM");
static_assert((int)::SEED_GRAVEBUSTER==(int)Original::SEED_GRAVEBUSTER,"Existing plant ID changed: SEED_GRAVEBUSTER");
static_assert((int)::SEED_HYPNOSHROOM==(int)Original::SEED_HYPNOSHROOM,"Existing plant ID changed: SEED_HYPNOSHROOM");
static_assert((int)::SEED_SCAREDYSHROOM==(int)Original::SEED_SCAREDYSHROOM,"Existing plant ID changed: SEED_SCAREDYSHROOM");
static_assert((int)::SEED_ICESHROOM==(int)Original::SEED_ICESHROOM,"Existing plant ID changed: SEED_ICESHROOM");
static_assert((int)::SEED_DOOMSHROOM==(int)Original::SEED_DOOMSHROOM,"Existing plant ID changed: SEED_DOOMSHROOM");
static_assert((int)::SEED_LILYPAD==(int)Original::SEED_LILYPAD,"Existing plant ID changed: SEED_LILYPAD");
static_assert((int)::SEED_SQUASH==(int)Original::SEED_SQUASH,"Existing plant ID changed: SEED_SQUASH");
static_assert((int)::SEED_THREEPEATER==(int)Original::SEED_THREEPEATER,"Existing plant ID changed: SEED_THREEPEATER");
static_assert((int)::SEED_TANGLEKELP==(int)Original::SEED_TANGLEKELP,"Existing plant ID changed: SEED_TANGLEKELP");
static_assert((int)::SEED_JALAPENO==(int)Original::SEED_JALAPENO,"Existing plant ID changed: SEED_JALAPENO");
static_assert((int)::SEED_SPIKEWEED==(int)Original::SEED_SPIKEWEED,"Existing plant ID changed: SEED_SPIKEWEED");
static_assert((int)::SEED_TORCHWOOD==(int)Original::SEED_TORCHWOOD,"Existing plant ID changed: SEED_TORCHWOOD");
static_assert((int)::SEED_TALLNUT==(int)Original::SEED_TALLNUT,"Existing plant ID changed: SEED_TALLNUT");
static_assert((int)::SEED_SEASHROOM==(int)Original::SEED_SEASHROOM,"Existing plant ID changed: SEED_SEASHROOM");
static_assert((int)::SEED_PLANTERN==(int)Original::SEED_PLANTERN,"Existing plant ID changed: SEED_PLANTERN");
static_assert((int)::SEED_CACTUS==(int)Original::SEED_CACTUS,"Existing plant ID changed: SEED_CACTUS");
static_assert((int)::SEED_BLOVER==(int)Original::SEED_BLOVER,"Existing plant ID changed: SEED_BLOVER");
static_assert((int)::SEED_SPLITPEA==(int)Original::SEED_SPLITPEA,"Existing plant ID changed: SEED_SPLITPEA");
static_assert((int)::SEED_STARFRUIT==(int)Original::SEED_STARFRUIT,"Existing plant ID changed: SEED_STARFRUIT");
static_assert((int)::SEED_PUMPKINSHELL==(int)Original::SEED_PUMPKINSHELL,"Existing plant ID changed: SEED_PUMPKINSHELL");
static_assert((int)::SEED_MAGNETSHROOM==(int)Original::SEED_MAGNETSHROOM,"Existing plant ID changed: SEED_MAGNETSHROOM");
static_assert((int)::SEED_CABBAGEPULT==(int)Original::SEED_CABBAGEPULT,"Existing plant ID changed: SEED_CABBAGEPULT");
static_assert((int)::SEED_FLOWERPOT==(int)Original::SEED_FLOWERPOT,"Existing plant ID changed: SEED_FLOWERPOT");
static_assert((int)::SEED_KERNELPULT==(int)Original::SEED_KERNELPULT,"Existing plant ID changed: SEED_KERNELPULT");
static_assert((int)::SEED_INSTANT_COFFEE==(int)Original::SEED_INSTANT_COFFEE,"Existing plant ID changed: SEED_INSTANT_COFFEE");
static_assert((int)::SEED_GARLIC==(int)Original::SEED_GARLIC,"Existing plant ID changed: SEED_GARLIC");
static_assert((int)::SEED_UMBRELLA==(int)Original::SEED_UMBRELLA,"Existing plant ID changed: SEED_UMBRELLA");
static_assert((int)::SEED_MARIGOLD==(int)Original::SEED_MARIGOLD,"Existing plant ID changed: SEED_MARIGOLD");
static_assert((int)::SEED_MELONPULT==(int)Original::SEED_MELONPULT,"Existing plant ID changed: SEED_MELONPULT");
static_assert((int)::SEED_GATLINGPEA==(int)Original::SEED_GATLINGPEA,"Existing plant ID changed: SEED_GATLINGPEA");
static_assert((int)::SEED_TWINSUNFLOWER==(int)Original::SEED_TWINSUNFLOWER,"Existing plant ID changed: SEED_TWINSUNFLOWER");
static_assert((int)::SEED_GLOOMSHROOM==(int)Original::SEED_GLOOMSHROOM,"Existing plant ID changed: SEED_GLOOMSHROOM");
static_assert((int)::SEED_CATTAIL==(int)Original::SEED_CATTAIL,"Existing plant ID changed: SEED_CATTAIL");
static_assert((int)::SEED_WINTERMELON==(int)Original::SEED_WINTERMELON,"Existing plant ID changed: SEED_WINTERMELON");
static_assert((int)::SEED_GOLD_MAGNET==(int)Original::SEED_GOLD_MAGNET,"Existing plant ID changed: SEED_GOLD_MAGNET");
static_assert((int)::SEED_SPIKEROCK==(int)Original::SEED_SPIKEROCK,"Existing plant ID changed: SEED_SPIKEROCK");
static_assert((int)::SEED_COBCANNON==(int)Original::SEED_COBCANNON,"Existing plant ID changed: SEED_COBCANNON");
static_assert((int)::SEED_IMITATER==(int)Original::SEED_IMITATER,"Existing plant ID changed: SEED_IMITATER");
static_assert((int)::SEED_ICEBERG_LETTUCE==(int)Original::SEED_ICEBERG_LETTUCE,"Existing plant ID changed: SEED_ICEBERG_LETTUCE");
static_assert((int)::SEED_MINT_APPEASE==(int)Original::SEED_MINT_APPEASE,"Existing plant ID changed: SEED_MINT_APPEASE");
static_assert((int)::SEED_MINT_ENLIGHTEN==(int)Original::SEED_MINT_ENLIGHTEN,"Existing plant ID changed: SEED_MINT_ENLIGHTEN");
static_assert((int)::SEED_MINT_BOMBARD==(int)Original::SEED_MINT_BOMBARD,"Existing plant ID changed: SEED_MINT_BOMBARD");
static_assert((int)::SEED_MINT_REINFORCE==(int)Original::SEED_MINT_REINFORCE,"Existing plant ID changed: SEED_MINT_REINFORCE");
static_assert((int)::SEED_MINT_WINTER==(int)Original::SEED_MINT_WINTER,"Existing plant ID changed: SEED_MINT_WINTER");
static_assert((int)::SEED_MINT_ENFORCE==(int)Original::SEED_MINT_ENFORCE,"Existing plant ID changed: SEED_MINT_ENFORCE");
static_assert((int)::SEED_MINT_AIL==(int)Original::SEED_MINT_AIL,"Existing plant ID changed: SEED_MINT_AIL");
static_assert((int)::SEED_MINT_CONTAIN==(int)Original::SEED_MINT_CONTAIN,"Existing plant ID changed: SEED_MINT_CONTAIN");
static_assert((int)::SEED_MINT_ENCHANT==(int)Original::SEED_MINT_ENCHANT,"Existing plant ID changed: SEED_MINT_ENCHANT");
static_assert((int)::SEED_MINT_SPEAR==(int)Original::SEED_MINT_SPEAR,"Existing plant ID changed: SEED_MINT_SPEAR");
static_assert((int)::SEED_MINT_PEPPER==(int)Original::SEED_MINT_PEPPER,"Existing plant ID changed: SEED_MINT_PEPPER");
static_assert((int)::SEED_MINT_ARMA==(int)Original::SEED_MINT_ARMA,"Existing plant ID changed: SEED_MINT_ARMA");
static_assert((int)::SEED_MACADAMIA==(int)Original::SEED_MACADAMIA,"Existing plant ID changed: SEED_MACADAMIA");
static_assert((int)::SEED_HURRIKALE==(int)Original::SEED_HURRIKALE,"Existing plant ID changed: SEED_HURRIKALE");
static_assert((int)::SEED_SKYSHOOTER==(int)Original::SEED_SKYSHOOTER,"Existing plant ID changed: SEED_SKYSHOOTER");
static_assert((int)::SEED_SPINAPPLE==(int)Original::SEED_SPINAPPLE,"Existing plant ID changed: SEED_SPINAPPLE");
static_assert((int)::SEED_MOON_BEAN==(int)Original::SEED_MOON_BEAN,"Existing plant ID changed: SEED_MOON_BEAN");
static_assert((int)::SEED_SKY_POT==(int)Original::SEED_SKY_POT,"Existing plant ID changed: SEED_SKY_POT");
static_assert((int)::SEED_MEGA_GATLING==(int)Original::SEED_MEGA_GATLING,"Existing plant ID changed: SEED_MEGA_GATLING");
static_assert((int)::SEED_MEGA_DOOM==(int)Original::SEED_MEGA_DOOM,"Existing plant ID changed: SEED_MEGA_DOOM");
static_assert((int)::SEED_MEGA_THREEPEATER==(int)Original::SEED_MEGA_THREEPEATER,"Existing plant ID changed: SEED_MEGA_THREEPEATER");
static_assert((int)::SEED_PRIMAL_SUNFLOWER==(int)Original::SEED_PRIMAL_SUNFLOWER,"Existing plant ID changed: SEED_PRIMAL_SUNFLOWER");
static_assert((int)::SEED_PRIMAL_PEASHOOTER==(int)Original::SEED_PRIMAL_PEASHOOTER,"Existing plant ID changed: SEED_PRIMAL_PEASHOOTER");
static_assert((int)::SEED_PRIMAL_POTATOMINE==(int)Original::SEED_PRIMAL_POTATOMINE,"Existing plant ID changed: SEED_PRIMAL_POTATOMINE");
static_assert((int)::SEED_PERFUME_SHROOM==(int)Original::SEED_PERFUME_SHROOM,"Existing plant ID changed: SEED_PERFUME_SHROOM");
static_assert((int)::SEED_MEGA_CHOMPER==(int)Original::SEED_MEGA_CHOMPER,"Existing plant ID changed: SEED_MEGA_CHOMPER");
static_assert((int)::SEED_GHOST_PEPPER==(int)Original::SEED_GHOST_PEPPER,"Existing plant ID changed: SEED_GHOST_PEPPER");
static_assert((int)::SEED_CORNUCOPIA_PULT==(int)Original::SEED_CORNUCOPIA_PULT,"Existing plant ID changed: SEED_CORNUCOPIA_PULT");
static_assert((int)::SEED_APPLEJACK_SHOOTER==(int)Original::SEED_APPLEJACK_SHOOTER,"Existing plant ID changed: SEED_APPLEJACK_SHOOTER");
static_assert((int)::SEED_EARTH_PAD==(int)Original::SEED_EARTH_PAD,"Existing plant ID changed: SEED_EARTH_PAD");
static_assert((int)::SEED_WATER_POT==(int)Original::SEED_WATER_POT,"Existing plant ID changed: SEED_WATER_POT");
static_assert((int)::SEED_LEAF_MASK==(int)Original::SEED_LEAF_MASK,"Existing plant ID changed: SEED_LEAF_MASK");
static_assert((int)::SEED_ELECTRIC_CATTAIL==(int)Original::SEED_ELECTRIC_CATTAIL,"Existing plant ID changed: SEED_ELECTRIC_CATTAIL");
static_assert((int)::SEED_GIGA_CATTAIL==(int)Original::SEED_GIGA_CATTAIL,"Existing plant ID changed: SEED_GIGA_CATTAIL");
static_assert((int)::SEED_MOON_BATH_SHROOM==(int)Original::SEED_MOON_BATH_SHROOM,"Existing plant ID changed: SEED_MOON_BATH_SHROOM");
static_assert((int)::SEED_SEASHOOTER==(int)Original::SEED_SEASHOOTER,"Existing plant ID changed: SEED_SEASHOOTER");
static_assert((int)::SEED_METAL_POT==(int)Original::SEED_METAL_POT,"Existing plant ID changed: SEED_METAL_POT");
static_assert((int)::SEED_GLUE_LILY==(int)Original::SEED_GLUE_LILY,"Existing plant ID changed: SEED_GLUE_LILY");
static_assert((int)::SEED_SCYLLA==(int)Original::SEED_SCYLLA,"Existing plant ID changed: SEED_SCYLLA");
static_assert((int)::SEED_FIRE_PEA==(int)Original::SEED_FIRE_PEA,"Existing plant ID changed: SEED_FIRE_PEA");
static_assert((int)::SEED_PEA_VINE==(int)Original::SEED_PEA_VINE,"Existing plant ID changed: SEED_PEA_VINE");
static_assert((int)::SEED_SOLAR_PEA==(int)Original::SEED_SOLAR_PEA,"Existing plant ID changed: SEED_SOLAR_PEA");
static_assert((int)::SEED_HOLY_VINE==(int)Original::SEED_HOLY_VINE,"Existing plant ID changed: SEED_HOLY_VINE");
static_assert((int)::SEED_LUNAR_SHROOM==(int)Original::SEED_LUNAR_SHROOM,"Existing plant ID changed: SEED_LUNAR_SHROOM");
static_assert((int)::SEED_ROOTED_PUMPKIN==(int)Original::SEED_ROOTED_PUMPKIN,"Existing plant ID changed: SEED_ROOTED_PUMPKIN");
static_assert((int)::SEED_BEESHOOTER==(int)Original::SEED_BEESHOOTER,"Existing plant ID changed: SEED_BEESHOOTER");
static_assert((int)::SEED_CHARD_GUARD==(int)Original::SEED_CHARD_GUARD,"Existing plant ID changed: SEED_CHARD_GUARD");
static_assert((int)::SEED_BONK_CHOY==(int)Original::SEED_BONK_CHOY,"Existing plant ID changed: SEED_BONK_CHOY");
static_assert((int)::SEED_LUME_SHROOM==(int)Original::SEED_LUME_SHROOM,"Existing plant ID changed: SEED_LUME_SHROOM");
static_assert((int)::SEED_MEGA_JALAPENO==(int)Original::SEED_MEGA_JALAPENO,"Existing plant ID changed: SEED_MEGA_JALAPENO");
static_assert((int)::SEED_BLOOM_O_RANG==(int)Original::SEED_BLOOM_O_RANG,"Existing plant ID changed: SEED_BLOOM_O_RANG");
static_assert((int)::SEED_PULT_SHROOM==(int)Original::SEED_PULT_SHROOM,"Existing plant ID changed: SEED_PULT_SHROOM");
static_assert((int)::SEED_MORTAR_SHROOM==(int)Original::SEED_MORTAR_SHROOM,"Existing plant ID changed: SEED_MORTAR_SHROOM");
static_assert((int)::SEED_BLOOD_ORANGE==(int)Original::SEED_BLOOD_ORANGE,"Existing plant ID changed: SEED_BLOOD_ORANGE");
static_assert((int)::SEED_LIGHTNING_REED==(int)Original::SEED_LIGHTNING_REED,"Existing plant ID changed: SEED_LIGHTNING_REED");
static_assert((int)::SEED_BIRD_FEEDER==(int)Original::SEED_BIRD_FEEDER,"Existing plant ID changed: SEED_BIRD_FEEDER");
static_assert((int)::SEED_VOLT_SHROOM==(int)Original::SEED_VOLT_SHROOM,"Existing plant ID changed: SEED_VOLT_SHROOM");
static_assert((int)::SEED_MEGA_MAGNET==(int)Original::SEED_MEGA_MAGNET,"Existing plant ID changed: SEED_MEGA_MAGNET");
static_assert((int)::SEED_UNROOTED_SHROOM==(int)Original::SEED_UNROOTED_SHROOM,"Existing plant ID changed: SEED_UNROOTED_SHROOM");
static_assert((int)::SEED_ZAPTAIL==(int)Original::SEED_ZAPTAIL,"Existing plant ID changed: SEED_ZAPTAIL");
static_assert((int)::SEED_BOWLING_BULB==(int)Original::SEED_BOWLING_BULB,"Existing plant ID changed: SEED_BOWLING_BULB");
static_assert((int)::SEED_MEGA_BOWLING_BULB==(int)Original::SEED_MEGA_BOWLING_BULB,"Existing plant ID changed: SEED_MEGA_BOWLING_BULB");
static_assert((int)::SEED_SPORE_SHOOTER==(int)Original::SEED_SPORE_SHOOTER,"Existing plant ID changed: SEED_SPORE_SHOOTER");
static_assert((int)::SEED_COCOON_SHROOM==(int)Original::SEED_COCOON_SHROOM,"Existing plant ID changed: SEED_COCOON_SHROOM");
static_assert((int)::SEED_CHRONO_ORB==(int)Original::SEED_CHRONO_ORB,"Existing plant ID changed: SEED_CHRONO_ORB");
static_assert((int)::SEED_CHRONO_PEA==(int)Original::SEED_CHRONO_PEA,"Existing plant ID changed: SEED_CHRONO_PEA");
static_assert((int)::SEED_LUMOS_PEA==(int)Original::SEED_LUMOS_PEA,"Existing plant ID changed: SEED_LUMOS_PEA");
static_assert((int)::SEED_JACK_BOX==(int)Original::SEED_JACK_BOX,"Existing plant ID changed: SEED_JACK_BOX");
static_assert((int)::SEED_JACK_UMBRELLA==(int)Original::SEED_JACK_UMBRELLA,"Existing plant ID changed: SEED_JACK_UMBRELLA");
static_assert((int)::SEED_EXPLODE_O_NUT==(int)Original::SEED_EXPLODE_O_NUT,"Existing plant ID changed: SEED_EXPLODE_O_NUT");
static_assert((int)::SEED_GIANT_WALLNUT==(int)Original::SEED_GIANT_WALLNUT,"Existing plant ID changed: SEED_GIANT_WALLNUT");
static_assert((int)::SEED_SPROUT==(int)Original::SEED_SPROUT,"Existing plant ID changed: SEED_SPROUT");
static_assert((int)::SEED_LEFTPEATER==(int)Original::SEED_LEFTPEATER,"Existing plant ID changed: SEED_LEFTPEATER");