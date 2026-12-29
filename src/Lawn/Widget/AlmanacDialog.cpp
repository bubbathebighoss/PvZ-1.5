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

#include "../Gods.h"   // PvZ 1.5 (v4.06)
#include "../ShovelTools.h"   // PvZ 1.5 (v5.71): the ITEMS tab
#include "../ArmorTitans.h"   // PvZ 1.5 (v5.77)
#include "../GatlingTurret.h"   // PvZ 1.5 (v5.23): TITAN_HEALTH
#include "../GigaDancer.h"
#include "../OddHats.h"
#include <format>
#include <memory>
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "GameButton.h"
#include "../SeedPacket.h"
#include "../../LawnApp.h"
#include "AlmanacDialog.h"
#include "../../Resources.h"
#include "../System/Music.h"
#include "../../GameConstants.h"
#include "../System/PlayerInfo.h"
#include "../System/PoolEffect.h"
#include "../System/ReanimationLawn.h"
#include "../../PvzpLib/PvzpStringFile.h"
#include "../Families.h"
#include "../Cheats.h"
#include "../Gladiantuar.h"   // PvZ 1.5 (v2.90)
#include "../DeepSea.h"       // PvZ 1.5 (v3.23): Poseidon
#include "../LeafBlower.h"   // PvZ 1.5 (v4.40)
#include "../Lumberjack.h"   // PvZ 1.5 (v4.42)
#include "../Bigfoot.h"      // PvZ 1.5 (v4.45)
#include "../Hunter.h"       // PvZ 1.5 (v4.47)
#include "../Vampire.h"      // PvZ 1.5 (v4.50)
#include "../Skeleton.h"     // PvZ 1.5 (v4.58)
#include "../PhantomKnight.h"
#include "../Scarecrow.h"    // PvZ 1.5 (v4.61)
#include "../ModArt.h"
#include "../Football.h"      // PvZ 1.5 (v3.03)
#include "../../PvzpLib/Reanimator.h"   // PvZ 1.5 (v2.89): RENDER_GROUP_HIDDEN

// ---- PvZ 1.5: Sky zombies in the Almanac (they're normal zombie types wearing extra gear) ----
struct ModAlmanacZombie
{
    int         mKind;          // 1 cloak, 2 imp attacker (SkyCity_DrawAlmanacExtras)
    ZombieType  mBaseType;
    int         mX, mY;
    int         mBeatenNeeded;  // Extra Levels beaten before it shows
    const char* mName;
    const char* mDescription;
    int         mPage = 0;      // v2.94: 1 = the second page of zombies
};
static const ModAlmanacZombie gModAlmanacZombies[] = {
    { 1, ZombieType::ZOMBIE_NORMAL, 277, 486, 1, "Cloak Zombie",
      "Cloak Zombie hides his jetpack under a heavy cloak.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}medium{SHORTLINE}"
      "{KEYWORD}Special: {STAT}Magnet-shrooms can't take his jetpack until the cloak is broken{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Sky 2{SHORTLINE}{FLAVOR}"
      "He says it's not a cape, it's a cloak. Capes are for show. Cloaks are for business." },
    { 3, ZombieType::ZOMBIE_NORMAL, 107, 486, 2, "Imp Carrier",
      "Imp Carriers are flying cannons. They hover up top where zombies come in and fire imps onto the back of your deck.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}high{SHORTLINE}"
      "{KEYWORD}Special: {STAT}fires 3 imps onto your last two tiles in any lane; the imps walk right, eating plants from behind{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Sky 3{SHORTLINE}{FLAVOR}"
      "The imps love it. They line up for another go. Every single time." },
    { 2, ZombieType::ZOMBIE_IMP, 362, 486, 2, "Imp Attacker",
      "Imp Attackers fly little gold ships with a cannon in the nose.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}low{SHORTLINE}"
      "{KEYWORD}Special: {STAT}stops to shoot your airship six times, right over your plants, then flies on{SHORTLINE}"
      "{KEYWORD}Weakness: {STAT}Spinapple bats his shots right back at him{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Sky 3{SHORTLINE}{FLAVOR}"
      "He built the ship himself. He is very proud of it. Please do not mention that it's a bucket with a cannon taped on." },
    // PvZ 1.5 (v2.89): the Giga-Gladiantuar (Boss Fights), in the empty spot left of the Imp Carrier
    { 4, ZombieType::ZOMBIE_REDEYE_GARGANTUAR, 22, 486, 0, "Giga-Gladiantuar",
      "The Giga-Gladiantuar is the biggest, meanest gargantuar in the arena.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}boss{SHORTLINE}"
      "{KEYWORD}Special: {STAT}calls up zombies, throws vases with special zombies in them, slams the ground to knock plants back, "
      "roars to make every zombie red and fast, and jumps between lanes. At half health he calls his army, "
      "then comes back with zombie hands that steal your plants{SHORTLINE}"
      "{KEYWORD}Weakness: {STAT}Tall-nuts take his slam, and Spikeweeds don't even feel it{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Boss Fights{SHORTLINE}{FLAVOR}"
      "He used to fight lions for a living. Now he fights Peashooters. He says the lions were nicer." },
    // v2.94: the Rally Zombie (Bubba), on the second page of zombies
    { 5, ZombieType::ZOMBIE_FLAG, 22, 86, 0, "Rally Zombie",
      "The Rally Zombie runs ahead of everyone and calls a huge wave of zombies behind him.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}low{SHORTLINE}"
      "{KEYWORD}Speed: {STAT}fast (faster than a Flag Zombie){SHORTLINE}"
      "{KEYWORD}Special: {STAT}calls a huge wave of Basic, Conehead and Buckethead Zombies. Hypnotize him and he plants "
      "plants for you on the free tiles of his column instead{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Sandbox{SHORTLINE}{FLAVOR}"
      "He doesn't need a flag. He has a very loud voice. Everyone on the street has asked him to stop.", 1 },
    // v3.03: Bubba's football zombies (kind 5 + FB_*), page 2 next to the Rally Zombie
    { 6, ZombieType::ZOMBIE_IMP, 107, 86, 0, "All-Star Imp",
      "The All-Star Imp is small, fast and always open for a pass.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}low{SHORTLINE}"
      "{KEYWORD}Special: {STAT}Football Zombies and All-Stars that catch up to him kick him far ahead{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Football Match{SHORTLINE}{FLAVOR}"
      "He thinks he's the quarterback. Nobody has the heart to tell him he's the ball.", 1 },
    { 7, ZombieType::ZOMBIE_FOOTBALL, 192, 86, 0, "All-Star Zombie",
      "The All-Star Zombie charges onto the lawn and tackles the first plant in his way.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}high{SHORTLINE}"
      "{KEYWORD}Speed: {STAT}very fast until his tackle, then fast{SHORTLINE}"
      "{KEYWORD}Special: {STAT}his tackle knocks the first plant he reaches right off the lawn{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Football Match{SHORTLINE}{FLAVOR}"
      "He has been named player of the week 400 weeks in a row. The other players are all zombies too, so it's not that hard.", 1 },
    { 8, ZombieType::ZOMBIE_FOOTBALL, 277, 86, 0, "Giga Football Zombie",
      "The Giga Football Zombie wears the heaviest gear on the team.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}very high (twice a Football Zombie's helmet and health){SHORTLINE}"
      "{KEYWORD}Speed: {STAT}fast{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Football Match{SHORTLINE}{FLAVOR}"
      "He tried out for the team as a regular Football Zombie. They said he was too big. He wore more pads out of spite.", 1 },
    { 9, ZombieType::ZOMBIE_FOOTBALL, 362, 86, 0, "Blitzer",
      "The Blitzer is a giga All-Star: just as fast, twice as tough.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}very high{SHORTLINE}"
      "{KEYWORD}Special: {STAT}charges in and tackles the first plant he reaches off the lawn{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Football Match{SHORTLINE}{FLAVOR}"
      "His coach told him to give it 110%. He gave it 220%. The coach is still in the hospital.", 1 },
    { 10, ZombieType::ZOMBIE_IMP, 22, 166, 0, "Blitzer Imp",
      "The Blitzer Imp never stops running into things.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}medium{SHORTLINE}"
      "{KEYWORD}Special: {STAT}charges a plant hard enough to knock a Wall-nut down a stage, lies knocked out for a while, "
      "then gets up and does it again. Football Zombies kick him ahead too{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Football Match{SHORTLINE}{FLAVOR}"
      "He sees stars every few seconds. He says they're very pretty.", 1 },
    { 11, ZombieType::ZOMBIE_GARGANTUAR, 107, 166, 0, "Football Gargantuar",
      "The Football Gargantuar is the team's whole defensive line.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}extremely high{SHORTLINE}"
      "{KEYWORD}Speed: {STAT}faster than a Gargantuar{SHORTLINE}"
      "{KEYWORD}Special: {STAT}throws three Imps, at 3/4, 1/2 and 1/4 health: an Imp, an All-Star Imp and a Blitzer Imp{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Football Match{SHORTLINE}{FLAVOR}"
      "He doesn't know the rules. He doesn't need to. Nobody has ever made him stop.", 1 },
    // v3.11: Bubba's Surfboard Zombie (Deep Sea), page 2 after the Football Gargantuar
    { 12, ZombieType::ZOMBIE_NORMAL, 192, 166, 0, "Surfboard Zombie",
      "The Surfboard Zombie rides the waves right over your plants.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}low{SHORTLINE}"
      "{KEYWORD}Speed: {STAT}fast{SHORTLINE}"
      "{KEYWORD}Special: {STAT}surfs over the first 2 plants he reaches, then eats like a normal zombie{SHORTLINE}"
      "{KEYWORD}Weakness: {STAT}a Tall-nut breaks his surfboard, and he can't swim without it{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Deep Sea 1{SHORTLINE}{FLAVOR}"
      "He says the waves out here are gnarly. Nobody knows what that means. He won't explain.", 1 },
    // v3.14: Bubba's Seaweed Zombie and his Kelp Zombies (Deep Sea)
    { 13, ZombieType::ZOMBIE_NORMAL, 277, 166, 0, "Seaweed Zombie",
      "The Seaweed Zombie is the Deep Sea's dancing zombie.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}medium{SHORTLINE}"
      "{KEYWORD}Special: {STAT}calls 4 Kelp Zombies as backup dancers (above, below, in front and behind him), and calls new ones when they're gone{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Deep Sea 2{SHORTLINE}{FLAVOR}"
      "He learned to dance from the jellyfish. The jellyfish say he's still not very good.", 1 },
    { 14, ZombieType::ZOMBIE_NORMAL, 362, 166, 0, "Kelp Zombie",
      "Kelp Zombies come up out of the water to back up the Seaweed Zombie.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}low{SHORTLINE}"
      "{KEYWORD}Special: {STAT}shows up in fours, all around a Seaweed Zombie{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Deep Sea 2{SHORTLINE}{FLAVOR}"
      "He's been underwater so long that he forgot what he was dancing for. He keeps dancing anyway.", 1 },
    // v3.15: Bubba's Jellyfish Zombie (Deep Sea 3)
    { 15, ZombieType::ZOMBIE_NORMAL, 22, 246, 0, "Jellyfish Zombie",
      "The Jellyfish Zombie wears a jellyfish on his head. It stings.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}low{SHORTLINE}"
      "{KEYWORD}Special: {STAT}every 10 seconds, when a plant in his lane is 3 tiles away or closer, he zaps it for 150 damage and freezes it for 3 seconds{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Deep Sea 3{SHORTLINE}{FLAVOR}"
      "He thinks the jellyfish is a hat. The jellyfish thinks he's a boat. They're both very happy.", 1 },
    // v3.23: Bubba's Poseidon (Deep Sea 4)
    { 16, ZombieType::ZOMBIE_GARGANTUAR, 107, 246, 0, "Poseidon",
      "Poseidon is the gargantuar of the sea. He wades right through the water.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}extremely high{SHORTLINE}"
      "{KEYWORD}Special: {STAT}smashes plants like a Gargantuar. At half health he throws his trident down his lane, "
      "and the first plant it hits takes 450 damage{SHORTLINE}"
      "{KEYWORD}Weakness: {STAT}too big for Tangle Kelp? No, that's not a weakness. He has none{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Deep Sea 4{SHORTLINE}{FLAVOR}"
      "He says he's the king of the sea. The fish have never voted for him.", 1 },
    // v3.63 (Bubba: "add them to almanac"): the Deep Dark Sea zombies, Giga Poseidon and the Football Mech
    { 17, ZombieType::ZOMBIE_FOOTBALL, 192, 246, 0, "Volleyball Zombie",
      "The Volleyball Zombie is a Football Zombie dressed for the beach. He swims.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}high{SHORTLINE}"
      "{KEYWORD}Speed: {STAT}fast{SHORTLINE}"
      "{KEYWORD}Special: {STAT}swims through the sea like it's nothing{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Deep Dark Sea 1{SHORTLINE}{FLAVOR}"
      "He keeps asking where the net is. There is no net. There is only the ocean.", 1 },
    { 18, ZombieType::ZOMBIE_NORMAL, 277, 246, 0, "Swan Tube Zombie",
      "The Swan Tube Zombie floats in on his favorite swan tube.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}medium (the swan takes hits first){SHORTLINE}"
      "{KEYWORD}Special: {STAT}when his swan pops, he gets mad and runs at you{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Deep Dark Sea 2{SHORTLINE}{FLAVOR}"
      "He named the swan Gerald. Please don't pop Gerald.", 1 },
    { 19, ZombieType::ZOMBIE_NORMAL, 362, 246, 0, "Lifeguard Zombie",
      "The Lifeguard Zombie keeps every zombie in the water moving.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}high{SHORTLINE}"
      "{KEYWORD}Special: {STAT}every 15 seconds he blows his whistle: every zombie on screen goes faster for 5 seconds, "
      "and every Swan Tube Zombie gets a brand new swan{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Deep Dark Sea 3{SHORTLINE}{FLAVOR}"
      "He has never saved anyone. He says that's because nobody has asked.", 1 },
    { 20, ZombieType::ZOMBIE_NORMAL, 22, 326, 0, "Fisherman Zombie",
      "The Fisherman Zombie fishes for plants instead of fish.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}medium{SHORTLINE}"
      "{KEYWORD}Special: {STAT}casts his line at the nearest plant ahead and reels it one tile toward him, off its Lily Pad. "
      "With nothing to stand on, it sinks{SHORTLINE}"
      "{KEYWORD}Weakness: {STAT}Tall-nuts are too heavy to reel in, and a Glue Lily holds its plant tight{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Deep Dark Sea 4{SHORTLINE}{FLAVOR}"
      "His biggest catch was a Wall-nut. He tells everyone it was this big. It was exactly Wall-nut big.", 1 },
    { 21, ZombieType::ZOMBIE_REDEYE_GARGANTUAR, 107, 326, 0, "Giga Poseidon",
      "Giga Poseidon rules the Abyss.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}boss{SHORTLINE}"
      "{KEYWORD}Special: {STAT}stands in the deep and lobs tridents at your toughest plant, twice if it lives. "
      "He also raises zombies out of the water in front of him{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Deep Sea 5{SHORTLINE}{FLAVOR}"
      "Poseidon is his little brother. He never lets him forget it.", 1 },
    { 22, ZombieType::ZOMBIE_FOOTBALL, 192, 326, 0, "Football Mech",
      "The Football Mech is a giant football robot with a zombie at the controls.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}boss{SHORTLINE}"
      "{KEYWORD}Special: {STAT}charges down the lane with the most plants, throws footballs that call in football zombies, "
      "and sends out football zombies{SHORTLINE}"
      "{KEYWORD}Weakness: {STAT}after a charge he's knocked out for a while. Spikeweeds pop his footballs{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Boss Fights{SHORTLINE}{FLAVOR}"
      "He built it to win the big game. Nobody told him the big game was cancelled.", 1 },
    { 23, ZombieType::ZOMBIE_NORMAL, 277, 326, 0, "Leaf Blower Zombie",   // v4.40 (Bubba)
      "The Leaf Blower Zombie doesn't eat plants. He just wants them out of his way.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}medium{SHORTLINE}"
      "{KEYWORD}Special: {STAT}when he touches a plant, every plant in his lane is blown back one tile. "
      "The one at the very back is flung off the lawn{SHORTLINE}"
      "{KEYWORD}Weakness: {STAT}Tall-nuts (he can't blow them away){SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Forest 1{SHORTLINE}{FLAVOR}"
      "He starts work at 6 in the morning. On a Sunday. The other zombies have asked him to stop.", 1 },
    // Bubba's Giga Dancer
    { 34, ZombieType::ZOMBIE_DANCER, 362, 326, 0, "Giga Dancer",
      "Giga Dancer never dances alone. He brings a whole square.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}medium{SHORTLINE}"
      "{KEYWORD}Special: {STAT}calls 8 Dancing Zombies in a square around him, and they call Backup Dancers of their own{SHORTLINE}"
      "{KEYWORD}Weakness: {STAT}when one of them stops to eat, everybody stops{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Giga Gathering{SHORTLINE}{FLAVOR}"
      "He tried a circle once. Somebody kept bumping into the mailbox. Squares have corners, and corners have rules.", 1 },
    { 24, ZombieType::ZOMBIE_NORMAL, 22, 406, 0, "Lumberjack Zombie",   // v4.42 (Bubba)
      "The Lumberjack Zombie came to the Forest for the trees. He stayed for the plants.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}medium{SHORTLINE}"
      "{KEYWORD}Special: {STAT}when he's hurt he drops his log, which crushes the plants on that tile and stops your shots. "
      "Then he gives the next plant one huge axe swing{SHORTLINE}"
      "{KEYWORD}Weakness: {STAT}lobbed shots go over the log, explosions break it{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Forest 2{SHORTLINE}{FLAVOR}"
      "He sleeps all night and he works all day. Nobody has told him zombies work nights.", 1 },
    { 25, ZombieType::ZOMBIE_YETI, 107, 406, 0, "Bigfoot Zombie",   // v4.45 (Bubba)
      "The Bigfoot Zombie is hardly ever seen, and only deep in the dark woods.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}high{SHORTLINE}"
      "{KEYWORD}Special: {STAT}walks from lane to lane, and drops five gemstones worth $1000 each{SHORTLINE}"
      "{KEYWORD}Weakness: {STAT}none, but he turns around and runs home if you take too long{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Forest 4, once you've beaten it{SHORTLINE}{FLAVOR}"
      "Every photo of him is blurry. He says it's the camera. It's him. He's just a blurry guy.", 1 },
    { 26, ZombieType::ZOMBIE_NORMAL, 192, 406, 0, "Hunter Zombie",   // v4.47 (Bubba)
      "The Hunter Zombie shoots plants from far away with his hunting rifle.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}medium{SHORTLINE}"
      "{KEYWORD}Special: {STAT}every 13 seconds he shoots the front plant in his lane. Only the toughest plants live through it{SHORTLINE}"
      "{KEYWORD}Weakness: {STAT}Magnet-shroom{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Forest 5{SHORTLINE}{FLAVOR}"
      "He tells everyone about the giant Wall-nut that got away. It didn't get away. It was planted right there.", 1 },
    { 27, ZombieType::ZOMBIE_NORMAL, 277, 406, 0, "Vampire Zombie",   // v4.50 (Bubba)
      "The Vampire Zombie gets better with every bite.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}medium{SHORTLINE}"
      "{KEYWORD}Special: {STAT}gets health back while he eats your plants, and a lot more when he finishes one{SHORTLINE}"
      "{KEYWORD}Weakness: {STAT}one bite of Garlic turns him to ash. Daylight and a Lume-shroom's light burn him up{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Moon 1{SHORTLINE}{FLAVOR}"
      "He moved to the Moon because the nights are longer. Nobody warned him about the plants.", 1 },
    { 28, ZombieType::ZOMBIE_NORMAL, 362, 406, 0, "Skeleton Zombie",   // v4.58 (Bubba)
      "The Skeleton Zombie falls apart, then pulls himself together.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}low, but his pile of bones is medium{SHORTLINE}"
      "{KEYWORD}Special: {STAT}when he's beaten he collapses into a pile of bones, and 7 seconds later he gets up and walks on{SHORTLINE}"
      "{KEYWORD}Weakness: {STAT}his bones never heal. Destroy the pile and he's gone for good{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Moon 2 and Plant-o-ween{SHORTLINE}{FLAVOR}"
      "Every time he gets up, one bone is in the wrong place. He has stopped checking which one.", 1 },
    { 29, ZombieType::ZOMBIE_NORMAL, 22, 486, 0, "Scarecrow Zombie",   // v4.61 (Bubba)
      "The Scarecrow Zombie is the worst scarecrow ever. The crows love him.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}medium{SHORTLINE}"
      "{KEYWORD}Special: {STAT}six crows swarm him and stop your shots. Near a plant he sends them off to peck it{SHORTLINE}"
      "{KEYWORD}Weakness: {STAT}a crow shot down while it's pecking isn't replaced, and a Blover blows them all away{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Plant-o-ween and Moon 4{SHORTLINE}{FLAVOR}"
      "He had one job. He made six friends instead.", 1 },
    { 30, ZombieType::ZOMBIE_NORMAL, 107, 486, 0, "Zombie Crow",   // v4.61 (Bubba)
      "Zombie Crows follow the Scarecrow Zombie, but some of them work alone.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}very low{SHORTLINE}"
      "{KEYWORD}Special: {STAT}flies over your whole lawn and pecks the front plant of a lane{SHORTLINE}"
      "{KEYWORD}Weakness: {STAT}Blover. A Grave Buster eats the scarecrows they come from{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Plant-o-ween{SHORTLINE}{FLAVOR}"
      "A group of crows is called a murder. The plants asked if it could be called something else.", 1 },
    { 31, ZombieType::ZOMBIE_NORMAL, 192, 486, 0, "Phantom Knight",   // v4.63 (Bubba)
      "Phantom Knights punch and headbutt plants. Something in there is not quite dead enough.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}high (three pieces of armor){SHORTLINE}{KEYWORD}Speed: {STAT}slow{SHORTLINE}"
      "{KEYWORD}Special: {STAT}doesn't eat, so Hypno-shroom and Garlic do nothing. Without his armor a ghost is left, which doubles the health of a zombie near it{SHORTLINE}"
      "{KEYWORD}Weakness: {STAT}Magnet-shroom takes his armor. Lume-shroom, Ghost Pepper, Blover and Hurrikale get the ghost{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}Moon 5{SHORTLINE}{FLAVOR}"
      "He swore to guard the castle forever. Nobody told him it was a roof.", 1 },
    { 32, ZombieType::ZOMBIE_TRAFFIC_CONE, 277, 486, 0, "Metal Conehead",   // v5.06 (Bubba)
      "The Metal Conehead traded his plastic cone for a steel one. It's exactly as tough.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}medium, the same as a Conehead{SHORTLINE}"
      "{KEYWORD}Weakness: {STAT}a Magnet-shroom takes his cone{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}anywhere Coneheads are, once you have the Magnet-shroom{SHORTLINE}{FLAVOR}"
      "He paid extra for the metal one. The other Coneheads are being nice about it.", 1 },
    { 33, ZombieType::ZOMBIE_PAIL, 362, 486, 0, "Rubber Buckethead",
      "The Rubber Buckethead found a bucket no magnet can touch.{SHORTLINE}"
      "{KEYWORD}Toughness: {STAT}high, the same as a Buckethead{SHORTLINE}"
      "{KEYWORD}Special: {STAT}magnets can't take his bucket, not even a Mega Magnet-shroom{SHORTLINE}"
      "{KEYWORD}First seen: {STAT}anywhere Bucketheads are, once you have the Magnet-shroom{SHORTLINE}{FLAVOR}"
      "It squeaks when he nods, so he has stopped agreeing with people.", 1 },
};
static int gAlmanacZombiePage = 0;   // v2.94: 0 = the original page, 1 = page 2 (the Rally Zombie)
static constexpr int ALMANAC_NUM_ZOMBIE_PAGES = 2;
static int gAlmanacModZombie = 0;   // which one is selected (0 = a normal entry)

