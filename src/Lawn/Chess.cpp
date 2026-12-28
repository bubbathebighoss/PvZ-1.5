// PvZ 1.5 (v3.18): Chess. See Chess.h.
#include "Chess.h"
#include "Badges.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "Plant.h"
#include "Zombie.h"
#include "../PvzpLib/PvzpStringFile.h"
#include "System/ReanimationLawn.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include "widget/Widget.h"
#include "widget/WidgetManager.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <cmath>
#include <cstdlib>
#include <format>
#include <string>
#include <vector>

using namespace Sexy;

#include "Cheats.h"   // after the namespace, like the other mod files that use its Graphics*

// ---- The rules ---------------------------------------------------------------------------------
// Squares are row * 8 + col, row 0 at the top (the zombies' back row). Plants (white) are > 0 and
// move up the board, zombies (black) are < 0.

namespace
{
enum { EMPTY = 0, PAWN = 1, KNIGHT, BISHOP, ROOK, QUEEN, KING };
enum { CASTLE_WK = 1, CASTLE_WQ = 2, CASTLE_BK = 4, CASTLE_BQ = 8 };

struct ChessPos
{
    std::array<int8_t, 64> mSq{};
    int mSide = 1;          // 1 = plants to move, -1 = zombies
    int mCastle = 15;
    int mEp = -1;           // the square a pawn can be taken en passant on
    int mHalf = 0;          // half-moves since a pawn move or a capture (50-move rule)
};

struct ChessMove
{
    int8_t mFrom = 0, mTo = 0;
    int    mOrder = 0;      // search order: captures first
};

inline int Row(int s) { return s >> 3; }
inline int Col(int s) { return s & 7; }
inline bool OnBoard(int r, int c) { return r >= 0 && r < 8 && c >= 0 && c < 8; }

const int kKnight[8][2] = { {1,2},{2,1},{-1,2},{-2,1},{1,-2},{2,-1},{-1,-2},{-2,-1} };
const int kKing[8][2]   = { {1,0},{-1,0},{0,1},{0,-1},{1,1},{1,-1},{-1,1},{-1,-1} };
const int kValue[7]     = { 0, 100, 320, 330, 500, 900, 0 };

void StartPos(ChessPos& p)
{
    const int8_t aBack[8] = { ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK };
    p = ChessPos();
    for (int c = 0; c < 8; c++)
    {
        p.mSq[c] = static_cast<int8_t>(-aBack[c]);
        p.mSq[8 + c] = -PAWN;
        p.mSq[48 + c] = PAWN;
        p.mSq[56 + c] = aBack[c];
    }
}

// Is theSq attacked by a piece of theBy's side?
bool Attacked(const ChessPos& p, int theSq, int theBy)
{
    int r = Row(theSq), c = Col(theSq);
    int aPawnRow = r + theBy;   // a plant pawn attacks the row above it, so it sits one row below
    for (int dc = -1; dc <= 1; dc += 2)
        if (OnBoard(aPawnRow, c + dc) && p.mSq[aPawnRow * 8 + c + dc] == theBy * PAWN)
            return true;
    for (auto& k : kKnight)
        if (OnBoard(r + k[0], c + k[1]) && p.mSq[(r + k[0]) * 8 + c + k[1]] == theBy * KNIGHT)
            return true;
    for (auto& k : kKing)
        if (OnBoard(r + k[0], c + k[1]) && p.mSq[(r + k[0]) * 8 + c + k[1]] == theBy * KING)
            return true;
    for (int d = 0; d < 8; d++)
    {
        int dr = kKing[d][0], dc = kKing[d][1];
        bool aDiag = dr != 0 && dc != 0;
        for (int rr = r + dr, cc = c + dc; OnBoard(rr, cc); rr += dr, cc += dc)
        {
            int v = p.mSq[rr * 8 + cc];
            if (v == 0)
                continue;
            if (v * theBy > 0)
            {
                int t = std::abs(v);
                if (t == QUEEN || (aDiag && t == BISHOP) || (!aDiag && t == ROOK))
                    return true;
            }
            break;
        }
    }
    return false;
}

int KingSquare(const ChessPos& p, int theSide)
{
    for (int s = 0; s < 64; s++)
        if (p.mSq[s] == theSide * KING)
            return s;
    return -1;
}

bool InCheck(const ChessPos& p, int theSide)
{
    int k = KingSquare(p, theSide);
    return k >= 0 && Attacked(p, k, -theSide);
}

void MakeMove(ChessPos& p, const ChessMove& m)
{
    int aPiece = p.mSq[m.mFrom], aTaken = p.mSq[m.mTo];
    int aType = std::abs(aPiece), aSide = aPiece > 0 ? 1 : -1;
    p.mHalf = (aType == PAWN || aTaken != 0) ? 0 : p.mHalf + 1;
    if (aType == PAWN && m.mTo == p.mEp && aTaken == 0)
        p.mSq[Row(m.mFrom) * 8 + Col(m.mTo)] = 0;   // en passant
    p.mSq[m.mTo] = static_cast<int8_t>(aPiece);
    p.mSq[m.mFrom] = 0;
    if (aType == PAWN && (Row(m.mTo) == 0 || Row(m.mTo) == 7))
        p.mSq[m.mTo] = static_cast<int8_t>(aSide * QUEEN);   // a pawn at the end becomes a queen
    if (aType == KING && std::abs(Col(m.mTo) - Col(m.mFrom)) == 2)
    {
        int aRow = Row(m.mFrom);
        bool aShort = Col(m.mTo) == 6;
        int aRookFrom = aRow * 8 + (aShort ? 7 : 0), aRookTo = aRow * 8 + (aShort ? 5 : 3);
        p.mSq[aRookTo] = p.mSq[aRookFrom];
        p.mSq[aRookFrom] = 0;
    }
    p.mEp = (aType == PAWN && std::abs(m.mTo - m.mFrom) == 16) ? (m.mFrom + m.mTo) / 2 : -1;
    for (int s : { (int)m.mFrom, (int)m.mTo })
    {
        if (s == 60) p.mCastle &= ~(CASTLE_WK | CASTLE_WQ);
        if (s == 63) p.mCastle &= ~CASTLE_WK;
        if (s == 56) p.mCastle &= ~CASTLE_WQ;
        if (s == 4)  p.mCastle &= ~(CASTLE_BK | CASTLE_BQ);
        if (s == 7)  p.mCastle &= ~CASTLE_BK;
        if (s == 0)  p.mCastle &= ~CASTLE_BQ;
    }
    p.mSide = -p.mSide;
}

void AddMove(const ChessPos& p, std::vector<ChessMove>& theMoves, int theFrom, int theTo)
{
    ChessMove m;
    m.mFrom = static_cast<int8_t>(theFrom);
    m.mTo = static_cast<int8_t>(theTo);
    int aTaken = std::abs(p.mSq[theTo]);
    m.mOrder = aTaken ? kValue[aTaken] * 10 - kValue[std::abs(p.mSq[theFrom])] / 10 : 0;
    if (std::abs(p.mSq[theFrom]) == PAWN && (Row(theTo) == 0 || Row(theTo) == 7))
        m.mOrder += 8000;
    theMoves.push_back(m);
}

// Every legal move for the side to move. theCapturesOnly is for the search's quiet check.
void LegalMoves(const ChessPos& p, std::vector<ChessMove>& theMoves, bool theCapturesOnly = false)
{
    std::vector<ChessMove> aAll;
    aAll.reserve(48);
    int s0 = p.mSide;
    for (int s = 0; s < 64; s++)
    {
        int v = p.mSq[s];
        if (v * s0 <= 0)
            continue;
        int t = std::abs(v), r = Row(s), c = Col(s);
        if (t == PAWN)
        {
            int dr = -s0, aStart = s0 > 0 ? 6 : 1;
            int r1 = r + dr;
            if (OnBoard(r1, c) && p.mSq[r1 * 8 + c] == 0)
            {
                if (!theCapturesOnly || r1 == 0 || r1 == 7)
                    AddMove(p, aAll, s, r1 * 8 + c);
                if (!theCapturesOnly && r == aStart && p.mSq[(r1 + dr) * 8 + c] == 0)
                    AddMove(p, aAll, s, (r1 + dr) * 8 + c);
            }
            for (int dc = -1; dc <= 1; dc += 2)
            {
                if (!OnBoard(r1, c + dc))
                    continue;
                int aTo = r1 * 8 + c + dc;
                if (p.mSq[aTo] * s0 < 0 || aTo == p.mEp)
                    AddMove(p, aAll, s, aTo);
            }
        }
        else if (t == KNIGHT || t == KING)
        {
            const int (*aDirs)[2] = t == KNIGHT ? kKnight : kKing;
            for (int d = 0; d < 8; d++)
            {
                int rr = r + aDirs[d][0], cc = c + aDirs[d][1];
                if (!OnBoard(rr, cc) || p.mSq[rr * 8 + cc] * s0 > 0)
                    continue;
                if (theCapturesOnly && p.mSq[rr * 8 + cc] == 0)
                    continue;
                AddMove(p, aAll, s, rr * 8 + cc);
            }
            if (t == KING && !theCapturesOnly && s == (s0 > 0 ? 60 : 4) && !Attacked(p, s, -s0))
            {
                int aShortBit = s0 > 0 ? CASTLE_WK : CASTLE_BK, aLongBit = s0 > 0 ? CASTLE_WQ : CASTLE_BQ;
                if ((p.mCastle & aShortBit) && p.mSq[s + 1] == 0 && p.mSq[s + 2] == 0 && p.mSq[s + 3] == s0 * ROOK &&
                    !Attacked(p, s + 1, -s0) && !Attacked(p, s + 2, -s0))
                    AddMove(p, aAll, s, s + 2);
                if ((p.mCastle & aLongBit) && p.mSq[s - 1] == 0 && p.mSq[s - 2] == 0 && p.mSq[s - 3] == 0 && p.mSq[s - 4] == s0 * ROOK &&
                    !Attacked(p, s - 1, -s0) && !Attacked(p, s - 2, -s0))
                    AddMove(p, aAll, s, s - 2);
            }
        }
        else
        {
            for (int d = 0; d < 8; d++)
            {
                int dr = kKing[d][0], dc = kKing[d][1];
                bool aDiag = dr != 0 && dc != 0;
                if ((t == BISHOP && !aDiag) || (t == ROOK && aDiag))
                    continue;
                for (int rr = r + dr, cc = c + dc; OnBoard(rr, cc); rr += dr, cc += dc)
                {
                    int w = p.mSq[rr * 8 + cc];
                    if (w * s0 > 0)
                        break;
                    if (!theCapturesOnly || w != 0)
                        AddMove(p, aAll, s, rr * 8 + cc);
                    if (w != 0)
                        break;
                }
            }
        }
    }
    theMoves.clear();
    for (const ChessMove& m : aAll)
    {
        ChessPos q = p;
        MakeMove(q, m);
        if (!InCheck(q, s0))
            theMoves.push_back(m);
    }
}

bool OnlyKings(const ChessPos& p)
{
    int aMinor = 0;
    for (int v : p.mSq)
    {
        int t = std::abs(v);
        if (t == PAWN || t == ROOK || t == QUEEN)
            return false;
        if (t == KNIGHT || t == BISHOP)
            aMinor++;
    }
    return aMinor <= 1;   // king against king, or king and one knight / bishop: no one can win
}

// ---- The computer's thinking -------------------------------------------------------------------

const int MATE = 100000;

int Evaluate(const ChessPos& p)   // for the side to move
{
    int aScore = 0;
    for (int s = 0; s < 64; s++)
    {
        int v = p.mSq[s];
        if (v == 0)
            continue;
        int t = std::abs(v), aSide = v > 0 ? 1 : -1;
        int r = Row(s), c = Col(s);
        int aAdvance = aSide > 0 ? 6 - r : r - 1;   // pawn rows moved forward
        int aCenter = 6 - (std::abs(2 * r - 7) + std::abs(2 * c - 7)) / 2;   // 0 at the corners, 6 in the middle
        int aBonus = 0;
        if (t == PAWN)
            aBonus = aAdvance * 8 + ((c == 3 || c == 4) ? 10 : 0);
        else if (t == KNIGHT || t == BISHOP)
            aBonus = aCenter * 5;
        else if (t == QUEEN)
            aBonus = aCenter * 2;
        else if (t == KING)
            aBonus = (aSide > 0 ? (r == 7 ? 10 : -10) : (r == 0 ? 10 : -10));   // stay home early
        aScore += aSide * (kValue[t] + aBonus);
    }
    return aScore * p.mSide;
}

struct Searcher
{
    long mNodes = 0;
    long mLimit = 400000;

