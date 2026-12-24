#include "Heroes.h"
#include "../LawnApp.h"
#include "sound/SDLSoundManager.h"
#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <zlib.h>
#include <array>
#include <algorithm>
#include <map>
#include <vector>
namespace {
struct Clip { MIX_Audio* audio=nullptr; Uint64 last=0; };
struct Voice { MIX_Track* track=nullptr; std::string key; Uint64 started=0; };
std::map<std::string,Clip> clips;
std::array<Voice,16> voices;
MIX_Mixer* mixer=nullptr;
float cachedVolume=-1;
}
void Heroes_ShutdownAudio(){
    for(auto& v:voices){if(v.track)MIX_DestroyTrack(v.track);v={};}
    for(auto& [key,c]:clips)if(c.audio)MIX_DestroyAudio(c.audio);
    clips.clear();mixer=nullptr;cachedVolume=-1;
}
void Heroes_Play(LawnApp* app,const std::string& key){
    if(!app||!app->mSoundManager||(app->IsMuted()||app->GetSfxVolume()<=0))return;
    auto manager=dynamic_cast<Sexy::SDLSoundManager*>(app->mSoundManager.get());
    if(!manager||!manager->GetMixer())return;
    if(mixer!=manager->GetMixer()){Heroes_ShutdownAudio();mixer=manager->GetMixer();}
    Uint64 now=SDL_GetTicks();
    auto found=clips.find(key);
    if(found!=clips.end()&&now-found->second.last<40)return;
    if(found==clips.end()){
        auto s=Heroes_SoundFile(key);if(!s)return;
        if(clips.size()>=32){
            auto oldest=clips.end();
            for(auto i=clips.begin();i!=clips.end();i++){
                bool playing=false;for(const auto& v:voices)if(v.track&&v.key==i->first&&MIX_TrackPlaying(v.track)){playing=true;break;}
                if(!playing&&(oldest==clips.end()||i->second.last<oldest->second.last))oldest=i;
            }
            if(oldest==clips.end())return;
            // Detach stopped tracks before releasing their cached audio.
            for(auto& v:voices)if(v.key==oldest->first){MIX_SetTrackAudio(v.track,nullptr);v.key.clear();}
            MIX_DestroyAudio(oldest->second.audio);clips.erase(oldest);
        }
        std::vector<unsigned char> raw(s->rawSize);uLongf length=raw.size();
        if(uncompress(raw.data(),&length,s->data,s->size)!=Z_OK||length!=raw.size())return;
        auto audio=MIX_LoadAudio_IO(mixer,SDL_IOFromConstMem(raw.data(),raw.size()),true,true);if(!audio)return;
        found=clips.emplace(key,Clip{audio,0}).first;
    }
    Voice* voice=nullptr;
    for(auto& v:voices)if(!v.track||!MIX_TrackPlaying(v.track)){voice=&v;break;}
    if(!voice){voice=&*std::min_element(voices.begin(),voices.end(),[](const Voice& a,const Voice& b){return a.started<b.started;});MIX_StopTrack(voice->track,0);}
    if(!voice->track)voice->track=MIX_CreateTrack(mixer);
    if(!voice->track)return;
    voice->key=key;voice->started=now;MIX_SetTrackAudio(voice->track,found->second.audio);
    MIX_SetTrackGain(voice->track,(float)app->GetSfxVolume());MIX_PlayTrack(voice->track,0);found->second.last=now;
}

void Heroes_AudioTick(LawnApp* app){
    if(!app)return;
    const float volume=app->IsMuted()?0.f:(float)app->GetSfxVolume();
    if(volume==cachedVolume)return;cachedVolume=volume;
    for(const auto& voice:voices)if(voice.track)MIX_SetTrackGain(voice.track,volume);
}