static const ModAlmanacZombie* ModAlmanacEntry(int theKind)
{
    for (const ModAlmanacZombie& aEntry : gModAlmanacZombies)
        if (aEntry.mKind == theKind)
            return &aEntry;
    return nullptr;
}

static bool ModAlmanacShown(LawnApp* theApp, const ModAlmanacZombie& theEntry)
{
    if (theEntry.mPage != gAlmanacZombiePage)
        return false;   // v2.94
    return Cheats_ExtraLevelsBeaten(theApp) >= theEntry.mBeatenNeeded;
}

static int ModAlmanacHitTest(LawnApp* theApp, int x, int y)
{
    for (const ModAlmanacZombie& aEntry : gModAlmanacZombies)
        if (ModAlmanacShown(theApp, aEntry) && Rect(aEntry.mX, aEntry.mY, 76, 76).Contains(x, y))
            return aEntry.mKind;
    return 0;
}
#include "widget/WidgetManager.h"

bool gZombieDefeated[NUM_ZOMBIE_TYPES] = { false };

// PvZ 1.5: the plant pages. Page 1 is the original almanac, page 2 has the new plants.
static int gAlmanacPlantPage = 0;
static int AlmanacNumPlantPages()   // v4.53: 48 a page, like the seed chooser (Family_AlmanacIndexOf)
{
	return (Family_AlmanacNumPlants() + CHOOSER_SLOTS_PER_PAGE - 1) / CHOOSER_SLOTS_PER_PAGE;
}

// PvZ 1.5 (v5.23, Bubba: "Make a gods tab for almanac and a titan tab"): PLANTS / GODS / TITANS at the top right of the
// plant part. The gods come from Gods.cpp's list; the titans are kAlmanacTitans, the same ones as on Sandbox's TITAN tab.
enum AlmanacTab { ATAB_PLANTS, ATAB_GODS, ATAB_TITANS, ATAB_ITEMS, NUM_ALMANAC_TABS };   // v5.71 (Bubba): ITEMS, what goes in the shovel's slot (ShovelTools.cpp)
static const char* kAlmanacTabNames[NUM_ALMANAC_TABS] = { "PLANTS", "GODS", "TITANS", "ITEMS" };
static const SeedType kAlmanacTitans[] = { SeedType::SEED_JICAMAGICKER, SeedType::SEED_GATLING_TURRET, SeedType::SEED_TITAN_CHOMPER, SeedType::SEED_TANK_MAW, SeedType::SEED_JUGGER_NUT, SeedType::SEED_BROOD_SHROOM, SeedType::SEED_PEANUT_TITAN, SeedType::SEED_CHOMPIZILLA, SeedType::SEED_JUGGERBOARD, SeedType::SEED_FORCE_SHROOM, SeedType::SEED_ANGLER_SHROOM,
	SeedType::SEED_MELON_CANNON, SeedType::SEED_MELON_TANK, SeedType::SEED_GATLING_CANNON, SeedType::SEED_CHOMPOMELON, SeedType::SEED_BROAD_CANNON, SeedType::SEED_ARMOR_PUMPKIN,
	SeedType::SEED_GATLING_PUMPKIN, SeedType::SEED_CHOMP_O_LANTERN, SeedType::SEED_JUGGER_PUMPKIN, SeedType::SEED_BROODKIN, SeedType::SEED_PUMPKIN_CANNON, SeedType::SEED_CABBAGE_PUMPKIN,
	SeedType::SEED_CABBAGE_CANNON, SeedType::SEED_CABBAGE_BARRAGE, SeedType::SEED_CABBAGE_TANK, SeedType::SEED_BROOD_CANNON, SeedType::SEED_SALAD_CANNON, SeedType::SEED_CABBAGE_MAW, SeedType::SEED_CRYO_CANNON, SeedType::SEED_PYRO_CANNON, SeedType::SEED_BUTTER_PUMPKIN, SeedType::SEED_KERNEL_PEA, SeedType::SEED_KERNEL_NUT, SeedType::SEED_KERNEL_MAW, SeedType::SEED_CROWN_PUMPKIN,
	SeedType::SEED_BRUTTER_SHROOM, SeedType::SEED_CABBAGE_KERNEL, SeedType::SEED_KERNEL_CANNON };   // new titans go here
