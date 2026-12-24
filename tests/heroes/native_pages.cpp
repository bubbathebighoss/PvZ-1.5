#include "Lawn/Families.h"
#include "Lawn/Heroes.h"
#include "Lawn/HeroRoundGate.h"
#include <algorithm>
#include <iostream>
#include <set>
#include <cassert>
#include <cmath>
static bool gods=false;
bool Gods_Active(){return gods;}bool Purgatory_HolyPower(){return false;}
int Gods_NumGods(){return 3;}
SeedType Gods_GodAt(int i){return i==0?SEED_SOLAR_PEA:i==1?SEED_HOLY_VINE:i==2?SEED_LUNAR_SHROOM:SEED_NONE;}
bool Heroes_Is(SeedType seed){return seed>=SEED_HERO_MATAILS&&seed<=SEED_HERO_KINOPICO;}
static const std::vector<SeedType>& ChooserOrder(bool theCompact)
{
    // Original chooser layout (each plant in its usual spot). The PvZ 1.5 plants
    // (Iceberg Lettuce and the mints) get the second tab.
    static std::vector<SeedType> sOrder[2];
    std::vector<SeedType>& aOrder = sOrder[theCompact ? 1 : 0];
    if (aOrder.empty())
    {
        int aLast = theCompact ? static_cast<int>(SeedType::SEED_GATLINGPEA) : static_cast<int>(SeedType::SEED_IMITATER);
        for (int i = 0; i < aLast; i++)
            aOrder.push_back(static_cast<SeedType>(i));
        if (!theCompact)
        {
            // v4.53 (Bubba): page 2 fills up first (48), only what doesn't fit goes on page 3
            for (int i = SeedType::SEED_ICEBERG_LETTUCE; i <= SeedType::SEED_SCYLLA; i++)
                aOrder.push_back(static_cast<SeedType>(i));
            aOrder.push_back(SeedType::SEED_FIRE_PEA);   // v4.01 (the gods have their own page, GodsPage)
            aOrder.push_back(SeedType::SEED_PEA_VINE);   // v4.06
            aOrder.push_back(SeedType::SEED_ROOTED_PUMPKIN);   // v4.25
            aOrder.push_back(SeedType::SEED_BEESHOOTER);       // v4.36
            aOrder.push_back(SeedType::SEED_CHARD_GUARD);      // v4.39
            aOrder.push_back(SeedType::SEED_BONK_CHOY);        // v4.43
            aOrder.push_back(SeedType::SEED_LUME_SHROOM);      // v4.46
            aOrder.push_back(SeedType::SEED_MEGA_JALAPENO);    // v4.48
            aOrder.push_back(SeedType::SEED_BLOOM_O_RANG);     // v4.51
            aOrder.push_back(SeedType::SEED_PULT_SHROOM);      // v4.55
            aOrder.push_back(SeedType::SEED_MORTAR_SHROOM);    // v4.56
            aOrder.push_back(SeedType::SEED_BLOOD_ORANGE);     // v4.60
            aOrder.push_back(SeedType::SEED_LIGHTNING_REED);   // v4.62
            aOrder.push_back(SeedType::SEED_BIRD_FEEDER);      // v4.62
            aOrder.push_back(SeedType::SEED_VOLT_SHROOM);      // v4.63
            aOrder.push_back(SeedType::SEED_MEGA_MAGNET);      // v4.63
            aOrder.push_back(SeedType::SEED_UNROOTED_SHROOM);  // v4.65
            aOrder.push_back(SeedType::SEED_ZAPTAIL);          // v4.65
            aOrder.push_back(SeedType::SEED_BOWLING_BULB);     // v4.66
            aOrder.push_back(SeedType::SEED_MEGA_BOWLING_BULB);// v4.68
            aOrder.push_back(SeedType::SEED_SPORE_SHOOTER);    // v4.77
            aOrder.push_back(SeedType::SEED_COCOON_SHROOM);    // v4.77
        }
    }
    return aOrder;
}

static int PageSize(bool theCompact)
{
    return theCompact ? 40 : CHOOSER_SLOTS_PER_PAGE;
}

// v4.01 (Bubba): in The Gods the last page is GODS, with only the gods
static int BasePages(bool theCompact);
static bool HasGodsPage() { return Gods_Active() || Purgatory_HolyPower(); }   // v4.18: Zombie Purgatory's Holy Power

static int ChooserIndexOf(SeedType theSeedType, bool theCompact)
{
    const auto& aOrder = ChooserOrder(theCompact);
    auto aFound = std::find(aOrder.begin(), aOrder.end(), theSeedType);
    return aFound == aOrder.end() ? -1 : static_cast<int>(aFound - aOrder.begin());
}

