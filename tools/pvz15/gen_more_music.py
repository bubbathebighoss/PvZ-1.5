"""Packs the More menu's song into src/Lawn/MoreMusicData.h (v5.29). Bubba bought the song in a game music pack ("Joker of the Pack").
Usage: python tools/pvz15/gen_more_music.py <song.wav>   (needs ffmpeg; the song itself is not kept in the repo as a file)"""
import os, subprocess, sys
out = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'src', 'Lawn', 'MoreMusicData.h')
# the quiet bits at both ends are cut off, so that it starts over without a gap
ogg = subprocess.run(['ffmpeg', '-v', 'error', '-ss', '0.38', '-to', '180.6', '-i', sys.argv[1], '-map_metadata', '-1', '-c:a', 'libvorbis', '-q:a', '4', '-f', 'ogg', '-'],
                     stdout=subprocess.PIPE, check=True).stdout
rows = [','.join(map(str, ogg[i:i + 64])) for i in range(0, len(ogg), 64)]
with open(out, 'w', newline='\n') as f:
    f.write('// Made by tools/pvz15/gen_more_music.py: the song of the More menu\n#pragma once\nstatic const unsigned char kMoreMusic[] = {\n' + ',\n'.join(rows) + '\n};\n')
print(len(ogg) // 1024, 'KB')