    int Quiet(const ChessPos& p, int theAlpha, int theBeta, int theDepth)
    {
        mNodes++;
        int aStand = Evaluate(p);
        if (aStand >= theBeta || theDepth <= 0 || mNodes > mLimit)
            return aStand;
        theAlpha = std::max(theAlpha, aStand);
        std::vector<ChessMove> aMoves;
        LegalMoves(p, aMoves, true);
        std::sort(aMoves.begin(), aMoves.end(), [](const ChessMove& a, const ChessMove& b) { return a.mOrder > b.mOrder; });
        for (const ChessMove& m : aMoves)
        {
            ChessPos q = p;
            MakeMove(q, m);
            int v = -Quiet(q, -theBeta, -theAlpha, theDepth - 1);
            if (v >= theBeta)
                return v;
            theAlpha = std::max(theAlpha, v);
        }
        return theAlpha;
    }

    int Search(const ChessPos& p, int theDepth, int theAlpha, int theBeta, int thePly)
    {
        mNodes++;
        std::vector<ChessMove> aMoves;
        LegalMoves(p, aMoves);
        if (aMoves.empty())
            return InCheck(p, p.mSide) ? -MATE + thePly : 0;
        if (p.mHalf >= 100 || OnlyKings(p))
            return 0;
        if (theDepth <= 0)
            return Quiet(p, theAlpha, theBeta, 6);
        std::sort(aMoves.begin(), aMoves.end(), [](const ChessMove& a, const ChessMove& b) { return a.mOrder > b.mOrder; });
        int aBest = -MATE * 2;
        for (const ChessMove& m : aMoves)
        {
            ChessPos q = p;
            MakeMove(q, m);
            int v = -Search(q, theDepth - 1, -theBeta, -theAlpha, thePly + 1);
            aBest = std::max(aBest, v);
            theAlpha = std::max(theAlpha, v);
            if (theAlpha >= theBeta)
                break;
        }
        return aBest;
    }
};

// theLevel 0 easy, 1 normal, 2 hard
bool PickMove(const ChessPos& p, int theLevel, ChessMove& theMove)
{
    std::vector<ChessMove> aMoves;
    LegalMoves(p, aMoves);
    if (aMoves.empty())
        return false;
    const int aDepth[3] = { 1, 2, 3 }, aNoise[3] = { 140, 25, 4 };
    Searcher aSearch;
    int aBest = -MATE * 3;
    for (const ChessMove& m : aMoves)
    {
        ChessPos q = p;
        MakeMove(q, m);
        int v = -aSearch.Search(q, aDepth[theLevel] - 1, -MATE * 2, MATE * 2, 1);
        if (std::abs(v) < MATE / 2)
            v += std::rand() % (aNoise[theLevel] + 1);   // so it doesn't play the same game every time
        if (v > aBest)
        {
            aBest = v;
            theMove = m;
        }
    }
    return true;
}
}   // namespace

