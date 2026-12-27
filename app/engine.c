#include "engine.h"
#include "fastmath.h"
#include "plat.h"
#include "tables.h"

#define RATE 44100
#define TICK (RATE * 60)
#define COUNT(a) (sizeof(a) / sizeof((a)[0]))

const uint8_t beach_min[PARAMS] = {[TEMPO] = 40, [FX_TIME] = 5, [ARP_TEMPO] = 40};
const uint8_t beach_max[PARAMS] = {
    100, 100, 100, 100, 100, 100, 100, 100, LAYER, 7, 220, 1, 2, 1, 1, ARP_DOWN, 1, 1,
    SOUND_CUSTOM, 1, 1, 1, 1, 100, 100,
    100, 100, 100, 100, VERB_PLATE, MAX_ECHO_TIME, 85, 1,
    [SYNTH_LEVEL] = 100, [ARP_TEMPO] = 220, [ARP_LINK] = 1
};
const uint8_t beach_pads[PERCUSSION] = {36, 38, 42, 64, 63, 60};
volatile uint8_t beach[PARAMS];
volatile int beach_step, beach_bar, beach_playing, beach_light;
volatile int beach_arp_note;

// Envelope rates per sample; vibrato depth in fractions of nominal frequency.
typedef struct {
    float attack, decay, vibrato, strike;
    int delayed;
} Colour;
// Layer is a program, not a wavetable. The last three tables are accompaniment only.
enum { BASS_PIPE = STRINGS + 1, CHORD_PIPE, HARP_PIPE };
// The string's pitch excursion is twice the brass/organ depth. Vibraphone
// modulates the VCA, not the pitch clock (PS-20 service manual, traces 7a/b).
static const Colour colours[] = {
    {.00075f, 1, 0, 0, 0},        // Organ 1
    {.0010f, 1, .0048f, 0, 1},    // Trumpet
    {.0013f, 1, 0, 0, 0},         // Clarinet
    {.009f, .999958f, 0, 0, 0},   // Piano
    {.00095f, 1, 0, 0, 0},        // Accordion
    {.009f, 1, .0048f, 0, 0},     // Organ 2
    {.00088f, 1, .0093f, 0, 1},   // String
    {.00092f, 1, .0048f, 0, 1},   // Oboe
    {.006f, .999955f, 0, 0, 0},   // Harpsichord
    {.009f, .999958f, 0, 0, 0},   // Vibraphone
    {.014f, .99981f, 0, 0, 0},    // Pluck
    {.00051f, 1, .0012f, 0, 1},   // Strings
    {.012f, .99992f, 0, 0, 0},    // Bass
    {.007f, 1, 0, 0, 0},          // Chord
    {.015f, .99976f, 0, .16f, 0}, // Harp
};
typedef struct {
    const int16_t *wave;
    int note, type, release;
    float phase, inc, level, target, strike, delay;
    float second, filter, cutoff;
} Pipe;
typedef struct {
    float level, phase, pitch;
    float attack, body, z1, z2, decay;
    int room, sequenced;
} Drum;

typedef struct {
    // Physical key velocities and the (optionally latched) set being scanned.
    uint8_t held[128], notes[128];
    int down, count, enabled, latch, last, direction, slot;
    uint32_t clock;
} KeyArp;
// Performance state belongs to the audio interrupt. The other six registers are
// reserved for automatic bass, four chord tones and an arpeggio.
static struct {
    Pipe pipe[16];
    Pipe picks[10];
    Drum drums[PERCUSSION];
    KeyArp keys;
    uint32_t noise, lower, chordKeys, latchKeys, clock, standby, arpIndex, harpClock, next;
    int chord[4], count, pedal, lastABC, lastStyle, lastFill, syncLatch;
    float previous, hatFilter, brush1, brush2, vibrato, slow, wow, flutter, gain, tone;
    float damping[4];
    unsigned write, tap[4], diffuse[2], roomAge;
    int spaceType;
    unsigned echoWrite, echoAge, echoTime, nextTime;
    float echoFade, echoTone;
} e;
static float delay[2048] PLAT_POOL;
static float room[4][3631] PLAT_POOL;
static float diffuser[2][347] PLAT_POOL;
static float echo[MAX_ECHO_TIME * (RATE / 100)] PLAT_POOL;

static float read_wave(const int16_t *w, float phase)
{
    int i = (int)phase;
    return (w[i] + (w[i + 1] - w[i]) * (phase - i)) * (1.0f / 32768);
}

static float advance(float *p, float inc)
{
    *p += inc;
    if (*p >= 512) *p -= 512;
    return read_wave(sine_wave[0], *p);
}

