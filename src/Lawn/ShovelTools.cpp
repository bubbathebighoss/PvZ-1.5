// PvZ 1.5 (v3.78, Bubba): the items (called shovel swap-outs until v5.71). See ShovelTools.h.
#include "ShovelTools.h"
#include "Gloves.h"   // PvZ 1.5 (v5.86)
#include "GloveShot.h"   // PvZ 1.5 (v5.90)
#include "GatlingTurret.h"
#include "TankMaw.h"
#include "ArmorTitans.h"   // PvZ 1.5 (v5.67)
#include "ArmorPumpkin.h"   // PvZ 1.5 (v5.45)
#include "JuggerNut.h"
#include "MelonCannon.h"
#include "NutTitans.h"
#include "ShroomTitans.h"   // PvZ 1.5 (v5.40)
#include "BroodShroom.h"
#include "TitanChomper.h"
#include "CocoonShroom.h"
#include "Gods.h"   // v4.01
#include "Badges.h"   // v5.89
#include "Board.h"
#include "Plant.h"
#include "Zombie.h"
#include "GridItem.h"
#include "Cheats.h"
#include "CursorObject.h"
#include "ModArt.h"
#include "Primal.h"
#include "PuffPack.h"   // v4.88: sold on this page too
#include "LightningReed.h"
#include "Football.h"
#include "Gladiantuar.h"
#include "PhantomKnight.h"
#include "Scarecrow.h"
#include "SandboxTiles.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/PvzpParticle.h"
#include "System/PlayerInfo.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include <algorithm>
#include <format>
#include <string>
#include <vector>

using namespace Sexy;

static const int TOOL_SLOT = 78;
static const int OWNED_SHIFT = 20;   // bits 20-23: Butter, Ladder, Lotus Pad, Glove owned
static const int PICK_SHIFT = 29;    // bits 29-31: the picked tool (0 = shovel)
static const int DELUXE_SLOT = 79;                    // v4.89: slot 78 has no bit left for the Deluxe Glove
static const uint32_t DELUXE_OWNED = 1u << 29;
static const int GLOVES_SLOT = 47;                    // v5.86: Separate, Exchange, Take, Heal owned, and the pick's 4th bit
static const int GLOVES_SHIFT = 23;
static const uint32_t PICK_HIGH = 1u << 27;
static const uint32_t SHOOT_OWNED = 1u << 28;         // v5.90: after the pick's bit
static const uint32_t ZOMBIE_GLOVE_OWNED = 1u << 29;  // v5.92
static uint32_t GloveBit(int theTool) { return theTool == SHOVEL_TOOL_ZOMBIE_GLOVE ? ZOMBIE_GLOVE_OWNED : theTool == SHOVEL_TOOL_SHOOT ? SHOOT_OWNED : 1u << (GLOVES_SHIFT + theTool - SHOVEL_TOOL_SEPARATE); }

// recharge in ticks after a use (guesses)
static const int kRecharge[NUM_SHOVEL_TOOLS] = { 0, 2000, 3000, 1500, 2000, 2000, 2000, 2000, 2000, 6000, 6000, 1500 };   // v3.79 (Bubba): the Glove 20 s (was 5); v5.87 (Bubba): Heal takes longer, 60 s (was 20)
static const int DELUXE_ZOMBIE_RECHARGE = 3000;   // v4.89: longer after moving a zombie (a guess)
static const char* const kNames[NUM_SHOVEL_TOOLS] = { "Shovel", "Butter", "Ladder", "Lotus Pad", "Glove", "Deluxe Glove", "Separate", "Exchange", "Take", "Heal", "Shoot", "Zombie Glove" };

static uint32_t gReadyAt[NUM_SHOVEL_TOOLS] = {};   // board mMainCounter when the tool is ready again
static int gLength[NUM_SHOVEL_TOOLS] = {};          // v4.01: how long this recharge is (longer after the Glove moves a god)
static PlantID gGlovePlant = PlantID::PLANTID_NULL;   // the plant the Glove is holding
static ZombieID gGloveZombie = ZombieID::ZOMBIEID_NULL;   // v4.89: the zombie the Deluxe Glove (v5.92: or the Zombie Glove) is holding

static int ToolOfItem(StoreItem theItem)
{
    switch (static_cast<int>(theItem))
    {
    case 96: return SHOVEL_TOOL_BUTTER;
    case 97: return SHOVEL_TOOL_LADDER;
    case 98: return SHOVEL_TOOL_LOTUS;
    case 99: return SHOVEL_TOOL_GLOVE;
    case 120: return SHOVEL_TOOL_DELUXE_GLOVE;
    case 121: case 122: case 123: case 124: case 125: case 126: return SHOVEL_TOOL_SEPARATE + theItem - 121;   // v5.86
    default: return -1;
    }
}

static uint32_t& Word(LawnApp* theApp) { return reinterpret_cast<uint32_t&>(theApp->mPlayerInfo->mPurchases[TOOL_SLOT]); }
static uint32_t& GlovesWord(LawnApp* theApp) { return reinterpret_cast<uint32_t&>(theApp->mPlayerInfo->mPurchases[GLOVES_SLOT]); }

static bool Owned(LawnApp* theApp, int theTool)
{
    if (theTool == SHOVEL_TOOL_SHOVEL)
        return true;
    if (theApp == nullptr || theApp->mPlayerInfo == nullptr || theTool <= 0 || theTool >= NUM_SHOVEL_TOOLS)
        return false;
    if (theTool == SHOVEL_TOOL_DELUXE_GLOVE)
        return (static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[DELUXE_SLOT]) & DELUXE_OWNED) != 0;
    if (theTool >= SHOVEL_TOOL_SEPARATE)
        return (GlovesWord(theApp) & GloveBit(theTool)) != 0;
    return (Word(theApp) >> (OWNED_SHIFT + theTool - 1)) & 1u;
}

bool ShovelTools_IsStoreItem(StoreItem theItem) { return ToolOfItem(theItem) >= 0 || theItem == STORE_ITEM_PUFF_PACK; }
bool ShovelTools_StoreOwned(LawnApp* theApp, StoreItem theItem)
{
    return theItem == STORE_ITEM_PUFF_PACK ? PuffPack_Owned(theApp) : Owned(theApp, ToolOfItem(theItem));
}

int ShovelTools_StoreCost(StoreItem theItem)
{
    if (theItem == STORE_ITEM_PUFF_PACK)
        return 1000;   // $10,000 (v4.88, a guess)
    switch (ToolOfItem(theItem))
    {
    case SHOVEL_TOOL_BUTTER: return 500;   // $5,000 (guesses)
    case SHOVEL_TOOL_LADDER: return 300;   // $3,000
    case SHOVEL_TOOL_LOTUS:  return 400;   // $4,000
    case SHOVEL_TOOL_GLOVE:  return 750;   // $7,500
    case SHOVEL_TOOL_DELUXE_GLOVE: return 1500;   // $15,000
    case SHOVEL_TOOL_SEPARATE: return 1000;   // $10,000 (v5.86, guesses too)
    case SHOVEL_TOOL_EXCHANGE: return 1000;   // $10,000
    case SHOVEL_TOOL_TAKE:   return 750;      // $7,500
    case SHOVEL_TOOL_HEAL:   return 1000;     // $10,000
    case SHOVEL_TOOL_SHOOT:  return 1500;     // $15,000 (v5.90, a guess)
    case SHOVEL_TOOL_ZOMBIE_GLOVE: return 1000;   // $10,000 (v5.92, a guess)
    default:                 return 0;
    }
}

void ShovelTools_StoreBought(LawnApp* theApp, StoreItem theItem)
{
    if (theItem == STORE_ITEM_PUFF_PACK && theApp->mPlayerInfo)
        PuffPack_Give(reinterpret_cast<uint32_t*>(&theApp->mPlayerInfo->mPurchases[0]));
    int aTool = ToolOfItem(theItem);
    if (aTool == SHOVEL_TOOL_DELUXE_GLOVE && theApp->mPlayerInfo)
        theApp->mPlayerInfo->mPurchases[DELUXE_SLOT] |= DELUXE_OWNED;
    else if (aTool >= SHOVEL_TOOL_SEPARATE && theApp->mPlayerInfo)
        GlovesWord(theApp) |= GloveBit(aTool);
    else if (aTool > 0 && theApp->mPlayerInfo)
        Word(theApp) |= 1u << (OWNED_SHIFT + aTool - 1);
}