// ---- The screen --------------------------------------------------------------------------------

namespace
{
const int BX = 272, BY = 64, SQ = 60;   // the board's top-left and square size
const int ANIM_TICKS = 16;
const int THINK_TICKS = 35;

enum { RESULT_PLAYING, RESULT_PLANTS_WIN, RESULT_ZOMBIES_WIN, RESULT_STALEMATE, RESULT_FIFTY, RESULT_MATERIAL, RESULT_LONG };   // v4.13: RESULT_LONG, an Auto Chess game past AUTO_MAX_MOVES
const int AUTO_MAX_MOVES = 400;   // v4.13: half-moves before an Auto Chess game is called a draw (a guess)

const char* kPieceWord[7] = { "", "pawn", "knight", "bishop", "rook", "queen", "king" };

bool BigZombie(ZombieType theType)   // drawn smaller so they fit a square
{
    return theType == ZombieType::ZOMBIE_GARGANTUAR || theType == ZombieType::ZOMBIE_REDEYE_GARGANTUAR || theType == ZombieType::ZOMBIE_ZAMBONI ||
        theType == ZombieType::ZOMBIE_CATAPULT || theType == ZombieType::ZOMBIE_BOBSLED;
}
}   // namespace

SeedType Chess_DefaultPlant(int thePiece)
{
    switch (thePiece)
    {
    case PAWN:   return SeedType::SEED_PUFFSHROOM;
    case KNIGHT: return SeedType::SEED_SQUASH;
    case BISHOP: return SeedType::SEED_SNOWPEA;
    case ROOK:   return SeedType::SEED_WALLNUT;
    case QUEEN:  return SeedType::SEED_SUNFLOWER;
    default:     return SeedType::SEED_REPEATER;
    }
}