static void start_pipe(Pipe *p, int type, int note, float level)
{
    p->type = type;
    p->note = note;
    p->wave = wave[type][wave_band[note]];
    p->phase = 0;
    p->inc = (256.0f * 440 / RATE) * fm_exp2f((note - 69) * (1.0f / 12));
    p->target = level;
    p->release = 0;
    p->level = 0;
    p->delay = colours[type].delayed ? -.27f : 1;
    p->strike = colours[type].strike;
    p->second = 124;
    p->filter = 0;
    if (type == PLUCK) {
        p->strike = 1;
        p->cutoff = fm_clampf(.095f + (note - 60) * .0017f, .05f, .22f);
    }
}

static void sound(int slot, int type, int note, float level) { start_pipe(&e.pipe[slot], type, note, level); }

static float sample(Pipe *p, float vibe, float slow, float drift)
{
    if (!p->wave) return 0;
    const Colour *c = &colours[p->type];
    if (p->release == 1) {
        if (p->type == PLUCK)
            p->level *= .99976f;
        else if (p->type == STRINGS && !beach[SUSTAIN])
            p->level *= .99965f;
        else
            p->level *= (p->type == 9 || (p->type <= STRINGS && beach[SUSTAIN])) ? .99993f : .9974f;
    } else {
        p->level += c->attack * (p->target - p->level);
        if (p->type != BASS_PIPE || beach_playing) p->target *= c->decay;
    }
    if (p->level < .000004f && (p->release == 1 || p->target < .000004f)) {
        p->wave = 0;
        return 0;
    }
    if (p->delay < 1) p->delay += .000034f;
    p->phase += p->inc * (1 + drift + vibe * c->vibrato * fm_maxf(0, p->delay));
    if (p->phase >= 512) p->phase -= 512;
    float out = read_wave(p->wave, p->phase);
    if (p->type == PLUCK) {
        p->filter += (p->cutoff + .19f * p->strike) * (out - p->filter);
        p->strike *= .99955f;
        out = p->filter;
    } else if (p->type == STRINGS) {
        p->second += p->inc * (1.0036f + drift + .0015f * slow);
        if (p->second >= 512) p->second -= 512;
        out = .72f * (out + read_wave(p->wave, p->second));
    } else if (p->strike > .0001f && p->note < 103) {
        float phase = p->phase * (p->type == 9 ? 8 : 6);
        out += p->strike * read_wave(sine_wave[0], phase - ((int)phase & ~511));
        p->strike *= .99952f;
    }
    if (p->type == 9) out *= .78f + .25f * slow;
    return p->level * out;
}

// Approximate band centres and tail lengths from trivorak's public PS-20
// spectrograms and envelope displays (Freesound pack 13838), not PCM.
static void hit(int id, float gain, int sequenced, int openHat)
{
    static const float hz[][PERCUSSION] = {{0, 0, 0, 173, 229, 611}, {57, 164, 0, 113, 0, 0}};
    static const float decay[][PERCUSSION] = {{.9990f, .99932f, .99850f, .99946f, .99935f, .99874f},
                                              {.99961f, .99968f, .99894f, .99972f, .99956f, .999955f}};
    Drum *d = &e.drums[id];
    d->room = beach[ROOM_KIT];
    d->sequenced = sequenced;
    d->decay = openHat ? .99980f : decay[d->room][id];
    d->level = gain;
    d->phase = d->body = d->z1 = d->z2 = 0;
    d->attack = 1;
    d->pitch = hz[d->room][id] * (512.0f / RATE);
}

// Unity-gain two-pole approximations of Tr4, Tr6 and Tr7 in the PS-20
// schematic. Both resistors are 47k; the capacitor pairs (nF) set pitch and Q.
// A short logic pulse excites the kick/snare networks, not a swept oscillator.
static float drum_filter(Drum *d, float input, float gain, float a1, float a2)
{
    float x = gain * input;
    float y = x + d->z1;
    d->z1 = 2 * x + a1 * y + d->z2;
    d->z2 = x + a2 * y;
    return y;
}

static float ps_drum(Drum *d, int id, float metal)
{
    if (id == KICK || id == SNARE) {
        float pulse = d->attack > .5f;
        d->attack *= .98f;
        if (id == KICK) // 330 / 1.5: 152 Hz
            return 1.28f * drum_filter(d, pulse, .0001173844f, 1.996611f, -.9970805f);
        // 100 / 1: 339 Hz knock plus the separate brush output
        return .36f * drum_filter(d, pulse, .00057902f, 1.9880847f, -.9904008f) + .48f * metal;
    }
    if (id == HAT) return .35f * metal;
    float s = advance(&d->phase, d->pitch);
    // Low conga has seven levels; the two high drums have four.
    float q = id == LOW ? fm_floorf(3 * s + .5f) / 3 : (fm_floorf(1.99f * s) + .5f) / 1.5f;
    float level = id == BONGO ? .74f : .43f;
    return level * drum_filter(d, q, .000789795f, 1.9680372f, -.97119636f); // 33 / 2.2
}

