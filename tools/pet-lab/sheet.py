"""One tall contact sheet for approving the look on a phone: python3 sheet.py out.png (run where the .pam files are).

Lays the pets out with HTML, because Pillow does not order Hebrew text by itself. Needs Playwright.
"""
import base64
import io
import sys

from playwright.sync_api import sync_playwright
from preview import pet

# (layers, label, size): the older the tiger, the bigger it is drawn
STAGES = [
    ('egg', 'ביצה', 84),
    ('cub', 'גור', 90),
    ('teen', 'מתבגר', 100),
    ('adult', 'בוגר', 88),
    ('legend', 'אגדה', 96),
]
ACCESSORIES = [
    ('scarf', 'צעיף'),
    ('cap', 'כובע מצחייה'),
    ('bow', 'פפיון'),
    ('headphones', 'אוזניות'),
    ('glasses', 'משקפי שמש'),
    ('grad', 'כובע סיום'),
    ('medal', 'מדליה'),
    ('tophat', 'מגבעת'),
    ('crown', 'כתר'),
    ('ribbon', 'סרט הקבוצה'),
    ('team-medal', 'עיטור הקבוצה'),
    ('gold-medal', 'מדליית ניצחון'),
]
WEAR = [
    ('shirt', 'חולצה'),
    ('vest', 'אפוד'),
    ('jacket', "ז'קט"),
    ('kimono', 'חגורה שחורה'),
    ('labcoat', 'חלוק מדענים'),
    ('shirt,medal,cap,glasses', 'הכול ביחד'),
]


def cell(spec, label, size=100):
    buf = io.BytesIO()
    pet(spec, (0, 0, 0, 0)).save(buf, 'PNG')
    src = base64.b64encode(buf.getvalue()).decode()
    return f'<figure><div><img style="width:{size}%" src="data:image/png;base64,{src}"></div><figcaption>{label}</figcaption></figure>'


def section(title, cells, cls=''):
    return f'<h2>{title}</h2><section class="{cls}">{"".join(cells)}</section>'


html = f"""<!doctype html><html lang="he" dir="rtl"><meta charset="utf-8"><style>
body{{margin:0;width:540px;padding:16px 12px;box-sizing:border-box;background:#d3ebe1;color:#12352c;font-family:Rubik,'Open Sans',sans-serif}}
h1{{font-size:30px;margin:0;text-align:center}}h2{{font-size:22px;margin:18px 4px 8px}}
section{{display:flex;flex-wrap:wrap;justify-content:center;gap:8px}}
figure{{margin:0;width:calc((100% - 16px)/3);background:#f3fbf7;border-radius:16px;overflow:hidden;text-align:center}}
figure div{{aspect-ratio:1;display:flex;align-items:flex-end;justify-content:center}}img{{display:block}}
figcaption{{font-weight:700;font-size:17px;padding:2px 2px 8px}}
.big figure:nth-child(n+4){{width:calc((100% - 8px)/2)}}.big figcaption{{font-size:20px}}
</style><h1>הנמר של Sprout</h1>
{section('חמשת השלבים', [cell(s, n, z) for s, n, z in STAGES], 'big')}
{section('12 האביזרים, על הגור', [cell('cub:' + i, n) for i, n in ACCESSORIES])}
{section('5 הבגדים, על הגור', [cell('cub:' + i, n) for i, n in WEAR])}"""
with sync_playwright() as p:
    browser = p.chromium.launch()
    page = browser.new_page(viewport={'width': 540, 'height': 800}, device_scale_factor=2)
    page.set_content(html)
    page.screenshot(path=sys.argv[1], full_page=True)
    browser.close()
