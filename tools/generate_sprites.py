"""Generates the ship sprites for Orbital Siege (all facing UP; the game rotates enemies 180 degrees).
Run:  python tools/generate_sprites.py      (needs Pillow)   Output: assets/sprites/*.png"""
# Imports provide drawing primitives, image operations, and file/path handling for generated sprite assets.
import os, math, random
from PIL import Image, ImageDraw, ImageChops, ImageFilter

SS = 4  # supersampling for smooth edges
OUT = os.path.join(os.path.dirname(__file__), "..", "assets", "sprites")

# Function definition: creates one reusable sprite or drawing operation.
def shade(c, k):
    return tuple(max(0, min(255, int(v * k))) for v in c[:3]) + (255,)

class Canvas:
    def __init__(self, size):
        self.n = size * SS
        self.img = Image.new("RGBA", (self.n, self.n), (0, 0, 0, 0))
    def P(self, pts):                       # normalised -> pixel
        return [(x * self.n, y * self.n) for x, y in pts]
    def mirror(self, half):                 # right-half outline -> full symmetric polygon
        left = [(1 - x, y) for x, y in reversed(half)]
        return half + left
    def part(self, pts, color, outline=(10, 12, 25, 255), bevel=0.012):
        """filled polygon with bevel lighting (light from upper-left) and a dark outline"""
        mask = Image.new("L", (self.n, self.n), 0)
        ImageDraw.Draw(mask).polygon(self.P(pts), fill=255)
        d = max(2, int(bevel * self.n))
        lit = ImageChops.subtract(mask, ImageChops.offset(mask, d, d))     # upper-left rim
        dark = ImageChops.subtract(mask, ImageChops.offset(mask, -d, -d))  # lower-right rim
        layer = Image.new("RGBA", (self.n, self.n), color)
        self.img.paste(layer, (0, 0), mask)
        self.img.paste(Image.new("RGBA", (self.n, self.n), shade(color, 1.45)), (0, 0), lit)
        self.img.paste(Image.new("RGBA", (self.n, self.n), shade(color, 0.6)), (0, 0), dark)
        ImageDraw.Draw(self.img).line(self.P(pts + [pts[0]]), fill=outline, width=max(2, int(0.008 * self.n)), joint="curve")
    def sym(self, half, color, **kw):
        self.part(self.mirror(half), color, **kw)
    def ellipse(self, cx, cy, rx, ry, color, outline=(10, 12, 25, 255)):
        b = [(cx - rx) * self.n, (cy - ry) * self.n, (cx + rx) * self.n, (cy + ry) * self.n]
        ImageDraw.Draw(self.img).ellipse(b, fill=color, outline=outline, width=max(2, int(0.006 * self.n)))
    def glow(self, cx, cy, r, color):
        g = Image.new("RGBA", (self.n, self.n), (0, 0, 0, 0))
        ImageDraw.Draw(g).ellipse([(cx - r) * self.n, (cy - r) * self.n, (cx + r) * self.n, (cy + r) * self.n], fill=color)
        g = g.filter(ImageFilter.GaussianBlur(r * self.n * 0.5))
        self.img = Image.alpha_composite(self.img, g)
    def line(self, a, b, color, w):
        ImageDraw.Draw(self.img).line(self.P([a, b]), fill=color, width=int(w * self.n))
    def save(self, name, size):
        out = self.img.resize((size, size), Image.LANCZOS)
        out.save(os.path.join(OUT, name + ".png"))
        return out

def engine(c, x, y, r=0.05):
    c.ellipse(x, y, r, r * 0.8, (40, 44, 60, 255))
    c.glow(x, y + 0.03, r * 1.3, (255, 150, 50, 200))
    c.ellipse(x, y + 0.01, r * 0.55, r * 0.4, (255, 235, 170, 255), outline=(255, 160, 60, 255))

def cockpit(c, x, y, rx, ry, col=(120, 220, 255, 255)):
    c.ellipse(x, y, rx, ry, col)
    c.ellipse(x - rx * 0.25, y - ry * 0.3, rx * 0.4, ry * 0.3, (230, 250, 255, 255), outline=(230, 250, 255, 0))

