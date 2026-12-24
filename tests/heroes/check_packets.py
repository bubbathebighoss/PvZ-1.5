"""Compile and exercise the production portrait renderer without starting the game."""
from pathlib import Path
import hashlib,json,struct,zlib,subprocess,tempfile
source=Path(__file__).resolve().parents[2]
assets=source/'heroes-assets'
manifest=json.loads((assets/'manifest.json').read_text())
catalogue=json.loads((assets/'catalogue.json').read_text())
test=Path(tempfile.mkdtemp(prefix='pvz15-packets-',dir='/private/tmp'))

def png(path):
    data=path.read_bytes(); w,h=struct.unpack('>II',data[16:24]);pos=8;packed=b''
    while pos<len(data):
        n=struct.unpack('>I',data[pos:pos+4])[0]
        if data[pos+4:pos+8]==b'IDAT':packed+=data[pos+8:pos+8+n]
        pos+=n+12
    raw=zlib.decompress(packed);pixels=[]
    for y in range(h):
        row=raw[y*(w*4+1):(y+1)*(w*4+1)];assert row[0]==0
        for x in range(w):
            r,g,b,a=row[1+x*4:5+x*4];pixels.append((a<<24)|(r<<16)|(g<<8)|b)
    return w,h,pixels

with (test/'images.bin').open('wb') as f:
    for hero in catalogue['characters']:
        path=hero['idleFrames'][0];key=('hero_'+hashlib.sha256(path.encode()).hexdigest()[:20]).encode()
        w,h,pixels=png(assets/manifest['graphics'][path]['file'])
        f.write(struct.pack('<I',len(key))+key+struct.pack('<II',w,h)+struct.pack('<'+'I'*len(pixels),*pixels))