static float percussion(void)
{
    float out = 0, hiss = 0, metal = 0, brush = 0;
    int noiseNeeded = e.drums[HAT].level || e.drums[SNARE].level;
    for (int i = 0; i < PERCUSSION && !noiseNeeded; i++)
        noiseNeeded = e.drums[i].room && e.drums[i].level;
    if (noiseNeeded) {
        uint32_t x = e.noise;
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        e.noise = x;
        float noise = (x & 1) ? 1 : -1;
        e.hatFilter += .64f * (noise - e.hatFilter);
        metal = noise - e.hatFilter;
        // Tr5: shared snare brush / hat high-pass, 5.6 nF pair and
        // 5.6k/27k resistors. Keep the Room kit on its own noise path.
        float input = .8482125f * e.hatFilter;
        brush = input + e.brush1;
        e.brush1 = -2 * input + 1.64959f * brush + e.brush2;
        e.brush2 = input - .7432598f * brush;
        e.previous += .29f * (noise - e.previous);
        hiss = e.previous;
    }
    for (int i = 0; i < PERCUSSION; i++) {
        Drum *d = &e.drums[i];
        if (!d->level) continue;
        float s;
        if (!d->room) {
            s = ps_drum(d, i, brush);
        } else {
            s = d->pitch ? advance(&d->phase, d->pitch * (1 + (i == KICK ? 1.9f : .105f) * d->attack)) : 0;
            // A soft machine transient under a longer shell sound. The last
            // two pads become a short, diffuse clap and a slow cymbal swell.
            float air = metal + .38f * hiss;
            d->body += (i == KICK ? .06f : .48f) * (air - d->body);
            switch (i) {
            case KICK:
                s = .96f * s + d->attack * 1.9f * d->body;
                break;
            case SNARE:
                s = .75f * hiss + .52f * d->body + s * (.22f + .35f * d->attack);
                break;
            case HAT:
                s = .30f * metal + .09f * d->body;
                break;
            case LOW:
                s = .78f * s + .26f * hiss * d->attack;
                break;
            case HIGH:
                s = (hiss + .48f * d->body) * (.58f + .7f * fm_fabsf(d->attack - .36f));
                break;
            case BONGO:
                s = .6f * (1 - d->attack) * (metal + d->body);
                break;
            }
            d->attack *= i == BONGO ? .99992f : .9973f;
        }
        out += s * d->level;
        d->level *= d->sequenced && beach[RHYTHM_MUTE] ? .98f : d->decay;
        if (d->level < .0001f) d->level = 0;
    }
    return out;
}

// Rows: kick, snare, hat, low/high conga, bongo, bass, chord. Swing uses
// triplet subdivisions, Waltz three beats and March two. 'o' opens the
// shared hat until the next stroke. These are original style arrangements.
typedef struct {
    int steps, division;
    const char *row[8];
} Pattern;
static const Pattern styles[] = {
    {8, 4, {"X...x...", "..X...X.", 0, 0, 0, 0, "x.......", "..x...x."}},
    {12, 4, {"X...........", 0, "....X...o...", 0, 0, 0, "x...........", "....x...x..."}},
    {16,
     4,
     {"X...x...x..xX...", "x...x...x...X.x.", "....x.......x...", 0, 0, 0, "x...x...x..xx...",
      "..x...x...x...x."}},
    {16,
     4,
     {"X.......x.......", 0, "x.x.x.x.x.x.x.x.", "......X...x...X.", "x..xx.x.x..xx.x.", "..x.xx....X.....",
      "x.....x.x.....x.", "...x..x....x..x."}},
    {16,
     4,
     {"X...X...X...X...", "....X.......X...", "x.o.x.o.x.o.x.o.", 0, 0, 0, "x.x.x.x.x.x.x.x.",
      "..x...x...x...x."}},
    {16,
     4,
     {"X.....x.X.x.....", "....X.......X...", "X.x.x.x.X.x.x.o.", 0, 0, 0, "x.....x.x.x.....",
      "....x.......x..."}},
    {12, 3, {"X.....x.....", "...X.....X..", "o..x.xo..x.x", 0, 0, 0, "x..x..x..x..", "...x.x...x.x"}},
    {16,
     4,
     {"X..xX..xX..xX..x", 0, "XxxxXxxxXxxxXxxx", "....X.......X...", "..x....x..x....x", "x..x.x..x..x.x..",
      "x..xx..xx..xx..x", "..x..x..x.x..x.."}}};