def fighter(size=128):
    c = Canvas(size); body = (70, 150, 235, 255); wing = (50, 105, 190, 255); trim = (235, 240, 250, 255)
    c.sym([(0.5, 0.52), (0.62, 0.50), (0.97, 0.80), (0.95, 0.90), (0.60, 0.80)], wing)
    c.sym([(0.5, 0.06), (0.57, 0.28), (0.60, 0.55), (0.56, 0.84), (0.5, 0.88)], body)
    c.sym([(0.5, 0.70), (0.53, 0.70), (0.54, 0.84), (0.5, 0.86)], trim)
    c.line((0.78, 0.74), (0.90, 0.86), (255, 90, 80, 255), 0.018); c.line((0.22, 0.74), (0.10, 0.86), (255, 90, 80, 255), 0.018)
    engine(c, 0.44, 0.89); engine(c, 0.56, 0.89)
    cockpit(c, 0.5, 0.36, 0.05, 0.095)
    return c.save("player_fighter", size)

def tank(size=128):
    c = Canvas(size); body = (80, 170, 95, 255); armor = (55, 120, 70, 255); trim = (210, 225, 200, 255)
    c.part([(0.70, 0.34), (0.94, 0.38), (0.96, 0.80), (0.72, 0.84)], armor); c.part([(0.06, 0.38), (0.30, 0.34), (0.28, 0.84), (0.04, 0.80)], armor)
    c.sym([(0.5, 0.08), (0.62, 0.14), (0.73, 0.30), (0.74, 0.80), (0.64, 0.90), (0.5, 0.92)], body)
    c.sym([(0.5, 0.20), (0.62, 0.30), (0.62, 0.50), (0.5, 0.55)], armor)
    c.line((0.83, 0.42), (0.83, 0.76), trim, 0.016); c.line((0.17, 0.42), (0.17, 0.76), trim, 0.016)
    engine(c, 0.38, 0.93, 0.06); engine(c, 0.62, 0.93, 0.06)
    cockpit(c, 0.5, 0.30, 0.07, 0.07)
    return c.save("player_tank", size)

def interceptor(size=128):
    c = Canvas(size); body = (255, 205, 80, 255); wing = (220, 130, 40, 255); dark = (80, 60, 40, 255)
    c.sym([(0.5, 0.44), (0.58, 0.46), (0.98, 0.93), (0.70, 0.91), (0.58, 0.80)], wing)
    c.sym([(0.5, 0.02), (0.55, 0.25), (0.58, 0.60), (0.55, 0.88), (0.5, 0.90)], body)
    c.sym([(0.5, 0.60), (0.54, 0.62), (0.55, 0.86), (0.5, 0.88)], dark)
    engine(c, 0.5, 0.91, 0.055)
    cockpit(c, 0.5, 0.30, 0.035, 0.085)
    return c.save("player_interceptor", size)

def scout(size=128, chaser=False):
    c = Canvas(size)
    body = (235, 85, 80, 255) if not chaser else (240, 110, 200, 255)
    wing = shade(body, 0.7)
    if chaser:   # extra spikes
        c.sym([(0.5, 0.40), (0.6, 0.44), (0.99, 0.55), (0.70, 0.70)], wing)
    c.sym([(0.5, 0.08), (0.60, 0.40), (0.92, 0.86), (0.64, 0.74), (0.5, 0.82)], wing)
    c.sym([(0.5, 0.14), (0.56, 0.42), (0.60, 0.70), (0.5, 0.80)], body)
    c.ellipse(0.5, 0.42, 0.045, 0.06, (255, 235, 120, 255)); c.glow(0.5, 0.42, 0.05, (255, 220, 80, 120))
    engine(c, 0.5, 0.84, 0.045)
    return c.save("enemy_chaser" if chaser else "enemy_scout", size)

