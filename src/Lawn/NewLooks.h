#pragma once
// PvZ 1.5 (v5.00, Bubba): new looks for zombies the mod already has. Looks only, nothing about how they play.
//   Blitzer            Bubba's animated picture (blitzer_0..15), and blitzer_bare_0..15 once his helmet is gone.
//   Giga-gargantuar    the game's own animation with black clothes, sunglasses and tattoos (giga_*).
//   Blitzer Imp, and every Imp in Giga Gathering   the game's own Imp in sunglasses and a black jacket (imp_shades_*).
// These pictures are only in the builds made for Bubba's computers (ModArtLocal.h), not in the repo: without them each
// zombie looks like before. The charred Giga-gargantuar's red eyes need no picture.
class Zombie;
class Reanimation;
namespace Sexy { class Graphics; }

bool NewLooks_DrawBlitzer(Zombie* theZombie, Sexy::Graphics* g);   // from Zombie::Draw, true: drawn
bool NewLooks_HasBlitzer();
bool NewLooks_ShadesImp(const Zombie* theZombie);                  // wears the sunglasses look
void NewLooks_Dress(Zombie* theZombie);                            // from Zombie::DrawReanim: swaps in the new parts
void NewLooks_DressGiga(Reanimation* theReanim, int theDamageIndex);
void NewLooks_CharredGiga(Reanimation* theReanim);                 // red eyes, his Imp's stay white
