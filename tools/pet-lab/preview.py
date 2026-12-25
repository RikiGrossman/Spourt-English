"""Preview sheet: python3 preview.py out.png "cub:shirt,scarf" "adult:" ...  (needs the STAGE-LAYER.pam files)."""
import math
import random
import sys

from PIL import Image, ImageChops, ImageDraw, ImageFilter

NECK = {'scarf', 'medal', 'gold-medal', 'team-medal', 'ribbon'}
WEAR = {'shirt', 'vest', 'jacket', 'kimono', 'labcoat'}


def load(name):
    data = open(name + '.pam', 'rb').read()
    i = data.index(b'ENDHDR\n') + 7
    head = data[:i].split()
    return Image.frombytes('RGBA', (int(head[2]), int(head[4])), data[i:])


def aura(layers):
    """The legend's golden glow: light that spreads from the animal's own outline, plus a few sparkles."""
    w = layers[0].width
    shape = Image.new('L', (w, w))
    for layer in layers:
        shape = ImageChops.lighter(shape, layer.getchannel('A'))
    out = Image.new('RGBA', (w, w), (255, 190, 40, 0))
    # fades out before the edge of the canvas, so the glow is never cut
    fade = Image.new('L', (w, w))
    ImageDraw.Draw(fade).rounded_rectangle([w * 0.05] * 2 + [w * 0.95] * 2, w * 0.2, fill=255)
    fade = fade.filter(ImageFilter.GaussianBlur(w * 0.022))
    for radius, gain, color in ((0.075, 1.0, (255, 178, 30)), (0.03, 1.1, (255, 205, 80)), (0.009, 1.5, (255, 240, 180))):
        glow = shape.filter(ImageFilter.GaussianBlur(radius * w)).point(lambda a, g=gain: min(255, int(a * g)))
        glow = ImageChops.multiply(glow, fade)
        out.alpha_composite(Image.merge('RGBA', [Image.new('L', (w, w), c) for c in color] + [glow]))
    big = Image.new('RGBA', (w * 3, w * 3), (255, 214, 90, 0))
    draw = ImageDraw.Draw(big)
    rnd = random.Random(4)
    for i in range(16):
        a = math.radians(-205 + i * 230 / 15)
        x, y = w * 3 * (0.46 + (0.33 + 0.08 * rnd.random()) * math.cos(a)), w * 3 * (0.50 + (0.38 + 0.08 * rnd.random()) * math.sin(a))
        r = w * 3 * (0.008 + 0.014 * rnd.random())
        pts = [(x + (r if k % 2 == 0 else r * 0.24) * math.cos(k * math.pi / 4), y + (r if k % 2 == 0 else r * 0.24) * math.sin(k * math.pi / 4)) for k in range(8)]
        draw.polygon(pts, fill=(255, 246, 205, 255))
    stars = big.resize((w, w), Image.LANCZOS)
    halo = stars.filter(ImageFilter.GaussianBlur(w * 0.006))
    halo.putalpha(halo.getchannel('A').point(lambda a: min(255, a * 2)))
    out.alpha_composite(halo)
    out.alpha_composite(stars)
    return out


def pet(spec, bg=(205, 232, 222, 255)):
    """Stacks the layers of one pet: tail, body, clothes, neck, head, then what is on the head and the glasses."""
    stage, items = (spec.split(':') + [''])[:2]
    items = [i for i in items.split(',') if i]
    if stage == 'egg':
        names = ['egg']
    else:
        head = 'blink' if 'blink' in items else 'head'
        items = [i for i in items if i != 'blink']
        names = ['tail', 'body', *[i for i in items if i in WEAR], *[i for i in items if i in NECK], head]
        names += sorted((i for i in items if i not in WEAR | NECK), key=lambda i: i == 'glasses')
    layers = [load(f'{stage}-{n}') for n in names]
    im = Image.new('RGBA', layers[0].size, bg)
    if stage == 'legend':
        layers.insert(0, aura(layers[:2] + [layers[names.index(head)]]))
    for layer in layers:
        im.alpha_composite(layer)
    return im


if __name__ == '__main__':
    cells = [pet(s) for s in sys.argv[2:]]
    w, cols = cells[0].width, min(4, len(cells))
    out = Image.new('RGB', (w * cols, w * -(-len(cells) // cols)))
    for i, c in enumerate(cells):
        out.paste(c.convert('RGB'), (i % cols * w, i // cols * w))
    out.save(sys.argv[1])