ZombieType Chess_DefaultZombie(int thePiece)
{
    switch (thePiece)
    {
    case PAWN:   return ZombieType::ZOMBIE_NORMAL;
    case KNIGHT: return ZombieType::ZOMBIE_POLEVAULTER;
    case BISHOP: return ZombieType::ZOMBIE_TRAFFIC_CONE;
    case ROOK:   return ZombieType::ZOMBIE_PAIL;
    case QUEEN:  return ZombieType::ZOMBIE_FOOTBALL;
    default:     return ZombieType::ZOMBIE_GARGANTUAR;
    }
}

class ChessWidget : public Widget
{
public:
    LawnApp*    mApp;
    SeedType    mPlant[7];         // v3.19: who plays each piece (a Map Editor CHESS map can change them)
    ZombieType  mZombie[7];
    std::string mTitle = "CHESS";
    ChessPos    mPos;
    std::vector<ChessPos> mHistory;   // positions before each of your moves, for UNDO
    std::vector<ChessMove> mLegal;    // the side to move's legal moves
    int         mLevel = 1;
    int         mSel = -1;
    int         mResult = RESULT_PLAYING;
    int         mThink = 0;
    int         mLastFrom = -1, mLastTo = -1;
    int         mAnimTo = -1, mAnimFrom = -1, mAnim = 0;
    int         mMouseX = -1, mMouseY = -1;
    int         mCounter = 0;
    bool        mAuto = false;     // v4.13 (Bubba: "auto chess"): the computer plays both sides
    bool        mFast = false;     // v4.13: FAST, less thinking time between moves
    int         mPlantLevel = 1;   // v4.13: Auto Chess, how hard the plants' side thinks
    int         mMoves = 0;        // v4.13: half-moves played this game
    bool        mAllHard = true;   // v5.88: every move of this game was on HARD, for the Checkmate achievement
    bool        mNewBadge = false;

    explicit ChessWidget(LawnApp* theApp) : mApp(theApp)
    {
        for (int t = PAWN; t <= KING; t++)
        {
            mPlant[t] = Chess_DefaultPlant(t);
            mZombie[t] = Chess_DefaultZombie(t);
        }
        mWantsFocus = true;
        NewGame();
    }