void ShovelTools_FullUnlock(uint32_t* thePurchases)
{
    thePurchases[TOOL_SLOT] |= 15u << OWNED_SHIFT;
    thePurchases[DELUXE_SLOT] |= DELUXE_OWNED;
    thePurchases[GLOVES_SLOT] |= (15u << GLOVES_SHIFT) | SHOOT_OWNED | ZOMBIE_GLOVE_OWNED;   // v5.86, v5.90, v5.92
    PuffPack_Give(thePurchases);   // v4.88
}

const char* ShovelTools_StoreDaveText(StoreItem theItem)
{
    if (theItem == STORE_ITEM_PUFF_PACK)
        return "The PUFF-SHROOM PACK! Squeeze THREE tiny shrooms onto one tile! Puffs, Pults, mix 'em up! Even with a ZAPTAIL or two in there!";
    switch (ToolOfItem(theItem))
    {
    case SHOVEL_TOOL_BUTTER: return "BUTTER! Swap it in for your shovel, then click a zombie and he's STUCK! Pick it by clicking the shovel when you choose your plants!";
    case SHOVEL_TOOL_LADDER: return "A LADDER! Lean it on a plant and the zombies climb right over it! Not allowed in Endangered. That would be CHEATING!";
    case SHOVEL_TOOL_LOTUS:  return "A LOTUS PAD! A free Lily Pad on any water, it just needs a little time to grow back! Swap it in for your shovel!";
    case SHOVEL_TOOL_GLOVE:  return "A GLOVE! Pick up a plant and put it somewhere else! Click the shovel when you choose your plants to swap it in!";
    case SHOVEL_TOOL_DELUXE_GLOVE: return "The DELUXE GLOVE! It moves a whole tile of tiny shrooms or Zaptails at once! It even moves ZOMBIES! Don't ask what it smells like!";
    case SHOVEL_TOOL_SEPARATE: return "The SEPARATE glove! It pulls titans and upgraded plants apart, and you keep BOTH halves! I tried it on a sandwich! Now I have bread!";
    case SHOVEL_TOOL_EXCHANGE: return "The EXCHANGE glove! Click one plant, click another, and they SWAP PLACES! It's like musical chairs, but nobody gets eaten! Probably!";
    case SHOVEL_TOOL_TAKE:   return "The TAKE glove! It digs up a plant and gives you ALL your sun back! I don't do refunds, but this glove DOES!";
    case SHOVEL_TOOL_HEAL:   return "The HEAL glove! One pat and a chewed-up plant is as good as NEW! It doesn't work on tacos! I checked!";
    case SHOVEL_TOOL_SHOOT:  return "The SHOOT glove! Point it, click, and PEW! One BIG shot, all the way down the lane! A and D turn it around! Don't point it at Dave!";
    case SHOVEL_TOOL_ZOMBIE_GLOVE: return "The ZOMBIE GLOVE! Grab a zombie, plop him down somewhere else! He won't even say thank you! I tried it on the mailman! He wasn't a zombie!";
    default:                 return "";
    }
}

// ---- drawing ------------------------------------------------------------------------------
// one tool picture, its middle at (cx, cy), about theSize px big
// (theLeft: v5.90, the Shoot glove turned around)
static void DrawToolPicture(Graphics* g, int theTool, float cx, float cy, float theSize, bool theLeft = false)
{
    Graphics aG(*g);
    switch (theTool)
    {
    case SHOVEL_TOOL_BUTTER:
    {
        Image* aImg = ModArt_Get("butter");
        if (aImg)
        {
            float aScale = theSize / std::max(aImg->mWidth, aImg->mHeight);
            ModArt_DrawScaled(&aG, "butter", cx - aImg->mWidth * aScale / 2, cy - aImg->mHeight * aScale / 2, aScale);
        }
        else
        {
            aG.SetColor(Color(250, 225, 90));
            aG.FillRect(static_cast<int>(cx - theSize / 3), static_cast<int>(cy - theSize / 5), static_cast<int>(theSize * 2 / 3), static_cast<int>(theSize * 2 / 5));
        }
        break;
    }
    case SHOVEL_TOOL_LADDER:
    {
        Image* aImg = IMAGE_REANIM_ZOMBIE_LADDER_5;
        if (aImg)
        {
            float aScale = theSize / std::max(aImg->mWidth, aImg->mHeight);
            PvzpDrawImageScaledF(&aG, aImg, cx - aImg->mWidth * aScale / 2, cy - aImg->mHeight * aScale / 2, aScale, aScale);
        }
        else
        {
            aG.SetColor(Color(150, 100, 50));
            int x0 = static_cast<int>(cx - theSize / 4), x1 = static_cast<int>(cx + theSize / 4);
            int y0 = static_cast<int>(cy - theSize / 2), h = static_cast<int>(theSize);
            aG.FillRect(x0, y0, 3, h);
            aG.FillRect(x1, y0, 3, h);
            for (int k = 1; k < 5; k++)
                aG.FillRect(x0, y0 + h * k / 5, x1 - x0 + 3, 3);
        }
        break;
    }
    case SHOVEL_TOOL_LOTUS:
    {
        // a pink Lily Pad
        float aScale = theSize / 80.0f;
        aG.mTransX += cx - 40 * aScale;
        aG.mTransY += cy - 50 * aScale;
        aG.mScaleX = aScale;
        aG.mScaleY = aScale;
        aG.SetColorizeImages(true);
        aG.SetColor(Color(255, 170, 220));
        Plant::DrawSeedType(&aG, SeedType::SEED_LILYPAD, SeedType::SEED_NONE, DrawVariation::VARIATION_NORMAL, 0, 0);
        aG.SetColorizeImages(false);
        break;
    }
    case SHOVEL_TOOL_GLOVE:
    case SHOVEL_TOOL_DELUXE_GLOVE:
    case SHOVEL_TOOL_SEPARATE:
    case SHOVEL_TOOL_EXCHANGE:
    case SHOVEL_TOOL_TAKE:
    case SHOVEL_TOOL_HEAL:
    case SHOVEL_TOOL_SHOOT:
    case SHOVEL_TOOL_ZOMBIE_GLOVE:
    {
        // v5.86: Bubba's drawings (the Deluxe Glove's, Shoot's and the Zombie Glove's were made with AI); the Zen Garden's glove if they can't load
        static const char* const kArt[] = { "glove_move", "glove_deluxe", "glove_separate", "glove_exchange", "glove_take", "glove_heal", "glove_shoot", "glove_zombie" };
        const char* anArt = kArt[theTool - SHOVEL_TOOL_GLOVE];
        if (Image* aImg = ModArt_Get(anArt))
        {
            float aScale = theSize / std::max(aImg->mWidth, aImg->mHeight);
            float aX = cx - aImg->mWidth * aScale / 2, aY = cy - aImg->mHeight * aScale / 2;
            if (theLeft)
                aG.DrawImageMirror(aImg, Rect(static_cast<int>(aX), static_cast<int>(aY), static_cast<int>(aImg->mWidth * aScale), static_cast<int>(aImg->mHeight * aScale)),
                    Rect(0, 0, aImg->mWidth, aImg->mHeight));
            else
                ModArt_DrawScaled(&aG, anArt, aX, aY, aScale);
        }
        else if (Image* aZen = IMAGE_ZEN_GARDENGLOVE)
        {
            float aScale = theSize / std::max(aZen->mWidth, aZen->mHeight);
            PvzpDrawImageScaledF(&aG, aZen, cx - aZen->mWidth * aScale / 2, cy - aZen->mHeight * aScale / 2, aScale, aScale);
        }
        break;
    }
    default:
        if (IMAGE_SHOVEL)
        {
            float aScale = theSize / std::max(IMAGE_SHOVEL->mWidth, IMAGE_SHOVEL->mHeight);
            PvzpDrawImageScaledF(&aG, IMAGE_SHOVEL, cx - IMAGE_SHOVEL->mWidth * aScale / 2, cy - IMAGE_SHOVEL->mHeight * aScale / 2, aScale, aScale);
        }
        break;
    }
}

void ShovelTools_DrawStoreIcon(Graphics* g, StoreItem theItem, int x, int y)
{
    if (theItem == STORE_ITEM_PUFF_PACK)
    {
        // v4.88: three Puff-shrooms, the front one last
        static const float kX[3] = { 14.0f, -14.0f, 0.0f }, kY[3] = { -7.0f, -7.0f, 6.0f };
        for (int i = 0; i < 3; i++)
        {
            Graphics aG(*g);
            aG.mTransX += x + 28.0f + kX[i] - 40.0f * 0.8f;
            aG.mTransY += y + 32.0f + kY[i] - 58.0f * 0.8f;
            aG.mScaleX = aG.mScaleY = 0.8f;
            Plant::DrawSeedType(&aG, SeedType::SEED_PUFFSHROOM, SeedType::SEED_NONE, DrawVariation::VARIATION_NORMAL, 0, 0);
        }
        return;
    }
    int aTool = ToolOfItem(theItem);
    if (aTool > 0)
        DrawToolPicture(g, aTool, x + 28.0f, y + 32.0f, 56.0f);   // spot is a guess
}