def bomber(size=128):
    c = Canvas(size); body = (250, 150, 55, 255); wing = (190, 95, 35, 255); metal = (90, 90, 110, 255)
    c.sym([(0.5, 0.30), (0.70, 0.32), (0.98, 0.62), (0.96, 0.82), (0.66, 0.78)], wing)
    c.sym([(0.5, 0.06), (0.64, 0.16), (0.74, 0.40), (0.72, 0.72), (0.60, 0.88), (0.5, 0.90)], body)
    c.part([(0.36, 0.46), (0.64, 0.46), (0.64, 0.62), (0.36, 0.62)], metal)
    for x in (0.42, 0.5, 0.58): c.ellipse(x, 0.54, 0.025, 0.025, (255, 90, 60, 255))
    c.ellipse(0.84, 0.72, 0.045, 0.045, metal); c.ellipse(0.16, 0.72, 0.045, 0.045, metal)
    engine(c, 0.40, 0.92); engine(c, 0.60, 0.92)
    cockpit(c, 0.5, 0.24, 0.06, 0.07, (255, 240, 150, 255))
    return c.save("enemy_bomber", size)

def sniper(size=128):
    c = Canvas(size); body = (170, 100, 245, 255); wing = (110, 60, 180, 255); metal = (60, 55, 80, 255)
    c.sym([(0.5, 0.50), (0.60, 0.54), (0.90, 0.80), (0.60, 0.80)], wing)
    c.part([(0.47, 0.00), (0.53, 0.00), (0.54, 0.34), (0.46, 0.34)], metal)          # long barrel
    c.sym([(0.5, 0.28), (0.60, 0.42), (0.62, 0.72), (0.56, 0.88), (0.5, 0.90)], body)
    c.ellipse(0.5, 0.50, 0.06, 0.07, (255, 90, 220, 255)); c.glow(0.5, 0.50, 0.08, (255, 90, 220, 140))
    engine(c, 0.5, 0.92, 0.05)
    return c.save("enemy_sniper", size)

def boss(size=256):
    c = Canvas(size); body = (205, 55, 65, 255); wing = (135, 30, 45, 255); metal = (70, 70, 95, 255); trim = (240, 200, 90, 255)
    c.sym([(0.5, 0.36), (0.68, 0.34), (0.99, 0.52), (0.97, 0.70), (0.80, 0.78), (0.62, 0.66)], wing)
    for x in (0.86, 0.14):  # wing cannons
        c.part([(x - 0.035, 0.52), (x + 0.035, 0.52), (x + 0.03, 0.88), (x - 0.03, 0.88)], metal)
        c.ellipse(x, 0.88, 0.03, 0.03, (255, 100, 60, 255))
    c.sym([(0.5, 0.04), (0.62, 0.14), (0.74, 0.40), (0.72, 0.72), (0.62, 0.90), (0.5, 0.94)], body)
    c.sym([(0.5, 0.22), (0.60, 0.30), (0.64, 0.56), (0.5, 0.64)], wing)
    c.sym([(0.5, 0.10), (0.53, 0.12), (0.58, 0.36), (0.5, 0.30)], trim)
    c.glow(0.5, 0.52, 0.12, (255, 80, 60, 200)); c.ellipse(0.5, 0.52, 0.06, 0.06, (255, 220, 120, 255), outline=(255, 100, 60, 255))
    for x in (0.38, 0.5, 0.62): engine(c, x, 0.94, 0.045)
    return c.save("enemy_boss", size)

def asteroid(size=128):
    random.seed(7)
    c = Canvas(size); n = 11; pts = []
    for i in range(n):
        a = 2 * math.pi * i / n; r = random.uniform(0.36, 0.48)
        pts.append((0.5 + r * math.cos(a), 0.5 + r * math.sin(a)))
    c.part(pts, (128, 116, 104, 255), outline=(40, 36, 32, 255), bevel=0.03)
    for _ in range(5):
        cx, cy, r = random.uniform(0.3, 0.7), random.uniform(0.3, 0.7), random.uniform(0.04, 0.09)
        c.ellipse(cx, cy, r, r * 0.85, (92, 82, 74, 255), outline=(60, 54, 48, 255))
    return c.save("asteroid", size)

