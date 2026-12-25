"""Convert the renderer's .pam layers in the current directory to demo/*.webp."""
import os
import sys
from PIL import Image

out = sys.argv[1] if len(sys.argv) > 1 else 'demo'
for n in 'tail body head blink scarf cap'.split():
    data = open('cub_' + n + '.pam', 'rb').read()
    i = data.index(b'ENDHDR\n') + 7
    h = data[:i].split()
    im = Image.frombytes('RGBA', (int(h[2]), int(h[4])), data[i:])
    im.save(os.path.join(out, n + '.webp'), quality=86, method=6)