int Family_ChooserPageOf(SeedType theSeedType, bool theCompact)
{
    if(Heroes_Is(theSeedType))return 2;
    for (int i = 0; i < Gods_NumGods(); i++)
        if (Gods_GodAt(i) == theSeedType)
            return HasGodsPage() ? BasePages(theCompact) : -1;
    int aIndex = ChooserIndexOf(theSeedType, theCompact);
    return aIndex < 0 ? -1 : aIndex / PageSize(theCompact) + (aIndex / PageSize(theCompact)>=2?1:0);
}

int Family_ChooserSlotOf(SeedType theSeedType, bool theCompact)
{
    if(Heroes_Is(theSeedType))return (int)theSeedType-(int)SEED_HERO_MATAILS;
    for (int i = 0; i < Gods_NumGods(); i++)
        if (Gods_GodAt(i) == theSeedType)
            return i;
    int aIndex = ChooserIndexOf(theSeedType, theCompact);
    return aIndex < 0 ? 0 : aIndex % PageSize(theCompact);
}

// v4.53: the Almanac's plant pages follow the seed chooser's, with the gods after the last plant
int Family_AlmanacIndexOf(SeedType theSeedType)
{
    if(Heroes_Is(theSeedType))return 2*CHOOSER_SLOTS_PER_PAGE+(int)theSeedType-(int)SEED_HERO_MATAILS;
    for (int i = 0; i < Gods_NumGods(); i++)
        if (Gods_GodAt(i) == theSeedType)
            return BasePages(false)*CHOOSER_SLOTS_PER_PAGE+i;
    int index=std::max(0,ChooserIndexOf(theSeedType,false));
    return index+(index>=2*CHOOSER_SLOTS_PER_PAGE?CHOOSER_SLOTS_PER_PAGE:0);
}

SeedType Family_SeedAtSlot(int thePage, int theSlot, bool theCompact)
{
    if(thePage==2)return theSlot>=0&&theSlot<(int)Heroes_Definitions().size()?Heroes_Definitions()[theSlot].seed:SEED_NONE;
    if (HasGodsPage() && thePage == BasePages(theCompact))
        return Gods_GodAt(theSlot);
    const auto& aOrder = ChooserOrder(theCompact);
    if(thePage>2)--thePage;
    size_t aIndex = static_cast<size_t>(thePage * PageSize(theCompact) + theSlot);
    return aIndex < aOrder.size() ? aOrder[aIndex] : SeedType::SEED_NONE;
}

static int gChooserPage = 0;

int Family_ChooserPage()
{
    return gChooserPage;
}

void Family_SetChooserPage(int thePage, bool theCompact)
{
    gChooserPage = std::clamp(thePage, 0, Family_NumChooserPages(theCompact) - 1);
}

static int BasePages(bool theCompact)
{
    int aSize = PageSize(theCompact);
    return std::max(3,(static_cast<int>(ChooserOrder(theCompact).size())+aSize-1)/aSize+1);
}

int Family_NumChooserPages(bool theCompact)
{
    return BasePages(theCompact) + (HasGodsPage() ? 1 : 0);
}

bool Family_OnGodsPage(bool theCompact)
{
    return HasGodsPage() && Family_ChooserPage() == BasePages(theCompact);
}

bool Family_OnChooserPage(SeedType theSeedType, bool theCompact)
{
    if (theSeedType == SeedType::SEED_IMITATER)
        return true;
    if (Family_ChooserPage() >= Family_NumChooserPages(theCompact))
        gChooserPage = 0;
    return Family_ChooserPageOf(theSeedType, theCompact) == Family_ChooserPage();
}


float Duration(const HeroAnimation& a){float ticks=0;for(const auto& f:a.frames)ticks+=std::max(1,f.ticks);return ticks/std::max(1.f,a.rate);}
const HeroFrame* Frame(const HeroAnimation& a,float elapsed,bool loop){
    if(a.frames.empty())return nullptr;
    int total=0;for(const auto& f:a.frames)total+=std::max(1,f.ticks);
    int t=std::max(0,(int)(elapsed*std::max(1.f,a.rate)));
    t=loop?t%total:std::min(t,total-1);
    for(const auto& f:a.frames){if(t<f.ticks)return &f;t-=f.ticks;}return &a.frames.back();
}