# ------------------------------------------------------------------ projectiles (non-square, facing UP)
def _layer(w, h):
    return Image.new("RGBA", (w * SS, h * SS), (0, 0, 0, 0))

def _finish(img, w, h, name):
    out = img.resize((w, h), Image.LANCZOS)
    out.save(os.path.join(OUT, name + ".png"))
    return out

def _blur_add(img, draw_fn, radius):
    g = Image.new("RGBA", img.size, (0, 0, 0, 0)); draw_fn(ImageDraw.Draw(g))
    return Image.alpha_composite(img, g.filter(ImageFilter.GaussianBlur(radius * SS)))

def blaster(name, col):
    w, h = 32, 64; img = _layer(w, h); W, H = w * SS, h * SS
    img = _blur_add(img, lambda d: d.rounded_rectangle([W * .25, H * .08, W * .75, H * .92], W * .25, fill=col[:3] + (190,)), 4)
    d = ImageDraw.Draw(img)
    d.rounded_rectangle([W * .36, H * .12, W * .64, H * .88], W * .14, fill=col[:3] + (255,))
    d.rounded_rectangle([W * .43, H * .18, W * .57, H * .74], W * .07, fill=(255, 255, 255, 255))
    return _finish(img, w, h, name)

def pellet(name, col):
    w = h = 32; img = _layer(w, h); W = w * SS
    img = _blur_add(img, lambda d: d.ellipse([W * .12, W * .12, W * .88, W * .88], fill=col[:3] + (200,)), 4)
    d = ImageDraw.Draw(img)
    d.ellipse([W * .28, W * .28, W * .72, W * .72], fill=col[:3] + (255,), outline=shade(col, .6), width=SS)
    d.ellipse([W * .40, W * .36, W * .56, W * .52], fill=(255, 255, 255, 255))
    return _finish(img, w, h, name)

def missile(name, accent):
    w, h = 32, 64; img = _layer(w, h); W, H = w * SS, h * SS
    # exhaust flame (bottom)
    img = _blur_add(img, lambda d: d.polygon([(W * .38, H * .72), (W * .62, H * .72), (W * .5, H * .99)], fill=(255, 170, 60, 230)), 3)
    d = ImageDraw.Draw(img)
    d.polygon([(W * .42, H * .74), (W * .58, H * .74), (W * .5, H * .93)], fill=(255, 240, 180, 255))
    fin = shade(accent, .8)
    d.polygon([(W * .38, H * .55), (W * .12, H * .80), (W * .38, H * .74)], fill=fin, outline=(10, 12, 25, 255))
    d.polygon([(W * .62, H * .55), (W * .88, H * .80), (W * .62, H * .74)], fill=fin, outline=(10, 12, 25, 255))
    d.rounded_rectangle([W * .36, H * .22, W * .64, H * .76], W * .1, fill=(215, 220, 232, 255), outline=(10, 12, 25, 255), width=SS)
    d.polygon([(W * .36, H * .26), (W * .5, H * .03), (W * .64, H * .26)], fill=accent, outline=(10, 12, 25, 255))
    d.rectangle([W * .36, H * .42, W * .64, H * .48], fill=accent)
    d.rectangle([W * .40, H * .26, W * .46, H * .70], fill=(255, 255, 255, 120))
    return _finish(img, w, h, name)

def laser(name, col):
    w, h = 32, 128; img = _layer(w, h); W, H = w * SS, h * SS
    img = _blur_add(img, lambda d: d.rounded_rectangle([W * .22, H * .02, W * .78, H * .98], W * .28, fill=col[:3] + (200,)), 4)
    d = ImageDraw.Draw(img)
    d.rounded_rectangle([W * .36, H * .03, W * .64, H * .97], W * .14, fill=col[:3] + (255,))
    d.rounded_rectangle([W * .44, H * .06, W * .56, H * .94], W * .06, fill=(255, 255, 255, 255))
    return _finish(img, w, h, name)