static int gAlmanacTab = ATAB_PLANTS;
static int gAlmanacItem = SHOVEL_TOOL_SHOVEL;   // v5.71: the item on the card

static Rect AlmanacItemRect(int theItem)   // 4 a row (v5.86; 3 before)
{
	return Rect(30 + theItem % 4 * 104, 98 + theItem / 4 * 116, 88, 84);
}

static int AlmanacItemHitTest(LawnApp* theApp, int x, int y)   // -1 = none (or not bought yet)
{
	for (int i = 0; i < NUM_SHOVEL_TOOLS; i++)
		if (AlmanacItemRect(i).Contains(x, y) && ShovelTools_Owned(theApp, i))
			return i;
	return -1;
}

static Rect AlmanacTabRect(int theTab)
{
	return Rect(478 + theTab * 60, 30, 58, 26);
}

// the entries of the GODS and TITANS tabs, in order (SEED_NONE after the last)
static SeedType AlmanacTabSeed(int theTab, int theIndex)
{
	if (theTab == ATAB_GODS)
		return Gods_GodAt(theIndex);
	if (theTab == ATAB_TITANS && theIndex >= 0 && theIndex < static_cast<int>(std::size(kAlmanacTitans)))
		return kAlmanacTitans[theIndex];
	return SeedType::SEED_NONE;
}

static int AlmanacTabSlot(int theTab, SeedType theSeedType)   // -1 = not on that tab
{
	for (int i = 0; AlmanacTabSeed(theTab, i) != SeedType::SEED_NONE; i++)
		if (AlmanacTabSeed(theTab, i) == theSeedType)
			return i;
	return -1;
}

static int AlmanacTabOf(SeedType theSeedType)
{
	for (int aTab : { ATAB_GODS, ATAB_TITANS })
		if (AlmanacTabSlot(aTab, theSeedType) >= 0)
			return aTab;
	return ATAB_PLANTS;
}
static Rect AlmanacArrowRect()
{
	return Rect(66, 34, 44, 28);   // next to the Imitater, left of the title
}
// PvZ 1.5: swaps the Flower Pot between normal and its Great Wall skin
static Rect AlmanacSkinArrowRect()
{
	return Rect(645, 112, 66, 28);   // v5.77: all of it in the window (the card's frame covered its right end)
}

// PvZ 1.5 (v3.25, Bubba): the Electric Cattail's page shows her Chinese text, or (arrow) the English one plus a second blurb
static bool gElectricCattailEnglish = false;

// PvZ 1.5: a description too long for its card scrolls, with a scroll bar on the right
// (mouse wheel, or click/drag the bar). It goes back to the top when you pick another entry.
static const int ALMANAC_SCROLL_STEP = 18;   // about one line per wheel notch
static int gAlmanacScroll = 0;
static int gAlmanacScrollMax = 0;            // 0 = the text fits, no bar
static int gAlmanacScrollKey = -1;           // which entry the scroll belongs to
static bool gAlmanacScrollDragging = false;
static Rect gAlmanacScrollTrack;

static void AlmanacScrollToMouse(int y)
{
	if (gAlmanacScrollMax <= 0 || gAlmanacScrollTrack.mHeight <= 0)
		return;
	float aFrac = static_cast<float>(y - gAlmanacScrollTrack.mY) / gAlmanacScrollTrack.mHeight;
	gAlmanacScroll = std::clamp(static_cast<int>(aFrac * gAlmanacScrollMax + 0.5f), 0, gAlmanacScrollMax);
}

static void AlmanacDrawScrollingText(Graphics* g, const std::string& theText, const Rect& theRect, int theKey)
{
	if (theKey != gAlmanacScrollKey)
	{
		gAlmanacScrollKey = theKey;
		gAlmanacScroll = 0;
		gAlmanacScrollDragging = false;
	}

	const Color aInk(40, 50, 90);
	std::string aText(PvzpStringTranslate(theText));
	int aHeight = PvzpDrawStringWrappedHelper(g, aText, theRect, Sexy::FONT_BRIANNETOD12, aInk, DS_ALIGN_LEFT, false);
	if (aHeight <= theRect.mHeight)
	{
		gAlmanacScrollMax = 0;
		gAlmanacScroll = 0;
		PvzpDrawStringWrappedHelper(g, aText, theRect, Sexy::FONT_BRIANNETOD12, aInk, DS_ALIGN_LEFT, true);
		return;
	}

	// too long: narrower text to make room for the bar, clipped to the card
	Rect aTextRect(theRect.mX, theRect.mY, theRect.mWidth - 12, theRect.mHeight);
	aHeight = PvzpDrawStringWrappedHelper(g, aText, aTextRect, Sexy::FONT_BRIANNETOD12, aInk, DS_ALIGN_LEFT, false);
	gAlmanacScrollMax = std::max(0, aHeight - theRect.mHeight + 6);
	gAlmanacScroll = std::clamp(gAlmanacScroll, 0, gAlmanacScrollMax);

	Graphics aClipG(*g);
	aClipG.SetClipRect(theRect.mX - 4, theRect.mY - 2, theRect.mWidth + 4, theRect.mHeight + 4);
	PvzpDrawStringWrappedHelper(&aClipG, aText, Rect(aTextRect.mX, aTextRect.mY - gAlmanacScroll, aTextRect.mWidth, aTextRect.mHeight),
		Sexy::FONT_BRIANNETOD12, aInk, DS_ALIGN_LEFT, true);

	gAlmanacScrollTrack = Rect(theRect.mX + theRect.mWidth - 7, theRect.mY, 6, theRect.mHeight);
	int aThumbH = std::max(20, gAlmanacScrollTrack.mHeight * theRect.mHeight / (aHeight + 6));
	int aThumbY = gAlmanacScrollTrack.mY + (gAlmanacScrollTrack.mHeight - aThumbH) * gAlmanacScroll / gAlmanacScrollMax;
	g->SetColor(Color(40, 50, 90, 50));
	g->FillRect(gAlmanacScrollTrack);
	g->SetColor(Color(40, 50, 90, 190));
	g->FillRect(gAlmanacScrollTrack.mX, aThumbY, gAlmanacScrollTrack.mWidth, aThumbH);
}
static int AlmanacPageOf(SeedType theSeedType)
{
	if (!Family_IsNewPlant(theSeedType))   // PvZ 1.5
		return 0;
	return Family_AlmanacIndexOf(theSeedType) / CHOOSER_SLOTS_PER_PAGE;   // v4.53
}
// is it on the tab and page being looked at?
static bool AlmanacShowsSeed(SeedType theSeedType)
{
	if (gAlmanacTab != AlmanacTabOf(theSeedType))
		return false;
	if (gAlmanacTab != ATAB_PLANTS)
		return true;
	return (theSeedType < NUM_ALMANAC_SEEDS || Family_IsNewPlant(theSeedType)) && AlmanacPageOf(theSeedType) == gAlmanacPlantPage;
}

AlmanacDialog::AlmanacDialog(LawnApp* theApp) : LawnDialog(theApp, DIALOG_ALMANAC, true, theApp->GetString("ALMANAC_HEADER", "Almanac"), "", "", BUTTONS_NONE)
{
	gAlmanacPlantPage = 0;
	gAlmanacTab = ATAB_PLANTS;   // PvZ 1.5 (v5.23)
	gAlmanacItem = SHOVEL_TOOL_SHOVEL;   // PvZ 1.5 (v5.71)
	mApp = (LawnApp*)gSexyAppBase;
	mOpenPage = ALMANAC_PAGE_INDEX;
	mSelectedSeed = SEED_PEASHOOTER;
	mSelectedZombie = ZOMBIE_NORMAL;
	gAlmanacModZombie = 0;
	DeepSea_SetAlmanacVolleyball(false);   // PvZ 1.5 (v3.63)
	mDrawStandardBack = false;
	mLoadedResourceNames.push_back("DelayLoad_Almanac");
	LawnDialog::Resize(0, 0, BOARD_WIDTH, BOARD_HEIGHT);

	for (std::string& resource : mLoadedResourceNames)
		PvzpLoadResources(resource.c_str());

	mCloseButton = std::make_unique<GameButton>(AlmanacDialog::ALMANAC_BUTTON_CLOSE);
	mCloseButton->SetLabel("[CLOSE_BUTTON]");
	mCloseButton->mButtonImage = Sexy::IMAGE_ALMANAC_CLOSEBUTTON;
	mCloseButton->mOverImage = Sexy::IMAGE_ALMANAC_CLOSEBUTTONHIGHLIGHT;
	mCloseButton->mDownImage = nullptr;
	mCloseButton->SetFont(Sexy::FONT_BRIANNETOD12);
	Color aColor = Color(42, 42, 90);
	mCloseButton->SetLabelColor(aColor);
	mCloseButton->SetLabelHiliteColor(aColor);
	mCloseButton->Resize(676, 567, 89, 26);
	mCloseButton->mParentWidget = this;
	mCloseButton->mTextOffsetX = -8;
	mCloseButton->mTextOffsetY = 1;

	mIndexButton = std::make_unique<GameButton>(AlmanacDialog::ALMANAC_BUTTON_INDEX);
	mIndexButton->SetLabel("[ALMANAC_INDEX]");
	mIndexButton->mButtonImage = Sexy::IMAGE_ALMANAC_INDEXBUTTON;
	mIndexButton->mOverImage = Sexy::IMAGE_ALMANAC_INDEXBUTTONHIGHLIGHT;
	mIndexButton->mDownImage = nullptr;
	mIndexButton->SetFont(Sexy::FONT_BRIANNETOD12);
	mIndexButton->SetLabelColor(aColor);
	mIndexButton->SetLabelHiliteColor(aColor);
	mIndexButton->Resize(32, 567, 164, 26);
	mIndexButton->mParentWidget = this;
	mIndexButton->mTextOffsetX = 8;
	mIndexButton->mTextOffsetY = 1;

	mPlantButton = std::make_unique<GameButton>(AlmanacDialog::ALMANAC_BUTTON_PLANT);
	mPlantButton->SetLabel("[VIEW_PLANTS]");
	mPlantButton->mButtonImage = Sexy::IMAGE_SEEDCHOOSER_BUTTON;
	mPlantButton->mOverImage = nullptr;
	mPlantButton->mDownImage = nullptr;
	mPlantButton->mDisabledImage = Sexy::IMAGE_SEEDCHOOSER_BUTTON_DISABLED;
	mPlantButton->mOverOverlayImage = Sexy::IMAGE_SEEDCHOOSER_BUTTON_GLOW;
	mPlantButton->SetFont(Sexy::FONT_DWARVENTODCRAFT18YELLOW);
	mPlantButton->SetLabelColor(Color::White);
	mPlantButton->SetLabelHiliteColor(Color::White);
	mPlantButton->Resize(130, 345, 156, 42);
	mPlantButton->mTextOffsetY = -1;
	mPlantButton->mParentWidget = this;

	mZombieButton = std::make_unique<GameButton>(AlmanacDialog::ALMANAC_BUTTON_ZOMBIE);
	mZombieButton->SetLabel("[VIEW_ZOMBIES]");
	mZombieButton->Resize(487, 345, 210, 48);
	mZombieButton->mDrawStoneButton = true;
	mZombieButton->mParentWidget = this;

	SetPage(ALMANAC_PAGE_INDEX);
	if (!mApp->mBoard || !mApp->mBoard->mPaused)
		mApp->mMusic->MakeSureMusicIsPlaying(MUSIC_TUNE_CHOOSE_YOUR_SEEDS);
}

AlmanacDialog::~AlmanacDialog()
{
	ClearPlantsAndZombies();
}

void AlmanacDialog::ClearPlantsAndZombies()
{
	if (mPlant)
	{
		mPlant->Die();
		mPlant.reset();
	}
	if (mZombie)
	{
		mZombie->DieNoLoot();
		mZombie.reset();
	}
	for (std::unique_ptr<Zombie>& aZombie : mZombiePerfTest)
	{
		if (aZombie)
		{
			aZombie->DieNoLoot();
			aZombie.reset();
		}
	}
}

void AlmanacDialog::RemovedFromManager(WidgetManager* theWidgetManager)
{
	LawnDialog::RemovedFromManager(theWidgetManager);
	ClearPlantsAndZombies();
}

void AlmanacDialog::SetupPlant()
{
	ClearPlantsAndZombies();

	float aPosX = ALMANAC_PLANT_POSITION_X;
	float aPosY = ALMANAC_PLANT_POSITION_Y;
	if (mSelectedSeed == SEED_JUGGER_NUT || mSelectedSeed == SEED_PEANUT_TITAN || mSelectedSeed == SEED_JUGGERBOARD)	aPosY += 20;   // PvZ 1.5 (v5.28): he is tall
	if (mSelectedSeed == SEED_PEANUT_TITAN)			aPosX -= 13;   // PvZ 1.5 (v5.38): room for his barrels
	if (mSelectedSeed == SEED_ANGLER_SHROOM)		{ aPosX -= 8; aPosY += 25; }   // PvZ 1.5 (v5.40): his cap and his light
	if (mSelectedSeed == SEED_TALLNUT)				aPosY += 18;
	else if (mSelectedSeed == SEED_COBCANNON || Titan_IsSeed(mSelectedSeed))	aPosX -= 40;
	else if (mSelectedSeed == SEED_FLOWERPOT)		aPosY -= 20;
	else if (mSelectedSeed == SEED_INSTANT_COFFEE)	aPosY += 20;
	else if (mSelectedSeed == SEED_GRAVEBUSTER)		aPosY += 55;

	mPlant = std::make_unique<Plant>();
	mPlant->mBoard = nullptr;
	mPlant->mIsOnBoard = false;
	mPlant->PlantInitialize(0, 0, mSelectedSeed, SEED_NONE);
	mPlant->mX = aPosX;
	mPlant->mY = aPosY;
}

