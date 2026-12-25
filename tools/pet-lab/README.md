# Pet lab

Offline renderer for the realistic pets. Nothing here ships in the app except the exported WebP layers.

`pet.c` models the tiger as signed distance fields and grows fur strand by strand. Every part is written as its own transparent layer on the same square canvas, so the app stacks and animates them with CSS.

- `pet.c` – the animal, the four ages and the camera.
- `items.h` – shapes of the 12 accessories, 5 clothes, the legend halo and the egg.
- `shade.h` – their materials.
- `main.h` – the command line.

```sh
gcc -O3 -march=native -ffast-math -fopenmp pet.c -o pet -lm
./pet 500 3 cub tail body head blink scarf cap   # size, supersampling, age, layers
python3 sheet.py 420 3                           # review sheet out.png: all stages, all items on the cub
python3 export.py                                # render every app layer into src/assets/pet/tiger (about 4 min on 4 cores)
```

Ages: `cub`, `teen`, `adult`, `legend`. Layers: `tail`, `body`, `head`, `blink` (closed eyes), `egg`, `cracked`, `halo`, the six foods (`apple`, `banana`, `carrot`, `fish`, `bread`, `cookie`), or an item id (the ids of `ACCESSORIES` in `src/lib/pet.ts` and of the clothes in `src/lib/pet-home.ts`). Output is `<age>_<layer>.pam`. Python needs Pillow.

- Items are modelled in the cub's head or body space, and an age is a warp of that space (longer legs, smaller head, wider chest, smaller eyes, longer muzzle, darker stripes), so every item follows every age.
- An item is rendered with the animal as a holdout (`surf(show, hold, occluders)`), so it is cut where the animal is in front, and its shadow on the fur is baked into the item's layer.
- Stacking order: tail, body, clothes, neck item, head (or closed eyes), head item, halo.
- Pivots, in % of the canvas: tail base 56/85 and feet 47/95 at every age; the neck and mouth differ by age (`PIVOTS` in `src/components/pet/TigerPet.tsx`).
- `demo/index.html` is the approved look and motion: breathing, blinking, tail wag, hop on tap, items dropping on.