bool Family_IsNewPlant(SeedType theSeedType)
{
    if(Heroes_Is(theSeedType))return true;
    return (theSeedType >= SeedType::SEED_ICEBERG_LETTUCE && theSeedType <= SeedType::SEED_PEA_VINE) || theSeedType == SeedType::SEED_ROOTED_PUMPKIN || theSeedType == SeedType::SEED_BEESHOOTER ||
        theSeedType == SeedType::SEED_CHARD_GUARD || theSeedType == SeedType::SEED_BONK_CHOY || theSeedType == SeedType::SEED_LUME_SHROOM || theSeedType == SeedType::SEED_MEGA_JALAPENO ||
        theSeedType == SeedType::SEED_BLOOM_O_RANG || theSeedType == SeedType::SEED_PULT_SHROOM || theSeedType == SeedType::SEED_MORTAR_SHROOM ||
        theSeedType == SeedType::SEED_BLOOD_ORANGE || theSeedType == SeedType::SEED_LIGHTNING_REED || theSeedType == SeedType::SEED_BIRD_FEEDER ||
        theSeedType == SeedType::SEED_VOLT_SHROOM || theSeedType == SeedType::SEED_MEGA_MAGNET ||
        theSeedType == SeedType::SEED_UNROOTED_SHROOM || theSeedType == SeedType::SEED_ZAPTAIL || theSeedType == SeedType::SEED_BOWLING_BULB || theSeedType == SeedType::SEED_MEGA_BOWLING_BULB ||
        theSeedType == SeedType::SEED_SPORE_SHOOTER || theSeedType == SeedType::SEED_COCOON_SHROOM;   // v4.77, v4.68, v4.66, v4.65, v4.63, v4.62, v4.60, v4.25, v4.36, v4.39, v4.43, v4.46   // PvZ 1.5 (v4.06 Pea Vine; v3.63; v3.67 Scylla; v4.01 Fire Pea, the gods aren't 'new plants'): was Seashooter, which hid the Metal Pot and Glue Lily
}
bool Family_IsMint(SeedType theSeedType)
{
    return theSeedType >= SeedType::SEED_MINT_APPEASE && theSeedType <= SeedType::SEED_MINT_ARMA;
}

struct Rect{int mX,mY,mWidth,mHeight;Rect(int x,int y,int w,int h):mX(x),mY(y),mWidth(w),mHeight(h){}};
class LawnApp{public:bool all=true;bool HasSeedType(SeedType seed){return all||Heroes_Is(seed)||(int)seed%3==0;}};
class Plant{public:static bool IsUpgrade(SeedType seed){return seed==SEED_ICEBERG_LETTUCE||seed==SEED_MACADAMIA;}};
constexpr int SEED_PACKET_HEIGHT=70;
static constexpr int IMITATER_PAGE_SEEDS = 40;   // 5 rows of 8; a 6th row would cover the tabs
static int gImitaterPage = 0;
static std::vector<SeedType> ImitaterNewSeeds(LawnApp* theApp)
{
	std::vector<SeedType> aSeeds;
	for (int i = SeedType::SEED_ICEBERG_LETTUCE; i < SeedType::NUM_SEEDS_IN_CHOOSER; i++)
	{
		SeedType aSeed = static_cast<SeedType>(i);
		if (!Heroes_Is(aSeed) && Family_IsNewPlant(aSeed) && !Family_IsMint(aSeed) && !Plant::IsUpgrade(aSeed) && theApp->HasSeedType(aSeed))
			aSeeds.push_back(aSeed);
	}
	return aSeeds;
}
static int ImitaterNumPages(LawnApp* theApp)
{
	return std::max(3,2+(static_cast<int>(ImitaterNewSeeds(theApp).size())+IMITATER_PAGE_SEEDS-1)/IMITATER_PAGE_SEEDS);
}
static std::vector<SeedType> ImitaterPageSeeds(LawnApp* theApp, int thePage)
{
	std::vector<SeedType> aSeeds;
    if(thePage==2){for(const auto& hero:Heroes_Definitions())if(theApp->HasSeedType(hero.seed))aSeeds.push_back(hero.seed);return aSeeds;}
    if(thePage>2)--thePage;
	if (thePage == 0)
	{
		for (int i = 0; i < SeedType::SEED_GATLINGPEA; i++)
			aSeeds.push_back(static_cast<SeedType>(i));
		return aSeeds;
	}
	std::vector<SeedType> aNew = ImitaterNewSeeds(theApp);
	for (int i = (thePage - 1) * IMITATER_PAGE_SEEDS; i < static_cast<int>(aNew.size()) && i < thePage * IMITATER_PAGE_SEEDS; i++)
		aSeeds.push_back(aNew[i]);
	return aSeeds;
}
static Rect ImitaterPageTab(int theDialogWidth, int i, int theNumPages)
{
    const int gap=6,heroWidth=136;
    int ordinary=(440-heroWidth-gap*(theNumPages-1))/std::max(1,theNumPages-1);
    int left=theDialogWidth/2-220+i*(ordinary+gap)+(i>2?heroWidth-ordinary:0);
    return Rect(left,112+5*(SEED_PACKET_HEIGHT+1)+4,i==2?heroWidth:ordinary,26);
}


