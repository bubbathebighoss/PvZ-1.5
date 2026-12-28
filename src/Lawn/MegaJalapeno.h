// PvZ 1.5 (v4.48, Bubba): the Mega Jalapeno (`SEED_MEGA_JALAPENO`, a Primal-style Jalapeno underneath). "He explodes in a row
// and a column": everything a Jalapeno's fire does in its lane, his does in his column too. Won by beating Forest 5.
// No picture from Bubba yet: a bigger Jalapeno with a plus of flames behind him (`mod-art/mega_jalapeno_fire.png`, drawn by
// tools/pvz15/gen_mega_jalapeno.py).
#pragma once

class Plant;
namespace Sexy { class Graphics; }

constexpr float MEGA_JALAPENO_SCALE = 1.25f;

bool MegaJalapeno_Is(const Plant* thePlant);
void MegaJalapeno_Explode(Plant* thePlant);   // from Plant::DoSpecial; with Plant Food 3 rows and 3 columns
bool MegaJalapeno_InColumn(const Plant* thePlant, int thePixelX);   // is this spot in the column he burns?
void MegaJalapeno_DrawFire(Sexy::Graphics* g, float theX, float theY, float theScale, int theCounter);   // behind him