    static Rect LevelRect(int i) { return Rect(20 + i * 78, 200, 72, 34); }
    static Rect NewRect()        { return Rect(20, 250, 110, 38); }
    static Rect UndoRect()       { return Rect(140, 250, 110, 38); }
    static Rect BackRect()       { return Rect(20, 540, 230, 40); }
    static Rect PlantLevelRect(int i) { return Rect(20 + i * 78, 156, 72, 22); }   // v4.13: Auto Chess, the plants' brains
    static Rect FastRect()       { return Rect(140, 250, 110, 38); }              // v4.13: Auto Chess has FAST where UNDO was
    bool Over(const Rect& r) const { return r.Contains(mMouseX, mMouseY); }

    void NewGame()
    {
        StartPos(mPos);
        mHistory.clear();
        mSel = -1;
        mResult = RESULT_PLAYING;
        mThink = 0;
        mLastFrom = mLastTo = mAnimTo = mAnimFrom = -1;
        mAnim = 0;
        mMoves = 0;
        mAllHard = true;
        mNewBadge = false;
        LegalMoves(mPos, mLegal);
        if (mAuto)
            mThink = THINK_TICKS;
    }

    int ThinkTicks() const { return mAuto && mFast ? 4 : THINK_TICKS; }

    void DoMove(const ChessMove& m)
    {
        bool aCapture = mPos.mSq[m.mTo] != 0 || (std::abs(mPos.mSq[m.mFrom]) == PAWN && m.mTo == mPos.mEp);
        MakeMove(mPos, m);
        mLastFrom = mAnimFrom = m.mFrom;
        mLastTo = mAnimTo = m.mTo;
        mAnim = mAuto && mFast ? ANIM_TICKS / 2 : ANIM_TICKS;
        mMoves++;
        mAllHard = mAllHard && mLevel == 2;
        mSel = -1;
        mApp->PlaySample(aCapture ? (mPos.mSide < 0 ? SOUND_SPLAT : SOUND_CHOMP) : SOUND_PLANT);
        LegalMoves(mPos, mLegal);
        if (mLegal.empty())
        {
            if (InCheck(mPos, mPos.mSide))
            {
                mResult = mPos.mSide < 0 ? RESULT_PLANTS_WIN : RESULT_ZOMBIES_WIN;
                mApp->PlaySample(mResult == RESULT_PLANTS_WIN ? SOUND_WINMUSIC : SOUND_LOSEMUSIC);
                if (mResult == RESULT_PLANTS_WIN && !mAuto && mAllHard)
                    mNewBadge = Badges_Give(mApp, BADGE_CHECKMATE, true);   // v5.88: no lawn here, so the screen says it
            }
            else
                mResult = RESULT_STALEMATE;
        }
        else if (mPos.mHalf >= 100)
            mResult = RESULT_FIFTY;
        else if (OnlyKings(mPos))
            mResult = RESULT_MATERIAL;
        else if (mAuto && mMoves >= AUTO_MAX_MOVES)
            mResult = RESULT_LONG;
        if (mResult == RESULT_PLAYING && (mPos.mSide < 0 || mAuto))
            mThink = ThinkTicks();
    }

    void Update() override
    {
        Widget::Update();
        mCounter++;
        if (mAnim > 0)
            mAnim--;
        if (mResult == RESULT_PLAYING && (mPos.mSide < 0 || mAuto) && mAnim == 0)
        {
            if (mThink > 0)
                mThink--;
            else
            {
                ChessMove m;
                if (PickMove(mPos, mPos.mSide > 0 ? mPlantLevel : mLevel, m))
                    DoMove(m);
            }
        }
        MarkDirty();
    }

    int SquareAt(int x, int y) const
    {
        if (x < BX || y < BY || x >= BX + 8 * SQ || y >= BY + 8 * SQ)
            return -1;
        return ((y - BY) / SQ) * 8 + (x - BX) / SQ;
    }

    bool IsTarget(int theSq) const
    {
        for (const ChessMove& m : mLegal)
            if (m.mFrom == mSel && m.mTo == theSq)
                return true;
        return false;
    }

    std::string PieceName(int v) const
    {
        int t = std::abs(v);
        std::string aWho = v > 0 ? Plant::GetNameString(mPlant[t], SeedType::SEED_NONE)
            : std::string(PvzpStringTranslate(std::format("[{}]", GetZombieDefinition(mZombie[t]).mZombieName)));
        return std::format("{} ({})", aWho, kPieceWord[t]);
    }