int main(){
    assert(Heroes_Definitions().size()==28);
    int boardA=0,boardB=0;HeroRoundGate round;
    assert(round.Enter(&boardA,0));for(int i=0;i<100;i++)assert(!round.Enter(&boardA,0));
    assert(round.Enter(&boardA,1));assert(!round.Enter(&boardA,1));assert(round.Enter(&boardB,0));round.Reset();assert(round.Enter(&boardB,0));
    int moves=0;
    for(bool compact:{false,true})for(bool mode:{false,true}){
        gods=mode;std::set<int> seen;
        for(int page=0;page<Family_NumChooserPages(compact);page++)for(int slot=0;slot<(compact?40:48);slot++){
            SeedType seed=Family_SeedAtSlot(page,slot,compact);if(seed==SEED_NONE)continue;
            assert(seen.insert((int)seed).second);
            assert(Family_ChooserPageOf(seed,compact)==page);
            assert(Family_ChooserSlotOf(seed,compact)==slot);
            assert((page==2)==Heroes_Is(seed));
        }
        for(auto seed:ChooserOrder(compact))assert(seen.count(seed)==1);
        for(const auto& h:Heroes_Definitions())assert(seen.count(h.seed)==1);
        for(int i=0;i<(compact?40:48);i++)assert(Family_SeedAtSlot(0,i,compact)==i);
        Family_SetChooserPage(2,compact);assert(Family_ChooserPage()==2);
        for(int i=0;i<100;i++){Family_SetChooserPage(1,compact);Family_SetChooserPage(2,compact);}
        assert(Family_ChooserPage()==2);
    }
    for(bool unlocked:{false,true}){
        LawnApp app;app.all=unlocked;std::set<int> seen;int pages=ImitaterNumPages(&app);
        for(int page=0;page<pages;page++){
            auto seeds=ImitaterPageSeeds(&app,page);assert(seeds.size()<=40);
            if(page==2)assert(seeds.size()==28);
            for(auto seed:seeds){assert(seen.insert(seed).second);assert((page==2)==Heroes_Is(seed));}
            auto tab=ImitaterPageTab(500,page,pages);assert(tab.mX>=0&&tab.mX+tab.mWidth<=500);
            if(page>0){auto before=ImitaterPageTab(500,page-1,pages);assert(before.mX+before.mWidth<tab.mX);}
        }
        for(auto seed:ImitaterNewSeeds(&app))assert(seen.count(seed)==1);
        for(const auto& hero:Heroes_Definitions())assert(seen.count(hero.seed)==1);
    }
    std::set<int> almanac;
    for(auto seed:ChooserOrder(false))assert(almanac.insert(Family_AlmanacIndexOf(seed)).second);
    for(const auto& h:Heroes_Definitions()){
        assert(Family_ChooserPageOf(h.seed,false)==2);
        int spot=Family_AlmanacIndexOf(h.seed);assert(spot/48==2&&almanac.insert(spot).second);
        assert(!h.idle.frames.empty()&&!h.attack.frames.empty());assert(!h.koDead.frames.empty()||!h.koRise.frames.empty());
        if(h.mugen){assert(h.cost==350&&h.wholeLawn&&!h.intros.empty());for(const auto& m:h.moves)assert(m.maxRange==0);}
        for(const auto& m:h.moves){assert(!m.id.empty()&&!m.name.empty()&&!m.kind.empty());moves++;}
    }
    for(int i=0;i<Gods_NumGods();i++)assert(almanac.insert(Family_AlmanacIndexOf(Gods_GodAt(i))).second);
    HeroAnimation a{{{"first",2},{"middle",3},{"last",1}},10};
    assert(std::abs(Duration(a)-.6f)<.00001f);
    assert(Frame(a,-2,false)->art=="first");assert(Frame(a,.2f,false)->art=="middle");
    assert(Frame(a,.5f,false)->art=="last");assert(Frame(a,4,false)->art=="last");
    assert(Frame(a,.6f,true)->art=="first");assert(Frame(HeroAnimation{},1,true)==nullptr);
    std::cout<<"PASS: production chooser/Almanac/Imitater routing preserves native and Gods pages; all 28 Heroes isolated on third page; compact/full layouts; repeated switching; "<<moves<<" moves; round-entry gate; real animation timing boundaries. No game launch.\n";
}
