"""Rebuild embedded Heroes resources from the editable local PNG/WAV assets.
No game execution, Unity installation or Fusion DLL is needed.
"""
from pathlib import Path
import json,struct,zlib,hashlib,os
from contextlib import contextmanager
root=Path(__file__).resolve().parents[2]
assets=root/'heroes-assets';out=root/'src/Lawn'
manifest=json.loads((assets/'manifest.json').read_text())
d=json.loads((assets/'catalogue.json').read_text())
def asset(record):
 p=(assets/record['file']).resolve()
 if not p.is_relative_to(assets.resolve()):raise ValueError('Asset outside heroes-assets')
 return p.read_bytes()
def digest(path):
 h=hashlib.sha256()
 with path.open('rb') as f:
  for block in iter(lambda:f.read(1048576),b''):h.update(block)
 return h.digest()
@contextmanager
def generated(path):
 temporary=path.with_name(path.name+'.generating')
 try:
  with temporary.open('w') as stream:yield stream
  if path.exists() and digest(path)==digest(temporary):temporary.unlink()
  else:os.replace(temporary,path)
 finally:
  if temporary.exists():temporary.unlink()
def q(s):return json.dumps(s,ensure_ascii=True)
def enum(h):return 'SEED_HERO_'+h['skinName'].upper().replace('-','_')
def art(path):return 'hero_'+hashlib.sha256(path.encode()).hexdigest()[:20]
def vec(v):return '{'+','.join(q(x) for x in v)+'}'
def bytearray_cpp(name,b):return 'static const unsigned char '+name+'[]=\n'+ '\n'.join('"'+''.join('\\x%02x'%v for v in b[i:i+4096])+'"' for i in range(0,len(b),4096))+';\n'
with generated(out/'HeroesArtData.h') as f:
 f.write('// Converted existing Hero textures. Included after ModArtData.h.\n#pragma once\n')
 rows=[]
 for path in sorted(manifest['graphics']):
  key=art(path);f.write(bytearray_cpp(key,asset(manifest['graphics'][path])));rows.append('{'+q(key)+','+key+',sizeof('+key+')-1}')
 f.write('static const ModArtFile kHeroesArtFiles[]={'+','.join(rows)+'};\n')
def frame(h,path,ticks):
 g=h.get('frameGeometry',{}).get(path)
 if not g:
  w,he=struct.unpack('>II',asset(manifest['graphics'][path])[16:24]);g=dict(width=w,height=he,left=w//2,top=he)
 return '{'+q(art(path))+','+str(max(1,int(ticks)))+','+','.join(str(g[k]) for k in ['width','height','left','top'])+'}'
def anim(h,paths,ticks=None,rate=None):
 ticks=ticks or [];return '{{'+','.join(frame(h,p,ticks[i] if i<len(ticks) else 1) for i,p in enumerate(paths))+'},'+str(rate or h.get('animationRate',8))+'}'
def ko(h,kind):
 a=h.get('koAnimations',{}).get(kind,{})
 return anim(h,a.get('frames',[]),a.get('frameTicks',[]),h.get('koAnimationRate',h.get('animationRate',8)))
hero_rows=[];move_kinds=set()
for h in d['characters']:
 moves=[]
 imported_moves=list(h.get('moves',[]))
 if h.get('customMoveset') and h.get('spinFrames'):imported_moves.append(dict(id='standard-spin',name='Spin Attack',kind='spin',moveToTarget=True,frames=h['spinFrames'],sounds=['vanilla/jump']))
 for m in imported_moves:
  move_kinds.add(m['kind'])
  moves.append('{'+','.join([q(m['id']),q(m['name']),q(m['kind']),anim(h,m.get('frames',[]),m.get('frameTicks',[])),anim(h,m.get('effectFrames',[]),m.get('effectTicks',[])),anim(h,m.get('projectileFrames',[]),m.get('projectileTicks',[])),str(m.get('moveToTarget',False)).lower(),str(m.get('hits',1)),str(m.get('radius',0)),str(m.get('windup',0)),str(0 if h.get('unlimitedMoveRange') else m.get('maxStartRange',0)),vec(m.get('sounds',[])),vec(m.get('voiceSounds',[])),vec(m.get('impactSounds',[]))])+'}')
 intros=[]
 for a in h.get('intros',[]):intros.append('{'+anim(h,a.get('frames',[]),a.get('frameTicks',[]))+','+vec(a.get('sounds',[]))+'}')
 row='{'+','.join(['SeedType::'+enum(h),q(h['id']),q(h['realName']),q(h.get('sourceGame','')),q(h.get('almanac','')),str(h['sunCost']),str(h.get('attackInterval',1)),str(h.get('spriteScale',1)),str(h.get('displayHeight',h.get('nativeHeight',72))),str(h.get('animationRate',8)),str(h.get('targetsWholeLawn',False)).lower(),str(h.get('sourceGame')=='mugen').lower(),anim(h,h['idleFrames'],h.get('idleFrameTicks',[])),anim(h,h['attackFrames']),anim(h,h.get('spinFrames',[])),*[ko(h,k) for k in ['rise','fall','ground','bounce','dead']],'{'+','.join(moves)+'}','{'+','.join(intros)+'}',vec(h.get('koSounds',[]))])+'}'
 hero_rows.append(row)
(out/'HeroesData.cpp').write_text('#include "HeroesData.h"\nconst std::vector<HeroDefinition>& Heroes_Definitions(){static const std::vector<HeroDefinition> data={\n'+',\n'.join(hero_rows)+'};return data;}\n')
with generated(out/'HeroesSounds.cpp') as f:
 f.write('#include "HeroesData.h"\n#include <cstring>\n')
 sounds=[]
 for i,(key,s) in enumerate(d['sounds'].items()):
  raw=asset(manifest['sounds'][key]);name='heroSound'+str(i);f.write(bytearray_cpp(name,zlib.compress(raw,9)));sounds.append('{'+q(key)+','+name+',sizeof('+name+')-1,'+str(len(raw))+'}')
 f.write('static const HeroSoundFile sounds[]={'+','.join(sounds)+'};\nconst HeroSoundFile* Heroes_SoundFile(const std::string& key){for(const auto& s:sounds)if(key==s.key)return &s;return nullptr;}\n')

(Path(__file__).parent/'asset-import.json').write_text(json.dumps(dict(heroes=len(d['characters']),sprites=len(rows),sounds=len(sounds),moveKinds=sorted(move_kinds),skinsPerHero=1,alternateSkinsIncluded=False,source='existing locally authorized Fusion Heroes embedded assets; image orientation converted, PCM unchanged'),indent=2))
(Path(__file__).parent/'hero-enums.inc').write_text('\n'.join('\t'+enum(h)+',' for h in d['characters'])+'\n')
(Path(__file__).parent/'hero-defs.inc').write_text('\n'.join('{ .mSeedType=SeedType::'+enum(h)+', .mPlantImage=nullptr, .mReanimationType=ReanimationType::REANIM_NONE, .mPacketIndex=0, .mSeedCost='+str(h['sunCost'])+', .mRefreshTime=750, .mSubClass=PlantSubClass::SUBCLASS_NORMAL, .mLaunchRate=100, .mPlantName='+q(h['realName'])+' },' for h in d['characters'])+'\n')
print('Imported',len(d['characters']),'heroes,',len(rows),'existing sprites and',len(sounds),'existing sounds.')