// ---- the Almanac's ITEMS tab (v5.71, Bubba) --------------------------------------------------------
bool ShovelTools_Owned(LawnApp* theApp, int theTool) { return Owned(theApp, theTool); }

void ShovelTools_DrawPicture(Graphics* g, int theTool, float cx, float cy, float theSize) { DrawToolPicture(g, theTool, cx, cy, theSize); }

std::string ShovelTools_AlmanacCost(int theTool)
{
    for (StoreItem anItem : { STORE_ITEM_TOOL_BUTTER, STORE_ITEM_TOOL_LADDER, STORE_ITEM_TOOL_LOTUS, STORE_ITEM_TOOL_GLOVE, STORE_ITEM_TOOL_DELUXE_GLOVE,
        STORE_ITEM_TOOL_SEPARATE, STORE_ITEM_TOOL_EXCHANGE, STORE_ITEM_TOOL_TAKE, STORE_ITEM_TOOL_HEAL, STORE_ITEM_TOOL_SHOOT, STORE_ITEM_TOOL_ZOMBIE_GLOVE })
        if (ToolOfItem(anItem) == theTool)
        {
            int aDollars = ShovelTools_StoreCost(anItem) * 10;
            return std::format("${},{:03}", aDollars / 1000, aDollars % 1000);
        }
    return "free";
}

std::string ShovelTools_AlmanacRecharge(int theTool)
{
    int aTicks = theTool >= 0 && theTool < NUM_SHOVEL_TOOLS ? kRecharge[theTool] : 0;
    return aTicks > 0 ? std::format("{} seconds", aTicks / 100) : "none";
}

const char* ShovelTools_AlmanacText(int theTool)
{
    switch (theTool)
    {
    case SHOVEL_TOOL_SHOVEL:
        return "The Shovel digs up a plant you don't want anymore.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} click it, then click a plant\n"
               "{KEYWORD}Special:{STAT} the only thing that cuts vines\n"
               "{SHORTLINE}\n"
               "{FLAVOR}The Shovel says it isn't jealous of the other items. It brings this up a lot.";
    case SHOVEL_TOOL_BUTTER:
        return "Butter stops one zombie right where he is.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} click a zombie\n"
               "{KEYWORD}Special:{STAT} he can't move or bite for a few seconds\n"
               "{KEYWORD}Weakness:{STAT} doesn't stick to bosses or hypnotized zombies\n{SHORTLINE}\n"
               "{FLAVOR}The Kernel-pult wants to know who has been in his fridge.";
    case SHOVEL_TOOL_LADDER:
        return "The Ladder lets zombies climb right over a plant.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} click a plant\n"
               "{KEYWORD}Special:{STAT} zombies climb over that plant and don't eat it\n"
               "{KEYWORD}Weakness:{STAT} not allowed in Endangered\n{SHORTLINE}\n"
               "{FLAVOR}\"Has anybody seen my ladder?\" asks the Ladder Zombie. Nobody says anything.";
    case SHOVEL_TOOL_LOTUS:
        return "The Lotus Pad gives you a free Lily Pad.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} click a tile where a Lily Pad can go\n"
               "{KEYWORD}Special:{STAT} costs no sun and no seed slot\n{SHORTLINE}\n"
               "{FLAVOR}It's just like a Lily Pad, but free. The Lily Pad doesn't see what the big deal is.";
    case SHOVEL_TOOL_GLOVE:
        return "The Glove moves a plant to another tile.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} click a plant, then click a tile\n"
               "{KEYWORD}Special:{STAT} works on titans, and a titan dropped on the right one fuses with him\n"
               "{KEYWORD}Hypnotized:{STAT} moves hypnotized zombies too\n"
               "{KEYWORD}Weakness:{STAT} can't move a Cob Cannon, and takes longer to recharge after a god\n{SHORTLINE}\n"
               "{FLAVOR}It came from the Zen Garden to see the world. So far it has seen one lawn.";
    case SHOVEL_TOOL_DELUXE_GLOVE:
        return "The Deluxe Glove moves whole tiles of tiny shrooms or Zaptails, and even zombies.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} click a plant or a zombie, then click a tile\n"
               "{KEYWORD}Special:{STAT} takes all the tiny shrooms or Zaptails on a tile at once\n"
               "{KEYWORD}Zombies:{STAT} takes 30 seconds to recharge after one\n"
               "{KEYWORD}Weakness:{STAT} can't move bosses, and only swimmers can go in the water\n{SHORTLINE}\n"
               "{FLAVOR}It has touched a lot of zombies. Please don't shake hands with it.";
    case SHOVEL_TOOL_SEPARATE:
        return "Separate takes titans and upgraded plants apart.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} click a titan or an upgraded plant\n"
               "{KEYWORD}Upgrades:{STAT} the plant you put it on stays, and you get the upgrade's seed packet back\n"
               "{KEYWORD}Titans:{STAT} one half stays and the other comes back as a seed packet\n"
               "{KEYWORD}Special:{STAT} a titan that isn't fused turns back into the plants he was made of\n{SHORTLINE}\n"
               "{FLAVOR}Separate is great at ending arguments. It is even better at starting them.";
    case SHOVEL_TOOL_EXCHANGE:
        return "Exchange makes two plants swap places.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} click a plant, then click another plant\n"
               "{KEYWORD}Special:{STAT} works on titans: they swap with whatever is on 2 tiles\n"
               "{KEYWORD}Weakness:{STAT} both plants must be able to grow in their new spot, and Pumpkins only swap with Pumpkins\n{SHORTLINE}\n"
               "{FLAVOR}The Potato Mine liked it better in the back. Nobody asked him.";
    case SHOVEL_TOOL_TAKE:
        return "Take digs up a plant and refunds it.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} click a plant\n"
               "{KEYWORD}Special:{STAT} you get back all the sun it cost, with everything that went into it\n"
               "{KEYWORD}Seed packet:{STAT} it is done recharging right away, so you can plant it again\n"
               "{KEYWORD}No sun:{STAT} in levels with a conveyor belt or vases you get the seed packets back\n{SHORTLINE}\n"
               "{FLAVOR}No receipt needed. Take never asks why, either.";
    case SHOVEL_TOOL_HEAL:
        return "Heal brings plants back to full health.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} click a hurt plant\n"
               "{KEYWORD}Special:{STAT} heals everybody on that tile, the Pumpkin too\n{SHORTLINE}\n"
               "{FLAVOR}Heal went to medical school for eight years. It mostly learned to pat things.";
    case SHOVEL_TOOL_SHOOT:
        return "Shoot fires one powerful shot down a lane.\n{SHORTLINE}\n"
               "{KEYWORD}Damage:{STAT} 1800 to every zombie in the way, as much as a Cherry Bomb\n"
               "{KEYWORD}Usage:{STAT} hold it over a lane and click. The shot starts at the glove\n"
#ifdef __ANDROID__
               "{KEYWORD}Special:{STAT} a two-finger tap turns it around\n"
#else
               "{KEYWORD}Special:{STAT} A turns it left, D turns it right\n"
#endif
               "{KEYWORD}Weakness:{STAT} goes over anybody underground\n{SHORTLINE}\n"
               "{FLAVOR}Shoot blows on its finger after every shot. It has no mouth. Nobody knows how.";
    case SHOVEL_TOOL_ZOMBIE_GLOVE:
        return "The Zombie Glove moves a zombie to another tile.\n{SHORTLINE}\n"
               "{KEYWORD}Usage:{STAT} click a zombie, then click a tile\n"
               "{KEYWORD}Special:{STAT} recharges twice as fast as the Deluxe Glove does after a zombie\n"
               "{KEYWORD}Hypnotized:{STAT} moves hypnotized plants too\n"
               "{KEYWORD}Weakness:{STAT} can't move other plants or bosses, and only swimmers can go in the water\n{SHORTLINE}\n"
               "{FLAVOR}Is it a glove for zombies, or a glove made of one? The Zombie Glove would rather not say.";
    default:
        return "";
    }
}

// ---- the pick ---------------------------------------------------------------------------------
bool ShovelTools_AnyOwned(LawnApp* theApp)
{
    for (int i = 1; i < NUM_SHOVEL_TOOLS; i++)
        if (Owned(theApp, i))
            return true;
    return false;
}