// One complete alternative percussion bar per style, in the same six lanes.
// The two Latin turnarounds trade conga and bongo accents instead of a snare roll.
static const char *const variations[][PERCUSSION] = {
    {"X..xX..x", "X.x.xxXX"},
    {"X.....x...x.", "..x..x..xxX.", "o...x...x..."},
    {"X..x..x.X..x..X.", "X...x..x..x.xxxX", "o...x...x.x.x..."},
    {"X.....x.X..x....", 0, "o.x.x.x.x.x.x.x.", "..x...X..x..x.x.", "X..xx..x..xx.x.x", ".x...x..X..x..X."},
    {"X...X...X.x.X..x", "x...X..x..x.Xxxx", "o.x.x.o.x.o.x.x."},
    {"X..x..x.X..x....", "x...X..x..x.Xxxx", "o.x.x.x.o.x.x..."},
    {"X.x...X..x..", "x..X.x..xxxx", "o.x..xo..x.."},
    {"X..x..x.X..x..x.", 0, "o.xxXxxxX.x.X.x.", "X...x..x..X.x.x.", "..x..xx..x.x.x.x", ".x.x..X.x..x..X."},
};

// Each digit triggers the corresponding note of the chord, from the bottom up.
static const char *const multiBass[] = {"0...2...",         "0...2...1...",     "0..2..1.0..22...",
                                        "0..2..1.0..2..1.", "0.2.0.1.0.2.1.2.", "0..2..1.0.2...2.",
                                        "0..1..2..1.2",     "0..2..0.1..2..0."};

int beach_steps(void) { return styles[beach[STYLE]].steps; }
int beach_division(void) { return styles[beach[STYLE]].division; }

static void organ_chord(void)
{
    for (int i = 0; i < e.count; i++)
        sound(11 + i, CHORD_PIPE, e.chord[i], .052f);
}

static void release_group(int first, int end)
{
    for (int i = first; i < end; i++)
        e.pipe[i].release = 1;
}

static void bass_note(int index)
{
    int pitch = e.chord[index % e.count];
    sound(10, BASS_PIPE, 32 + (pitch + 4) % 12, .19f);
}

static void harp_stroke(int arp)
{
    int size = e.count * 2;
    int idx = e.arpIndex++ % (arp == ARP_UP_DOWN ? size * 2 - 2 : size);
    if (arp == ARP_DOWN) idx = size - 1 - idx;
    else if (idx >= size) idx = 2 * size - 2 - idx;
    int type = beach[VOICE] == PLUCK || beach[VOICE] == LAYER ? PLUCK : HARP_PIPE;
    sound(15, type, e.chord[idx % e.count] + 12 + 12 * (idx / e.count), .12f);
}

static void arrange(const Pattern *pattern, int linkedArp)
{
    int step = beach_step;
    if (!beach[RHYTHM_MUTE]) {
        const char *const *rows = beach[FILL] && beach_bar == 7 ? variations[e.lastStyle] : pattern->row;
        for (int i = 0; i < PERCUSSION; i++) {
            const char *row = rows[i];
            if (row && row[step] != '.') hit(i, row[step] == 'X' ? 1 : .72f, 1, row[step] == 'o');
        }
    }
    if (!e.count) return;
    release_group(11, 15);
    if (beach[MULTI]) {
        char note = multiBass[e.lastStyle][step];
        if (note != '.') bass_note(note - '0');
    } else if (pattern->row[6][step] == 'x')
        bass_note(0);
    if (pattern->row[7][step] == 'x') organ_chord();
    // Only linked arpeggios follow the arranger's swing subdivisions.
    if (linkedArp && (pattern->division == 3 ? step % 3 != 1 : !(step % 2)))
        harp_stroke(linkedArp);
}