packet=(source/'src/Lawn/SeedPacket.cpp').read_text()
start=packet.index('void SeedPacketDrawSeed(')
prefix=packet[start:packet.index('Image* aImage =',start)]
fixture=r'''
#include "Lawn/Heroes.h"
#include "graphics/MemoryImage.h"
#include <cassert>
#include <cmath>
#include <fstream>
#include <map>
#include <iostream>
using namespace Sexy;
std::map<std::string,MemoryImage> images;
Image* ModArt_Get(const char* key){auto i=images.find(key);return i==images.end()?nullptr:&i->second;}
const HeroDefinition* Heroes_Get(SeedType seed){for(const auto& h:Heroes_Definitions())if(h.seed==seed)return &h;return nullptr;}
int fallbacks=0;
'''+prefix+r'''
    ++fallbacks;
}
bool same(const Rect&a,const Rect&b){return a.mX==b.mX&&a.mY==b.mY&&a.mWidth==b.mWidth&&a.mHeight==b.mHeight;}
int main(int argc,char**argv){
    std::ifstream in(argv[1],std::ios::binary);
    for(int i=0;i<28;++i){
        uint32_t n,w,h;in.read((char*)&n,4);std::string key(n,' ');in.read(key.data(),n);
        in.read((char*)&w,4);in.read((char*)&h,4);auto& image=images[key];image.w=w;image.h=h;
        image.pixels.resize(w*h);in.read((char*)image.pixels.data(),w*h*4);assert(in.good());
    }
    int checked=0;
    for(const auto& hero:Heroes_Definitions()){
        auto& image=images.at(hero.idle.frames.front().art);
        int left=image.w,top=image.h,right=-1,bottom=-1;
        for(int y=0;y<image.h;++y)for(int x=0;x<image.w;++x)if(image.pixels[y*image.w+x]>>24){
            left=std::min(left,x);right=std::max(right,x);top=std::min(top,y);bottom=std::max(bottom,y);
        }
        assert(right>=left);Rect bounds(left,top,right-left+1,bottom-top+1);
        for(float sx:{.5f,1.f,1.5f,2.7f,3.f})for(float sy:{.75f,1.f,2.7f})
        for(int slot:{0,7,8,19,27})for(bool tinted:{false,true})for(bool imitater:{false,true}){
            float x=14+(slot%8)*58*sx,y=16+(slot/8)*80*sy;
            std::vector<Draw> draws;Graphics g;g.draws=&draws;
            g.mScaleX=sx;g.mScaleY=sy;g.mTransX=13;g.mTransY=21;g.mColorizeImages=tinted;g.mColor=tinted?81:255;
            Rect parentClip=g.mClipRect;
            for(int repeat=0;repeat<2;++repeat){
                SeedPacketDrawSeed(&g,x,y,imitater?SEED_IMITATER:hero.seed,imitater?hero.seed:SEED_NONE,999,-999,.001f);
                assert(draws.size()==(size_t)repeat+1);const auto& d=draws.back();
                assert(same(d.source,bounds));
                int ax=std::lround(x+4*sx)+13,ay=std::lround(y+8*sy)+21;
                int aw=std::lround(42*sx),ah=std::lround(44*sy);
                assert(d.dest.mX>=ax&&d.dest.mY>=ay);
                assert(d.dest.mX+d.dest.mWidth<=ax+aw&&d.dest.mY+d.dest.mHeight<=ay+ah);
                assert(std::abs(2*d.dest.mX+d.dest.mWidth-(2*ax+aw))<=1);
                assert(std::abs(2*d.dest.mY+d.dest.mHeight-(2*ay+ah))<=1);
                assert(d.dest.mY+d.dest.mHeight<y+54*sy+21);
                float fit=std::min((float)aw/bounds.mWidth,(float)ah/bounds.mHeight);
                assert(std::abs(d.dest.mWidth-bounds.mWidth*fit)<=.51f);
                assert(std::abs(d.dest.mHeight-bounds.mHeight*fit)<=.51f);
                assert(d.tinted==tinted&&d.color==g.mColor);
                assert(same(g.mClipRect,parentClip)&&g.mScaleX==sx&&g.mScaleY==sy);
                assert(same(d.clip,Rect(ax,ay,aw,ah)));
                if(repeat)assert(same(draws.front().dest,d.dest));
                ++checked;
            }
        }
        assert(image.reads==1); // cached alpha bounds, no repeated pixel scan
    }
    assert(fallbacks==0);Graphics g;std::vector<Draw> draws;g.draws=&draws;
    SeedPacketDrawSeed(&g,0,0,SEED_PEASHOOTER,SEED_NONE,5,8,.5f);assert(fallbacks==1&&draws.empty());
    g.mClipRect=Rect(10,20,15,18);
    assert(Heroes_DrawPacket(&g,Heroes_Definitions().front().seed,0,0));
    assert(draws.size()==1&&same(draws.back().clip,Rect(10,20,15,18)));
    assert(same(g.mClipRect,Rect(10,20,15,18)));draws.clear();
    g.mScaleX=0;assert(Heroes_DrawPacket(&g,Heroes_Definitions().front().seed,0,0));assert(draws.empty());
    std::cout<<"PASS: "<<checked<<" production portrait draws; 28 real default sprites, scaling, centering, cost clearance, tint, caching, Imitater routing and vanilla fallback. No game launch.\n";
}
'''
(test/'packets.cpp').write_text(fixture)
compiler=['clang++','-std=c++20','-O0','-isysroot','/Library/Developer/CommandLineTools/SDKs/MacOSX26.5.sdk',
          '-I'+str(Path(__file__).parent/'packet-stubs'),'-I'+str(source/'src')]
subprocess.run(compiler+[str(test/'packets.cpp'),str(source/'src/Lawn/HeroSeedArtwork.cpp'),str(source/'src/Lawn/HeroesData.cpp'),'-o',str(test/'packets')],check=True)
subprocess.run([str(test/'packets'),str(test/'images.bin')],check=True)
report=dict(result='PASS',heroes=28,productionDraws=16800,alphaBoundsCached=True,packetScales=[.5,1,1.5,2.7,3],nonuniformScaling=True,imitaterRouting=True,vanillaFallback=True,inheritedClipping=True,gameLaunched=False)
(test/'packet-checks.json').write_text(json.dumps(report,indent=2))
print('Report:',test/'packet-checks.json')
