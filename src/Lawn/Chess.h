#pragma once
// PvZ 1.5 (v3.18): Chess, a Challenges card (Bubba: "it is just chess"). Its own full-screen widget,
// like Crazy Dave's Street: you play the plants (bottom, move first) against the computer's zombies.
// Plants: Repeater king, Sunflower queen, Puff-shroom pawns (Bubba's picks), Wall-nut rooks, Squash
// knights, Snow Pea bishops. Zombies: Gargantuar king, Football Zombie queen, Buckethead rooks, Pole
// Vaulter knights, Conehead bishops, Basic Zombie pawns. Full rules (castling, en passant, a pawn that
// reaches the end becomes a queen, check, checkmate, stalemate, 50-move draw). EASY / NORMAL / HARD.

// v3.19: a Map Editor map can be a CHESS map (GAME MODE CHESS) that picks who plays each piece.

#include "../ConstEnums.h"
#include <string>

class LawnApp;

// thePieces (or nullptr for the usual pieces): 12 numbers, plants' seed types for pawn, knight, bishop, rook,
// queen, king, then zombies' zombie types in the same order; -1 keeps the usual one.
void            Chess_Open(LawnApp* theApp, const int* thePieces = nullptr, const std::string& theTitle = "", bool theAuto = false);   // v4.13: theAuto = Auto Chess, the computer plays both sides
void            Chess_Close(LawnApp* theApp);
bool            Chess_IsOpen();
SeedType        Chess_DefaultPlant(int thePiece);    // thePiece 1 pawn .. 6 king
ZombieType      Chess_DefaultZombie(int thePiece);