static void update_chord(void)
{
    int mode = beach[ABC];
    int changed = mode != e.lastABC;
    if (changed || !beach[MEMORY]) e.latchKeys = e.lower;
    e.lastABC = mode;
    if (!beach[SYNC])
        e.syncLatch = 0;
    else if (e.keys.enabled ? e.keys.down : e.lower != 0)
        e.syncLatch = 1;
    else if (!beach[RUN] && !beach[MEMORY])
        e.syncLatch = 0;
    int play = beach[SYNC] ? e.syncLatch : beach[RUN];
    int restart = play != beach_playing || e.lastStyle != beach[STYLE];
    if (restart) {
        beach_playing = play;
        e.lastStyle = beach[STYLE];
        beach_step = -1;
        beach_bar = e.arpIndex = 0;
        e.clock = e.harpClock = TICK;
    }
    // An enable in the second half counts the *following* bar as one.
    // -1 is the remainder before that downbeat; never play a fill there.
    if (play && !restart && beach[FILL] && !e.lastFill)
        beach_bar = beach_step >= styles[e.lastStyle].steps / 2 ? -1 : 0;
    if (!beach[FILL] && beach_bar < 0) beach_bar = 0;
    e.lastFill = beach[FILL];

    // Keep the entire voicing through staggered key-ups. A fresh key-down
    // invalidates the latch, as does switching mode or releasing Memory.
    uint32_t keys = mode ? e.latchKeys : 0;
    if (!changed && !restart && keys == e.chordKeys) return;
    e.chordKeys = keys;
    e.count = 0;
    release_group(10, 16);
    if (!keys) return;
    if (mode == 1) {
        int root = 18, minor = 0, seventh = 0;
        while (!(keys & (1u << root)))
            root--;
        for (int i = 0; i < root; i++)
            if (keys & (1u << i)) {
                if (0x54au & (1u << (i % 12)))
                    minor = 1;
                else
                    seventh = 1;
            }
        e.chord[0] = 48 + root;
        e.chord[1] = e.chord[0] + 4 - minor;
        e.chord[2] = e.chord[0] + 7;
        e.chord[3] = e.chord[0] + 10;
        e.count = 3 + seventh;
    } else {
        for (int i = 0; i < 19 && e.count < 4; i++)
            if (keys & (1u << i)) e.chord[e.count++] = 48 + i;
    }
    if (!play) {
        bass_note(0);
        organ_chord();
    }
}

void beach_panic(void)
{
    e = (__typeof__(e)){.noise = 1981, .lastStyle = -1};
    for (unsigned i = 0; i < COUNT(delay); i++)
        delay[i] = 0;
    // roomAge and echoAge fence off old samples without clearing the long lines in the IRQ.
    beach[RUN] = beach[SYNC] = beach_playing = beach_bar = beach_light = 0;
    beach_step = beach_arp_note = -1;
}

void beach_init(void)
{
    static const uint8_t defaults[PARAMS] = {65, 18, 32, 34, 75, 70, 72, 65, 5, 5, 94,
                                             [FX_TIME] = 32, [FX_FEEDBACK] = 38,
                                             [SYNTH_LEVEL] = 100, [ARP_TEMPO] = 94, [ARP_LINK] = 1};
    for (int i = 0; i < PARAMS; i++)
        beach[i] = defaults[i];
    beach[EXPRESSION] = 100;
#ifndef PLAT_WEB
    beach[AUX] = 100; // Keep normal FM-1 USB monitoring. Browser inputs start silent.
#endif
    beach_panic();
}

static int play_voice(int note, int velocity);

static void arp_release(void)
{
    if (beach_arp_note < 0) return;
    e.pipe[e.keys.slot].release = 1;
    beach_arp_note = -1;
}

static void arp_rewind(KeyArp *a)
{
    arp_release();
    a->clock = TICK;
    // A left-to-right chord can arrive over several scans. Collect the top
    // note for 12 ms before the first Down stroke, not on every repeat.
    if (beach[ARP] == ARP_DOWN) a->clock -= (RATE * 12 / 1000) * beach[ARP_TEMPO] * 2;
    a->last = -1;
    a->direction = 1;
}

// A mode change while the keys are held transfers them between manual and
// arpeggiated playing. A memory chord never becomes held manual notes.
static void arp_mode(void)
{
    KeyArp *a = &e.keys;
    int enabled = beach[ARP] && !beach[ABC];
    int latch = beach[MEMORY] || e.pedal;
    int changed = a->enabled != enabled;
    if (changed) {
        release_group(0, 10);
        arp_rewind(a);
        a->enabled = enabled;
    }
    if (changed || (enabled && a->latch && !latch)) {
        a->count = 0;
        for (int n = 0; n < 128; n++) {
            a->notes[n] = enabled ? a->held[n] : 0;
            if (a->notes[n]) a->count++;
            if (!enabled && a->held[n] && !(beach[ABC] && n >= 36 && n < 55)) play_voice(n, a->held[n]);
        }
        if (!a->count) arp_rewind(a);
    }
    a->latch = latch;
}

static void arp_key(int note, int velocity)
{
    KeyArp *a = &e.keys;
    if (a->enabled && velocity && !a->down && !e.pedal) {
        // The first key after lifting the whole hand replaces a latched chord.
        if (a->count) {
            for (int i = 0; i < 128; i++)
                a->notes[i] = 0;
            a->count = 0;
        }
        arp_rewind(a);
    }
    a->down += !!velocity - !!a->held[note];
    a->held[note] = velocity;
    if (!a->enabled || (!velocity && a->latch)) return;
    a->count += !!velocity - !!a->notes[note];
    a->notes[note] = velocity;
    if (!a->count) arp_rewind(a);
}