void AlmanacDialog::SetupZombie()
{
	ClearPlantsAndZombies();

	mZombie = std::make_unique<Zombie>();
	mZombie->mBoard = nullptr;
	mZombie->ZombieInitialize(0, mSelectedZombie, false, nullptr, Zombie::ZOMBIE_WAVE_UI);
	mZombie->mPosX = ALMANAC_ZOMBIE_POSITION_X;
	mZombie->mPosY = ALMANAC_ZOMBIE_POSITION_Y;
	if (gAlmanacModZombie == 4)
	{
		mZombie->mHasObject = false;   // PvZ 1.5 (v2.89): the Giga-Gladiantuar carries no Imp
		mZombie->ReanimShowPrefix("Zombie_imp", RENDER_GROUP_HIDDEN);
	}
}

void AlmanacDialog::SetPage(AlmanacPage thePage)
{
	mOpenPage = thePage;
	ClearPlantsAndZombies();

	if (mOpenPage == AlmanacPage::ALMANAC_PAGE_INDEX)
	{
		mPlant = std::make_unique<Plant>();
		mPlant->mBoard = nullptr;
		mPlant->mIsOnBoard = false;
		mPlant->PlantInitialize(0, 0, SeedType::SEED_SUNFLOWER, SeedType::SEED_NONE);
		mPlant->mX = ALMANAC_INDEXPLANT_POSITION_X;
		mPlant->mY = ALMANAC_INDEXPLANT_POSITION_Y;

		mZombie = std::make_unique<Zombie>();
		mZombie->mBoard = nullptr;
		mZombie->ZombieInitialize(0, ZombieType::ZOMBIE_NORMAL, false, nullptr, Zombie::ZOMBIE_WAVE_UI);
		mZombie->mPosX = ALMANAC_INDEXZOMBIE_POSITION_X;
		mZombie->mPosY = ALMANAC_INDEXZOMBIE_POSITION_Y;

		mIndexButton->mBtnNoDraw = true;
		mPlantButton->mBtnNoDraw = false;
		mZombieButton->mBtnNoDraw = false;
	}
	else
	{
		if (mOpenPage == AlmanacPage::ALMANAC_PAGE_PLANTS)
			SetupPlant();
		else if (mOpenPage == AlmanacPage::ALMANAC_PAGE_ZOMBIES)
			SetupZombie();
		else return;

		mIndexButton->mBtnNoDraw = false;
		mPlantButton->mBtnNoDraw = true;
		mZombieButton->mBtnNoDraw = true;
	}
}

void AlmanacDialog::ShowPlant(SeedType theSeedType)
{
	mSelectedSeed = theSeedType;
	gAlmanacTab = AlmanacTabOf(theSeedType);   // PvZ 1.5 (v5.23)
	SetPage(ALMANAC_PAGE_PLANTS);
}

void AlmanacDialog::ShowZombie(ZombieType theZombieType)
{
	mSelectedZombie = theZombieType;
	gAlmanacModZombie = 0;
	DeepSea_SetAlmanacVolleyball(false);   // PvZ 1.5 (v3.63)
	SetPage(ALMANAC_PAGE_ZOMBIES);
}

void AlmanacDialog::Update()
{
	if (Cheats_PotSkinHint(mApp, true, 1))
	{
		// PvZ 1.5: first time in the Almanac after winning the Great Wall pot
		mApp->DoDialog(20104, true, "NEW SKIN!", "Look at the Flower Pot!", "[DIALOG_BUTTON_OK]", Dialog::BUTTONS_FOOTER);
	}
	else if (Cheats_SnowPeaSkinHint(mApp, true, 1))
	{
		// PvZ 1.5 (v2.26): first time in the Almanac after winning the ice Snow Pea
		mApp->DoDialog(20104, true, "NEW SKIN!", "Look at the Snow Pea!", "[DIALOG_BUTTON_OK]", Dialog::BUTTONS_FOOTER);
	}
	else if (Cheats_PultSkinHint(mApp, true, 1))
	{
		// PvZ 1.5 (v4.55): first time in the Almanac after winning the Pult-shroom's colors
		mApp->DoDialog(20104, true, "NEW SKIN!", "Look at the Pult-shroom!", "[DIALOG_BUTTON_OK]", Dialog::BUTTONS_FOOTER);
	}
	mCloseButton->Update();
	mIndexButton->Update();
	mPlantButton->Update();
	mZombieButton->Update();
	if (mPlant) mPlant->Update();
	if (mZombie) mZombie->Update();
	for (const std::unique_ptr<Zombie>& aZombie : mZombiePerfTest)
	{
		if (aZombie)
		{
			aZombie->Update();
		}
	}

	int aMouseX = mApp->mWidgetManager->mLastMouseX;
	int aMouseY = mApp->mWidgetManager->mLastMouseY;
	if (SeedHitTest(aMouseX, aMouseY) != SeedType::SEED_NONE || ZombieHitTest(aMouseX, aMouseY) != ZombieType::ZOMBIE_INVALID ||
		(mOpenPage == AlmanacPage::ALMANAC_PAGE_ZOMBIES && mMouseVisible && ModAlmanacHitTest(mApp, aMouseX, aMouseY) != 0) ||
		(mOpenPage == AlmanacPage::ALMANAC_PAGE_PLANTS && mMouseVisible && Rect(541, 30, 178, 26).Contains(aMouseX, aMouseY)) ||   // PvZ 1.5 (v5.23): the tabs
		mCloseButton->IsMouseOver() || mIndexButton->IsMouseOver() || mPlantButton->IsMouseOver() || mZombieButton->IsMouseOver())
	{
		mApp->SetCursor(CURSOR_HAND);
	}
	else
	{
		mApp->SetCursor(CURSOR_POINTER);
	}

	mApp->mPoolEffect->PoolEffectUpdate();
	MarkDirty();
}

ZombieType AlmanacDialog::GetZombieType(int theIndex)
{
	return theIndex < NUM_ZOMBIE_TYPES ? (ZombieType)theIndex : ZOMBIE_INVALID;
}

void AlmanacDialog::DrawIndex(Graphics* g)
{
	g->DrawImage(Sexy::IMAGE_ALMANAC_INDEXBACK, 0, 0);
	PvzpDrawString(g, "[SUBURBAN_ALMANAC_INDEX]", BOARD_WIDTH / 2, 60, Sexy::FONT_HOUSEOFTERROR28, Color(220, 220, 220), DrawStringJustification::DS_ALIGN_CENTER);

	if (mPlant)
	{
		Graphics aPlantGraphics = Graphics(*g);
		mPlant->BeginDraw(&aPlantGraphics);
		mPlant->Draw(&aPlantGraphics);
	}
	if (mZombie)
	{
		Graphics aZombieGraphics = Graphics(*g);
		mZombie->BeginDraw(&aZombieGraphics);
		mZombie->Draw(&aZombieGraphics);
	}
}

// PvZ 1.5 (v5.71, Bubba: "add a whole new tab to almanac, its items"): the shovel and what can go in its slot
static void AlmanacDrawItems(LawnApp* theApp, Graphics* g)
{
	int aMouseOn = AlmanacItemHitTest(theApp, theApp->mWidgetManager->mLastMouseX, theApp->mWidgetManager->mLastMouseY);
	bool aLocked = false;
	for (int i = 0; i < NUM_SHOVEL_TOOLS; i++)
	{
		Rect aRect = AlmanacItemRect(i);
		bool aOwned = ShovelTools_Owned(theApp, i);
		bool aPicked = i == gAlmanacItem;
		aLocked |= !aOwned;
		g->SetColor(!aOwned ? Color(40, 30, 20, 160) : i == aMouseOn ? Color(150, 118, 66) : Color(115, 86, 46));
		g->FillRect(aRect);
		g->SetColor(aPicked ? Color(255, 245, 140) : Color(230, 200, 110, aOwned ? 255 : 160));
		g->DrawRect(aRect.mX, aRect.mY, aRect.mWidth - 1, aRect.mHeight - 1);
		if (aPicked)
			g->DrawRect(aRect.mX + 1, aRect.mY + 1, aRect.mWidth - 3, aRect.mHeight - 3);
		int aMidX = aRect.mX + aRect.mWidth / 2;
		if (aOwned)
			ShovelTools_DrawPicture(g, i, static_cast<float>(aMidX), aRect.mY + aRect.mHeight / 2.0f, 68.0f);
		else
			PvzpDrawString(g, "?", aMidX, aRect.mY + 50, Sexy::FONT_BRIANNETOD16, Color(255, 230, 120), DS_ALIGN_CENTER);
		PvzpDrawString(g, aOwned ? ShovelTools_Name(i) : "???", aMidX, aRect.mY + aRect.mHeight + 18, Sexy::FONT_BRIANNETOD16, Color(90, 50, 20), DS_ALIGN_CENTER);
	}
	std::string aText = "Items take the Shovel's place in a level. Click the Shovel when you choose your plants, or right-click it in a level, to swap.";
	if (aLocked)
		aText += "\n\nBuy more items in Crazy Dave's shop.";
	PvzpDrawStringWrapped(g, aText, Rect(30, 452, 410, 110), Sexy::FONT_BRIANNETOD16, Color(90, 50, 20), DS_ALIGN_LEFT);

	// the card
	g->DrawImage(Sexy::IMAGE_ALMANAC_GROUNDDAY, 521, 107);
	ShovelTools_DrawPicture(g, gAlmanacItem, 617.0f, 180.0f, 100.0f);
	g->DrawImage(Sexy::IMAGE_ALMANAC_PLANTCARD, 459, 86);
	PvzpDrawString(g, ShovelTools_Name(gAlmanacItem), 617, 288, Sexy::FONT_DWARVENTODCRAFT18YELLOW, Color::White, DS_ALIGN_CENTER);
	AlmanacDrawScrollingText(g, ShovelTools_AlmanacText(gAlmanacItem), Rect(485, 309, 258, 207), 100000 + gAlmanacItem);   // a key no plant or zombie has
	PvzpDrawStringWrapped(g, "{KEYWORD}Cost:{STAT} " + ShovelTools_AlmanacCost(gAlmanacItem), Rect(485, 520, 134, 50), Sexy::FONT_BRIANNETOD12, Color::White, DS_ALIGN_LEFT);
	PvzpDrawStringWrapped(g, "{KEYWORD}Recharge:{STAT} " + ShovelTools_AlmanacRecharge(gAlmanacItem), Rect(600, 520, 139, 50), Sexy::FONT_BRIANNETOD12, Color(40, 50, 90), DS_ALIGN_RIGHT);
}

