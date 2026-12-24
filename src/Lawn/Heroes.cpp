// Native PvZ 1.5 adapter for the existing Fusion Heroes character catalogue.
#include "Heroes.h"
#include "Board.h"
#include "Plant.h"
#include "Zombie.h"
#include "ModArt.h"
#include "PlantFood.h"
#include "Challenge.h"
#include "HeroRoundGate.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../PvzpLib/PvzpCommon.h"
#include "FileSystem.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include "sound/SoundManager.h"
#include "sound/SoundInstance.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <map>
#include <unordered_map>
#include <zlib.h>
using namespace Sexy;
namespace {
constexpr float kTicks=100.f;
struct State {
    int tick=0,next=0,attackAt=-10000,executeAt=0,intro=-1,introAt=0;
    int move=-1,shield=0,lastHealth=300,boostUntil=0;
    ZombieID target=ZombieID::ZOMBIEID_NULL;
    bool executed=true,left=false,started=false,dying=false;
    float attackDuration=0,offsetX=0,offsetY=0;
};
struct Lift { Plant* owner; ZombieID victim; const HeroMove* move; int at; float fromX,altitude; bool lethal; };
std::vector<Lift> gLifts;
struct Shot { Plant* owner; ZombieID target; const HeroDefinition* hero; const HeroMove* move; int at,duration; float x,y; bool left; };
struct DelayedHit { Plant* owner; ZombieID target; const HeroDefinition* hero; const HeroMove* move; int at; };
struct Visual { const HeroDefinition* hero; const HeroAnimation* animation; int at; float x,y,duration; bool left,death; };
Board* gBoard=nullptr;
HeroRoundGate gRoundGate;
std::unordered_map<Plant*,State> gStates;
std::vector<Shot> gShots;
std::vector<DelayedHit> gHits;
std::vector<Visual> gVisuals;
const HeroMove kPea{.id="native-pea",.name="Pea",.kind="native-pea"};
int Now(Board* b){return b?b->mMainCounter:0;}
bool Valid(Zombie* z){return z&&!z->mDead&&z->mBodyHealth>0&&z->IsOnBoard()&&!z->mMindControlled;}
float Duration(const HeroAnimation& a){float ticks=0;for(const auto& f:a.frames)ticks+=std::max(1,f.ticks);return ticks/std::max(1.f,a.rate);}
const HeroFrame* Frame(const HeroAnimation& a,float elapsed,bool loop){
    if(a.frames.empty())return nullptr;
    int total=0;for(const auto& f:a.frames)total+=std::max(1,f.ticks);
    int t=std::max(0,(int)(elapsed*std::max(1.f,a.rate)));
    t=loop?t%total:std::min(t,total-1);
    for(const auto& f:a.frames){if(t<f.ticks)return &f;t-=f.ticks;}return &a.frames.back();
}
void DrawFrame(Graphics* g,const HeroDefinition& h,const HeroAnimation& anim,float elapsed,bool loop,float x,float y,bool left,float factor=1,int alpha=255){
    auto f=Frame(anim,elapsed,loop);if(!f)return;
    std::string key=f->art;
    Image* image=ModArt_Get(key.c_str());if(!image)return;
    float scale=64.f/std::max(1.f,h.referenceHeight)*factor;
    int w=std::max(1,(int)(f->width*scale)),height=std::max(1,(int)(f->height*scale));
    float origin=left?f->width-f->left:f->left;
    Graphics draw(*g);draw.SetColor(Color(255,255,255,std::clamp(alpha,0,255)));draw.SetColorizeImages(alpha!=255);
    draw.DrawImageMirror(image,Rect((int)(x-origin*scale),(int)(y-f->top*scale),w,height),Rect(0,0,image->GetWidth(),image->GetHeight()),left);
}
void PlayAny(LawnApp* app,const std::vector<std::string>& list){if(!list.empty())Heroes_Play(app,list[Rand((int)list.size())]);}
void Hit(Plant* p,Zombie* z,const HeroMove& move){
    if(!Valid(z))return;
    auto definition=Heroes_Get(p->mSeedType);
    z->TakeDamage(RandRangeInt(150,600),definition&&definition->wholeLawn?127:p->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY));
    const auto& k=move.kind;
    if(k=="bubble"||k=="freeze"||k=="stun"||k=="web-stun"||k=="sleep"||k=="drain")z->mIceTrapCounter=std::max(z->mIceTrapCounter,k=="bubble"?125:k=="web-stun"?150:100);
    if(k=="ice")z->mChilledCounter=std::max(z->mChilledCounter,150);
    if(k=="web"||k=="web-stun"||k=="pull"||k=="chain")z->mChilledCounter=std::max(z->mChilledCounter,300);
    if(k=="knockback")z->mPosX+=(z->mPosX<p->mX?-1:1)*52;
    if(k=="inhale"||k=="pull")z->mPosX+=(p->mX-z->mPosX)*.3f;
}
void Effect(Plant* p,Zombie* z,const HeroDefinition& h,const HeroMove& move){
    if(move.effect.frames.empty())return;
    bool atPlant=move.id=="mugen-1500"||move.id=="mugen-1530";
    gVisuals.push_back({&h,&move.effect,Now(p->mBoard),z&&!atPlant?z->mX+40.f:p->mX+40.f,z&&!atPlant?z->mY+70.f:p->mY+70.f,std::max(.15f,Duration(move.effect)),gStates[p].left,false});
}
std::vector<Zombie*> Targets(Plant* p,const HeroDefinition& h){
    std::vector<Zombie*> hits;
    for(Zombie* z:p->mBoard->mZombies)if(Valid(z)&&(h.wholeLawn||(z->mRow==p->mRow&&(z->mPosX-p->mX)*(p->mSandboxBackward?-1:1)>=-16&&z->EffectedByDamage(p->GetDamageRangeFlags())))&&std::none_of(gLifts.begin(),gLifts.end(),[p,z](const Lift& l){return l.victim==p->mBoard->ZombieGetID(z);}))hits.push_back(z);
    std::sort(hits.begin(),hits.end(),[p,&h](Zombie* a,Zombie* b){auto distance=[p,&h](Zombie* z){float x=z->mPosX-p->mX,y=h.wholeLawn?(z->mRow-p->mRow)*100.f:0.f;return x*x+y*y;};return distance(a)<distance(b);});
    return hits;
}
void Execute(Plant* p,Zombie* z,const HeroDefinition& h,const HeroMove& m){
    if(!Valid(z))return;
    auto& s=gStates[p];const auto& k=m.kind;
    PlayAny(p->mApp,m.impacts);Effect(p,z,h,m);
    auto hits=Targets(p,h);int now=Now(p->mBoard),count=std::clamp(m.hits,1,h.mugen?14:8);
    if(k=="guard"||k=="counter"||k=="share"||k=="empower")s.shield=std::min(300,s.shield+75);
    if(k=="sleep")p->mPlantHealth=std::min(p->mPlantMaxHealth,p->mPlantHealth+75);
    if(k=="share")for(Plant* other:p->mBoard->mPlants)if(!other->mDead&&Heroes_Is(other->mSeedType)&&other->mRow==p->mRow&&std::abs(other->mX-p->mX)<=160)gStates[other].shield=std::min(300,gStates[other].shield+75);
    if(k=="haste"||k=="empower"||k=="share")s.boostUntil=s.tick+200;
    if(k=="drain"){p->mPlantHealth=std::min(p->mPlantMaxHealth,p->mPlantHealth+95);Hit(p,z,m);return;}
    if(k=="poison"){for(int i=0;i<6;i++)gHits.push_back({p,p->mBoard->ZombieGetID(z),&h,&m,now+i*100});return;}
    if(k=="combo"||k=="barrage"||k=="swordrain"||k=="chain"){
        if(count==1)count=k=="swordrain"?5:3;
        int targets=k=="chain"?std::min(3,(int)hits.size()):k=="swordrain"?std::min(count,(int)hits.size()):1;
        for(int j=0;j<targets;j++)for(int i=0;i<(k=="swordrain"?1:count);i++)
            gHits.push_back({p,p->mBoard->ZombieGetID(k=="combo"||k=="barrage"?z:hits[j]),&h,&m,now+(h.id=="mugen_alesa_deluxegamer705"&&m.name.find("RabiShoes")!=std::string::npos?(int)(i*Duration(m.body)*100/std::max(1,count)):(i+j)*12)});
        return;
    }
    if(k=="beam"||k=="freeze"){for(auto target:hits)Hit(p,target,m);return;}
    if(k=="lift"||k=="throw"){gLifts.push_back({p,p->mBoard->ZombieGetID(z),&m,now,z->mPosX,z->mAltitude,k=="lift"});z->mIceTrapCounter=std::max(z->mIceTrapCounter,110);return;}
    if(k=="mugen-projectile"||k=="fire"||k=="fireball"||k=="cork"||k=="bubble"||k=="web"||k=="web-stun"||k=="ice"||k=="crystal"){
        for(int i=0;i<std::min(count,5);i++)gShots.push_back({p,p->mBoard->ZombieGetID(z),&h,&m,now+i*10,50,p->mX+40.f,p->mY+40.f,s.left});
        return;
    }
    if(k=="bomb"||k=="spin"||k=="stomp"||k=="pull"||k=="guard"||k=="counter"){
        float radius=80*(m.radius>0?std::clamp(m.radius,.25f,5.f):(k=="bomb"||k=="pull"?1.3f:.75f));
        for(auto target:hits)if(std::abs(target->mPosX-z->mPosX)<=radius)Hit(p,target,m);
        return;
    }
    Hit(p,z,m);
}
}
bool Heroes_Is(SeedType seed){return seed>=SeedType::SEED_HERO_MATAILS&&seed<=SeedType::SEED_HERO_KINOPICO;}
const HeroDefinition* Heroes_Get(SeedType seed){if(!Heroes_Is(seed))return nullptr;return &Heroes_Definitions()[(int)seed-(int)SeedType::SEED_HERO_MATAILS];}
void Heroes_Init(Plant* p){if(!Heroes_Is(p->mSeedType))return;Heroes_Died(p);p->mPlantHealth=p->mPlantMaxHealth=300;p->mState=PlantState::STATE_READY;p->mLaunchCounter=8640000;}
void Heroes_Update(Plant* p){
    auto h=Heroes_Get(p->mSeedType);if(!h||p->mDead)return;
    Heroes_AbsorbDamage(p);
    if(p->mPlantHealth<=0){p->Die();return;}
    if(!p->IsOnBoard()||!p->mBoard)return;
    if(p->mApp->mGameScene!=GameScenes::SCENE_PLAYING&&p->mApp->mGameScene!=GameScenes::SCENE_LEVEL_INTRO)return;
    auto& s=gStates[p];s.tick++;
    if(p->mEatenFlashCountdown>0)p->mEatenFlashCountdown--;
    if(!s.started){s.started=true;if(!h->intros.empty()){s.intro=Rand((int)h->intros.size());s.introAt=s.tick;PlayAny(p->mApp,h->intros[s.intro].sounds);}}
    if(s.intro>=0){if((s.tick-s.introAt)/kTicks<Duration(h->intros[s.intro].animation))return;s.intro=-1;}
    if(p->mApp->mGameScene!=GameScenes::SCENE_PLAYING||p->mButtered>0||p->mJellyFreeze>0){p->mButtered=std::max(0,p->mButtered-1);p->mJellyFreeze=std::max(0,p->mJellyFreeze-1);return;}
    PlantFood_UpdatePlant(p);
    float age=(s.tick-s.attackAt)/kTicks;s.offsetX=s.offsetY=0;
    if(s.move>=0&&age<s.attackDuration){
        const auto& m=h->moves[s.move];Zombie* z=p->mBoard->ZombieTryToGet(s.target);
        if(m.approach&&Valid(z)){
            float t=age<.25f?age/.25f:age>s.attackDuration-.4f?(s.attackDuration-age)/.4f:1.f;
            s.offsetX=(z->mX-p->mX)*std::clamp(t,0.f,1.f);
            if(m.name.find("Rabi")!=std::string::npos)s.offsetY=-std::abs(std::sin(age*10.f))*35;
            else if(m.kind=="flight"||m.kind=="stomp"||m.kind=="lift"||m.kind=="uppercut")s.offsetY=-std::sin(std::min(age,1.f)*3.14159f)*55;
        }
        if(!s.executed&&s.tick>=s.executeAt){s.executed=true;Execute(p,z,*h,m);}
    }
    if(s.tick<s.next)return;
    auto targets=Targets(p,*h);if(targets.empty()){s.next=s.tick+10;return;}
    Zombie* target=targets.front();s.left=h->wholeLawn?target->mX<p->mX:p->mSandboxBackward;s.target=p->mBoard->ZombieGetID(target);
    if(h->moves.empty()){Heroes_Play(p->mApp,"vanilla/thok");gShots.push_back({p,s.target,h,&kPea,Now(p->mBoard),40,p->mX+40.f,p->mY+40.f,s.left});s.next=s.tick+100;return;}
    std::vector<int> available;
    for(int i=0;i<(int)h->moves.size();i++)if(h->moves[i].maxRange<=0||std::abs(target->mX-p->mX)<=h->moves[i].maxRange*80)available.push_back(i);
    if(available.empty()){s.next=s.tick+10;return;}
    int spin=h->moves.back().id=="standard-spin"?(int)h->moves.size()-1:-1;
    if(spin>=0&&available.size()>1&&Rand(2)==0)s.move=spin;
    else{if(spin>=0&&available.size()>1)std::erase(available,spin);s.move=available[Rand((int)available.size())];}
    const auto& m=h->moves[s.move];
    PlayAny(p->mApp,m.voices);
    if(m.sounds.empty()){
        static const std::map<std::string,std::string> defaults={{"fire","fire"},{"ice","s3k4c"},{"freeze","s3k4c"},{"stun","s3k4c"},{"cork","corkp"},{"beam","rail1"},{"crystal","rail1"},{"swordrain","rail1"},{"chain","s3k45"},{"lift","s3k4a"},{"throw","s3k4a"},{"guard","shield"},{"share","shield"},{"empower","shield"},{"bomb","bkpoof"},{"flight","putput"},{"dash","thok"},{"haste","zoom"},{"sleep","s3k4b"}};
        auto found=defaults.find(m.kind);Heroes_Play(p->mApp,"vanilla/"+(found==defaults.end()?std::string("jump"):found->second));
    }else if(h->mugen){for(const auto& key:m.sounds)Heroes_Play(p->mApp,key);}else PlayAny(p->mApp,m.sounds);
    s.attackAt=s.tick;s.attackDuration=std::max(.55f,Duration(m.body));if(m.approach)s.attackDuration+=1.65f;
    s.executeAt=s.tick+(int)(std::max(m.windup,m.approach?.25f:0.f)*kTicks);s.executed=false;
    s.next=s.tick+(int)(std::max(h->interval/(s.tick<s.boostUntil?1.5f:1.f),s.attackDuration)*kTicks);
}
bool Heroes_DrawPlant(Plant* p,Graphics* g){
    auto h=Heroes_Get(p->mSeedType);if(!h)return false;
    auto found=gStates.find(p);State defaultState;const State& s=found==gStates.end()?defaultState:found->second;
    const HeroAnimation* anim=&h->idle;float elapsed=(found==gStates.end()||!p->IsOnBoard()?p->mApp->mAppCounter:s.tick)/kTicks;bool loop=true;
    if(s.intro>=0){anim=&h->intros[s.intro].animation;elapsed=(s.tick-s.introAt)/kTicks;loop=false;}
    else if(s.move>=0&&(s.tick-s.attackAt)/kTicks<s.attackDuration){const auto& m=h->moves[s.move];anim=m.body.frames.empty()?&h->attack:&m.body;elapsed=(s.tick-s.attackAt)/kTicks;loop=false;}
    DrawFrame(g,*h,*anim,elapsed,loop,40+s.offsetX,72+s.offsetY,s.left,p->mStreetScale);
    return true;
}
bool Heroes_DrawSeed(Graphics* g,SeedType seed,float x,float y){auto h=Heroes_Get(seed);if(!h)return false;DrawFrame(g,*h,h->idle,0,true,x+40,y+72,false);return true;}
void Heroes_Died(Plant* p,bool crushed){
    auto h=Heroes_Get(p->mSeedType);if(!h)return;
    auto found=gStates.find(p);bool already=found!=gStates.end()&&found->second.dying;
    if(!already&&(p->mPlantHealth<=0||crushed)&&p->IsOnBoard()){
        PlayAny(p->mApp,h->deathSounds);
        const auto* a=!h->koDead.frames.empty()?&h->koDead:!h->koRise.frames.empty()?&h->koRise:&h->idle;
        gVisuals.push_back({h,a,Now(p->mBoard),p->mX+40.f,p->mY+72.f,std::max(1.3f,Duration(*a)+.3f),found!=gStates.end()&&found->second.left,true});
    }
    for(int i=(int)gLifts.size()-1;i>=0;i--)if(gLifts[i].owner==p){if(p->mBoard)if(auto z=p->mBoard->ZombieTryToGet(gLifts[i].victim))z->mAltitude=gLifts[i].altitude;gLifts.erase(gLifts.begin()+i);}
    if(crushed)gStates[p].dying=true;else gStates.erase(p);
    std::erase_if(gShots,[p](const Shot& s){return s.owner==p;});std::erase_if(gHits,[p](const DelayedHit& s){return s.owner==p;});
}
void Heroes_Reset(Board* b){if(gBoard==b||!gBoard){for(const auto& lift:gLifts)if(auto z=b->ZombieTryToGet(lift.victim))z->mAltitude=lift.altitude;gLifts.clear();gStates.clear();gShots.clear();gHits.clear();gVisuals.clear();gRoundGate.Reset();gBoard=nullptr;}}
void Heroes_UpdateBoard(Board* b){
    if(gBoard!=b){gLifts.clear();gStates.clear();gShots.clear();gHits.clear();gVisuals.clear();gBoard=b;gRoundGate.Enter(b,b->mChallenge?b->mChallenge->mSurvivalStage:0);}
    int now=Now(b);
    std::erase_if(gStates,[b](const auto& item){for(Plant* plant:b->mPlants)if(plant==item.first&&!plant->mDead&&Heroes_Is(plant->mSeedType))return false;return true;});
    auto owned=[](Plant* p){auto i=gStates.find(p);return i!=gStates.end()&&!i->second.dying;};
    for(int i=(int)gLifts.size()-1;i>=0;i--){auto lift=gLifts[i];auto z=b->ZombieTryToGet(lift.victim);float age=(now-lift.at)/kTicks;
        if(!Valid(z)||!owned(lift.owner)||age>=1.05f){if(Valid(z)){z->mAltitude=lift.altitude;if(owned(lift.owner)){z->mPosX=lift.fromX+(gStates[lift.owner].left?-64.f:64.f);if(lift.lethal)z->DieWithLoot();else Hit(lift.owner,z,*lift.move);}}gLifts.erase(gLifts.begin()+i);continue;}
        float hand=lift.owner->mX+40.f,landing=lift.fromX+(gStates[lift.owner].left?-64.f:64.f);
        if(age<.35f){float t=age/.35f;z->mPosX=lift.fromX+(hand-lift.fromX)*t;z->mAltitude=lift.altitude+60*t;}
        else if(age<.55f){z->mPosX=hand;z->mAltitude=lift.altitude+60;}
        else{float t=(age-.55f)/.5f;z->mPosX=hand+(landing-hand)*t;z->mAltitude=lift.altitude+60*(1-t)+std::sin(t*3.14159f)*40;}
    }
    for(int i=(int)gHits.size()-1;i>=0;i--){auto hit=gHits[i];if(!owned(hit.owner)){gHits.erase(gHits.begin()+i);continue;}if(now>=hit.at){Hit(hit.owner,b->ZombieTryToGet(hit.target),*hit.move);PlayAny(hit.owner->mApp,hit.move->impacts);gHits.erase(gHits.begin()+i);}}
    for(int i=(int)gShots.size()-1;i>=0;i--){auto shot=gShots[i];auto z=b->ZombieTryToGet(shot.target);if(!owned(shot.owner)||!Valid(z)){gShots.erase(gShots.begin()+i);continue;}if(now>=shot.at+shot.duration){Hit(shot.owner,z,*shot.move);PlayAny(shot.owner->mApp,shot.move->impacts);gShots.erase(gShots.begin()+i);}}
    std::erase_if(gVisuals,[now](const Visual& v){return (now-v.at)/kTicks>v.duration;});
}
void Heroes_DrawBoard(Board* b,Graphics* g){
    int now=Now(b);
    for(const auto& shot:gShots){auto z=b->ZombieTryToGet(shot.target);if(!Valid(z)||now<shot.at)continue;float t=std::clamp((now-shot.at)/(float)shot.duration,0.f,1.f);if(shot.move==&kPea&&Sexy::IMAGE_PROJECTILEPEA){g->DrawImage(Sexy::IMAGE_PROJECTILEPEA,(int)(shot.x+(z->mX+40-shot.x)*t),(int)(shot.y+(z->mY+40-shot.y)*t));continue;}const auto& anim=shot.move->projectile.frames.empty()?shot.hero->idle:shot.move->projectile;DrawFrame(g,*shot.hero,anim,(now-shot.at)/kTicks,true,shot.x+(z->mX+40-shot.x)*t,shot.y+(z->mY+40-shot.y)*t,shot.left,.5f);}
    for(const auto& v:gVisuals){float age=(now-v.at)/kTicks,y=v.y;const HeroAnimation* a=v.animation;int alpha=255;
        if(v.death){y+=-150*age+150*age*age;alpha=(int)(255*std::clamp((v.duration-age)/.35f,0.f,1.f));
            if(v.hero->mugen){if(age<.35f&&!v.hero->koRise.frames.empty())a=&v.hero->koRise;else if(age<.8f&&!v.hero->koFall.frames.empty())a=&v.hero->koFall;else if(age<1.f&&!v.hero->koBounce.frames.empty())a=&v.hero->koBounce;else if(!v.hero->koGround.frames.empty())a=&v.hero->koGround;}}
        DrawFrame(g,*v.hero,*a,age,false,v.x,y,v.left,1,alpha);
    }
}
std::string Heroes_Description(SeedType seed){auto h=Heroes_Get(seed);if(!h)return {};std::string text="{KEYWORD}Cost:{STAT} "+std::to_string(h->cost)+" sun\n{KEYWORD}Health:{STAT} 300\n{KEYWORD}Damage:{STAT} 150-600 per hit\n{KEYWORD}Range:{STAT} "+(h->wholeLawn?"Anywhere on the lawn":"Own lane")+"\n{KEYWORD}Attacks:{STAT} automatic, randomly selected\n\n"+h->description;for(const auto& m:h->moves)text+="\n"+m.name;return text;}

void Heroes_BeginRound(Board* b){
    if(!b||gBoard!=b||!gRoundGate.Enter(b,b->mChallenge?b->mChallenge->mSurvivalStage:0))return;
    for(const auto& lift:gLifts)if(auto z=b->ZombieTryToGet(lift.victim))z->mAltitude=lift.altitude;
    gLifts.clear();gShots.clear();gHits.clear();gVisuals.clear();
    for(auto& [plant,state]:gStates){state.started=false;state.intro=-1;state.executed=true;state.move=-1;state.next=state.tick;state.offsetX=state.offsetY=0;}
}
bool Heroes_AbsorbDamage(Plant* p){
    if(!p||!Heroes_Is(p->mSeedType))return false;
    auto& s=gStates[p];if(s.dying)return false;
    int damage=std::max(0,s.lastHealth-p->mPlantHealth),absorbed=std::min(damage,s.shield);
    p->mPlantHealth+=absorbed;s.shield-=absorbed;s.lastHealth=p->mPlantHealth;
    return absorbed>0&&p->mPlantHealth>0;
}
