#pragma once
#include "../ConstEnums.h"
#include <array>
#include <string>
#include <vector>

struct HeroFrame {
    std::string art;
    int ticks=1, width=1, height=1, left=0, top=0;
};
struct HeroAnimation { std::vector<HeroFrame> frames; float rate=8; };
struct HeroMove {
    std::string id,name,kind;
    HeroAnimation body,effect,projectile;
    bool approach=false;
    int hits=1;
    float radius=0,windup=0,maxRange=0;
    std::vector<std::string> sounds,voices,impacts;
};
struct HeroIntro { HeroAnimation animation; std::vector<std::string> sounds; };
struct HeroDefinition {
    SeedType seed;
    std::string id,name,source,description;
    int cost=150;
    float interval=1,scale=1,referenceHeight=72,rate=8;
    bool wholeLawn=false,mugen=false;
    HeroAnimation idle,attack,spin,koRise,koFall,koGround,koBounce,koDead;
    std::vector<HeroMove> moves;
    std::vector<HeroIntro> intros;
    std::vector<std::string> deathSounds;
};
const std::vector<HeroDefinition>& Heroes_Definitions();
struct HeroSoundFile { const char* key; const unsigned char* data; unsigned long size,rawSize; };
const HeroSoundFile* Heroes_SoundFile(const std::string& key);
