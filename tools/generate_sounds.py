"""Generates every sound effect and both music loops for Orbital Siege (original, synthesised).
Run:  python tools/generate_sounds.py      (needs numpy)
Output: assets/sounds/*.wav (mono, 44.1 kHz) and assets/music/*.wav (mono, 22.05 kHz, seamless loops)."""
# Imports provide file/path handling, numeric processing, and WAV writing for generated audio assets.
import os, wave
import numpy as np

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "assets")
SR = 44100
rng = np.random.default_rng(42)

# ------------------------------------------------------------ building blocks
# Function definition: groups one reusable sound-generation task; parameters control the sound's characteristics.
def tt(d, sr=SR): return np.arange(int(d * sr)) / sr
def sine(f, t): return np.sin(2 * np.pi * f * t)
def chirp(f0, f1, d, sr=SR, kind="sine"):
    t = tt(d, sr); ph = 2 * np.pi * (f0 * t + (f1 - f0) * t * t / (2 * d))
    if kind == "square": return np.sign(np.sin(ph))
    if kind == "saw": return 2 * ((ph / (2 * np.pi)) % 1) - 1
    return np.sin(ph)
def noise(d, sr=SR): return rng.uniform(-1, 1, int(d * sr))
def lowpass(x, cutoff, sr=SR):
    X = np.fft.rfft(x); f = np.fft.rfftfreq(len(x), 1 / sr)
    X *= 1 / (1 + (f / cutoff) ** 4); return np.fft.irfft(X, len(x))
def highpass(x, cutoff, sr=SR): return x - lowpass(x, cutoff, sr)
def env(n, attack=0.004, decay=6.0, sr=SR):
    t = np.arange(n) / sr; e = np.exp(-decay * t)
    a = int(attack * sr)
    if a > 0: e[:a] *= np.linspace(0, 1, a)
    return e
def fade_out(x, ms=8, sr=SR):
    n = int(ms / 1000 * sr); x = x.copy(); x[-n:] *= np.linspace(1, 0, n); return x
def mix(*parts):
    n = max(len(p) for p in parts); out = np.zeros(n)
    for p in parts: out[:len(p)] += p
    return out
def seq(notes, sr=SR):  # [(start_sec, signal)]
    n = max(int(s * sr) + len(x) for s, x in notes); out = np.zeros(n)
    for s, x in notes: i = int(s * sr); out[i:i + len(x)] += x
    return out
def tone(f, d, kind="sine", decay=5.0, attack=0.005, sr=SR):
    t = tt(d, sr)
    base = {"sine": sine(f, t), "square": np.sign(sine(f, t)) * 0.6, "tri": 2 / np.pi * np.arcsin(sine(f, t)),
            "saw": 2 * ((f * t) % 1) - 1}[kind]
    return base * env(len(t), attack, decay, sr)
def save(path, x, sr=SR, peak=0.85):
    x = fade_out(x, 8, sr); m = np.max(np.abs(x)) or 1; x = x / m * peak
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with wave.open(path, "wb") as w:
        w.setnchannels(1); w.setsampwidth(2); w.setframerate(sr); w.writeframes((x * 32767).astype("<i2").tobytes())
def midi(n): return 440.0 * 2 ** ((n - 69) / 12)

# ------------------------------------------------------------ sound effects
def blaster():
    d = .14; x = chirp(1100, 280, d, kind="square") * .5 + chirp(1100, 280, d) * .5
    return x * env(len(x), .002, 22)
def spread():
    d = .2; return (lowpass(noise(d), 3500) * .6 + chirp(700, 180, d, kind="saw") * .4) * env(int(d * SR), .002, 16)
def missile():
    d = .45; n = lowpass(noise(d), 2200) * env(int(d * SR), .06, 6); return n * .8 + chirp(160, 90, d) * .4 * env(int(d * SR), .02, 5)
def laser():
    d = .25; return (chirp(2400, 500, d) + .4 * chirp(4800, 1000, d)) * env(int(d * SR), .002, 12)
def explosion(d=.65, cut=900):
    n = lowpass(noise(d), cut) * env(int(d * SR), .003, 5.5)
    return n + chirp(110, 38, d) * .8 * env(int(d * SR), .003, 6)
def boss_explosion():
    a = explosion(1.5, 650); b = explosion(1.0, 1200) * .6; return mix(a, np.concatenate([np.zeros(int(.25 * SR)), b]))
def hit():
    d = .2; return (lowpass(noise(d), 1800) * .7 + chirp(150, 55, d) * .9) * env(int(d * SR), .001, 18)
def pickup():
    return seq([(0, tone(988, .09, "sine", 12)), (.07, tone(1480, .16, "sine", 10))])
def powerup():
    return seq([(i * .065, tone(f, .14, "tri", 9)) for i, f in enumerate([523, 659, 784, 1047])])
def special():
    d = .55; x = chirp(180, 1300, d, kind="saw"); x = lowpass(x, 3500)
    return x * np.sin(np.pi * np.linspace(0, 1, len(x))) ** .6
def upgrade():
    return seq([(0, tone(523, .5, "tri", 5)), (.08, tone(659, .5, "tri", 5)), (.16, tone(784, .6, "tri", 4.5)), (.24, tone(1047, .7, "sine", 4))])