void AlmanacDialog::DrawPlants(Graphics* g)
{
	g->DrawImage(Sexy::IMAGE_ALMANAC_PLANTBACK, 0, 0);
	PvzpDrawString(g, gAlmanacTab == ATAB_ITEMS ? "Suburban Almanac - Items" : "[SUBURBAN_ALMANAC_PLANTS]", 318, 48,   // PvZ 1.5 (v5.71): moved left, to make room for 4 tabs
		 Sexy::FONT_HOUSEOFTERROR20, Color(213, 159, 43), DrawStringJustification::DS_ALIGN_CENTER);

	SeedType aSeedMouseOn = SeedHitTest(mApp->mWidgetManager->mLastMouseX, mApp->mWidgetManager->mLastMouseY);

	// PvZ 1.5: arrow to the page of new plants
	if (gAlmanacTab == ATAB_PLANTS)
	{
		Rect aArrow = AlmanacArrowRect();
		bool aOver = aArrow.Contains(mApp->mWidgetManager->mLastMouseX, mApp->mWidgetManager->mLastMouseY);
		g->SetColor(aOver ? Color(120, 95, 50) : Color(90, 70, 40));
		g->FillRect(aArrow);
		g->SetColor(Color(230, 200, 110));
		g->DrawRect(aArrow.mX, aArrow.mY, aArrow.mWidth - 1, aArrow.mHeight - 1);
		bool aLeft = gAlmanacPlantPage == AlmanacNumPlantPages() - 1;
		int aCX = aArrow.mX + aArrow.mWidth / 2;
		int aCY = aArrow.mY + aArrow.mHeight / 2;
		g->SetColor(aOver ? Color(255, 245, 140) : Color(255, 225, 80));
		for (int i = 0; i <= 8; i++)
		{
			int aHalf = 8 - i;
			int aColX = aLeft ? aCX + 5 - i : aCX - 5 + i;
			g->FillRect(aColX, aCY - aHalf, 1, aHalf * 2 + 1);
		}
		g->FillRect(aLeft ? aCX + 5 : aCX - 13, aCY - 3, 9, 7);
		PvzpDrawString(g, std::format("{}/{}", gAlmanacPlantPage + 1, AlmanacNumPlantPages()), aArrow.mX + aArrow.mWidth + 6, aArrow.mY + 19,
			Sexy::FONT_BRIANNETOD12, Color(255, 240, 160), DS_ALIGN_LEFT);
		if (gAlmanacPlantPage >= 1)
			PvzpDrawString(g, "NEW IN PvZ 1.5", 230, 80, Sexy::FONT_BRIANNETOD16, Color(255, 230, 120), DS_ALIGN_CENTER);
	}

	// PvZ 1.5 (v5.23): the PLANTS / GODS / TITANS tabs
	for (int aTab = 0; aTab < NUM_ALMANAC_TABS; aTab++)
	{
		Rect aRect = AlmanacTabRect(aTab);
		bool aOpen = aTab == gAlmanacTab;
		bool aOver = aRect.Contains(mApp->mWidgetManager->mLastMouseX, mApp->mWidgetManager->mLastMouseY);
		g->SetColor(aOpen ? Color(200, 150, 50) : aOver ? Color(120, 95, 50) : Color(90, 70, 40));
		g->FillRect(aRect);
		g->SetColor(aOpen ? Color(255, 245, 170) : Color(230, 200, 110));
		g->DrawRect(aRect.mX, aRect.mY, aRect.mWidth - 1, aRect.mHeight - 1);
		PvzpDrawString(g, kAlmanacTabNames[aTab], aRect.mX + aRect.mWidth / 2, aRect.mY + 18, Sexy::FONT_BRIANNETOD12,
			aOpen ? Color(50, 30, 0) : Color(255, 240, 160), DS_ALIGN_CENTER);
	}
	if (gAlmanacTab == ATAB_ITEMS)
	{
		AlmanacDrawItems(mApp, g);   // PvZ 1.5 (v5.71)
		return;
	}
	if (gAlmanacTab != ATAB_PLANTS)
	{
		bool aGods = gAlmanacTab == ATAB_GODS;
		bool aLocked = false;
		for (int i = 0; AlmanacTabSeed(gAlmanacTab, i) != SeedType::SEED_NONE; i++)
		{
			SeedType aSeedType = AlmanacTabSeed(gAlmanacTab, i);
			if (mApp->HasSeedType(aSeedType))
				continue;
			// not won yet: an empty spot with a ?
			aLocked = true;
			int aPosX, aPosY;
			GetSeedPosition(aSeedType, aPosX, aPosY);
			g->SetColor(Color(40, 30, 20, 160));
			g->FillRect(aPosX, aPosY, SEED_PACKET_WIDTH, SEED_PACKET_HEIGHT);
			g->SetColor(Color(230, 200, 110, 160));
			g->DrawRect(aPosX, aPosY, SEED_PACKET_WIDTH - 1, SEED_PACKET_HEIGHT - 1);
			PvzpDrawString(g, "?", aPosX + SEED_PACKET_WIDTH / 2, aPosY + 42, Sexy::FONT_BRIANNETOD16, Color(255, 230, 120), DS_ALIGN_CENTER);
		}
		std::string aText = aGods ? "Only 1 of each god can be on the lawn at a time." :
			// v5.85: 5 rows of titans, so only 2 lines fit under them
			aLocked && !mApp->HasSeedType(SeedType::SEED_JICAMAGICKER) ? "Win Jicamagicker in Zombie Lab Endless. His trick makes titans, and they take up 2 tiles." :
			"Titans take up 2 tiles. Jicamagicker's trick makes them, or one titan planted on another.";
		if (aLocked && aGods)
			aText += "\n\nWin more gods by playing The Gods in the Zombie Lab.";
		int aTextY = 180 + (aGods ? 0 : (static_cast<int>(std::size(kAlmanacTitans)) - 1) / 8 * 78);   // under the last row of packets
		PvzpDrawStringWrapped(g, aText, Rect(30, aTextY, 400, 120), Sexy::FONT_BRIANNETOD16, Color(90, 50, 20), DS_ALIGN_LEFT);
	}

	for (SeedType aSeedType = SeedType::SEED_PEASHOOTER; aSeedType < NUM_SEED_TYPES; aSeedType = (SeedType)(aSeedType + 1))   // PvZ 1.5 (v5.23): the titans are after the chooser's plants
	{
		if (!AlmanacShowsSeed(aSeedType))
			continue;
		int aPosX, aPosY;
		GetSeedPosition(aSeedType, aPosX, aPosY);
		if (mApp->HasSeedType(aSeedType))
		{
			if (aSeedType == SeedType::SEED_IMITATER)
			{
				if (aSeedType == aSeedMouseOn)
					g->DrawImage(Sexy::IMAGE_ALMANAC_IMITATER, aPosX, aPosY);
				g->DrawImage(Sexy::IMAGE_ALMANAC_IMITATER, aPosX, aPosY);
			}
			else
			{
				DrawSeedPacket(g, aPosX, aPosY, aSeedType, SeedType::SEED_NONE, 0, 255, true, false);
				if (aSeedType == aSeedMouseOn)
					g->DrawImage(Sexy::IMAGE_SEEDPACKETFLASH, aPosX, aPosY);
			}
		}
	}

	if (mSelectedSeed == SeedType::SEED_LILYPAD || mSelectedSeed == SeedType::SEED_TANGLEKELP ||
		mSelectedSeed == SeedType::SEED_CATTAIL || mSelectedSeed == SeedType::SEED_SEASHROOM)
	{
		bool aNight = mSelectedSeed == SeedType::SEED_SEASHROOM;
		g->DrawImage(aNight ? Sexy::IMAGE_ALMANAC_GROUNDNIGHTPOOL : Sexy::IMAGE_ALMANAC_GROUNDPOOL, 521, 107);

		if (mApp->Is3DAccelerated())
		{
			g->SetClipRect(475, 0, 397, 500);
			g->mTransY -= 145;
			mApp->mPoolEffect->PoolEffectDraw(g, aNight);
			g->mTransY += 145;
			g->ClearClipRect();
		}
	}
	else
	{
		g->DrawImage(
			Plant::IsNocturnal(mSelectedSeed) || mSelectedSeed == SeedType::SEED_GRAVEBUSTER || mSelectedSeed == SeedType::SEED_PLANTERN ? Sexy::IMAGE_ALMANAC_GROUNDNIGHT :
			mSelectedSeed == SeedType::SEED_FLOWERPOT ? Sexy::IMAGE_ALMANAC_GROUNDROOF : Sexy::IMAGE_ALMANAC_GROUNDDAY,
			521, 107
		);
	}

	if (mPlant)
	{
		Graphics aPlantGraphics = Graphics(*g);
		mPlant->BeginDraw(&aPlantGraphics);
		mPlant->Draw(&aPlantGraphics);
	}

	bool aSnowPeaSkin = mSelectedSeed == SeedType::SEED_SNOWPEA && Cheats_SnowPeaSkinUnlocked(mApp);   // PvZ 1.5 (v2.26)
	bool aPultSkin = mSelectedSeed == SeedType::SEED_PULT_SHROOM && Cheats_PultSkinUnlocked(mApp);   // PvZ 1.5 (v4.55)
	if ((mSelectedSeed == SeedType::SEED_FLOWERPOT && Cheats_PotSkinUnlocked(mApp)) || aSnowPeaSkin || aPultSkin || ArmorTitans_OgUnlocked(mApp, mSelectedSeed))
	{
		// PvZ 1.5: the skin arrow
		Rect aArrow = AlmanacSkinArrowRect();
		bool aOver = aArrow.Contains(mApp->mWidgetManager->mLastMouseX, mApp->mWidgetManager->mLastMouseY);
		g->SetColor(aOver ? Color(120, 95, 50) : Color(90, 70, 40));
		g->FillRect(aArrow);
		g->SetColor(Color(230, 200, 110));
		g->DrawRect(aArrow.mX, aArrow.mY, aArrow.mWidth - 1, aArrow.mHeight - 1);
		int aCY = aArrow.mY + aArrow.mHeight / 2;
		for (int i = 0; i <= 8; i++)
			g->FillRect(aArrow.mX + aArrow.mWidth - 16 + i, aCY - (8 - i), 1, (8 - i) * 2 + 1);
		PvzpDrawString(g, (ArmorTitans_OgUnlocked(mApp, mSelectedSeed) ? ArmorTitans_OgOn(mApp, mSelectedSeed) : aPultSkin ? Cheats_PultSkinOn(mApp) : aSnowPeaSkin ? Cheats_SnowPeaSkinOn(mApp) : Cheats_PotSkinOn(mApp)) ? (ArmorTitans_OgUnlocked(mApp, mSelectedSeed) ? "OG" : "SKIN") : "NORMAL", aArrow.mX + 25, aArrow.mY + 19, Sexy::FONT_BRIANNETOD12, Color(255, 235, 170), DS_ALIGN_CENTER);
	}

	if (mSelectedSeed == SeedType::SEED_ELECTRIC_CATTAIL)
	{
		// PvZ 1.5 (v3.25): the language arrow, in the skin arrow's spot
		Rect aArrow = AlmanacSkinArrowRect();
		bool aOver = aArrow.Contains(mApp->mWidgetManager->mLastMouseX, mApp->mWidgetManager->mLastMouseY);
		g->SetColor(aOver ? Color(120, 95, 50) : Color(90, 70, 40));
		g->FillRect(aArrow);
		g->SetColor(Color(230, 200, 110));
		g->DrawRect(aArrow.mX, aArrow.mY, aArrow.mWidth - 1, aArrow.mHeight - 1);
		int aCY = aArrow.mY + aArrow.mHeight / 2;
		for (int i = 0; i <= 8; i++)
			g->FillRect(aArrow.mX + aArrow.mWidth - 16 + i, aCY - (8 - i), 1, (8 - i) * 2 + 1);
		PvzpDrawString(g, gElectricCattailEnglish ? "CHINESE" : "ENGLISH", aArrow.mX + 25, aArrow.mY + 19, Sexy::FONT_BRIANNETOD12, Color(255, 235, 170), DS_ALIGN_CENTER);
	}

	g->DrawImage(Sexy::IMAGE_ALMANAC_PLANTCARD, 459, 86);
	const PlantDefinition& aPlantDef = GetPlantDefinition(mSelectedSeed);
	std::string aName = Plant::GetNameString(mSelectedSeed, SEED_NONE);
	std::string aDescriptionName = std::format("[{}_DESCRIPTION]", aPlantDef.mPlantName);
	if (Family_IsNewPlant(mSelectedSeed) || AlmanacTabOf(mSelectedSeed) != ATAB_PLANTS)   // PvZ 1.5 (v5.23): gods and titans too
	{
		aDescriptionName = Family_AlmanacDescription(mSelectedSeed);   // PvZ 1.5 plants have no string-table entry
		if (ArmorTitans_IsSeed(mSelectedSeed))   // PvZ 1.5 (v5.77): the OG skin, the one skin that changes a plant
		{
			size_t aFrom = aDescriptionName.find("{KEYWORD}Holds plants:"), aTo = aDescriptionName.find('\n', aFrom);
			if (aFrom != std::string::npos && aTo != std::string::npos)
			{
				if (ArmorTitans_OgOn(mApp, mSelectedSeed))
					aDescriptionName.replace(aFrom, aTo - aFrom, "{KEYWORD}OG skin:{STAT} nothing can be planted on him. The ones on the lawn already stay as they are");
				else if (!ArmorTitans_OgUnlocked(mApp, mSelectedSeed))
					aDescriptionName.insert(aTo, "\n{KEYWORD}OG skin:{STAT} unlock it with him and a " + Plant::GetNameString(ArmorTitans_Other(mSelectedSeed), SeedType::SEED_NONE) + " on the lawn at once");
			}
		}
	}
	else if (const char* aPlantFood = PlantFood_AlmanacText(mSelectedSeed))
	{
		// PvZ 1.5: a Plant Food line before the flavor text
		std::string aText(PvzpStringTranslate(aDescriptionName));
		std::string aLine = std::string("\n{KEYWORD}Plant Food:{STAT} ") + aPlantFood;
		size_t aFlavor = aText.find("{FLAVOR}");
		if (aFlavor != std::string::npos)
		{
			// right after the last stat line, keeping the gap before the flavor text
			while (aFlavor > 0 && (aText[aFlavor - 1] == '\n' || aText[aFlavor - 1] == '\r' || aText[aFlavor - 1] == ' '))
				aFlavor--;
			aText.insert(aFlavor, aLine);
		}
		else
			aText += aLine;
		aDescriptionName = aText;
	}
	PvzpDrawString(g, aName, 617, 288, Sexy::FONT_DWARVENTODCRAFT18YELLOW, Color::White, DS_ALIGN_CENTER);
	if (mSelectedSeed == SeedType::SEED_ELECTRIC_CATTAIL && gElectricCattailEnglish)
		aDescriptionName = Family_ElectricCattailEnglish();   // v3.25: the English text and a second blurb (scrolls)
	Image* aChineseText = mSelectedSeed == SeedType::SEED_ELECTRIC_CATTAIL && !gElectricCattailEnglish ? ModArt_Get("electric_cattail_almanac") : nullptr;
	if (aChineseText)
	{
		// PvZ 1.5 (v3.24): Bubba's Chinese flavor text, as a picture (the game's fonts have no Chinese letters), under the stats
		int aTextH = aChineseText->GetHeight();
		AlmanacDrawScrollingText(g, aDescriptionName, Rect(485, 309, 258, 207 - aTextH - 4), static_cast<int>(mSelectedSeed));
		g->DrawImage(aChineseText, 485, 309 + 207 - aTextH);
	}
	else
	AlmanacDrawScrollingText(g, aDescriptionName, Rect(485, 309, 258, 207), static_cast<int>(mSelectedSeed));   // PvZ 1.5: long ones scroll

	if (mSelectedSeed != SeedType::SEED_IMITATER)
	{
		std::string aCostStr = PvzpReplaceString(std::format("{{KEYWORD}}{{COST}}:{{STAT}} {}", aPlantDef.mSeedCost), "{COST}", "[COST]");
		PvzpDrawStringWrapped(g, aCostStr, Rect(485, 520, 134, 50), Sexy::FONT_BRIANNETOD12, Color::White, DS_ALIGN_LEFT);

		std::string aRechargeStr = PvzpReplaceString(
			"{KEYWORD}{WAIT_TIME}: {STAT}{WAIT_TIME_LENGTH}",
			"{WAIT_TIME_LENGTH}",
			aPlantDef.mRefreshTime <= 750 ? "[WAIT_TIME_SHORT]" : aPlantDef.mRefreshTime <= 3000 ? "[WAIT_TIME_LONG]" : "[WAIT_TIME_VERY_LONG]"
		);
		aRechargeStr = PvzpReplaceString(aRechargeStr, "{WAIT_TIME}", "[WAIT_TIME]");
		PvzpDrawStringWrapped(g, aRechargeStr, Rect(600, 520, 139, 50), Sexy::FONT_BRIANNETOD12, Color(40, 50, 90), DS_ALIGN_RIGHT);
	}
}