# ------------------------------------------------------------------ power-up icons (64x64 badges)
def badge(c, ring):
    c.glow(0.5, 0.5, 0.36, ring[:3] + (110,))
    c.ellipse(0.5, 0.5, 0.40, 0.40, ring)
    c.ellipse(0.5, 0.5, 0.33, 0.33, (16, 20, 42, 255), outline=shade(ring, .6))

def pu_shield(size=64):
    c = Canvas(size); ring = (80, 160, 255, 255); badge(c, ring)
    c.part([(0.5, 0.22), (0.70, 0.30), (0.69, 0.53), (0.5, 0.78), (0.31, 0.53), (0.30, 0.30)], (70, 140, 240, 255), bevel=0.02)
    c.part([(0.5, 0.30), (0.62, 0.35), (0.61, 0.50), (0.5, 0.66), (0.5, 0.30)], (170, 215, 255, 255), outline=(0, 0, 0, 0), bevel=0.0)
    return c.save("powerup_shield", size)

def pu_rapid(size=64):
    c = Canvas(size); ring = (255, 225, 70, 255); badge(c, ring)
    c.part([(0.57, 0.18), (0.34, 0.54), (0.48, 0.54), (0.42, 0.82), (0.67, 0.44), (0.52, 0.44)], (255, 235, 90, 255), bevel=0.02)
    return c.save("powerup_rapid", size)

def pu_repair(size=64):
    c = Canvas(size); ring = (90, 230, 110, 255); badge(c, ring)
    c.part([(0.43, 0.24), (0.57, 0.24), (0.57, 0.43), (0.76, 0.43), (0.76, 0.57), (0.57, 0.57), (0.57, 0.76),
            (0.43, 0.76), (0.43, 0.57), (0.24, 0.57), (0.24, 0.43), (0.43, 0.43)], (100, 235, 120, 255), bevel=0.02)
    return c.save("powerup_repair", size)

def pu_salvage(size=64):
    c = Canvas(size); ring = (255, 190, 50, 255); badge(c, ring)
    hexpts = [(0.5 + 0.24 * math.cos(math.radians(60 * i + 30)), 0.5 + 0.24 * math.sin(math.radians(60 * i + 30))) for i in range(6)]
    c.part(hexpts, (255, 200, 60, 255), bevel=0.02)
    c.ellipse(0.5, 0.5, 0.10, 0.10, (16, 20, 42, 255), outline=shade((255, 200, 60, 255), .6))
    return c.save("powerup_salvage", size)

def make_projectiles_and_powerups():
    names = []
    for who, col, acc in (("player", (120, 230, 255, 255), (255, 190, 60, 255)), ("enemy", (255, 110, 70, 255), (255, 80, 200, 255))):
        blaster("bullet_blaster_" + who, col); pellet("bullet_pellet_" + who, col); missile("bullet_missile_" + who, acc)
        laser("bullet_laser_" + who, (180, 255, 180, 255) if who == "player" else (255, 60, 60, 255))
    pu_shield(); pu_rapid(); pu_repair(); pu_salvage()

# Main guard: generate image files only when this script is run directly.
if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    sheet = Image.new("RGBA", (128 * 8 + 256, 256), (8, 10, 24, 255))
    x = 0
    for f in (fighter, tank, interceptor, scout, lambda: scout(128, True), bomber, sniper, asteroid):
        im = f(); sheet.paste(im, (x, 0), im); x += 128
    b = boss(); sheet.paste(b, (x, 0), b)
    sheet.save(os.path.join(OUT, "..", "..", "tools", "preview_sheet.png"))
    make_projectiles_and_powerups()
    sheet2 = Image.new("RGBA", (1200, 140), (8, 10, 24, 255)); x = 10
    for n in sorted(f[:-4] for f in os.listdir(OUT) if f.startswith(("bullet_", "powerup_"))):
        im = Image.open(os.path.join(OUT, n + ".png")).convert("RGBA"); sheet2.paste(im, (x, 10), im); x += im.width + 24
    sheet2.save(os.path.join(os.path.dirname(__file__), "preview_sheet2.png"))
    print("sprites written to", os.path.normpath(OUT))
