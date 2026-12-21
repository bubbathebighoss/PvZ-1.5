#pragma once
// PvZ 1.5 (v3.18): Chess, a Challenges card (Bubba: "it is just chess"). Its own full-screen widget,
// like Crazy Dave's Street: you play the plants (bottom, move first) against the computer's zombies.
// Plants: Repeater king, Sunflower queen, Puff-shroom pawns (Bubba's picks), Wall-nut rooks, Squash
// knights, Snow Pea bishops. Zombies: Gargantuar king, Football Zombie queen, Buckethead rooks, Pole
// Vaulter knights, Conehead bishops, Basic Zombie pawns. Full rules (castling, en passant, a pawn that
// reaches the end becomes a queen, check, checkmate, stalemate, 50-move draw). EASY / NORMAL / HARD.

class LawnApp;

void            Chess_Open(LawnApp* theApp);    // from the Challenges card
void            Chess_Close(LawnApp* theApp);
bool            Chess_IsOpen();
