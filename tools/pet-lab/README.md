# Pet lab

Offline renderer for the realistic pets. Nothing here ships in the app except the exported WebP layers.

`pet.c` models the tiger cub as signed distance fields and grows fur strand by strand. Every part is written as its own transparent layer on the same square canvas, so the app stacks and animates them with CSS.

```sh
gcc -O3 -march=native -ffast-math -fopenmp pet.c -o pet -lm
./pet 500 2 tbhcsk   # preview: size, supersampling, layers (about 30 s on 2 cores)
python3 preview.py   # composites out.png: bare, and dressed with closed eyes
./pet 880 3 tbhcsk   # final quality
python3 export.py demo
```

Layers: `t` tail, `b` body, `h` head, `c` head with closed eyes, `s` scarf, `k` cap. Python needs Pillow.

- An item is rendered with the animal as a holdout (`surf(show, hold, occluders)`), so it is cut where the animal is in front, and its shadow on the fur is baked into the item's layer.
- Stacking order: tail, body, neck and body items, head (or closed eyes), head items.
- Pivots, in % of the canvas: neck 47/52, tail base 56/85, feet 47/95.
- `demo/index.html` is the approved look and motion: breathing, blinking, tail wag, hop on tap, items dropping on.
