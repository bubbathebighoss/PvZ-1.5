// PvZ 1.5 (v4.62, Bubba): the Bird Feeder (`SEED_BIRD_FEEDER`, a Primal-style Wall-nut underneath), 75 sun, a Zombie Lab Endless
// reward: every Zombie Crow that comes into the 5x5 around it goes to it and just keeps pecking, which doesn't hurt it. Crows
// taken from a Scarecrow Zombie aren't in his flock any more, so shooting them doesn't bring new ones. Zombies can eat it.
// Plant Food: 20 seconds long it calls every crow on the lawn. The picture is a stand-in (tools/pvz15/gen_bird_feeder.py)
// until Bubba draws one.
#pragma once

class Plant;
class Zombie;

constexpr int BIRD_FEEDER_HEALTH = 300;     // a normal plant's (Claude's pick)
constexpr int BIRD_FEEDER_CALL = 2000;      // ticks its Plant Food calls every crow

bool   BirdFeeder_Is(const Plant* thePlant);
Plant* BirdFeeder_For(Zombie* theCrow);     // the closest one this crow can't resist, or null
void   BirdFeeder_PlantFood(Plant* thePlant);
