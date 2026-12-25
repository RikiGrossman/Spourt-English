# Pet lab

Offline renderer for the realistic pets. Nothing here ships in the app except the exported WebP layers.

`pet.c` models the tiger as signed distance fields and grows fur strand by strand; `items.h` holds what it wears. Every part is written as its own transparent layer on the same square canvas, so the app stacks and animates them with CSS.

```sh
gcc -O3 -march=native -ffast-math -fopenmp pet.c -o pet -lm
./pet 450 2 cub tail,body,head,shirt,scarf   # size, supersampling, stage, layers -> STAGE-LAYER.pam
./pet 450 2 egg egg
python3 preview.py out.png egg cub cub:shirt,scarf,cap   # composites pets side by side
./pet 880 3 cub tail,body,head,blink         # final quality
python3 export.py OUT_DIR                    # .pam -> .webp
python3 sheet.py out.png                     # the labelled sheet for approving the look
```

- Stages: `egg`, `cub`, `teen`, `adult`, `legend`. The proportions of each are one row of `STG` in `pet.c`. The legend's golden glow is `aura()` in `preview.py`.
- Animal layers: `tail`, `body`, `head`, `blink` (head with closed eyes).
- Head: `cap`, `bow`, `headphones`, `grad`, `tophat`, `crown`. Face: `glasses`. Neck: `scarf`, `medal`, `ribbon`, `team-medal`, `gold-medal`. Clothes: `shirt`, `vest`, `jacket`, `kimono`, `labcoat`. The names are the ids used in `src/lib/pet.ts` and `src/lib/pet-home.ts`.
- Stacking order: tail, body, clothes, neck item, head (or closed eyes), head item, face item.
- An item is rendered with the animal as a holdout (`surf(show, hold, occluders)`), so it is cut where the animal is in front, and its shadow on the fur is baked into the item's layer.
- Head items are modelled in head space, and clothes and medals from the body's own surface, so they follow the shape of each stage.
- A stage takes about 45 s at preview size on 2 cores, and an item 2–4 s.
- Pivots of the cub, in % of the canvas: neck 47/52, tail base 56/85, feet 47/95.
- `demo/index.html` is the motion that was approved: breathing, blinking, tail wag, hop on tap, items dropping on.
- Python needs Pillow; `sheet.py` also needs Playwright.
