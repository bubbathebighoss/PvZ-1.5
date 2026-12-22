#pragma once
// PvZ 1.5 (v3.09, Bubba): the Deep Sea (the DEEP SEA challenge card and the DEEP SEA tab of Extra Levels; level data in
// Cheats.cpp). The day pool lawn with every lane water, and its own rules:
//   - Sea-shrooms are happy: awake in the day and shooting faster
//   - a Tangle Kelp pulls 2 zombies under: 2 at once if two are close together, else one, then another later
//   - every 5 zombies a Cattail kills drop a Lily Pad seed packet
//   - the catch: every plant that isn't aquatic shoots / makes sun slower
//   - Scaredy-shrooms are always scared (hiding)

class Board;
class LawnApp;
class Plant;
class Zombie;
namespace Sexy { class Graphics; class Color; }

bool    DeepSea_Active();
// v3.76 (Bubba): Deep Dark Sea Endless. Fog Endless (the night pool lawn) with this flag: fog off, every lane water,
// the Deep Dark Sea's zombies mixed in more each round. Own name, save file (_ddsendless), best flags in
// mChallengeRecords[DEEP_DARK_ENDLESS_RECORD] and its own leaderboard. Started from the DEEP SEA tab of Extra Levels.
constexpr int DEEP_DARK_ENDLESS_RECORD = 77;
bool    DeepSea_DarkEndless();
void    DeepSea_StartDarkEndless(LawnApp* theApp);
void    DeepSea_ClearDarkEndless();
void    DeepSea_DarkEndlessPick(Board* theBoard);         // the zombies allowed (swimmers only)
void    DeepSea_OnInitLevel(Board* theBoard);              // every lane water
void    DeepSea_DrawWater(Board* theBoard, Sexy::Graphics* g);   // the water over the lawn picture's grass
bool    DeepSea_SeaShroomAwake(Plant* thePlant);           // true: don't put it to sleep
int     DeepSea_LaunchTime(Plant* thePlant, int theTicks); // a shooter's / sun plant's next wait
bool    DeepSea_PlantInSea(Plant* thePlant);               // v3.15: the Deep Sea, or on a Sea tile
bool    DeepSea_ScaredyScared(Plant* thePlant);            // Scaredy-shrooms hide all the time
void    DeepSea_CattailKill(Board* theBoard, Zombie* theZombie);   // a Cattail spike finished a zombie off
bool    DeepSea_KelpSecondGrab(Plant* theKelp);            // true: the kelp stays for its second zombie
Zombie* DeepSea_KelpPartner(Plant* theKelp, Zombie* theFirst);   // a second zombie to pull under together, or nullptr
// v3.11 (Bubba): the Surfboard Zombie, a Basic Zombie on a surfboard (Deep Sea 1 on). Quick; surfs over the first 2
// plants he reaches; a Tall-nut breaks his board, and without it he can't swim, so he's gone.
void    DeepSea_OnZombieInit(Zombie* theZombie);
void    DeepSea_MakeSurfer(Zombie* theZombie);
void    DeepSea_SurferUpdate(Zombie* theZombie);
bool    DeepSea_SurferSkipsEating(Zombie* theZombie, Plant* thePlant);
void    DeepSea_DrawSurfboard(Zombie* theZombie, Sexy::Graphics* g, float theX, float theY);
// v3.14 (Bubba): the Seaweed Zombie, "a dancing zombie" who calls 4 Kelp Zombies as backup dancers (above, below, in
// front and behind), and calls new ones when they're gone. Dancing Zombies can't swim, so he's built on a Basic
// Zombie (swims, walks on land too), tinted green; the Kelp Zombies are dark green Basic Zombies. No art yet.
void    DeepSea_MakeSeaweed(Zombie* theZombie);
void    DeepSea_SeaweedUpdate(Zombie* theZombie);
Zombie* DeepSea_SpawnKelp(Board* theBoard, int theRow, float thePosX, Zombie* theLeader);   // nullptr leader: a lone Kelp Zombie
void    DeepSea_DrawTint(Zombie* theZombie, Sexy::Color& theColorOverride);
// v3.15 (Bubba): the Jellyfish Zombie (Deep Sea 3 on), a pink Basic Zombie: every 10 s, if a plant in his lane is
// 3 tiles away or closer, he zaps it for 150 damage and freezes it for 3 seconds (Plant::mJellyFreeze)
void    DeepSea_MakeJelly(Zombie* theZombie);
void    DeepSea_JellyUpdate(Zombie* theZombie);
void    DeepSea_DrawJellyZap(Zombie* theZombie, Sexy::Graphics* g);
// v3.58 (Bubba): the Swan Tube Zombie (Deep Dark Sea 2): a swan tube with its own health; once it breaks he runs
void    DeepSea_MakeSwan(Zombie* theZombie);
bool    DeepSea_SwanTakeDamage(Zombie* theZombie, int& theDamage);   // true: the tube took it all
void    DeepSea_SwanUpdate(Zombie* theZombie);
void    DeepSea_DrawSwan(Zombie* theZombie, Sexy::Graphics* g, float theX, float theY);   // drawn shapes, only if the picture is missing
bool    DeepSea_DrawSwanZombie(Zombie* theZombie, Sexy::Graphics* g);   // v3.59: Bubba's picture; false: no picture
// v3.60 (Bubba): the Lifeguard Zombie (Deep Dark Sea 3): every 15 s he blows his whistle: every zombie on screen is boosted for 5 s,
// and every Swan Tube Zombie gets a new swan tube
void    DeepSea_MakeLifeguard(Zombie* theZombie);
void    DeepSea_LifeguardUpdate(Zombie* theZombie);
void    DeepSea_BoostUpdate(Zombie* theZombie);
bool    DeepSea_Boosted(Zombie* theZombie);
bool    DeepSea_DrawLifeguard(Zombie* theZombie, Sexy::Graphics* g);
// v3.62 (Bubba): the Fisherman Zombie (Deep Dark Sea 4): every 9 s he casts at the nearest plant ahead in his lane and pulls it
// one tile toward him, off its Lily Pad (it sinks if it can't stand there). A Glue Lily holds its plant; a Tall-nut stops the line.
void    DeepSea_MakeFisherman(Zombie* theZombie);
void    DeepSea_SetAlmanacVolleyball(bool theOn);   // v3.63: the Almanac's Football Zombie gets the Volleyball colors
void    DeepSea_FishermanUpdate(Zombie* theZombie);
void    DeepSea_DrawFisherman(Zombie* theZombie, Sexy::Graphics* g);
// v3.22 (Bubba): Poseidon, a sea Gargantuar (Deep Sea 4, one in every flag wave). He wades through the water holding a
// trident instead of carrying an Imp; at half health he throws it down his lane: the first plant it hits takes 450.
// Tangle Kelp can't pull him under. Tinted sea blue, the trident is drawn shapes (no art).
void    DeepSea_MakePoseidon(Zombie* theZombie);
void    DeepSea_OnWave(Board* theBoard, int theWave);
void    DeepSea_PoseidonThrow(Zombie* theZombie);
void    DeepSea_PoseidonUpdate(Zombie* theZombie);
void    DeepSea_DrawTrident(Zombie* theZombie, Sexy::Graphics* g);
bool    DeepSea_DrawPoseidon(Zombie* theZombie, Sexy::Graphics* g);   // Bubba's picture (mod-art/poseidon.png); false: no picture
// v3.23 (Bubba): the secret Trident Cart Zombie (mPoseidon = 2), "like a basketball zombie": a Catapult Zombie on land
// that lobs tridents (450 to the plant hit) instead of basketballs. Bubba's picture mod-art/trident_cart.png.
// Sandbox / Map Editor / I, Zombie Endless Deluxe only, hidden until all 5 Deep Sea levels are beaten.
void    DeepSea_MakeTridentCart(Zombie* theZombie);
// v3.26 (Bubba): Giga Poseidon (mPoseidon = 3), Deep Sea 5: a Giga-gargantuar that lobs tridents at your tankiest plant
// (a second one if it survives) and raises zombies out of the water
void    DeepSea_MakeGigaPoseidon(Zombie* theZombie);
// v3.26 (Bubba): Deep Sea 5 is his boss fight: no waves, night (fog off), a health bar; Sea-shrooms at night shoot at
// 2/5 the wait and now and then use their Plant Food by themselves
void    DeepSea_ResetBoss();
bool    DeepSea_BlocksWaves();
bool    DeepSea_NoFog();
void    DeepSea_UpdateBoard(Board* theBoard);
void    DeepSea_DrawOverlay(Board* theBoard, Sexy::Graphics* g);
void    DeepSea_PlantUpdate(Plant* thePlant);
// v3.24 (Bubba): the Electric Cattail (won in Deep Sea 4) paralyzes zombies: Zombie::mShock, counted in IsImmobilizied
void    DeepSea_Shock(Zombie* theZombie, int theTicks);
int     DeepSea_TridentDamage();
void    DeepSea_DrawProjectileTrident(Sexy::Graphics* g);   // Bubba's picture (mod-art/poseidon.png); false: no picture
