"""Convert the renderer's STAGE-LAYER.pam files in the current directory to WebP: python3 export.py OUT_DIR."""
import glob
import os
import sys

from preview import load

out = sys.argv[1]
os.makedirs(out, exist_ok=True)
for path in glob.glob('*.pam'):
    name = path[: -len('.pam')]
    load(name).save(os.path.join(out, name + '.webp'), quality=86, method=6)