void AlmanacDialog::DrawZombies(Graphics* g)
{
	g->DrawImage(Sexy::IMAGE_ALMANAC_ZOMBIEBACK, 0, 0);
	PvzpDrawString(g, "[SUBURBAN_ALMANAC_ZOMBIES]", BOARD_WIDTH / 2, 54, Sexy::FONT_DWARVENTODCRAFT24, Color(0, 196, 0), DS_ALIGN_CENTER);

	ZombieType aZombieMouseOn = ZombieHitTest(mApp->mWidgetManager->mLastMouseX, mApp->mWidgetManager->mLastMouseY);
	// PvZ 1.5 (v2.94): arrow to the second page of zombies
	{
		Rect aArrow = AlmanacArrowRect();
		bool aOver = aArrow.Contains(mApp->mWidgetManager->mLastMouseX, mApp->mWidgetManager->mLastMouseY);
		g->SetColor(aOver ? Color(120, 95, 50) : Color(90, 70, 40));
		g->FillRect(aArrow);
		g->SetColor(Color(230, 200, 110));
		g->DrawRect(aArrow.mX, aArrow.mY, aArrow.mWidth - 1, aArrow.mHeight - 1);
		bool aLeft = gAlmanacZombiePage == ALMANAC_NUM_ZOMBIE_PAGES - 1;
		int aCX = aArrow.mX + aArrow.mWidth / 2;
		int aCY = aArrow.mY + aArrow.mHeight / 2;
		g->SetColor(aOver ? Color(255, 245, 140) : Color(255, 225, 80));
		for (int i = 0; i <= 8; i++)
		{
			int aHalf = 8 - i;
			g->FillRect(aLeft ? aCX + 5 - i : aCX - 5 + i, aCY - aHalf, 1, aHalf * 2 + 1);
		}
		g->FillRect(aLeft ? aCX + 5 : aCX - 13, aCY - 3, 9, 7);
		PvzpDrawString(g, std::format("{}/{}", gAlmanacZombiePage + 1, ALMANAC_NUM_ZOMBIE_PAGES), aArrow.mX + aArrow.mWidth + 6, aArrow.mY + 19,
			Sexy::FONT_BRIANNETOD12, Color(255, 240, 160), DS_ALIGN_LEFT);
		if (gAlmanacZombiePage == 1)
			PvzpDrawString(g, "NEW IN PvZ 1.5", 230, 80, Sexy::FONT_BRIANNETOD16, Color(255, 230, 120), DS_ALIGN_CENTER);
	}
	for (int i = 0; i < (gAlmanacZombiePage == 0 ? NUM_ALMANAC_ZOMBIES : 0); i++)
	{
		ZombieType aZombieType = GetZombieType(i);
		int aPosX, aPosY;
		GetZombiePosition(aZombieType, aPosX, aPosY);
		if (aZombieType != ZombieType::ZOMBIE_INVALID)
		{
			if (!ZombieIsShown(aZombieType))
				g->DrawImage(Sexy::IMAGE_ALMANAC_ZOMBIEBLANK, aPosX, aPosY);
			else
			{
				g->DrawImage(Sexy::IMAGE_ALMANAC_ZOMBIEWINDOW, aPosX, aPosY);
				if (aZombieType == aZombieMouseOn)
				{
					g->SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
					g->SetColor(Color(255, 255, 255, 48));
					g->SetColorizeImages(true);
					g->DrawImage(Sexy::IMAGE_ALMANAC_ZOMBIEWINDOW, aPosX, aPosY);
					g->SetDrawMode(Graphics::DRAWMODE_NORMAL);
					g->SetColorizeImages(false);
				}

				ZombieType aZombieTypeToDraw = aZombieType;
				Graphics aZombieGraphics = Graphics(*g);
				aZombieGraphics.SetClipRect(aPosX + 2, aPosY + 2, 72, 72);
				aZombieGraphics.Translate(aPosX + 1, aPosY - 6);
				aZombieGraphics.mScaleX = 0.5f;
				aZombieGraphics.mScaleY = 0.5f;
				switch (aZombieType)
				{
				case ZombieType::ZOMBIE_POLEVAULTER:
					aZombieGraphics.TranslateF(2, -3);
					aZombieTypeToDraw = ZombieType::ZOMBIE_CACHED_POLEVAULTER_WITH_POLE;		break;
				case ZombieType::ZOMBIE_FLAG:			aZombieGraphics.TranslateF(2, 10);	break;
				case ZombieType::ZOMBIE_TRAFFIC_CONE:	aZombieGraphics.TranslateF(0, 12);	break;
				case ZombieType::ZOMBIE_PAIL:			aZombieGraphics.TranslateF(0, 9);		break;
				case ZombieType::ZOMBIE_FOOTBALL:		aZombieGraphics.TranslateF(-15, -1);	break;
				case ZombieType::ZOMBIE_ZAMBONI:		aZombieGraphics.TranslateF(0, 3);		break;
				case ZombieType::ZOMBIE_DOLPHIN_RIDER:	aZombieGraphics.TranslateF(-2, -10);	break;
				case ZombieType::ZOMBIE_POGO:			aZombieGraphics.TranslateF(0, -3);	break;
				case ZombieType::ZOMBIE_GARGANTUAR:		aZombieGraphics.TranslateF(15, 17);	break;
				case ZombieType::ZOMBIE_IMP:			aZombieGraphics.TranslateF(-8, -7);	break;
				case ZombieType::ZOMBIE_BUNGEE:			aZombieGraphics.TranslateF(-4, 3);	break;
				case ZombieType::ZOMBIE_DANCER:			aZombieGraphics.TranslateF(0, 15);	break;
				case ZombieType::ZOMBIE_BACKUP_DANCER:	aZombieGraphics.TranslateF(-4, 20);	break;
				case ZombieType::ZOMBIE_SNORKEL:		aZombieGraphics.TranslateF(-10, 0);	break;
				case ZombieType::ZOMBIE_YETI:			aZombieGraphics.TranslateF(0, 4);		break;
				case ZombieType::ZOMBIE_CATAPULT:		aZombieGraphics.TranslateF(-24, -1);	break;
				case ZombieType::ZOMBIE_BOBSLED:		aZombieGraphics.TranslateF(0, -8);	break;
				case ZombieType::ZOMBIE_LADDER:			aZombieGraphics.TranslateF(0, -3);	break;
				default: break;
				}
				if (ZombieHasSilhouette(aZombieType))
				{
					aZombieGraphics.SetColor(Color(0, 0, 0, 40));
					aZombieGraphics.SetColorizeImages(true);
				}
				mApp->mReanimatorCache->DrawCachedZombie(&aZombieGraphics, 0, 0, aZombieTypeToDraw);
				aZombieGraphics.SetColorizeImages(false);

				g->DrawImage(Sexy::IMAGE_ALMANAC_ZOMBIEWINDOW2, aPosX, aPosY);
				if (aZombieType == aZombieMouseOn)
				{
					g->SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
					g->SetColor(Color(255, 255, 255, 48));
					g->SetColorizeImages(true);
					g->DrawImage(Sexy::IMAGE_ALMANAC_ZOMBIEWINDOW2, aPosX, aPosY);
					g->SetDrawMode(Graphics::DRAWMODE_NORMAL);
					g->SetColorizeImages(false);
				}
			}
		}
	}

	int aModMouseOn = mMouseVisible ? ModAlmanacHitTest(mApp, mApp->mWidgetManager->mLastMouseX, mApp->mWidgetManager->mLastMouseY) : 0;
	for (const ModAlmanacZombie& aEntry : gModAlmanacZombies)
	{
		if (!ModAlmanacShown(mApp, aEntry))
			continue;
		int aPosX = aEntry.mX, aPosY = aEntry.mY;
		for (int aLayer = 0; aLayer < 2; aLayer++)
		{
			Image* aWindow = aLayer == 0 ? Sexy::IMAGE_ALMANAC_ZOMBIEWINDOW : Sexy::IMAGE_ALMANAC_ZOMBIEWINDOW2;
			if (aLayer == 1)
			{
				Graphics aZombieGraphics = Graphics(*g);
				aZombieGraphics.SetClipRect(aPosX + 2, aPosY + 2, 72, 72);
				aZombieGraphics.Translate(aPosX + 1, aPosY - 6);
				aZombieGraphics.mScaleX = 0.5f;
				aZombieGraphics.mScaleY = 0.5f;
				if (aEntry.mBaseType == ZombieType::ZOMBIE_IMP)
					aZombieGraphics.TranslateF(-8, -7);
				if (aEntry.mKind == 5)
				{
					aZombieGraphics.TranslateF(2, 10);   // v2.94: the Rally Zombie, a Flag Zombie (v2.95: purple flag)
					mApp->mReanimatorCache->DrawCachedZombie(&aZombieGraphics, 0, 0, aEntry.mBaseType);
					PvzpDrawString(g, "!", aPosX + 60, aPosY + 30, Sexy::FONT_HOUSEOFTERROR20, Color(190, 90, 255), DS_ALIGN_CENTER);
				}
				else if (const char* aLook = aEntry.mKind == 9 ? "blitzer_0" : aEntry.mKind == 10 ? "blitzer_imp_icon" : nullptr; aLook && ModArt_Known(aLook) && ModArt_Get(aLook))
				{
					// v5.00: Bubba's new looks for the Blitzer and the Blitzer Imp
					Image* aArt = ModArt_Get(aLook);
					int aH = aEntry.mKind == 9 ? 68 : 54, aW = aArt->GetWidth() * aH / aArt->GetHeight();
					Graphics aArtG(*g);
					aArtG.SetClipRect(aPosX + 2, aPosY + 2, 72, 72);
					aArtG.DrawImage(aArt, Rect(aPosX + 38 - aW / 2, aPosY + 72 - aH, aW, aH), Rect(0, 0, aArt->GetWidth(), aArt->GetHeight()));
				}
				else if (aEntry.mKind >= 6 && aEntry.mKind <= 11)
				{
					// v3.03: a football zombie, in its color
					Color aTint;
					Football_Tint(aEntry.mKind - 5, aTint);
					if (aEntry.mBaseType == ZombieType::ZOMBIE_GARGANTUAR)
					{
						aZombieGraphics.mScaleX = aZombieGraphics.mScaleY = 0.35f;
						aZombieGraphics.TranslateF(8, 10);
					}
					aZombieGraphics.SetColorizeImages(true);
					aZombieGraphics.SetColor(aTint);
					mApp->mReanimatorCache->DrawCachedZombie(&aZombieGraphics, 0, 0, aEntry.mBaseType);
					aZombieGraphics.SetColorizeImages(false);
				}
				else if (aEntry.mKind == 13 || aEntry.mKind == 14 || aEntry.mKind == 15)
				{
					// v3.14: green Basic Zombies (no art yet); v3.15: the pink Jellyfish Zombie
					aZombieGraphics.SetColorizeImages(true);
					aZombieGraphics.SetColor(aEntry.mKind == 13 ? Color(140, 235, 120) : aEntry.mKind == 14 ? Color(70, 140, 80) : Color(235, 150, 255));
					mApp->mReanimatorCache->DrawCachedZombie(&aZombieGraphics, 0, 0, aEntry.mBaseType);
					aZombieGraphics.SetColorizeImages(false);
				}
				else if (aEntry.mKind == 12)
				{
					// v3.11: a Basic Zombie standing on his surfboard (drawn shapes)
					mApp->mReanimatorCache->DrawCachedZombie(&aZombieGraphics, 0, 0, aEntry.mBaseType);
					g->SetColor(Color(120, 70, 20));
					g->FillRect(aPosX + 10, aPosY + 61, 58, 8);
					g->SetColor(Color(255, 210, 60));
					g->FillRect(aPosX + 11, aPosY + 62, 56, 6);
					g->SetColor(Color(230, 50, 40));
					g->FillRect(aPosX + 13, aPosY + 64, 52, 1);
				}
				else if (aEntry.mKind == 17 || aEntry.mKind == 20)
				{
					// v3.63: the Volleyball Zombie in beach colors; the Fisherman khaki with a drawn rod
					aZombieGraphics.SetColorizeImages(true);
					aZombieGraphics.SetColor(aEntry.mKind == 17 ? Color(255, 225, 150) : Color(200, 215, 150));
					mApp->mReanimatorCache->DrawCachedZombie(&aZombieGraphics, 0, 0, aEntry.mBaseType);
					aZombieGraphics.SetColorizeImages(false);
					if (aEntry.mKind == 20)
					{
						g->SetColor(Color(110, 70, 30));
						g->DrawLine(aPosX + 22, aPosY + 44, aPosX + 6, aPosY + 14);
						g->DrawLine(aPosX + 23, aPosY + 44, aPosX + 7, aPosY + 14);
						g->SetColor(Color(235, 235, 235));
						g->DrawLine(aPosX + 6, aPosY + 14, aPosX + 5, aPosY + 40);
					}
				}
				else if (aEntry.mKind == 18 || aEntry.mKind == 19 || aEntry.mKind == 21 || aEntry.mKind == 22 || aEntry.mKind == 23 || aEntry.mKind == 24 || aEntry.mKind == 25 || aEntry.mKind == 26 || aEntry.mKind == 27 || aEntry.mKind == 28 || aEntry.mKind == 29 || aEntry.mKind == 30 || aEntry.mKind == 31 || aEntry.mKind == 34)
				{
					// v3.63: Bubba's pictures, fit into the window
					const char* aName = aEntry.mKind == 18 ? "swan_tube_zombie" : aEntry.mKind == 19 ? "lifeguard_zombie" : aEntry.mKind == 21 ? "poseidon" : aEntry.mKind == 23 ? "leaf_blower_0" : aEntry.mKind == 24 ? "lumberjack_0" : aEntry.mKind == 25 ? "bigfoot_0" : aEntry.mKind == 26 ? "hunter_0" : aEntry.mKind == 27 ? "vampire_0" : aEntry.mKind == 28 ? "skeleton_0" : aEntry.mKind == 29 ? "scarecrow_zombie_0" : aEntry.mKind == 30 ? "crow_stand" : aEntry.mKind == 31 ? "phantom_knight_0_0" : aEntry.mKind == 34 ? "giga_dancer_0" : "football_mech";
					if (Image* aArt = ModArt_Get(aName))
					{
						Graphics aArtG(*g);
						aArtG.SetClipRect(aPosX + 2, aPosY + 2, 72, 72);
						if (aEntry.mKind == 21)
						{
							aArtG.SetColorizeImages(true);
							aArtG.SetColor(Color(110, 160, 255));   // deeper blue than Poseidon, like in the game
						}
						int aBox = 68;
						int aW = aArt->GetWidth(), aH = aArt->GetHeight();
						if (aW > aH) { aH = aH * aBox / aW; aW = aBox; } else { aW = aW * aBox / aH; aH = aBox; }
						aArtG.DrawImage(aArt, Rect(aPosX + 38 - aW / 2, aPosY + 72 - aH, aW, aH), Rect(0, 0, aArt->GetWidth(), aArt->GetHeight()));
					}
					else
						mApp->mReanimatorCache->DrawCachedZombie(&aZombieGraphics, 0, 0, aEntry.mBaseType);
				}
				else if (aEntry.mKind == 4)
					Gladiantuar_DrawPortrait(g, aPosX + 4, aPosY + 2, 70);   // v2.90: Bubba's picture
				else if (aEntry.mKind == 16)
				{
					// v3.23: Bubba's picture of Poseidon, fit into the window
					if (Image* aArt = ModArt_Get("poseidon"))
					{
						Graphics aArtG(*g);
						aArtG.SetClipRect(aPosX + 2, aPosY + 2, 72, 72);
						int aH = 70, aW = aArt->GetWidth() * aH / aArt->GetHeight();
						aArtG.DrawImage(aArt, Rect(aPosX + 38 - aW / 2, aPosY + 4, aW, aH), Rect(0, 0, aArt->GetWidth(), aArt->GetHeight()));
					}
				}
				else if (aEntry.mKind == 32 || aEntry.mKind == 33)
					OddHats_DrawIcon(&aZombieGraphics, aEntry.mKind == 32 ? ODD_HAT_METAL_CONE : ODD_HAT_RUBBER_BUCKET, 0, 0);   // v5.06
				else if (aEntry.mKind != 3)   // the Imp Carrier is just a cannon, no zombie
					mApp->mReanimatorCache->DrawCachedZombie(&aZombieGraphics, 0, 0, aEntry.mBaseType);
				aZombieGraphics.mScaleX = 1.0f;
				aZombieGraphics.mScaleY = 1.0f;
				SkyCity_DrawAlmanacIcon(&aZombieGraphics, 0, 0, aEntry.mKind);
			}
			g->DrawImage(aWindow, aPosX, aPosY);
			if (aModMouseOn == aEntry.mKind)
			{
				g->SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
				g->SetColor(Color(255, 255, 255, 48));
				g->SetColorizeImages(true);
				g->DrawImage(aWindow, aPosX, aPosY);
				g->SetDrawMode(Graphics::DRAWMODE_NORMAL);
				g->SetColorizeImages(false);
			}
		}
	}

	g->DrawImage(mZombie->mZombieType == ZombieType::ZOMBIE_ZAMBONI || mZombie->mZombieType == ZombieType::ZOMBIE_BOBSLED ?
		Sexy::IMAGE_ALMANAC_GROUNDICE : Sexy::IMAGE_ALMANAC_GROUNDDAY, 518, 110);
	if (mZombie && !ZombieHasSilhouette(mZombie->mZombieType))
	{
		Graphics aZombieGraphics = Graphics(*g);
		mZombie->BeginDraw(&aZombieGraphics);
		aZombieGraphics.SetClipRect(-42, -51, 197, 187);
		switch (mZombie->mZombieType)
		{
		case ZombieType::ZOMBIE_ZAMBONI:		aZombieGraphics.TranslateF(-30, 5);		break;
		case ZombieType::ZOMBIE_GARGANTUAR:		aZombieGraphics.TranslateF(0, 40);		break;
		case ZombieType::ZOMBIE_REDEYE_GARGANTUAR:	aZombieGraphics.TranslateF(0, 40);		break;   // PvZ 1.5 (v2.89): the Giga-Gladiantuar
		case ZombieType::ZOMBIE_FOOTBALL:		aZombieGraphics.TranslateF(-10, 0);		break;
		case ZombieType::ZOMBIE_BALLOON:		aZombieGraphics.TranslateF(0, -20);		break;
		case ZombieType::ZOMBIE_BUNGEE:			aZombieGraphics.TranslateF(15, 0);		break;
		case ZombieType::ZOMBIE_CATAPULT:		aZombieGraphics.TranslateF(-10, 0);		break;
		case ZombieType::ZOMBIE_BOSS:			aZombieGraphics.TranslateF(-540, -175);	break;
		default: break;
		}
		if (mZombie->mZombieType != ZombieType::ZOMBIE_BUNGEE && mZombie->mZombieType != ZombieType::ZOMBIE_BOSS &&
			mZombie->mZombieType != ZombieType::ZOMBIE_ZAMBONI && mZombie->mZombieType != ZombieType::ZOMBIE_CATAPULT)
			if (gAlmanacModZombie != 3 && gAlmanacModZombie != 4)
				mZombie->DrawShadow(&aZombieGraphics);
		if (gAlmanacModZombie == 4)
			Gladiantuar_DrawPortrait(&aZombieGraphics, -30, -40, 175);   // v2.90: Bubba's picture of the Giga-Gladiantuar
		else if (gAlmanacModZombie != 3)   // the Imp Carrier is just a cannon, no zombie
			mZombie->Draw(&aZombieGraphics);
		if (gAlmanacModZombie != 0)
			SkyCity_DrawAlmanacExtras(&aZombieGraphics, mZombie.get(), gAlmanacModZombie);
	}
	g->DrawImage(Sexy::IMAGE_ALMANAC_ZOMBIECARD, 455, 78);

	const ZombieDefinition& aZombieDef = GetZombieDefinition(mSelectedZombie);
	std::string aName = ZombieHasSilhouette(mSelectedZombie) ? "???" : std::format("[{}]", aZombieDef.mZombieName);
	const ModAlmanacZombie* aModEntry = ModAlmanacEntry(gAlmanacModZombie);
	if (aModEntry)
		aName = aModEntry->mName;
	PvzpDrawString(g, aName, 613, 362, Sexy::FONT_DWARVENTODCRAFT18GREENINSET, Color(190, 255, 235, 255), DS_ALIGN_CENTER);

	std::string aDescription;
	DrawStringJustification aAlign;
	if (aModEntry)
	{
		aDescription = aModEntry->mDescription;
		// PvZ 1.5: a line ends only at a \n, as in LawnStrings.txt; the texts above leave it out, so they ran together
		for (size_t aPos = 0; (aPos = aDescription.find("{SHORTLINE}", aPos)) != std::string::npos; aPos += 13)
			aDescription.replace(aPos, 11, "\n{SHORTLINE}\n");
		aAlign = DS_ALIGN_LEFT;
	}
	else if (ZombieHasDescription(mSelectedZombie))
	{
		aDescription = PvzpStringTranslate(std::format("[{}_DESCRIPTION]", aZombieDef.mZombieName));
		aAlign = DS_ALIGN_LEFT;
	}
	else
	{
		aDescription = "[NOT_ENCOUNTERED_YET]";
		aAlign = DS_ALIGN_CENTER_VERTICAL_MIDDLE;
	}
	for (PvzpStringListFormat& aFormat : gLawnStringFormats)
	{
		if (TestBit(aFormat.mFormatFlags, PvzpStringFormatFlag::PVZP_FORMAT_HIDE_UNTIL_MAGNETSHROOM))
		{
			if (mApp->HasSeedType(SeedType::SEED_MAGNETSHROOM))
			{
				aFormat.mNewColor.mAlpha = 255;
				aFormat.mLineSpacingOffset = 0;
			}
			else
			{
				aFormat.mNewColor.mAlpha = 0;
				aFormat.mLineSpacingOffset = -17;
			}
		}
	}
	// todo: fix stuff that have another formatter after them, ex: "{KEYWORD}Weakness:{STAT} fume-shroom{METAL} and magnet-shroom{KEYWORD}" (magnet-shroom will show with the {KEYWORD} colors)
	Rect aDescRect(484, mSelectedZombie == ZombieType::ZOMBIE_ZAMBONI ? 372 : 377, 258, 170);
	if (aAlign == DS_ALIGN_LEFT)
		AlmanacDrawScrollingText(g, aDescription, aDescRect, 100000 + static_cast<int>(mSelectedZombie) * 1000 + gAlmanacModZombie);   // PvZ 1.5: long ones scroll
	else
	{
		gAlmanacScrollMax = 0;
		PvzpDrawStringWrapped(g, aDescription, aDescRect, Sexy::FONT_BRIANNETOD12, Color(40, 50, 90), aAlign);
	}
}