def menu_move(): return tone(740, .05, "sine", 40, .001) * .7
def menu_select(): return seq([(0, tone(520, .07, "tri", 25, .001)), (.06, tone(780, .1, "tri", 20, .001))])
def wave_start():
    d = .8; sweep = lowpass(chirp(90, 260, d, kind="saw"), 1200) * np.sin(np.pi * np.linspace(0, 1, int(d * SR))) ** .8
    horn = seq([(.35, tone(196, .45, "saw", 3)), (.35, tone(294, .45, "saw", 3))]); horn = lowpass(horn, 1800)
    return mix(sweep * .8, horn * .6)
def wave_clear():
    return seq([(i * .1, tone(f, .7, "tri", 3.5)) for i, f in enumerate([523, 659, 784, 1047, 1319])])
def victory():
    n = [(0, 523, .16), (.18, 523, .16), (.36, 523, .16), (.54, 659, .35), (.95, 587, .2), (1.18, 784, .9)]
    parts = [(s, lowpass(tone(f, d + .25, "saw", 3.2), 2600) + tone(f / 2, d + .25, "tri", 3.2) * .6) for s, f, d in n]
    return seq(parts)
def game_over():
    n = [(0, 440, .4), (.45, 349, .4), (.9, 294, .4), (1.35, 220, 1.1)]
    return seq([(s, lowpass(tone(f, d + .3, "saw", 2.6), 1500) * .8 + tone(f / 2, d + .3, "sine", 2.6) * .6) for s, f, d in n])

SOUNDS = dict(blaster=blaster, spread=spread, missile=missile, laser=laser, explosion=explosion,
              boss_explosion=boss_explosion, hit=hit, pickup=pickup, powerup=powerup, special=special,
              upgrade=upgrade, menu_move=menu_move, menu_select=menu_select, wave_start=wave_start,
              wave_clear=wave_clear, victory=victory, game_over=game_over)

# ------------------------------------------------------------ music (original compositions, 120 BPM, 8 bars = 16 s loop)
MSR = 22050; BEAT = .5; BARS = 8; LOOP = BEAT * 4 * BARS
CHORDS = [(57, [57, 60, 64]), (53, [53, 57, 60]), (48, [48, 52, 55]), (55, [55, 59, 62])]   # Am F C G, 2 bars each

def place(buf, start, sig):
    i = int(start * MSR); n = min(len(sig), len(buf) - i)
    if n > 0: buf[i:i + n] += sig[:n]
def note(f, d, kind, decay, attack=.005): return tone(f, d, kind, decay, attack, MSR)

def music(energetic):
    buf = np.zeros(int(LOOP * MSR))
    for ci, (root, chord) in enumerate(CHORDS):
        t0 = ci * 2 * 4 * BEAT   # 2 bars per chord
        dur = 2 * 4 * BEAT
        # pad: three soft detuned saws per chord note
        for n in chord:
            pad = sum(note(midi(n) * (1 + k), dur + .3, "saw", .25, .35) for k in (-.004, 0, .004))
            place(buf, t0, lowpass(pad, 900 if not energetic else 1300, MSR) * (.16 if energetic else .30))
        # bass: eighths (energetic) or half notes (calm)
        steps = 16 if energetic else 4
        for s in range(steps):
            st = t0 + s * (dur / steps)
            place(buf, st, note(midi(root - 12), dur / steps * (.9 if energetic else 1.0), "tri" if not energetic else "saw", 4 if energetic else 1.5) * (.34 if energetic else .28)
                  if True else 0)
        # arpeggio over the chord (16ths in energetic, 8ths in calm)
        sub = .125 if energetic else .5
        for s in range(int(dur / sub)):
            n = chord[s % 3] + (12 if (s // 3) % 2 else 24)
            place(buf, t0 + s * sub, note(midi(n), sub * 1.6, "tri", 9 if energetic else 4) * (.17 if energetic else .15))
    if energetic:   # drums: kick on beats, snare on 2 & 4, hats on offbeats
        for beat in range(BARS * 4):
            tb = beat * BEAT
            place(buf, tb, chirp(130, 45, .18, MSR) * env(int(.18 * MSR), .001, 18, MSR) * .55)
            if beat % 2 == 1:
                place(buf, tb, lowpass(noise(.14, MSR), 4500, MSR) * env(int(.14 * MSR), .001, 22, MSR) * .30)
            place(buf, tb + BEAT / 2, highpass(noise(.05, MSR), 6000, MSR) * env(int(.05 * MSR), .001, 60, MSR) * .20)
    # seamless loop: nothing sustained crosses the end, but clean tiny edges anyway
    buf[:64] *= np.linspace(0, 1, 64); buf[-64:] *= np.linspace(1, 0, 64)
    return buf

# Main guard: run asset generation only when this script is executed directly, not when imported.
if __name__ == "__main__":
    for name, fn in SOUNDS.items():
        save(os.path.join(ROOT, "sounds", name + ".wav"), fn())
    save(os.path.join(ROOT, "music", "music_menu.wav"), music(False), MSR, .8)
    save(os.path.join(ROOT, "music", "music_game.wav"), music(True), MSR, .8)
    print("wrote", len(SOUNDS), "sound effects and 2 music loops to", os.path.normpath(ROOT))
