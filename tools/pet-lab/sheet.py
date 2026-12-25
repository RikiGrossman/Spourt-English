"""Render and lay out the review sheet: every stage, and every item on the cub.
usage: python3 sheet.py [tile=300] [supersample=2]"""
import subprocess
import sys
from PIL import Image, ImageDraw, ImageFilter, ImageFont

SIZE = int(sys.argv[1]) if len(sys.argv) > 1 else 300
SS = sys.argv[2] if len(sys.argv) > 2 else '2'
STAGES = [('egg', 'ביצה'), ('cracked', 'בקיעה'), ('cub', 'גור'), ('teen', 'מתבגר'), ('adult', 'בוגר'), ('legend', 'אגדה')]
ITEMS = [('scarf', 'צעיף'), ('cap', 'כובע מצחייה'), ('bow', 'פפיון'), ('headphones', 'אוזניות'), ('glasses', 'משקפי שמש'),
         ('grad', 'כובע סיום'), ('medal', 'מדליה'), ('tophat', 'מגבעת'), ('crown', 'כתר'), ('ribbon', 'סרט הקבוצה'),
         ('team-medal', 'עיטור הקבוצה'), ('gold-medal', 'מדליית ניצחון'), ('shirt', 'חולצה'), ('vest', 'אפוד'),
         ('jacket', "ז'קט"), ('kimono', 'חגורה שחורה'), ('labcoat', 'חלוק מדענים')]
COMBO = (['crown', 'glasses', 'medal', 'jacket'], 'ארבעה פריטים יחד')
HEAD = {'cap', 'bow', 'headphones', 'glasses', 'grad', 'tophat', 'crown'}
CLOTHES = {'shirt', 'vest', 'jacket', 'kimono', 'labcoat'}


def render(stage, layers):
    subprocess.run(['./pet', str(SIZE), SS, stage, *layers], check=True)


def layer(stage, name):
    data = open(f'{stage}_{name}.pam', 'rb').read()
    i = data.index(b'ENDHDR\n') + 7
    h = data[:i].split()
    return Image.frombytes('RGBA', (int(h[2]), int(h[4])), data[i:])


def tile(stage, worn=(), egg=None):
    im = Image.new('RGBA', (SIZE, SIZE), (191, 230, 211, 255))
    d = ImageDraw.Draw(im)
    d.rectangle([0, SIZE * 0.78, SIZE, SIZE], fill=(142, 207, 176, 255))

    def soft(box, fill, blur):
        s = Image.new('RGBA', im.size)
        ImageDraw.Draw(s).ellipse([v * SIZE for v in box], fill=fill)
        im.alpha_composite(s.filter(ImageFilter.GaussianBlur(SIZE * blur)))

    if stage == 'legend':
        m = Image.new('L', im.size)
        ImageDraw.Draw(m).ellipse([v * SIZE for v in (0.12, 0.06, 0.82, 0.82)], fill=215)
        glow = Image.new('RGBA', im.size, (255, 208, 72, 0))
        glow.putalpha(m.filter(ImageFilter.GaussianBlur(SIZE * 0.09)))
        im.alpha_composite(glow)
    soft((0.2, 0.895, 0.76, 0.965), (10, 42, 32, 130), 0.012)
    if egg:
        im.alpha_composite(layer('cub', egg))
        return im
    order = ['tail', 'body', *[w for w in worn if w in CLOTHES], *[w for w in worn if w not in CLOTHES | HEAD],
             'head', *[w for w in worn if w in HEAD]]
    for name in order:
        im.alpha_composite(layer(stage, name))
    if stage == 'legend':
        im.alpha_composite(layer(stage, 'halo'))
    return im


render('cub', ['tail', 'body', 'head', 'egg', 'cracked', *[i for i, _ in ITEMS]])
for st in ('teen', 'adult'):
    render(st, ['tail', 'body', 'head'])
render('legend', ['tail', 'body', 'head', 'halo'])

font = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf', SIZE // 14)
COLS, BAR, GAP = 6, SIZE // 9, 8


def heb(t):
    # Pillow without libraqm draws left to right; reversing is enough for these plain Hebrew labels.
    from PIL import features
    return t if features.check('raqm') else t[::-1]


stages = [(tile('cub', egg=k) if k in ('egg', 'cracked') else tile(k), label) for k, label in STAGES]
items = [(tile('cub', [k]), label) for k, label in ITEMS] + [(tile('cub', COMBO[0]), COMBO[1])]
rows = [stages] + [items[i:i + COLS] for i in range(0, len(items), COLS)]
sheet = Image.new('RGB', (COLS * (SIZE + GAP) + GAP, len(rows) * (SIZE + BAR + GAP) + GAP), (18, 53, 44))
d = ImageDraw.Draw(sheet)
for r, row in enumerate(rows):
    y = GAP + r * (SIZE + BAR + GAP)
    for c, (im, label) in enumerate(row):
        x = sheet.width - (c + 1) * (SIZE + GAP)  # right to left
        sheet.paste(im.convert('RGB'), (x, y))
        d.text((x + SIZE / 2, y + SIZE + BAR / 2), heb(label), font=font, fill=(234, 250, 242), anchor='mm')
sheet.save('out.png')