void AlmanacDialog::Draw(Graphics* g)
{
	g->SetLinearBlend(true);
	switch (mOpenPage)
	{
	case AlmanacPage::ALMANAC_PAGE_INDEX:	DrawIndex(g);	break;
	case AlmanacPage::ALMANAC_PAGE_PLANTS:	DrawPlants(g);	break;
	case AlmanacPage::ALMANAC_PAGE_ZOMBIES:	DrawZombies(g);	break;
	}

	for (const std::unique_ptr<Zombie>& aZombie : mZombiePerfTest)
	{
		if (aZombie)
		{
			Graphics aTestGraphics = Graphics(*g);
			aZombie->Draw(&aTestGraphics);
		}
	}

	mCloseButton->Draw(g);
	mIndexButton->Draw(g);
	mPlantButton->Draw(g);
	mZombieButton->Draw(g);
}

void AlmanacDialog::GetSeedPosition(SeedType theSeedType, int& x, int& y)
{
	if (theSeedType == SeedType::SEED_IMITATER)
		x = 20, y = 23;
	else
	{
		int aTab = AlmanacTabOf(theSeedType);   // PvZ 1.5 (v5.23)
		int aSlot = aTab != ATAB_PLANTS ? AlmanacTabSlot(aTab, theSeedType) : AlmanacPageOf(theSeedType) == 0 ? static_cast<int>(theSeedType) : Family_AlmanacIndexOf(theSeedType) % CHOOSER_SLOTS_PER_PAGE;   // v4.53
		x = aSlot % 8 * 52 + 26;
		y = aSlot / 8 * 78 + 92;
	}
}

SeedType AlmanacDialog::SeedHitTest(int x, int y)
{
	if (mMouseVisible && mOpenPage == AlmanacPage::ALMANAC_PAGE_PLANTS)
	{
		for (SeedType aSeedType = SeedType::SEED_PEASHOOTER; aSeedType < NUM_SEED_TYPES; aSeedType = (SeedType)(aSeedType + 1))   // PvZ 1.5 (v5.23): the titans are after the chooser's plants
		{
			if (!AlmanacShowsSeed(aSeedType))
				continue;
			if (mApp->HasSeedType(aSeedType))
			{
				int aSeedX, aSeedY;
				GetSeedPosition(aSeedType, aSeedX, aSeedY);
				Rect aSeedRect = aSeedType == SeedType::SEED_IMITATER ? Rect(aSeedX, aSeedY, 34, 46) : Rect(aSeedX, aSeedY, SEED_PACKET_WIDTH, SEED_PACKET_HEIGHT);
				if (aSeedRect.Contains(x, y)) return aSeedType;
			}
		}
	}
	return SeedType::SEED_NONE;
}

bool AlmanacDialog::ZombieHasSilhouette(ZombieType theZombieType)
{
	// only the Yeti can be a silhouette, and not once it can spawn
	if (theZombieType != ZombieType::ZOMBIE_YETI || mApp->CanSpawnYetis())
		return false;

	// the silhouette shows once adventure is finished or the Yeti's debut level is passed
	return mApp->HasFinishedAdventure() || mApp->mPlayerInfo->GetLevel() > GetZombieDefinition(ZombieType::ZOMBIE_YETI).mStartingLevel;
}

bool AlmanacDialog::ZombieIsShown(ZombieType theZombieType)
{
	// trial mode only shows zombies up to the Snorkel Zombie
	if (mApp->IsTrialStageLocked() && theZombieType > ZombieType::ZOMBIE_SNORKEL)
		return false;

	// the Yeti is shown once it can spawn, or earlier as a silhouette
	if (theZombieType == ZombieType::ZOMBIE_YETI)
		return mApp->CanSpawnYetis() || ZombieHasSilhouette(ZombieType::ZOMBIE_YETI);

	// zombies encountered in adventure mode
	if (theZombieType <= ZombieType::ZOMBIE_BOSS)
	{
		// once adventure is finished, every zombie is shown
		if (mApp->HasFinishedAdventure())
			return true;

		int aLevel = mApp->mPlayerInfo->GetLevel();
		int aStart = GetZombieDefinition(theZombieType).mStartingLevel;
		// must have reached the zombie's debut level; spawn-only zombies also require passing it or defeating the zombie once
		return aStart <= aLevel && (aStart != aLevel || !Board::IsZombieTypeSpawnedOnly(theZombieType) || gZombieDefeated[theZombieType]);
	}

	return false;
}

bool AlmanacDialog::ZombieHasDescription(ZombieType theZombieType)
{
	int aLevel = mApp->mPlayerInfo->GetLevel();
	int aStart = GetZombieDefinition(theZombieType).mStartingLevel;

	if (theZombieType == ZombieType::ZOMBIE_YETI)
	{
		// no description until the Yeti can spawn
		if (!mApp->CanSpawnYetis())
			return false;
		// from the third playthrough on, the description always shows
		if (mApp->mPlayerInfo->mFinishedAdventure >= 2)
			return true;
	}
	// other zombies always show their description once adventure is finished
	else if (mApp->HasFinishedAdventure())
		return true;

	// otherwise require reaching the zombie's debut level, plus passing it or defeating the zombie
	return aStart <= aLevel && (aStart != aLevel || gZombieDefeated[theZombieType]);
}

