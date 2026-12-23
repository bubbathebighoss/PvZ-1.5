// PvZ 1.5 (v4.93, Bubba): the Mortar Zapper-pult (`SEED_MORTAR_ZAPPER`, a Primal-style Melon-pult underneath), "a combo of mortar
// shroom melon pult 5 zap tails". He does what all three do:
//     Melon-pult: lobs melons, 80 damage and a splash
//     Mortar-shroom: his melons fly over zombies within 1.5 tiles of him (MORTAR_BLIND_RANGE)
//     5 Zaptails: a zap every 30 ticks in his lane and the ones beside it, close zombies too (LightningReed_Update)
// and the three together: his melons are charged, so one that hits a zombie sends a zap on to the zombies around it
// (`Projectile::mMortar` on a PROJECTILE_MELON; on a PROJECTILE_PUFF it is a Mortar-shroom's spore).
// Plant Food: a melon at every zombie on screen, twice, and the 5 Zaptails' storm cloud.
// Everything but the three plants is Claude's pick: 600 sun, slow recharge, never sleeps, $30,000 in the shop once Moon 7 is
// beaten (that is when you have both the Mortar-shroom and the Zaptail).
// His picture is only in the builds for Bubba's computers (ModArtLocal.h), not in the repo; without it he is a brown Melon-pult.
#pragma once

class Plant;
class Projectile;
class Zombie;
namespace Sexy { class Graphics; }

static constexpr int   MORTAR_ZAPPER_TAILS = 5;
// in his picture, from his top left corner (the script next to the picture prints these)
static constexpr float MORTAR_ZAPPER_HOLE_X = 58.2f, MORTAR_ZAPPER_HOLE_Y = 32.4f;
static constexpr float MORTAR_ZAPPER_TIP_X = 10.1f, MORTAR_ZAPPER_TIP_Y = 6.1f;

bool MortarZapper_Is(const Plant* thePlant);
void MortarZapper_Fired(Plant* thePlant, Projectile* theMelon);      // from Plant::Fire
void MortarZapper_MelonHit(Projectile* theMelon, Zombie* theZombie);  // from Projectile::DoImpact, after the splash
bool MortarZapper_HasPicture();   // false in a build made from the repo alone
bool MortarZapper_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);