// Preview the retained input notes, not the chord tones generated by the arranger.
// Each display requests up to 27 consecutive MIDI notes, low key first.
uint32_t beach_latched_keys(int first, int count)
{
    const volatile KeyArp *a = &e.keys;
    if (beach[ABC]) {
        if (!beach[MEMORY] || first >= 55) return 0;
        // The split starts at F2 on the FM-1 and C2 on the web keyboard.
        return (e.chordKeys >> (first - 36)) & ((1u << count) - 1);
    }
    if (!a->enabled || !a->latch || !a->count) return 0;
    uint32_t mask = 0;
    for (int i = 0; i < count; i++)
        if (a->notes[first + i]) mask |= 1u << i;
    return mask;
}

static int next_pitch(const KeyArp *a, int from, int direction)
{
    for (int n = from + direction; n >= 0 && n < 128; n += direction)
        if (a->notes[n]) return n;
    return -1;
}

static void arp_tick(KeyArp *a, unsigned increment)
{
    if (a->clock >= TICK) {
        a->clock -= TICK;
        int pattern = beach[ARP];
        if (pattern != ARP_UP_DOWN) a->direction = pattern == ARP_DOWN ? -1 : 1;
        int n = next_pitch(a, a->last, a->direction);
        if (n < 0 && pattern == ARP_UP_DOWN) {
            a->direction = -a->direction;
            n = next_pitch(a, a->last, a->direction);
        }
        if (n < 0) n = next_pitch(a, a->direction < 0 ? 128 : -1, a->direction);
        a->last = n;
        a->slot = play_voice(n, a->notes[n]);
        beach_arp_note = n;
    } else if (a->clock >= TICK * 2 / 3) {
        arp_release();
    }
    a->clock += increment;
}

void beach_midi(int status, int note, int velocity)
{
    int cmd = status & 0xf0;
    if (cmd == 0xb0) {
        if (note == 120 || note == 123) beach_panic();
        if (note == 11) beach[EXPRESSION] = (velocity * 100 + 63) / 127;
        if (note == 121) beach[EXPRESSION] = 100;
        if (note >= 20 && note <= 27) beach[note - 20] = (velocity * 100 + 63) / 127;
        if (note == 64) {
            e.pedal = velocity >= 64;
            if (!e.pedal)
                for (int i = 0; i < 10; i++)
                    if (e.pipe[i].release == 2) e.pipe[i].release = 1;
        }
        return;
    }
    if (cmd == 0xc0 && note <= LAYER) beach[VOICE] = note;
    if (cmd != 0x90 && cmd != 0x80) return;
    int on = cmd == 0x90 && velocity;
    if ((status & 15) == 9) {
        if (on) {
            if (note == 46)
                hit(HAT, velocity / 127.f, 0, 1);
            else
                for (int i = 0; i < PERCUSSION; i++)
                    if (note == beach_pads[i]) hit(i, velocity / 127.f, 0, 0);
        }
        return;
    }
    arp_mode();
    arp_key(note, on ? velocity : 0);
    if (note >= 36 && note < 55) {
        uint32_t bit = 1u << (note - 36);
        if (on)
            e.lower |= bit;
        else
            e.lower &= ~bit;
        if (on && beach[ABC]) {
            e.latchKeys = e.lower;
            return;
        }
    }
    if (e.keys.enabled) return;
    if (!on) {
        for (int i = 0; i < 10; i++) {
            Pipe *p = &e.pipe[i];
            if (p->note == note && !p->release) p->release = e.pedal ? 2 : 1;
        }
        return;
    }
    play_voice(note, velocity);
}

static int play_voice(int note, int velocity)
{
    int limit = beach[ABC] ? 4 : 10, pick = e.next % limit;
    for (int j = 0; j < limit; j++) {
        int i = (e.next + j) % limit;
        if (!e.pipe[i].wave) {
            pick = i;
            break;
        }
        if (e.pipe[i].release && (!e.pipe[pick].release || e.pipe[i].level < e.pipe[pick].level)) pick = i;
    }
    e.next = (pick + 1) % limit;
    float gain = .115f * (.3f + velocity * (.7f / 127));
    int voice = beach[VOICE];
    e.picks[pick].wave = 0;
    if (voice == LAYER) {
        start_pipe(&e.picks[pick], PLUCK, note, gain);
        sound(pick, STRINGS, note, gain * .74f);
    } else
        sound(pick, voice, note, gain);
    return pick;
}

static float chorus(float offset)
{
    float at = e.write + 2048.f - offset;
    int i = (int)at;
    float a = delay[i & 2047];
    return a + (at - i) * (delay[(i + 1) & 2047] - a);
}