int ShovelTools_Selected(LawnApp* theApp)
{
    if (theApp == nullptr || theApp->mPlayerInfo == nullptr)
        return SHOVEL_TOOL_SHOVEL;
    int aPick = static_cast<int>((Word(theApp) >> PICK_SHIFT) & 7u) | ((GlovesWord(theApp) & PICK_HIGH) ? 8 : 0);   // v5.86: 10 items don't fit in 3 bits
    return aPick < NUM_SHOVEL_TOOLS && Owned(theApp, aPick) ? aPick : SHOVEL_TOOL_SHOVEL;
}

static void SetSelected(LawnApp* theApp, int theTool)
{
    Word(theApp) = (Word(theApp) & ~(7u << PICK_SHIFT)) | ((static_cast<uint32_t>(theTool) & 7u) << PICK_SHIFT);
    GlovesWord(theApp) = (GlovesWord(theApp) & ~PICK_HIGH) | (theTool & 8 ? PICK_HIGH : 0u);
}

const char* ShovelTools_Name(int theTool)
{
    return theTool >= 0 && theTool < NUM_SHOVEL_TOOLS ? kNames[theTool] : "";
}

// ---- the seed chooser's button ---------------------------------------------------------------------
// drawn where the shovel sits during the level (right of the seed bank)
// v3.80 (Bubba: "its just not there"): inside the seed picker's bottom area, above the Almanac button (a guess)
static Rect ChooserRect(Board*) { return Rect(568, 488, IMAGE_SHOVELBANK ? IMAGE_SHOVELBANK->mWidth : 70, IMAGE_SHOVELBANK ? IMAGE_SHOVELBANK->mHeight : 72); }

void ShovelTools_DrawChooser(Board* theBoard, Graphics* g, int theMouseX, int theMouseY)
{
    LawnApp* aApp = theBoard ? theBoard->mApp : nullptr;
    if (aApp == nullptr || IMAGE_SHOVELBANK == nullptr)
        return;
    Rect r = ChooserRect(theBoard);   // v3.80: always shown, so it's clear where the items go
    g->DrawImage(IMAGE_SHOVELBANK, r.mX, r.mY);
    int aTool = ShovelTools_Selected(aApp);
    if (aTool == SHOVEL_TOOL_SHOVEL)
        g->DrawImage(IMAGE_SHOVEL, r.mX - 7, r.mY - 3);
    else
        DrawToolPicture(g, aTool, r.mX + r.mWidth / 2.0f, r.mY + r.mHeight / 2.0f, r.mHeight * 0.85f);
    if (r.Contains(theMouseX, theMouseY))
    {
        g->SetColor(Color(255, 255, 255, 60));
        g->FillRect(r);
    }
    // the name and a hint beside it (spot is a guess)
    g->SetColor(Color(0, 0, 0, 150));
    g->FillRect(r.mX + r.mWidth + 2, r.mY + 14, 150, 44);
    PvzpDrawString(g, ShovelTools_Name(aTool), r.mX + r.mWidth + 8, r.mY + 32, FONT_BRIANNETOD16, Color(255, 240, 150), DS_ALIGN_LEFT);
    PvzpDrawString(g, ShovelTools_AnyOwned(aApp) ? "click to swap items" : "buy items in the shop", r.mX + r.mWidth + 8, r.mY + 50, FONT_BRIANNETOD12, Color(230, 230, 230), DS_ALIGN_LEFT);
}

static int Cycle(LawnApp* theApp)
{
    int aTool = ShovelTools_Selected(theApp);
    do
        aTool = (aTool + 1) % NUM_SHOVEL_TOOLS;
    while (!Owned(theApp, aTool));
    SetSelected(theApp, aTool);
    theApp->PlayFoley(FoleyType::FOLEY_SHOVEL);
    return aTool;
}

bool ShovelTools_ChooserClick(Board* theBoard, int x, int y)
{
    LawnApp* aApp = theBoard ? theBoard->mApp : nullptr;
    if (aApp == nullptr || !ChooserRect(theBoard).Contains(x, y))
        return false;
    if (!ShovelTools_AnyOwned(aApp))
    {
        aApp->PlaySample(SOUND_BUZZER);   // nothing to swap to yet: the TOOLS page of Crazy Dave's shop
        return true;
    }
    Cycle(aApp);
    return true;
}

