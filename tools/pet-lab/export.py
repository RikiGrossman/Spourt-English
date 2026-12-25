"""Render the app's tiger layers and convert them to WebP in src/assets/pet/tiger/.

usage: python3 export.py [size=560] [supersample=3]
"""
import glob
import os
import subprocess
import sys

from PIL import Image

SIZE = sys.argv[1] if len(sys.argv) > 1 else '560'
SS = sys.argv[2] if len(sys.argv) > 2 else '3'
OUT = os.path.join(os.path.dirname(__file__), '../../src/assets/pet/tiger')
BODY = ['tail', 'body', 'head', 'blink']
ITEMS = ['scarf', 'cap', 'bow', 'headphones', 'glasses', 'grad', 'medal', 'tophat', 'crown', 'ribbon', 'team-medal',
         'gold-medal', 'shirt', 'vest', 'jacket', 'kimono', 'labcoat']
FOODS = ['apple', 'banana', 'carrot', 'fish', 'bread', 'cookie']


def convert(pam, name, size=None):
    data = open(pam, 'rb').read()
    i = data.index(b'ENDHDR\n') + 7
    h = data[:i].split()
    im = Image.frombytes('RGBA', (int(h[2]), int(h[4])), data[i:])
    if size:
        im = im.resize((size, size), Image.LANCZOS)
    im.save(os.path.join(OUT, name + '.webp'), quality=84, method=6)


os.makedirs(OUT, exist_ok=True)
for stage in ('cub', 'teen', 'adult', 'legend'):
    extra = ['egg', 'cracked', *FOODS] if stage == 'cub' else ['halo'] if stage == 'legend' else []
    subprocess.run(['./pet', SIZE, SS, stage, *BODY, *ITEMS, *extra], check=True)
    for name in BODY + ITEMS + extra:
        food = name in FOODS
        key = name if food or name in ('egg', 'cracked', 'halo') else f'{stage}-{name}'
        convert(f'{stage}_{name}.pam', key, 144 if food else None)
for f in glob.glob('*.pam'):
    os.remove(f)
files = glob.glob(OUT + '/*.webp')
print(len(files), 'files,', sum(map(os.path.getsize, files)) // 1024, 'KB')