// Keep the Beach network intact. Custom rooms set decay independently of wet level.
typedef struct {
    unsigned length[4];
    float brightness, feedback;
} Space;
static const Space spaces[] = {
    [VERB_ROOM] = {{631, 887, 1153, 1423}, .40f, .71f},
    [VERB_HALL] = {{2017, 2539, 3163, 3613}, .22f, .89f},
    [VERB_PLATE] = {{997, 1289, 1487, 1789}, .68f, .90f},
    [VERB_PLATE + 1] = {{1559, 2081, 2801, 3631}, .29f, 0},
};

static float diffuse(float input, int line, unsigned length)
{
    unsigned pos = e.diffuse[line];
    float delayed = e.roomAge < length ? 0 : diffuser[line][pos];
    float out = delayed - .62f * input;
    diffuser[line][pos] = input + .62f * out;
    e.diffuse[line] = pos + 1 == length ? 0 : pos + 1;
    return out;
}

static void ambience(const Space *space, float input, float amount, float feedback, float *left, float *right)
{
    float sum = 0;
    for (int i = 0; i < 4; i++) {
        float reflected = e.roomAge < space->length[i] ? 0 : room[i][e.tap[i]];
        e.damping[i] += space->brightness * (reflected - e.damping[i]);
        sum += e.damping[i];
    }
    for (int i = 0; i < 4; i++) {
        room[i][e.tap[i]] = input + feedback * (.5f * sum - e.damping[i]);
        if (++e.tap[i] == space->length[i]) e.tap[i] = 0;
    }
    if (e.roomAge < COUNT(room[0])) e.roomAge++;
    *left += amount * .45f * (e.damping[0] - e.damping[2]);
    *right += amount * .45f * (e.damping[1] - e.damping[3]);
}

static float echo_tap(unsigned time)
{
    if (e.echoAge < time) return 0;
    unsigned pos = e.echoWrite < time ? e.echoWrite + COUNT(echo) : e.echoWrite;
    return echo[pos - time];
}

static float repeat(float input, float feedback)
{
    float tap = echo_tap(e.echoTime);
    // Crossfade fixed taps rather than pitching a live tail when the knob moves.
    if (e.nextTime != e.echoTime) {
        e.echoFade += 1.f / 512;
        tap += e.echoFade * (echo_tap(e.nextTime) - tap);
        if (e.echoFade >= 1) {
            e.echoTime = e.nextTime;
            e.echoFade = 0;
        }
    }
    e.echoTone += .36f * (tap - e.echoTone);
    echo[e.echoWrite] = input + feedback * e.echoTone;
    if (++e.echoWrite == COUNT(echo)) e.echoWrite = 0;
    if (e.echoAge < COUNT(echo)) e.echoAge++;
    return tap;
}