// v3.79 (Bubba: "in boss rush and most proably more the shove swaps dont show"): right-clicking the shovel's slot during
// a level swaps too, so it works in modes with no seed chooser (Sandbox, conveyor levels, ...)
bool ShovelTools_BoardRightClick(Board* theBoard, int x, int y)
{
    LawnApp* aApp = theBoard ? theBoard->mApp : nullptr;
    if (aApp == nullptr || !theBoard->mShowShovel || !ShovelTools_AnyOwned(aApp) || !theBoard->GetShovelButtonRect().Contains(x, y) ||
        aApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN || aApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM)
        return false;
    if (theBoard->mCursorObject->mCursorType == CursorType::CURSOR_TYPE_SHOVEL)
        theBoard->ClearCursor();
    int aTool = Cycle(aApp);
    theBoard->DisplayAdvice(std::format("{} (right-click the shovel to swap)", ShovelTools_Name(aTool)), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    return true;
}

// ---- on the lawn ------------------------------------------------------------------------------
void ShovelTools_Reset()
{
    for (uint32_t& r : gReadyAt)
        r = 0;
    gGlovePlant = PlantID::PLANTID_NULL;
    gGloveZombie = ZombieID::ZOMBIEID_NULL;
    GloveShot_Reset();   // v5.90
}

void ShovelTools_CursorCleared()
{
    gGlovePlant = PlantID::PLANTID_NULL;
    gGloveZombie = ZombieID::ZOMBIEID_NULL;
}

static int MiddleX(Zombie* theZombie);
static std::vector<Plant*> TakenWith(Board* theBoard, Plant* thePlant, int theTool);

static int ToolHere(Board* theBoard)
{
    if (theBoard == nullptr || theBoard->mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN ||
        theBoard->mApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM)
        return SHOVEL_TOOL_SHOVEL;
    return ShovelTools_Selected(theBoard->mApp);
}

static uint32_t TicksLeft(Board* theBoard, int theTool)
{
    uint32_t aNow = theBoard->mMainCounter;
    if (gReadyAt[theTool] > aNow + 100000)
        gReadyAt[theTool] = 0;   // left over from another board
    return gReadyAt[theTool] > aNow ? gReadyAt[theTool] - aNow : 0;
}

bool ShovelTools_Recharging(Board* theBoard)
{
    int aTool = ToolHere(theBoard);
    return TicksLeft(theBoard, aTool) > 0;   // v5.10: the plain Shovel too, after it cuts a vine
}

static void DrawRecharge(Board* theBoard, Graphics* g, int theTool, int x, int y)
{
    uint32_t aLeft = TicksLeft(theBoard, theTool);
    if (aLeft == 0)
        return;
    // gray cover going down as it recharges, like a seed packet
    int w = IMAGE_SHOVELBANK ? IMAGE_SHOVELBANK->mWidth : 70;
    int h = IMAGE_SHOVELBANK ? IMAGE_SHOVELBANK->mHeight : 72;
    int aCover = static_cast<int>(h * static_cast<float>(aLeft) / std::max(1, gLength[theTool] > 0 ? gLength[theTool] : kRecharge[theTool]));
    g->SetColor(Color(0, 0, 0, 128));
    g->FillRect(x + 4, y + 4, w - 8, std::clamp(aCover, 0, h - 8));
}

bool ShovelTools_DrawBankTool(Board* theBoard, Graphics* g, int x, int y, bool theInCursor)
{
    int aTool = ToolHere(theBoard);
    if (aTool == SHOVEL_TOOL_SHOVEL)
        return false;
    if (theInCursor)
        return true;   // the bank is empty while it's in your hand
    int w = IMAGE_SHOVELBANK ? IMAGE_SHOVELBANK->mWidth : 70;
    int h = IMAGE_SHOVELBANK ? IMAGE_SHOVELBANK->mHeight : 72;
    DrawToolPicture(g, aTool, x + w / 2.0f, y + h / 2.0f, h * 0.85f, aTool == SHOVEL_TOOL_SHOOT && GloveShot_Left());
    DrawRecharge(theBoard, g, aTool, x, y);
    return true;
}

void ShovelTools_DrawShovelRecharge(Board* theBoard, Graphics* g, int x, int y)
{
    DrawRecharge(theBoard, g, SHOVEL_TOOL_SHOVEL, x, y);
}

bool ShovelTools_IsPlainShovel(Board* theBoard) { return ToolHere(theBoard) == SHOVEL_TOOL_SHOVEL; }

bool ShovelTools_DrawCursor(Board* theBoard, Graphics* g)
{
    int aTool = ToolHere(theBoard);
    if (aTool == SHOVEL_TOOL_SHOVEL)
        return false;
    if ((aTool == SHOVEL_TOOL_GLOVE || aTool == SHOVEL_TOOL_DELUXE_GLOVE || aTool == SHOVEL_TOOL_EXCHANGE || aTool == SHOVEL_TOOL_ZOMBIE_GLOVE) && gGlovePlant != PlantID::PLANTID_NULL)
    {
        Plant* aPlant = theBoard->mPlants.DataArrayTryToGet(static_cast<unsigned int>(gGlovePlant));
        if (aPlant && !aPlant->mDead)
        {
            for (Plant* aTaken : TakenWith(theBoard, aPlant, aTool))
            {
                Graphics aG(*g);
                float aX = -15.0f + aTaken->mPackX, aY = -10.0f + aTaken->mPackY;
                if (Zaptail_Is(aTaken) && ModArt_Get(Zaptail_Art(aTaken)))
                {
                    ModArt_Draw(&aG, Zaptail_Art(aTaken), aX, aY);   // v4.89: as many as there are
                    continue;
                }
                // v4.89: a plant built on another one (a Pult-shroom...) shows as itself
                bool aBuiltOn = aTaken->mMegaFusion != SeedType::SEED_NONE && Primal_BaseSeed(aTaken->mMegaFusion) == aTaken->mSeedType;
                aG.SetColorizeImages(true);
                aG.SetColor(Color(255, 255, 255, 170));
                Plant::DrawSeedType(&aG, aBuiltOn ? aTaken->mMegaFusion : aTaken->mSeedType, aTaken->mImitaterType, DrawVariation::VARIATION_NORMAL, aX, aY);
                aG.SetColorizeImages(false);
            }
        }
    }
    if (gGloveZombie != ZombieID::ZOMBIEID_NULL)
    {
        // v4.89: he hangs from the Glove (he keeps walking until he's put down)
        Zombie* aZombie = theBoard->ZombieTryToGet(gGloveZombie);
        if (aZombie && !aZombie->mDead && !aZombie->IsDeadOrDying())
        {
            Graphics aG(*g);
            aG.Translate(25 - (MiddleX(aZombie) - aZombie->mX), 15);   // spot is a guess
            aZombie->Draw(&aG);
        }
    }
    if (aTool == SHOVEL_TOOL_SHOOT)
        DrawToolPicture(g, aTool, 25.0f, 38.0f, 72.0f, GloveShot_Left());   // v5.90: right on the mouse, so you see where he aims
    else
        DrawToolPicture(g, aTool, 45.0f, 10.0f, 60.0f);   // spot is a guess
    return true;
}

const char* ShovelTools_ToolTip(Board* theBoard)
{
    switch (ToolHere(theBoard))
    {
    case SHOVEL_TOOL_BUTTER: return "Butter: click a zombie (right-click to swap)";
    case SHOVEL_TOOL_LADDER: return "Ladder: click a plant (right-click to swap)";
    case SHOVEL_TOOL_LOTUS:  return "Lotus Pad: free Lily Pad (right-click to swap)";
    case SHOVEL_TOOL_GLOVE:  return "Glove: move a plant (right-click to swap)";
    case SHOVEL_TOOL_DELUXE_GLOVE: return "Deluxe Glove: move plants or a zombie (right-click to swap)";
    case SHOVEL_TOOL_SEPARATE: return "Separate: take a titan or upgrade apart (right-click to swap)";
    case SHOVEL_TOOL_EXCHANGE: return "Exchange: two plants swap places (right-click to swap)";
    case SHOVEL_TOOL_TAKE:   return "Take: refund a plant (right-click to swap)";
    case SHOVEL_TOOL_HEAL:   return "Heal: heal a plant (right-click to swap)";
    case SHOVEL_TOOL_SHOOT:  return "Shoot: a big shot down a lane, A and D turn it (right-click to swap)";
    case SHOVEL_TOOL_ZOMBIE_GLOVE: return "Zombie Glove: move a zombie (right-click to swap)";
    default:                 return ShovelTools_AnyOwned(theBoard ? theBoard->mApp : nullptr) ? "Shovel (right-click to swap)" : nullptr;
    }
}

static void Hint(Board* theBoard, const char* theText)
{
    theBoard->DisplayAdvice(theText, MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    theBoard->mApp->PlaySample(SOUND_BUZZER);
}

static void Used(Board* theBoard, int theTool, int theLength = -1)
{
    if (Cheats_IsSandbox())
        theLength = 0;   // PvZ 1.5 (v5.79, Bubba): items don't recharge in Sandbox
    else if (theTool >= SHOVEL_TOOL_GLOVE && theTool <= SHOVEL_TOOL_ZOMBIE_GLOVE)   // PvZ 1.5 (v5.89, Bubba): the Glover achievement
    {
        constexpr uint32_t ALL_GLOVES = ((1u << (SHOVEL_TOOL_ZOMBIE_GLOVE - SHOVEL_TOOL_GLOVE + 1)) - 1) * BOARD_GLOVE_FIRST;
        theBoard->mModFlags |= static_cast<uint32_t>(BOARD_GLOVE_FIRST) << (theTool - SHOVEL_TOOL_GLOVE);
        if ((theBoard->mModFlags & ALL_GLOVES) == ALL_GLOVES)
            Badges_Give(theBoard->mApp, BADGE_GLOVER);
    }
    gLength[theTool] = theLength >= 0 ? theLength : kRecharge[theTool];
    gReadyAt[theTool] = theBoard->mMainCounter + gLength[theTool];
    theBoard->ClearCursor();
}

void ShovelTools_UsedShovel(Board* theBoard, int theTicks)
{
    Used(theBoard, SHOVEL_TOOL_SHOVEL, theTicks);
}

static bool IsBoss(Zombie* z)
{
    return z->mZombieType == ZombieType::ZOMBIE_BOSS || z->mGladiantuar != 0 || z->mPoseidon >= 3 || z->mFootball == FB_MECH;
}

// the seed to check a moved plant's new tile with
static SeedType PlantedAs(Plant* thePlant)
{
    if (thePlant->mCocoon)
        return SeedType::SEED_COCOON_SHROOM;   // v4.77: he can go wherever he can turn into something
    if (thePlant->mMegaGatling)
        return SeedType::SEED_MEGA_GATLING;
    switch (thePlant->mMegaFusion)   // v5.86: these only go on another plant
    {
    case SeedType::SEED_CHRONO_PEA:    return SeedType::SEED_PEASHOOTER;
    case SeedType::SEED_LUMOS_PEA:     return SeedType::SEED_SPLITPEA;
    case SeedType::SEED_JACK_UMBRELLA: return SeedType::SEED_UMBRELLA;
    default: break;
    }
    if (thePlant->mMegaFusion != SeedType::SEED_NONE && Primal_BaseSeed(thePlant->mMegaFusion) == thePlant->mSeedType)
        return thePlant->mMegaFusion;
    switch (thePlant->mSeedType)
    {
    case SeedType::SEED_GATLINGPEA:    return SeedType::SEED_REPEATER;   // an upgrade on an empty tile: check it like what it grew from
    case SeedType::SEED_WINTERMELON:   return SeedType::SEED_MELONPULT;
    case SeedType::SEED_TWINSUNFLOWER: return SeedType::SEED_SUNFLOWER;
    case SeedType::SEED_SPIKEROCK:     return SeedType::SEED_SPIKEWEED;
    case SeedType::SEED_GOLD_MAGNET:   return SeedType::SEED_MAGNETSHROOM;
    case SeedType::SEED_GLOOMSHROOM:   return SeedType::SEED_FUMESHROOM;
    case SeedType::SEED_COLDSLAW_PULT:
    case SeedType::SEED_MACADAMIA:     return SeedType::SEED_WALLNUT;
    default:                           return thePlant->mSeedType;
    }
}

// returns the plant that stands there now: a Cocoon-shroom adapts to his new tile (v4.77)
static Plant* MovePlant(Board* theBoard, Plant* thePlant, int theCol, int theRow)
{
    if (Plant* aNew = Cocoon_Moved(theBoard, thePlant, theCol, theRow))
        return aNew;
    int aPosX = theBoard->GridToPixelX(theCol, theRow);
    int aPosY = theBoard->GridToPixelY(theCol, theRow);
    float aDeltaX = static_cast<float>(aPosX - thePlant->mX), aDeltaY = static_cast<float>(aPosY - thePlant->mY);
    thePlant->mX = aPosX;
    thePlant->mY = aPosY;
    thePlant->mPitDrop = 0;   // v5.44: SandboxTiles.cpp puts him in the middle of a Concrete Pit
    PuffPack_ResetSpot(thePlant);   // v4.88
    thePlant->mPlantCol = theCol;
    thePlant->mRow = theRow;
    thePlant->mRenderOrder = thePlant->CalcRenderOrder();
    PvzpParticleSystem* aParticle = theBoard->mApp->ParticleTryToGet(thePlant->mParticleID);
    if (aParticle && aParticle->mEmitterList.mSize)
    {
        PvzpParticleEmitter* aEmitter = aParticle->mParticleHolder->mEmitters.DataArrayGet(static_cast<unsigned int>(aParticle->mEmitterList.GetHead()->mValue));
        aParticle->SystemMove(aEmitter->mSystemCenter.x + aDeltaX, aEmitter->mSystemCenter.y + aDeltaY);
    }
    return thePlant;
}

// v4.89 (Bubba): the Deluxe Glove takes everything that shares the tile. All of it goes, or nothing does
static bool MovePack(Board* theBoard, const std::vector<Plant*>& thePack, int theCol, int theRow, int theTool)
{
    int aTiny = 0, aZaptails = 0;
    std::vector<Plant*> aAll = PuffPack_Members(theBoard, theCol, theRow);
    aAll.insert(aAll.end(), thePack.begin(), thePack.end());
    for (Plant* aPlant : aAll)
    {
        if (TinyShroom_Is(aPlant))
            aTiny++;
        else
            aZaptails += aPlant->mZaptails;
    }
    for (Plant* aPlant : thePack)
    {
        ArmorTitans_SetMoving(aPlant);   // v5.77: he keeps his skin, OG or not
        PlantingReason aReason = theBoard->CanPlantAt(theCol, theRow, PlantedAs(aPlant));
        ArmorTitans_SetMoving(nullptr);
        if (aReason != PlantingReason::PLANTING_OK)
        {
            Hint(theBoard, "They can't go there");
            return true;
        }
    }
    if (aTiny + aZaptails > PUFF_PACK_MAX)   // (v4.91: 2 Zaptails and a tiny shroom too)
    {
        Hint(theBoard, "They don't all fit there");
        return true;
    }
    Plant* aLast = nullptr;
    for (Plant* aPlant : thePack)
        aLast = MovePlant(theBoard, aPlant, theCol, theRow);
    theBoard->DoPlantingEffects(theCol, theRow, aLast);
    Used(theBoard, theTool);
    return true;
}

// what the glove takes: thePlant, and with the Deluxe Glove whatever shares its tile
static std::vector<Plant*> TakenWith(Board* theBoard, Plant* thePlant, int theTool)
{
    if ((theTool == SHOVEL_TOOL_DELUXE_GLOVE || theTool == SHOVEL_TOOL_EXCHANGE) && PuffPack_IsMember(thePlant))
        return PuffPack_Members(theBoard, thePlant->mPlantCol, thePlant->mRow);
    return { thePlant };
}

static bool RealCob(const Plant* thePlant)   // not a titan, nor a Cryo or Pyro Cannon
{
    return thePlant->mSeedType == SeedType::SEED_COBCANNON && !Titan_IsSeed(thePlant->mMegaFusion);
}

static bool TwoTiles(const Plant* thePlant)   // v5.24: the wide ones the Glove can move
{
    return RealCob(thePlant) || Titan_IsSeed(thePlant->mMegaFusion);   // v5.52: every titan (v5.41) and the Armor Pumpkin (v5.45)
}

static bool GloveMouseDown(Board* theBoard, int x, int y, int theTool)
{
    LawnApp* aApp = theBoard->mApp;
    Plant* aHeld = gGlovePlant != PlantID::PLANTID_NULL ? theBoard->mPlants.DataArrayTryToGet(static_cast<unsigned int>(gGlovePlant)) : nullptr;
    if (aHeld && aHeld->mDead)
        aHeld = nullptr;
    if (aHeld == nullptr)
    {
        // first click: pick a plant up
        gGlovePlant = PlantID::PLANTID_NULL;
        Plant* aPlant = theBoard->ToolHitTest(x, y);
        if (aPlant == nullptr)
        {
            theBoard->ClearCursor();
            aApp->PlayFoley(FoleyType::FOLEY_DROP);
            return true;
        }
        if (theTool != SHOVEL_TOOL_DELUXE_GLOVE && (RealCob(aPlant) || Titan_IsGolden(aPlant->mMegaFusion)))
        {
            Hint(theBoard, "Only the Deluxe Glove can move that one");   // v5.96 (Bubba)
            return true;
        }
        if (aPlant->NotOnGround())   // v5.24 (Bubba): the Titan Chomper Maw moves, even in the middle of a bite; v5.41 (Bubba): every titan does
        {
            Hint(theBoard, "The Glove can't move that one");
            return true;
        }
        PlantsOnLawn aOn;
        theBoard->GetPlantsOnLawn(aPlant->mPlantCol, aPlant->mRow, &aOn);
        if ((aPlant == aOn.mUnderPlant || aPlant == aOn.mUnderPlant2) && (aOn.mNormalPlant || aOn.mPumpkinPlant || aOn.mFlyingPlant))
        {
            Hint(theBoard, "Move the plant on top of it first");
            return true;
        }
        gGlovePlant = static_cast<PlantID>(theBoard->mPlants.DataArrayGetID(aPlant));
        aApp->PlayFoley(FoleyType::FOLEY_FLOOP);
        return true;
    }
    // second click: put it down
    if (Primal_KrakenFuse(theBoard, aHeld, x, y))
    {
        Used(theBoard, theTool);   // v3.79 (Bubba): a Kraken-shroom dropped on a Scylla boosts her
        return true;
    }
    int aCol = theBoard->PlantingPixelToGridX(x, y, aHeld->mSeedType);
    int aRow = theBoard->PlantingPixelToGridY(x, y, aHeld->mSeedType);
    if (aCol < 0 || aRow < 0 || (aCol == aHeld->mPlantCol && aRow == aHeld->mRow))
    {
        theBoard->ClearCursor();   // dropped back where it was
        aApp->PlayFoley(FoleyType::FOLEY_DROP);
        return true;
    }
    if (Plant* aMaw = TankMaw_Target(theBoard, aCol, aRow, PlantedAs(aHeld)); aMaw && !aHeld->mSandboxHypno)
    {
        aHeld->Die();   // v5.41: a turret dropped on a Titan Chomper Maw, or the other way around
        TankMaw_Make(aMaw);
        Used(theBoard, theTool);
        return true;
    }
    if (Plant* aHalf = NutTitans_Target(theBoard, aCol, aRow, PlantedAs(aHeld)); aHalf && !aHeld->mSandboxHypno)
    {
        // v5.38: a titan dropped on the one he fuses with
        SeedType aSeed = PlantedAs(aHeld);
        bool anAwake = BroodShroom_Is(aHeld) && !aHeld->mIsAsleep;   // v5.39
        aHeld->Die();
        NutTitans_Make(aHalf, aSeed, anAwake);
        Used(theBoard, theTool);
        return true;
    }
    if (Plant* aHalf = ShroomTitans_Target(theBoard, aCol, aRow, PlantedAs(aHeld)); aHalf && !aHeld->mSandboxHypno)
    {
        SeedType aSeed = PlantedAs(aHeld);   // v5.40
        bool anAwake = BroodShroom_Is(aHeld) && !aHeld->mIsAsleep;
        aHeld->Die();
        ShroomTitans_Make(aHalf, aSeed, anAwake);
        Used(theBoard, theTool);
        return true;
    }
    if (ArmorPumpkin_Armored(aHeld))
        aCol = ArmorPumpkin_Col(theBoard, aCol, aRow);   // v5.45
    else if (RealCob(aHeld) || Titan_IsSeed(PlantedAs(aHeld)))
        aCol = ArmorPumpkin_TitanCol(theBoard, aCol, aRow);   // v5.67
    std::vector<Plant*> aPack = TakenWith(theBoard, aHeld, theTool);
    if (aPack.size() > 1)
        return MovePack(theBoard, aPack, aCol, aRow, theTool);
    int aOldCol = aHeld->mPlantCol;
    if (TwoTiles(aHeld))
        aHeld->mPlantCol = -10;   // v5.24: one tile over, he'd be in his own way
    ArmorTitans_SetMoving(aHeld);   // v5.77
    // v5.96: a Cob Cannon is planted on Kernel-pults, so he moves to where a titan could stand
    PlantingReason aReason = RealCob(aHeld) ? (GatlingTurret_CanStand(theBoard, aCol, aRow) ? PlantingReason::PLANTING_OK : PlantingReason::PLANTING_NOT_HERE) : theBoard->CanPlantAt(aCol, aRow, PlantedAs(aHeld));
    ArmorTitans_SetMoving(nullptr);
    aHeld->mPlantCol = aOldCol;
    if (aReason != PlantingReason::PLANTING_OK)
    {
        Hint(theBoard, TwoTiles(aHeld) ? "He needs 2 free tiles side by side" : "It can't go there");
        return true;
    }
    if (!PuffPack_ZaptailsFit(theBoard, aHeld, aCol, aRow))
    {
        Hint(theBoard, "Only 3 fit on a tile with tiny shrooms");   // v4.91
        return true;
    }
    if (Plant* aStack = Zaptail_Is(aHeld) ? Zaptail_StackTarget(theBoard, aCol, aRow, SeedType::SEED_ZAPTAIL) : nullptr)
    {
        // v4.65: Zaptails dropped on Zaptails join them
        if (aStack->mZaptails + aHeld->mZaptails > ZAPTAIL_MAX)
        {
            Hint(theBoard, "Only 5 Zaptails fit on a tile");
            return true;
        }
        Zaptail_Join(aStack, aHeld->mZaptails);
        aHeld->Die();
        theBoard->DoPlantingEffects(aCol, aRow, aStack);
        Used(theBoard, theTool);
        return true;
    }
    int aRecharge = Gods_GloveRecharge(aHeld, kRecharge[theTool]);   // v4.01: longer after moving a god
    theBoard->DoPlantingEffects(aCol, aRow, MovePlant(theBoard, aHeld, aCol, aRow));
    Used(theBoard, theTool, aRecharge);
    return true;
}

SeedType ShovelTools_GloveSeed(Board* theBoard)
{
    if (ToolHere(theBoard) == SHOVEL_TOOL_EXCHANGE)
        return SeedType::SEED_NONE;   // v5.86: he only swaps, he doesn't fuse
    Plant* aHeld = gGlovePlant != PlantID::PLANTID_NULL ? theBoard->mPlants.DataArrayTryToGet(static_cast<unsigned int>(gGlovePlant)) : nullptr;
    return aHeld && !aHeld->mSandboxHypno && theBoard->mCursorObject->mCursorType == CursorType::CURSOR_TYPE_SHOVEL ? PlantedAs(aHeld) : SeedType::SEED_NONE;
}

// ---- for Gloves.cpp (v5.86) --------------------------------------------------------------------------
SeedType ShovelTools_PlantedAs(Plant* thePlant) { return PlantedAs(thePlant); }
Plant* ShovelTools_MovePlant(Board* theBoard, Plant* thePlant, int theCol, int theRow) { return MovePlant(theBoard, thePlant, theCol, theRow); }
void ShovelTools_Hint(Board* theBoard, const char* theText) { Hint(theBoard, theText); }
void ShovelTools_Used(Board* theBoard, int theTool, int theLength) { Used(theBoard, theTool, theLength); }
int ShovelTools_RechargeTicks(int theTool) { return kRecharge[theTool]; }

Plant* ShovelTools_Held(Board* theBoard)
{
    Plant* aHeld = gGlovePlant != PlantID::PLANTID_NULL ? theBoard->mPlants.DataArrayTryToGet(static_cast<unsigned int>(gGlovePlant)) : nullptr;
    return aHeld && !aHeld->mDead ? aHeld : nullptr;
}

void ShovelTools_Hold(Board* theBoard, Plant* thePlant)
{
    gGlovePlant = static_cast<PlantID>(theBoard->mPlants.DataArrayGetID(thePlant));
}

bool ShovelTools_Drop(Board* theBoard)
{
    theBoard->ClearCursor();
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_DROP);
    return true;
}

// ---- the Deluxe Glove and zombies (v4.89, Bubba) ----------------------------------------------------
// Bosses are too big; the rest is anyone in the middle of something that ends at a set spot (a jump, a tunnel, a throw)
static bool CanCarry(Zombie* theZombie)
{
    if (theZombie->mDead || theZombie->IsDeadOrDying() || !theZombie->IsOnBoard() || theZombie->mRow < 0 || theZombie->mRow >= LawnRows())
        return false;
    if (theZombie->mGladiantuar == GLAD_BOSS || theZombie->mGladiantuar == GLAD_HAND || theZombie->mPoseidon >= 3 ||
        theZombie->mFootball == FB_MECH || theZombie->mFootball == FB_BALL || theZombie->mScarecrow == SCARECROW_CROW || PhantomKnight_IsGhost(theZombie) ||
        theZombie->mSkyDragon || theZombie->mSkyCarrier || theZombie->mSkyAttacker || theZombie->mSkyFall > 0 || theZombie->mSkyParachute)
        return false;
    if (theZombie->mChardFling > 0 || theZombie->mBlowPush != 0 || theZombie->mBlowingAway || theZombie->mKelpPull > 0 || theZombie->mSurfJump > 0 || theZombie->IsTangleKelpTarget() ||
        theZombie->mZombieHeight != ZombieHeight::HEIGHT_ZOMBIE_NORMAL)
        return false;
    switch (theZombie->mZombieType)
    {
    case ZombieType::ZOMBIE_BOSS:
    case ZombieType::ZOMBIE_BUNGEE:
    case ZombieType::ZOMBIE_BOBSLED:
        return false;
    default:
        break;
    }
    switch (theZombie->mZombiePhase)
    {
    case ZombiePhase::PHASE_RISING_FROM_GRAVE:
    case ZombiePhase::PHASE_POLEVAULTER_IN_VAULT:
    case ZombiePhase::PHASE_JACK_IN_THE_BOX_POPPING:
    case ZombiePhase::PHASE_DIGGER_TUNNELING:
    case ZombiePhase::PHASE_DIGGER_RISING:
    case ZombiePhase::PHASE_DIGGER_TUNNELING_PAUSE_WITHOUT_AXE:
    case ZombiePhase::PHASE_DIGGER_RISE_WITHOUT_AXE:
    case ZombiePhase::PHASE_DANCER_RISING:
    case ZombiePhase::PHASE_DOLPHIN_WALKING:   // these two jump in at the edge of the pool, and only there
    case ZombiePhase::PHASE_SNORKEL_WALKING:
    case ZombiePhase::PHASE_DOLPHIN_INTO_POOL:
    case ZombiePhase::PHASE_DOLPHIN_IN_JUMP:
    case ZombiePhase::PHASE_DOLPHIN_WALKING_WITHOUT_DOLPHIN:
    case ZombiePhase::PHASE_SNORKEL_INTO_POOL:
    case ZombiePhase::PHASE_SNORKEL_UP_TO_EAT:
    case ZombiePhase::PHASE_SNORKEL_DOWN_FROM_EAT:
    case ZombiePhase::PHASE_GARGANTUAR_THROWING:
    case ZombiePhase::PHASE_IMP_GETTING_THROWN:
    case ZombiePhase::PHASE_IMP_LANDING:
    case ZombiePhase::PHASE_BALLOON_POPPING:
    case ZombiePhase::PHASE_LADDER_PLACING:
    case ZombiePhase::PHASE_SQUASH_PRE_LAUNCH:
    case ZombiePhase::PHASE_SQUASH_RISING:
    case ZombiePhase::PHASE_SQUASH_FALLING:
    case ZombiePhase::PHASE_SQUASH_DONE_FALLING:
        return false;
    default:
        return true;
    }
}

// nullptr = he can be put there
static const char* WhyNotThere(Board* theBoard, Zombie* theZombie, int theCol, int theRow)
{
    if (!theBoard->RowCanHaveZombies(theRow))
        return "Zombies can't go there";
    if (theZombie->mZombiePhase == ZombiePhase::PHASE_BALLOON_FLYING)
        return nullptr;
    bool aWater = theBoard->IsPoolSquare(theCol, theRow);
    if (theZombie->mZombieType == ZombieType::ZOMBIE_SNORKEL || theZombie->mZombieType == ZombieType::ZOMBIE_DOLPHIN_RIDER)
        return theZombie->mInPool && !aWater ? "He has to stay in the water" : nullptr;
    if ((aWater || theBoard->mPlantRow[theRow] == PlantRowType::PLANTROW_POOL) && !Zombie::ZombieTypeCanGoInPool(theZombie->mZombieType))
        return "He can't swim";
    return nullptr;
}

static int MiddleX(Zombie* theZombie)
{
    Rect aRect = theZombie->GetZombieRect();
    return aRect.mX + aRect.mWidth / 2;
}

static void PutZombie(Board* theBoard, Zombie* theZombie, int theCol, int theRow)
{
    if (theZombie->mIsEating)
        theZombie->StopEating();
    int aToMiddle = MiddleX(theZombie) - theZombie->mX;
    theZombie->mPosX = static_cast<float>(theBoard->GridToPixelX(theCol, theRow) + 40 - aToMiddle);
    theZombie->mTestX = theZombie->mPosX;   // v5.72: the Test Zombie stands here now
    theZombie->mX = static_cast<int>(theZombie->mPosX);
    theZombie->SetRow(theRow);
    theZombie->mPosY = theZombie->GetPosYBasedOnRow(theRow);
    theZombie->mY = static_cast<int>(theZombie->mPosY);
    theZombie->mAllOutCol = theCol;               // All Out Attack: the column he walks up or down
    theZombie->mMadeHoldX = theZombie->mPosX;     // a Zombie Maker zombie standing still to smash
}

bool ShovelTools_HoldsZombie() { return gGloveZombie != ZombieID::ZOMBIEID_NULL; }

// v5.92 (Bubba): anything hypnotized is both a plant and a zombie, so the Glove takes hypnotized zombies too and the Zombie Glove hypnotized plants
static bool TakesZombie(int theTool, Zombie* theZombie) { return theTool != SHOVEL_TOOL_GLOVE || theZombie->mMindControlled; }
static bool TakesPlant(int theTool, Plant* thePlant) { return theTool != SHOVEL_TOOL_ZOMBIE_GLOVE || thePlant->mSandboxHypno; }

// Board::ZombieHitTest, only for the zombies this glove takes
static Zombie* ZombieToTake(Board* theBoard, int x, int y, int theTool)
{
    Zombie* aFound = nullptr;
    for (Zombie* aZombie : theBoard->mZombies)
    {
        if (!aZombie->mDead && !aZombie->IsDeadOrDying() && TakesZombie(theTool, aZombie) && aZombie->GetZombieRect().Contains(x, y) &&
            (aFound == nullptr || aZombie->mY > aFound->mY))
            aFound = aZombie;
    }
    return aFound;
}

// v5.92: the Glove, the Deluxe Glove and the Zombie Glove
static bool CarryMouseDown(Board* theBoard, int x, int y, int theTool)
{
    LawnApp* aApp = theBoard->mApp;
    if (gGloveZombie != ZombieID::ZOMBIEID_NULL)
    {
        // second click: put the zombie down
        Zombie* aHeld = theBoard->ZombieTryToGet(gGloveZombie);
        int aCol = theBoard->PlantingPixelToGridX(x, y, SeedType::SEED_PEASHOOTER);
        int aRow = theBoard->PlantingPixelToGridY(x, y, SeedType::SEED_PEASHOOTER);
        if (aHeld == nullptr || aHeld->mDead || aHeld->IsDeadOrDying() || aCol < 0 || aRow < 0)
        {
            theBoard->ClearCursor();   // he died, or let go off the lawn
            aApp->PlayFoley(FoleyType::FOLEY_DROP);
            return true;
        }
        if (!CanCarry(aHeld))
        {
            Hint(theBoard, "Wait a moment, he's busy");
            return true;
        }
        if (const char* aWhy = WhyNotThere(theBoard, aHeld, aCol, aRow))
        {
            Hint(theBoard, aWhy);
            return true;
        }
        PutZombie(theBoard, aHeld, aCol, aRow);
        aApp->PlayFoley(FoleyType::FOLEY_THUMP);
        Used(theBoard, theTool, theTool == SHOVEL_TOOL_DELUXE_GLOVE ? DELUXE_ZOMBIE_RECHARGE : kRecharge[theTool]);
        return true;
    }
    if (gGlovePlant == PlantID::PLANTID_NULL)
    {
        // first click: a zombie standing on a plant is picked if the click is closer to his middle than to the plant's
        Zombie* aZombie = ZombieToTake(theBoard, x, y, theTool);
        Plant* aPlant = theBoard->ToolHitTest(x, y);
        if (aPlant && !TakesPlant(theTool, aPlant))
            aPlant = nullptr;
        if (aZombie && (aPlant == nullptr || std::abs(x - MiddleX(aZombie)) <= std::abs(x - (aPlant->mX + 40))))
        {
            if (!CanCarry(aZombie))
            {
                Hint(theBoard, IsBoss(aZombie) && aZombie->mGladiantuar != GLAD_PLAIN ? "Bosses are too big to grab" : "You can't grab that one right now");
                return true;
            }
            gGloveZombie = theBoard->ZombieGetID(aZombie);
            aApp->PlayFoley(FoleyType::FOLEY_FLOOP);
            return true;
        }
        if (aPlant == nullptr)
            return ShovelTools_Drop(theBoard);   // nothing there for this glove
    }
    return GloveMouseDown(theBoard, x, y, theTool);
}

bool ShovelTools_MouseDown(Board* theBoard, int x, int y)
{
    int aTool = ToolHere(theBoard);
    if (aTool == SHOVEL_TOOL_SHOVEL)
        return false;
    LawnApp* aApp = theBoard->mApp;
    switch (aTool)
    {
    case SHOVEL_TOOL_BUTTER:
    {
        Zombie* aZombie = theBoard->ZombieHitTest(x, y);
        if (aZombie == nullptr)
        {
            theBoard->ClearCursor();
            aApp->PlayFoley(FoleyType::FOLEY_DROP);
            return true;
        }
        if (aZombie->mMindControlled || IsBoss(aZombie))
        {
            Hint(theBoard, "Butter won't stick to that one");
            return true;
        }
        aZombie->mButteredCounter = 0;
        aZombie->ApplyButter();
        if (aZombie->mButteredCounter <= 0)
        {
            Hint(theBoard, "Butter won't stick to that one");
            return true;
        }
        aApp->PlaySample(SOUND_BUTTER);
        Used(theBoard, SHOVEL_TOOL_BUTTER);
        return true;
    }
    case SHOVEL_TOOL_LADDER:
    {
        Plant* aPlant = theBoard->ToolHitTest(x, y);
        if (aPlant == nullptr)
        {
            theBoard->ClearCursor();
            aApp->PlayFoley(FoleyType::FOLEY_DROP);
            return true;
        }
        if (Cheats_IsEndangered() || SandboxTiles_IsEndangered(aPlant->mPlantCol, aPlant->mRow))
        {
            Hint(theBoard, "No ladders in Endangered!");   // Bubba: not allowed in Endangered
            return true;
        }
        if (theBoard->GetLadderAt(aPlant->mPlantCol, aPlant->mRow))
        {
            Hint(theBoard, "That plant already has a ladder");
            return true;
        }
        theBoard->AddALadder(aPlant->mPlantCol, aPlant->mRow);
        aApp->PlaySample(SOUND_LADDER_ZOMBIE);
        Used(theBoard, SHOVEL_TOOL_LADDER);
        return true;
    }
    case SHOVEL_TOOL_LOTUS:
    {
        int aCol = theBoard->PlantingPixelToGridX(x, y, SeedType::SEED_LILYPAD);
        int aRow = theBoard->PlantingPixelToGridY(x, y, SeedType::SEED_LILYPAD);
        if (aCol < 0 || aRow < 0)
        {
            theBoard->ClearCursor();
            aApp->PlayFoley(FoleyType::FOLEY_DROP);
            return true;
        }
        if (theBoard->CanPlantAt(aCol, aRow, SeedType::SEED_LILYPAD) != PlantingReason::PLANTING_OK)
        {
            Hint(theBoard, "The Lotus Pad goes on an empty water tile");
            return true;
        }
        Plant* aPlant = theBoard->AddPlant(aCol, aRow, SeedType::SEED_LILYPAD, SeedType::SEED_NONE);
        if (aPlant)
            theBoard->DoPlantingEffects(aCol, aRow, aPlant);
        Used(theBoard, SHOVEL_TOOL_LOTUS);
        return true;
    }
    case SHOVEL_TOOL_GLOVE:
    case SHOVEL_TOOL_DELUXE_GLOVE:
    case SHOVEL_TOOL_ZOMBIE_GLOVE:   // v5.92
        return CarryMouseDown(theBoard, x, y, aTool);
    case SHOVEL_TOOL_SEPARATE:
        return Gloves_SeparateMouseDown(theBoard, x, y);
    case SHOVEL_TOOL_EXCHANGE:
        return Gloves_ExchangeMouseDown(theBoard, x, y);
    case SHOVEL_TOOL_TAKE:
        return Gloves_TakeMouseDown(theBoard, x, y);
    case SHOVEL_TOOL_HEAL:
        return Gloves_HealMouseDown(theBoard, x, y);
    case SHOVEL_TOOL_SHOOT:   // v5.90
        return GloveShot_MouseDown(theBoard, x, y);
    default:
        return false;
    }
}