    // Piece pictures: the size and spot in the square are guesses until a screenshot.
    void DrawPiece(Graphics* g, int v, float x, float y, float theScale = 1.0f)
    {
        ReanimatorCache* aCache = mApp->mReanimatorCache.get();
        if (aCache == nullptr || v == 0)
            return;
        int t = std::abs(v);
        Graphics aG(*g);
        if (v > 0)
        {
            // v3.19: drawn like a seed packet's picture, so the new plants work too
            float s = 0.66f * theScale;
            aG.mScaleX = aG.mScaleY = s;
            Plant::DrawSeedType(&aG, mPlant[t], SeedType::SEED_NONE, DrawVariation::VARIATION_NORMAL,
                x + (SQ * theScale - 80.0f * s) / 2.0f, y + SQ * theScale - 80.0f * s - 3.0f * theScale);
        }
        else
        {
            bool aBig = BigZombie(mZombie[t]);
            float s = (aBig ? 0.25f : 0.31f) * theScale;
            aG.mScaleX = aG.mScaleY = s;
            aCache->DrawCachedZombie(&aG, x - (aBig ? 2.0f : 6.0f) * theScale, y - (aBig ? 4.0f : 10.0f) * theScale, mZombie[t]);
        }
    }

    void DrawButton(Graphics* g, const Rect& r, const char* theText, bool theOn = false)
    {
        g->SetColor(theOn ? Color(200, 150, 60) : Over(r) ? Color(170, 115, 60) : Color(130, 85, 40));
        g->FillRect(r);
        g->SetColor(Color(60, 35, 15));
        g->DrawRect(r.mX, r.mY, r.mWidth - 1, r.mHeight - 1);
        PvzpDrawString(g, theText, r.mX + r.mWidth / 2, r.mY + r.mHeight / 2 + 7, FONT_HOUSEOFTERROR16, Color(255, 240, 200), DS_ALIGN_CENTER);
    }