void AlmanacDialog::GetZombiePosition(ZombieType theZombieType, int& x, int& y)
{
	if (theZombieType == ZombieType::ZOMBIE_BOSS)
		x = 192, y = 486;
	else
	{
		x = theZombieType % 5 * 85 + 22;
		y = theZombieType / 5 * 80 + 86;
	}
}

ZombieType AlmanacDialog::ZombieHitTest(int x, int y)
{
	if (mMouseVisible && mOpenPage == AlmanacPage::ALMANAC_PAGE_ZOMBIES && gAlmanacZombiePage == 0)   // PvZ 1.5 (v2.94): page 2 has only mod zombies
	{
		for (int i = 0; i < NUM_ALMANAC_ZOMBIES; i++)
		{
			ZombieType aZombieType = GetZombieType(i);
			if (aZombieType != ZombieType::ZOMBIE_INVALID && ZombieIsShown(aZombieType))
			{
				int aZombieX, aZombieY;
				GetZombiePosition(aZombieType, aZombieX, aZombieY);
				if (Rect(aZombieX, aZombieY, 76, 76).Contains(x, y))
					return aZombieType;
			}
		}
	}
	return ZombieType::ZOMBIE_INVALID;
}

void AlmanacDialog::MouseWheel(int theDelta)
{
	// PvZ 1.5: scroll a long description
	if (gAlmanacScrollMax > 0 && mOpenPage != AlmanacPage::ALMANAC_PAGE_INDEX)
		gAlmanacScroll = std::clamp(gAlmanacScroll - theDelta * ALMANAC_SCROLL_STEP, 0, gAlmanacScrollMax);
}

void AlmanacDialog::MouseDrag(int x, int y)
{
	LawnDialog::MouseDrag(x, y);
	if (gAlmanacScrollDragging)
		AlmanacScrollToMouse(y);
}

void AlmanacDialog::MouseUp([[maybe_unused]] int x, [[maybe_unused]] int y, [[maybe_unused]] int theClickCount)
{
	gAlmanacScrollDragging = false;
	if (mPlantButton->IsMouseOver())		SetPage(ALMANAC_PAGE_PLANTS);
	else if (mZombieButton->IsMouseOver())	SetPage(ALMANAC_PAGE_ZOMBIES);
	else if (mCloseButton->IsMouseOver())	mApp->KillAlmanacDialog();
	else if (mIndexButton->IsMouseOver())	SetPage(ALMANAC_PAGE_INDEX);
}

void AlmanacDialog::MouseDown(int x, int y, [[maybe_unused]] int theClickCount)
{
	if (mPlantButton->IsMouseOver() || mCloseButton->IsMouseOver() || mIndexButton->IsMouseOver())
		mApp->PlaySample(Sexy::SOUND_TAP);
	if (mZombieButton->IsMouseOver())
		mApp->PlaySample(Sexy::SOUND_GRAVEBUTTON);

	if (mOpenPage != AlmanacPage::ALMANAC_PAGE_INDEX && gAlmanacScrollMax > 0)
	{
		// PvZ 1.5: click or drag the scroll bar of a long description
		Rect aGrab(gAlmanacScrollTrack.mX - 6, gAlmanacScrollTrack.mY, gAlmanacScrollTrack.mWidth + 12, gAlmanacScrollTrack.mHeight);
		if (aGrab.Contains(x, y))
		{
			gAlmanacScrollDragging = true;
			AlmanacScrollToMouse(y);
			return;
		}
	}

	bool aItemsOpen = mOpenPage == AlmanacPage::ALMANAC_PAGE_PLANTS && gAlmanacTab == ATAB_ITEMS;   // PvZ 1.5 (v5.71)
	if (int anItem = aItemsOpen ? AlmanacItemHitTest(mApp, x, y) : -1; anItem >= 0)
	{
		if (anItem != gAlmanacItem)
		{
			gAlmanacItem = anItem;
			mApp->PlaySample(Sexy::SOUND_TAP);
		}
		return;
	}
	if (!aItemsOpen && mOpenPage == AlmanacPage::ALMANAC_PAGE_PLANTS && mSelectedSeed == SeedType::SEED_ELECTRIC_CATTAIL && AlmanacSkinArrowRect().Contains(x, y))
	{
		gElectricCattailEnglish = !gElectricCattailEnglish;   // PvZ 1.5 (v3.25): Chinese <-> English
		mApp->PlaySample(Sexy::SOUND_TAP);
		return;
	}

	bool aSnowPeaArrow = mSelectedSeed == SeedType::SEED_SNOWPEA && Cheats_SnowPeaSkinUnlocked(mApp);   // PvZ 1.5 (v2.26)
	bool aPultArrow = mSelectedSeed == SeedType::SEED_PULT_SHROOM && Cheats_PultSkinUnlocked(mApp);   // PvZ 1.5 (v4.55)
	if (!aItemsOpen && mOpenPage == AlmanacPage::ALMANAC_PAGE_PLANTS && ((mSelectedSeed == SeedType::SEED_FLOWERPOT && Cheats_PotSkinUnlocked(mApp)) || aSnowPeaArrow || aPultArrow || ArmorTitans_OgUnlocked(mApp, mSelectedSeed)) &&
		AlmanacSkinArrowRect().Contains(x, y))
	{
		if (ArmorTitans_OgUnlocked(mApp, mSelectedSeed))
			ArmorTitans_ToggleOg(mApp, mSelectedSeed);   // PvZ 1.5 (v5.77)
		else if (aPultArrow)
			Cheats_TogglePultSkin(mApp);
		else if (aSnowPeaArrow)
			Cheats_ToggleSnowPeaSkin(mApp);
		else
			Cheats_TogglePotSkin(mApp);   // PvZ 1.5
		SetupPlant();
		mApp->PlaySample(Sexy::SOUND_TAP);
		return;
	}

	if (mOpenPage == AlmanacPage::ALMANAC_PAGE_ZOMBIES && AlmanacArrowRect().Contains(x, y))
	{
		gAlmanacZombiePage = (gAlmanacZombiePage + 1) % ALMANAC_NUM_ZOMBIE_PAGES;   // v2.94
		mApp->PlaySample(Sexy::SOUND_TAP);
		return;
	}
	for (int aTab = 0; aTab < NUM_ALMANAC_TABS && mOpenPage == AlmanacPage::ALMANAC_PAGE_PLANTS; aTab++)
	{
		if (!AlmanacTabRect(aTab).Contains(x, y))
			continue;
		// PvZ 1.5 (v5.23): open a tab, with its first plant you have on the card
		if (aTab != gAlmanacTab)
		{
			gAlmanacTab = aTab;
			gAlmanacPlantPage = 0;
			SeedType aFirst = aTab == ATAB_PLANTS ? SeedType::SEED_PEASHOOTER : SeedType::SEED_NONE;
			for (int i = 0; aFirst == SeedType::SEED_NONE && AlmanacTabSeed(aTab, i) != SeedType::SEED_NONE; i++)
				if (mApp->HasSeedType(AlmanacTabSeed(aTab, i)))
					aFirst = AlmanacTabSeed(aTab, i);
			if (aFirst != SeedType::SEED_NONE)
			{
				mSelectedSeed = aFirst;
				SetupPlant();
			}
		}
		mApp->PlaySample(Sexy::SOUND_TAP);
		return;
	}
	if (mOpenPage == AlmanacPage::ALMANAC_PAGE_PLANTS && gAlmanacTab == ATAB_PLANTS && AlmanacArrowRect().Contains(x, y))
	{
		gAlmanacPlantPage = (gAlmanacPlantPage + 1) % AlmanacNumPlantPages();
		mApp->PlaySample(Sexy::SOUND_TAP);
		return;
	}

	SeedType aSeedType = SeedHitTest(x, y);
	if (aSeedType != SeedType::SEED_NONE && aSeedType != mSelectedSeed)
	{
		mSelectedSeed = aSeedType;
		SetupPlant();
		mApp->PlaySample(Sexy::SOUND_TAP);
	}
	if (aSeedType == SeedType::SEED_FLOWERPOT && Cheats_PotSkinHint(mApp, true, 2))
	{
		// PvZ 1.5: the first look at the Flower Pot after winning its skin
		mApp->DoDialog(20105, true, "FLOWER POT SKIN", "Click the arrow to swap from normal and skins anytime!", "[DIALOG_BUTTON_OK]", Dialog::BUTTONS_FOOTER);
		return;
	}
	if (aSeedType == SeedType::SEED_SNOWPEA && Cheats_SnowPeaSkinHint(mApp, true, 2))
	{
		// PvZ 1.5 (v2.26): the first look at the Snow Pea after winning its skin
		mApp->DoDialog(20105, true, "SNOW PEA SKIN", "Click the arrow to swap from normal and skins anytime!", "[DIALOG_BUTTON_OK]", Dialog::BUTTONS_FOOTER);
		return;
	}
	if (aSeedType == SeedType::SEED_PULT_SHROOM && Cheats_PultSkinHint(mApp, true, 2))
	{
		// PvZ 1.5 (v4.55): the first look at the Pult-shroom after winning his skin
		mApp->DoDialog(20105, true, "PULT-SHROOM SKIN", "Click the arrow to swap skins anytime! In a level, right-click him to change his color.", "[DIALOG_BUTTON_OK]", Dialog::BUTTONS_FOOTER);
		return;
	}
	int aModKind = mOpenPage == AlmanacPage::ALMANAC_PAGE_ZOMBIES && mMouseVisible ? ModAlmanacHitTest(mApp, x, y) : 0;
	if (aModKind != 0)
	{
		if (aModKind != gAlmanacModZombie)
		{
			gAlmanacModZombie = aModKind;
			mSelectedZombie = ModAlmanacEntry(aModKind)->mBaseType;
			SetupZombie();
			if (aModKind >= 6 && aModKind <= 11 && mZombie)
				mZombie->mFootball = aModKind - 5;   // v3.03: its color
			if (aModKind == 12 && mZombie)
				mZombie->mSurfer = 1;   // v3.11
			if ((aModKind == 13 || aModKind == 14) && mZombie)
				mZombie->mSeaweed = aModKind - 12;   // v3.14: its green (1 = Seaweed, 2 = Kelp)
			if (aModKind == 15 && mZombie)
				mZombie->mJelly = 1;   // v3.15: pink
			if (aModKind == 16 && mZombie)
				DeepSea_MakePoseidon(mZombie.get());   // v3.23: drawn with Bubba's picture
			DeepSea_SetAlmanacVolleyball(aModKind == 17);   // v3.63: beach colors
			if (aModKind == 18 && mZombie)
				DeepSea_MakeSwan(mZombie.get());
			if (aModKind == 19 && mZombie)
				DeepSea_MakeLifeguard(mZombie.get());
			if (aModKind == 20 && mZombie)
				DeepSea_MakeFisherman(mZombie.get());
			if (aModKind == 21 && mZombie)
				DeepSea_MakeGigaPoseidon(mZombie.get());
			if (aModKind == 22 && mZombie)
				mZombie->mFootball = FB_MECH;   // drawn as Bubba's picture
			if (aModKind == 23 && mZombie)
				LeafBlower_Make(mZombie.get());   // v4.40: drawn with Bubba's picture
			if (aModKind == 24 && mZombie)
				Lumberjack_Make(mZombie.get());   // v4.42
			if (aModKind == 25 && mZombie)
				Bigfoot_Make(mZombie.get());      // v4.45
			if (aModKind == 26 && mZombie)
				Hunter_Make(mZombie.get());       // v4.47
			if (aModKind == 27 && mZombie)
				Vampire_Make(mZombie.get());      // v4.50
			if (aModKind == 28 && mZombie)
				Skeleton_Make(mZombie.get());     // v4.58
			if (aModKind == 29 && mZombie)
				Scarecrow_Make(mZombie.get());    // v4.61
			if (aModKind == 30 && mZombie)
				Scarecrow_MakeCrow(mZombie.get());
			if (aModKind == 31 && mZombie)
				PhantomKnight_Make(mZombie.get());   // v4.63
			if (aModKind == 34 && mZombie)
				GigaDancer_Make(mZombie.get());
			if ((aModKind == 32 || aModKind == 33) && mZombie)
				OddHats_Make(mZombie.get(), aModKind == 32 ? ODD_HAT_METAL_CONE : ODD_HAT_RUBBER_BUCKET);   // v5.06
			if (aModKind == 5 && mZombie)
				mZombie->mRally = 2;   // v2.94 (v2.95: his purple flag)
			mApp->PlaySample(Sexy::SOUND_TAP);
		}
		return;
	}
	ZombieType aZombieType = ZombieHitTest(x, y);
	if (aZombieType != ZombieType::ZOMBIE_INVALID && (aZombieType != mSelectedZombie || gAlmanacModZombie != 0))
	{
		gAlmanacModZombie = 0;
		DeepSea_SetAlmanacVolleyball(false);   // PvZ 1.5 (v3.63)
		mSelectedZombie = aZombieType;
		SetupZombie();
		mApp->PlaySample(Sexy::SOUND_TAP);
	}
}

void AlmanacDialog::KeyDown(KeyCode theKey)
{
	if (theKey == KeyCode::KEYCODE_ESCAPE)
	{
		if (mOpenPage == AlmanacPage::ALMANAC_PAGE_INDEX)
			mApp->KillAlmanacDialog();
		else
			SetPage(AlmanacPage::ALMANAC_PAGE_INDEX);
		return;
	}

	LawnDialog::KeyDown(theKey);
}

void AlmanacInitForPlayer()
{
	for (int i = 0; i < ZombieType::NUM_ZOMBIE_TYPES; i++)
		gZombieDefeated[i] = false;
}

void AlmanacPlayerDefeatedZombie(ZombieType theZombieType)
{
	gZombieDefeated[theZombieType] = true;
}