void beach_render(int32_t *lr, uint32_t n, uint32_t gain)
{
    arp_mode();
    update_chord();
    const Pattern *pattern = &styles[e.lastStyle];
    unsigned tempo = beach[TEMPO];
    unsigned tick = tempo * pattern->division;
    unsigned arpTick = beach[ARP_TEMPO] * 2;
    int direction = beach[ARP];
    int linkedArp = beach[ARP_LINK] ? direction : ARP_OFF;
    int freeHarp = e.count && !linkedArp && direction;
    if (!e.count || !direction) e.harpClock = TICK;
    int mode = beach[BEACH_MODE], custom = mode == SOUND_CUSTOM;
    float tone = mode == SOUND_BEACH ? .065f + .008f * beach[TONE] : 1;
    float wet = mode == SOUND_1981 ? 0 : .01f;
    float drift = mode == SOUND_BEACH ? wet * beach[DRIFT] : 0;
    float bloom = wet * beach[custom ? FX_CHORUS : BLOOM];
    float space = wet * beach[custom ? FX_REVERB : SPACE];
    int type = custom ? beach[FX_ROOM] : VERB_PLATE + 1;
    const Space *verb = &spaces[type];
    float decay = custom ? verb->feedback : .62f + .30f * space;
    if (type != e.spaceType || (custom && !space && e.roomAge)) {
        e.spaceType = type;
        e.roomAge = 0;
        for (int i = 0; i < 4; i++) {
            e.damping[i] = 0;
            e.tap[i] = 0;
        }
    }
    float echoMix = custom ? .0075f * beach[FX_DELAY] : 0;
    float feedback = .01f * beach[FX_FEEDBACK];
    unsigned time = beach[FX_TIME] * (RATE / 100);
    if (!echoMix || !e.echoAge) {
        e.echoAge = 0;
        e.echoTone = e.echoFade = 0;
        e.echoTime = e.nextTime = time;
    } else if (e.echoTime == e.nextTime)
        e.nextTime = time;
    float drive = custom ? .01f * beach[FX_DRIVE] : 0;
    float push = 1 + 24 * drive * drive, trim = 1 / (1 + 2.6f * drive);
    int hard = beach[FX_CLIP];
    float synth = .01f * beach[SYNTH_LEVEL], drums = .0026f * beach[DRUMS];
    float bass = .01f * beach[BASS];
    float chords = .01f * beach[CHORD], arp = .01f * beach[HARP];
    float target = gain * (8300000.f / 4096) * (.01f * beach[EXPRESSION]);
    // The standby lamp is clocked in samples like the arranger. It never
    // advances the pattern, so the first played key always starts beat one.
    if (!beach_playing && beach[SYNC]) {
        beach_light = e.standby < TICK / 5;
        e.standby += tempo * n;
        if (e.standby >= TICK) e.standby -= TICK;
    } else {
        e.standby = 0;
        beach_light = beach_playing && beach_step == 0;
    }
    for (uint32_t j = 0; j < n; j++) {
        if (beach_playing) {
            if (e.clock >= TICK) {
                e.clock -= TICK;
                if (++beach_step >= pattern->steps) {
                    beach_step = 0;
                    beach_bar = (beach_bar + 1) % 8;
                }
                beach_light = beach_step == 0;
                arrange(pattern, linkedArp);
            }
            e.clock += tick;
            if (freeHarp) {
                if (e.harpClock >= TICK) {
                    e.harpClock -= TICK;
                    harp_stroke(direction);
                }
                e.harpClock += arpTick;
            }
        }
        if (e.keys.count) arp_tick(&e.keys, arpTick);
        float vibe = advance(&e.vibrato, 512.f * 6.5f / RATE);
        float slow = advance(&e.slow, 512.f * 4.f / RATE);
        float wow = advance(&e.wow, 512.f * .37f / RATE);
        float flutter = advance(&e.flutter, 512.f * .63f / RATE);
        float detune = drift * (.007f * wow + .0019f * slow + .002f * flutter);
        float x = 0;
        for (int i = 0; i < 10; i++) {
            x += sample(&e.pipe[i], vibe, slow, detune);
            if (e.picks[i].wave) {
                e.picks[i].release = e.pipe[i].release;
                x += sample(&e.picks[i], vibe, slow, detune);
            }
        }
        x += bass * sample(&e.pipe[10], 0, 0, detune);
        for (int i = 11; i < 15; i++)
            x += chords * sample(&e.pipe[i], 0, 0, detune);
        x += arp * sample(&e.pipe[15], 0, 0, detune);
        x = synth * x + drums * percussion();
        e.tone += tone * (x - e.tone);
        x = e.tone * 1.85f;
        if (mode == SOUND_BEACH)
            x /= 1 + (1 + 1.6f * drift) * x * x * .31f;
        else if (drive) {
            float hot = fm_clampf(x * push, -1.5f, 1.5f);
            float shaped = hard ? fm_clampf(hot, -1, 1) : hot * (1 - (4.f / 27) * hot * hot);
            x += drive * (trim * shaped - x);
        } else if (fm_fabsf(x) > .8f) {
            // Preserve the measured spectrum at ordinary levels. Leave
            // headroom for coincident attacks on the ten-voice dry bus.
            float over = fm_fabsf(x) - .8f;
            x = (x < 0 ? -1 : 1) * (.8f + over / (1 + 5 * over));
        }
        delay[e.write] = x;
        float l = x, r = x;
        if (bloom) {
            l += bloom * .6f * chorus(575 + 95 * wow);
            r += bloom * .6f * chorus(773 + 123 * flutter);
        }
        e.write = (e.write + 1) & 2047;
        if (echoMix) {
            float echoOut = echoMix * repeat((l + r) * .5f, feedback);
            l += echoOut;
            r += echoOut;
        }
        if (!custom || space) {
            float send = (l + r) * .5f;
            if (custom) send = diffuse(diffuse(send, 0, 191), 1, 347);
            ambience(verb, send, space, decay, &l, &r);
        }
        e.gain += .005f * (target - e.gain);
        lr[2 * j] = (int32_t)(e.gain * fm_clampf(l, -1, 1));
        lr[2 * j + 1] = (int32_t)(e.gain * fm_clampf(r, -1, 1));
    }
    // Carry the current eighth-note phase into a live unlink, without a second attack.
    if (linkedArp && e.count && beach_playing) {
        // A swung pair lasts two steps then one. Keep a pending tick at
        // the block boundary rather than wrapping it back to zero.
        int shortStep = pattern->division == 3 && beach_step % 3 == 2;
        e.harpClock = shortStep ? e.clock : ((beach_step % pattern->division % 2) * TICK + e.clock) / 2;
    }
}