    void Draw(Graphics* g) override
    {
        g->SetColor(Color(30, 50, 25));
        g->FillRect(0, 0, mWidth, mHeight);

        // left panel
        PvzpDrawString(g, mTitle, 135, 50, FONT_HOUSEOFTERROR28, Color(255, 225, 80), DS_ALIGN_CENTER);
        PvzpDrawString(g, mAuto ? "The computer plays both sides." : "You are the plants.", 135, 80, FONT_BRIANNETOD16, Color(220, 255, 190), DS_ALIGN_CENTER);
        std::string aStatus;
        Color aStatusColor(255, 240, 200);
        switch (mResult)
        {
        case RESULT_PLANTS_WIN:  aStatus = mAuto ? "CHECKMATE! Plants win!" : "CHECKMATE! You win!"; aStatusColor = Color(140, 255, 120); break;
        case RESULT_LONG:        aStatus = std::format("{} moves: a draw.", AUTO_MAX_MOVES / 2); break;
        case RESULT_ZOMBIES_WIN: aStatus = "CHECKMATE! Zombies win!"; aStatusColor = Color(255, 110, 90); break;
        case RESULT_STALEMATE:   aStatus = "Stalemate: a draw."; break;
        case RESULT_FIFTY:       aStatus = "50 moves: a draw."; break;
        case RESULT_MATERIAL:    aStatus = "Only kings: a draw."; break;
        default:
            aStatus = mPos.mSide > 0 ? (mAuto ? "The plants are thinking..." : "Your move") : "The zombies are thinking...";
            break;
        }
        PvzpDrawString(g, aStatus, 135, 120, FONT_HOUSEOFTERROR16, aStatusColor, DS_ALIGN_CENTER);
        if (mResult == RESULT_PLAYING && InCheck(mPos, mPos.mSide))
            PvzpDrawString(g, "CHECK!", 135, mAuto ? 140 : 150, FONT_HOUSEOFTERROR20, Color(255, 90, 70), DS_ALIGN_CENTER);

        if (mNewBadge && mResult != RESULT_PLAYING)
            PvzpDrawString(g, "New achievement: Checkmate!", 135, 150, FONT_BRIANNETOD12, Color(255, 225, 80), DS_ALIGN_CENTER);

        PvzpDrawString(g, "Zombie brains:", 135, 192, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
        const char* aLevels[3] = { "EASY", "NORMAL", "HARD" };
        for (int i = 0; i < 3; i++)
            DrawButton(g, LevelRect(i), aLevels[i], mLevel == i);
        if (mAuto)   // v4.13
        {
            PvzpDrawString(g, "Plant brains:", 135, 152, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
            for (int i = 0; i < 3; i++)
                DrawButton(g, PlantLevelRect(i), aLevels[i], mPlantLevel == i);
        }
        DrawButton(g, NewRect(), mAuto && mResult != RESULT_PLAYING ? "WATCH AGAIN" : "NEW GAME");
        if (mAuto)
            DrawButton(g, FastRect(), "FAST", mFast);
        else
            DrawButton(g, UndoRect(), "UNDO");
        DrawButton(g, BackRect(), "BACK");

        // taken pieces: what's missing from each side's starting set
        const int kStart[7] = { 0, 8, 2, 2, 2, 1, 1 };
        int aCount[2][7] = {};
        for (int v : mPos.mSq)
            if (v != 0)
                aCount[v > 0 ? 0 : 1][std::abs(v)]++;
        for (int aSide = 0; aSide < 2; aSide++)
        {
            int y = 316 + aSide * 110;
            PvzpDrawString(g, aSide == 0 ? "Zombies you took:" : "Plants they took:", 20, y, FONT_BRIANNETOD12, Color(255, 235, 190), DS_ALIGN_LEFT);
            int k = 0;
            for (int t = QUEEN; t >= PAWN; t--)
            {
                int aTaken = std::max(0, kStart[t] - aCount[aSide == 0 ? 1 : 0][t]);
                for (int n = 0; n < aTaken; n++, k++)
                    DrawPiece(g, aSide == 0 ? -t : t, 16.0f + (k % 8) * 29.0f, y + 6.0f + (k / 8) * 40.0f, 0.5f);
            }
        }

        // the board
        int aCheckKing = (mResult == RESULT_PLAYING || mResult == RESULT_PLANTS_WIN || mResult == RESULT_ZOMBIES_WIN) && InCheck(mPos, mPos.mSide) ? KingSquare(mPos, mPos.mSide) : -1;
        g->SetColor(Color(60, 35, 15));
        g->FillRect(BX - 6, BY - 6, 8 * SQ + 12, 8 * SQ + 12);
        for (int s = 0; s < 64; s++)
        {
            int x = BX + Col(s) * SQ, y = BY + Row(s) * SQ;
            bool aLight = (Row(s) + Col(s)) % 2 == 0;
            g->SetColor(aLight ? Color(150, 205, 90) : Color(85, 145, 50));
            g->FillRect(x, y, SQ, SQ);
            if (s == mLastFrom || s == mLastTo)
            {
                g->SetColor(Color(255, 255, 120, 70));
                g->FillRect(x, y, SQ, SQ);
            }
            if (s == mSel)
            {
                g->SetColor(Color(255, 230, 60, 130));
                g->FillRect(x, y, SQ, SQ);
            }
            if (s == aCheckKing)
            {
                g->SetColor(Color(255, 50, 40, 120 + (mCounter / 3 % 2) * 40));
                g->FillRect(x, y, SQ, SQ);
            }
        }
        for (int c = 0; c < 8; c++)
        {
            std::string aFile(1, static_cast<char>('a' + c));
            PvzpDrawString(g, aFile, BX + c * SQ + SQ / 2, BY + 8 * SQ + 2 + 0, FONT_BRIANNETOD12, Color(255, 235, 190), DS_ALIGN_CENTER);
        }
        for (int r = 0; r < 8; r++)
            PvzpDrawString(g, std::format("{}", 8 - r), BX - 14, BY + r * SQ + SQ / 2 + 5, FONT_BRIANNETOD12, Color(255, 235, 190), DS_ALIGN_CENTER);
        // pieces, top row first so lower ones overlap the ones behind
        for (int s = 0; s < 64; s++)
        {
            int v = mPos.mSq[s];
            if (v == 0)
                continue;
            float x = static_cast<float>(BX + Col(s) * SQ), y = static_cast<float>(BY + Row(s) * SQ);
            if (s == mAnimTo && mAnim > 0)
            {
                float f = static_cast<float>(mAnim) / ANIM_TICKS;
                x += (Col(mAnimFrom) - Col(s)) * SQ * f;
                y += (Row(mAnimFrom) - Row(s)) * SQ * f - std::sin(f * 3.14159f) * 14.0f;
            }
            DrawPiece(g, v, x, y);
        }
        // where the picked piece can go
        if (mSel >= 0)
            for (const ChessMove& m : mLegal)
                if (m.mFrom == mSel)
                {
                    int cx = BX + Col(m.mTo) * SQ + SQ / 2, cy = BY + Row(m.mTo) * SQ + SQ / 2;
                    bool aTake = mPos.mSq[m.mTo] != 0;
                    g->SetColor(aTake ? Color(255, 80, 60, 170) : Color(255, 255, 140, 170));
                    if (aTake)
                    {
                        int x = BX + Col(m.mTo) * SQ, y = BY + Row(m.mTo) * SQ;
                        for (int k = 0; k < 3; k++)
                            g->DrawRect(x + k, y + k, SQ - 1 - 2 * k, SQ - 1 - 2 * k);
                    }
                    else
                        g->FillRect(cx - 6, cy - 6, 12, 12);
                }
        // name of the piece under the mouse
        int aHover = SquareAt(mMouseX, mMouseY);
        if (aHover >= 0 && mPos.mSq[aHover] != 0)
            PvzpDrawString(g, PieceName(mPos.mSq[aHover]), BX + 4 * SQ, 26, FONT_BRIANNETOD16, Color(255, 255, 160), DS_ALIGN_CENTER);
        else if (mAuto)
            PvzpDrawString(g, std::format("Auto Chess: move {}", mMoves / 2 + 1), BX + 4 * SQ, 26, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
        else
            PvzpDrawString(g, "Click a plant, then where it goes.", BX + 4 * SQ, 26, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
    }

    void MouseMove(int x, int y) override
    {
        mMouseX = x;
        mMouseY = y;
    }

    void MouseDrag(int x, int y) override
    {
        mMouseX = x;
        mMouseY = y;
    }

    void MouseDown(int x, int y, int theBtnNum, int theClickCount) override
    {
        (void)theClickCount;
        mMouseX = x;
        mMouseY = y;
        if (theBtnNum != 0)
        {
            mSel = -1;
            return;
        }
        if (BackRect().Contains(x, y))
        {
            mApp->PlaySample(SOUND_TAP);
            Chess_Close(mApp);
            return;
        }
        if (NewRect().Contains(x, y))
        {
            mApp->PlaySample(SOUND_TAP);
            NewGame();
            return;
        }
        if (mAuto)   // v4.13: Auto Chess, no clicks on the board
        {
            if (FastRect().Contains(x, y))
            {
                mApp->PlaySample(SOUND_TAP);
                mFast = !mFast;
                return;
            }
            for (int i = 0; i < 3; i++)
            {
                if (PlantLevelRect(i).Contains(x, y))
                {
                    mApp->PlaySample(SOUND_TAP);
                    mPlantLevel = i;
                    return;
                }
                if (LevelRect(i).Contains(x, y))
                {
                    mApp->PlaySample(SOUND_TAP);
                    mLevel = i;
                    return;
                }
            }
            return;
        }
        if (UndoRect().Contains(x, y))
        {
            if (mHistory.empty())
            {
                mApp->PlaySample(SOUND_BUZZER);
                return;
            }
            mApp->PlaySample(SOUND_TAP);
            mPos = mHistory.back();
            mHistory.pop_back();
            mSel = -1;
            mResult = RESULT_PLAYING;
            mThink = 0;
            mAnim = 0;
            mLastFrom = mLastTo = mAnimTo = mAnimFrom = -1;
            LegalMoves(mPos, mLegal);
            return;
        }
        for (int i = 0; i < 3; i++)
            if (LevelRect(i).Contains(x, y))
            {
                mApp->PlaySample(SOUND_TAP);
                mLevel = i;
                return;
            }
        int s = SquareAt(x, y);
        if (s < 0 || mResult != RESULT_PLAYING || mPos.mSide < 0 || mAnim > 0)
            return;
        if (mSel >= 0 && IsTarget(s))
        {
            for (const ChessMove& m : mLegal)
                if (m.mFrom == mSel && m.mTo == s)
                {
                    mHistory.push_back(mPos);
                    DoMove(m);
                    break;
                }
            return;
        }
        if (mPos.mSq[s] > 0)
        {
            mSel = s == mSel ? -1 : s;
            mApp->PlaySample(SOUND_TAP);
        }
        else
            mSel = -1;
    }

    void KeyDown(KeyCode theKey) override
    {
        if (theKey == KeyCode::KEYCODE_ESCAPE)
            Chess_Close(mApp);
    }
};

static ChessWidget* gChess = nullptr;

bool Chess_IsOpen()
{
    return gChess != nullptr;
}

void Chess_Open(LawnApp* theApp, const int* thePieces, const std::string& theTitle, bool theAuto)
{
    if (gChess)
        return;
    gChess = new ChessWidget(theApp);
    if (theAuto)   // v4.13: Auto Chess
    {
        gChess->mAuto = true;
        gChess->mTitle = "AUTO CHESS";
        gChess->NewGame();
    }
    if (thePieces)   // v3.19: a CHESS map: 0..5 plants, 6..11 zombies (pawn..king), -1 = the usual one
    {
        for (int t = PAWN; t <= KING; t++)
        {
            int p = thePieces[t - 1], z = thePieces[6 + t - 1];
            if (p >= 0 && p < SeedType::NUM_SEEDS_IN_CHOOSER)
                gChess->mPlant[t] = static_cast<SeedType>(p);
            if (z >= 0 && z < ZombieType::NUM_ZOMBIE_TYPES)
                gChess->mZombie[t] = static_cast<ZombieType>(z);
        }
    }
    if (!theTitle.empty())
        gChess->mTitle = theTitle;
    gChess->Resize(0, 0, BOARD_WIDTH, BOARD_HEIGHT);
    theApp->mWidgetManager->AddWidget(gChess);
    theApp->mWidgetManager->BringToFront(gChess);
    theApp->mWidgetManager->SetFocus(gChess);
}

void Chess_Close(LawnApp* theApp)
{
    if (gChess == nullptr)
        return;
    ChessWidget* aChess = gChess;
    gChess = nullptr;
    theApp->mWidgetManager->RemoveWidget(aChess);
    theApp->SafeDeleteWidget(aChess);
    Cheats_FocusMoreMenu(theApp);
}
