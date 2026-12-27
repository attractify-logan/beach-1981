// Included by fm1-base's device and host unity builds, after the canvas and MIDI drivers.
#include "engine.h"
#include "splash.h"

static const char *const voices[] = {"ORGAN 1", "TRUMPET", "CLARINET", "PIANO",       "ACCORDION",
                                     "ORGAN 2", "STRING",  "OBOE",     "HARPSICHORD", "VIBRAPHONE",
                                     "PLUCK",   "STRINGS", "LAYER"};
static const char *const rhythms[] = {"MARCH", "WALTZ", "TANGO", "RHUMBA", "DISCO", "ROCK", "SWING", "SAMBA"};
static const char *const labels[] = {"TONE",      "DRIFT",      "BLOOM",       "SPACE",     "DRUMS",
                                     "CHORD",     "BASS",       "HARP",        "ORCHESTRA", "RHYTHM",
                                     "TEMPO",     "SUSTAIN",    "AUTO BASS",   "MEMORY",    "MULTI BASS",
                                     "ARPEGGIO",  "8 BAR FILL", "SYNCHRO",     "SOUND",     "DRUM PADS",
                                     "TRANSPORT", "DRUM KIT",   "RHYTHM MUTE", "EXPR",      "AUX IN"};
static const char *const abc_names[] = {"OFF", "SINGLE", "FINGERED"};
static const char *const arp_names[] = {"OFF", "UP", "UP-DOWN"};
static const int pages[][4] = {{TONE, DRIFT, BLOOM, SPACE},
                               {DRUMS, CHORD, BASS, HARP},
                               {ABC, MEMORY, MULTI, ARP},
                               {EXPRESSION, AUX, ROOM_KIT, RHYTHM_MUTE}};
static const char *const page_names[] = {"COLOUR", "MIX", "AUTO BASS", "LIVE"};
#ifdef PLAT_WEB
static int web_aux_gain;
#endif

typedef struct {
    uint32_t magic;
    uint8_t v[RUN];
    int8_t octave;
    uint8_t drumFlags; // bit 0: Room kit; bit 1: rhythm mute
} Registration;
static struct {
    uint32_t buttons, keys, until, seqStart, arpKey, started;
    uint8_t splash; // Last frame + 1; zero once playing or skipped.
    int longSeq, recFromKeys, recHit, returnPage;
    uint8_t notes[NKEYS], drums[NKEYS];
    int octave, page, dirty, draw, lastStep, lastLight, lastBar;
    char msg[2][24];
    uint8_t last[PARAMS];
} beach_ui;

// One producer (panel) and one consumer (audio IRQ). A message includes its
// original pitch and channel, even if KIT or OCT changes before key-up.
static volatile uint32_t events[64], incoming, outgoing, silence;

void app_panic(void) { silence = 1; }

void app_init(void)
{
    incoming = outgoing = silence = 0;
    beach_ui = (__typeof__(beach_ui)){.draw = 1, .splash = 1};
    beach_init();
    Registration r;
    if (plat_store_load(OBJ_SETTINGS, &r, sizeof r) != (int)sizeof r || r.magic != 0x42438102u || r.octave < -2 ||
        r.octave > 2 || r.drumFlags > 3)
        return;
    for (int i = 0; i < RUN; i++)
        if (r.v[i] < beach_min[i] || r.v[i] > beach_max[i]) return;
    for (int i = 0; i < RUN; i++)
        beach[i] = r.v[i];
    beach[ROOM_KIT] = r.drumFlags & 1;
    beach[RHYTHM_MUTE] = r.drumFlags >> 1;
    beach_ui.octave = r.octave;
    if (beach[KIT]) beach_ui.page = 1;
}

static void receive_packet(uint32_t m) { beach_midi((m >> 8) & 255, (m >> 16) & 127, (m >> 24) & 127); }

void app_render(int32_t *lr, uint32_t n, uint32_t master)
{
    uint32_t m;
    int port;
    if (silence) {
        outgoing = incoming;
        beach_panic();
        silence = 0;
    }
    while (outgoing != incoming) {
        receive_packet(events[outgoing & 63]);
        outgoing++;
    }
    while (plat_midi_in(&m, &port))
        receive_packet(m);
#ifdef PLAT_WEB
    web_aux_gain = master * beach[AUX];
#else
    plat_usb_play_gain((4096u * beach[AUX] + 50u) / 100u);
#endif
    beach_render(lr, n, master);
}

void app_say(const char *a, const char *b)
{
    for (int j = 0; j < 2; j++) {
        const char *s = j ? b : a;
        int i = 0;
        while (i < 23 && s && s[i]) {
            beach_ui.msg[j][i] = s[i];
            i++;
        }
        beach_ui.msg[j][i] = 0;
    }
    beach_ui.splash = 0;
    beach_ui.until = plat_ms() + 1150;
    beach_ui.draw = 1;
    if (ann_on()) ann_say(beach_ui.msg[0], 0, ANN_NOW);
}

static const char *digits(int v, char *b)
{
    char *p = b;
    if (v < 0) {
        *p++ = '-';
        v = -v;
    }
    if (v >= 100) *p++ = '0' + v / 100;
    if (v >= 10) *p++ = '0' + v / 10 % 10;
    *p++ = '0' + v % 10;
    *p = 0;
    return b;
}

static const char *value_label(int id, char *buf)
{
    int v = beach[id];
    if (id == VOICE) return voices[v];
    if (id == BEACH_MODE) return v ? "BEACH" : "1981";
    if (id == RUN) return v ? "PLAY" : "STOP";
    if (id == ROOM_KIT) return v ? "ROOM" : "PS-20";
    if (id == STYLE) return rhythms[v];
    if (id == ARP) return arp_names[v];
    if (id == ABC) return abc_names[v];
    if (beach_max[id] == 1) return v ? "ON" : "OFF";
    return digits(v, buf);
}

static void adjust(int id, int value)
{
    char buf[8];
    beach[id] = clamp(value, beach_min[id], beach_max[id]);
    if (id == RUN) beach[SYNC] = 0;
    if (id != RUN && id < EXPRESSION) beach_ui.dirty = 1;
    app_say(labels[id], value_label(id, buf));
}

// A sound registration only: keep the player's rhythm choice and tempo.
static void intro_sound(void)
{
    app_panic();
    beach[RUN] = beach[SYNC] = beach[FILL] = 0;
    beach[ABC] = beach[ARP] = beach[MEMORY] = beach[SUSTAIN] = 0;
    beach[RHYTHM_MUTE] = 0;
    beach[KIT] = beach[ROOM_KIT] = 0;
    beach[VOICE] = PLUCK;
    beach[DRUMS] = 48;
    beach[BEACH_MODE] = 1;
    beach[TONE] = 44;
    beach[DRIFT] = 6;
    beach[BLOOM] = 24;
    beach[SPACE] = 8;
    beach_ui.page = 1;
    beach_ui.recFromKeys = 0;
    beach_ui.dirty = 1;
    app_say("INTRO", "PLUCK + PS-20");
}

static void panel_button(int button)
{
    static const int switches[] = {BEACH_MODE, ABC, SUSTAIN, SYNC, -1, MEMORY, -1, -1, ARP, -1, -1, -1};
    char buf[8];
    if (button == B_HOME) {
        beach_ui.page = 0;
        app_panic();
        app_say("ALL NOTES", "OFF");
    } else if (button == B_PLAY) {
        // Synchro can start the clock without setting RUN.
        adjust(RUN, !beach_playing);
    } else if (button == B_REC) {
        beach_ui.recFromKeys = !beach[KIT];
        beach_ui.recHit = 0;
        if (beach_ui.recFromKeys) {
            beach_ui.returnPage = beach_ui.page;
            beach_ui.page = 1;
            beach[KIT] = 1;
            app_say("PADS", "HOLD REC + KEY");
        } else {
            beach_ui.page = beach_ui.returnPage;
            adjust(KIT, 0);
        }
    } else if (button == B_SEQ) {
        beach_ui.seqStart = plat_ms();
        beach_ui.longSeq = 0;
    } else if (button == B_EDIT) {
        beach_ui.page = (beach_ui.page + 1) % (sizeof pages / sizeof pages[0]);
        app_say("KNOBS", page_names[beach_ui.page]);
    } else if (button == B_SAVE) {
        Registration r = {.magic = 0x42438102u,
                          .octave = beach_ui.octave,
                          .drumFlags = beach[ROOM_KIT] | (beach[RHYTHM_MUTE] << 1)};
        for (int i = 0; i < RUN; i++)
            r.v[i] = beach[i];
        if (plat_store_save(OBJ_SETTINGS, &r, sizeof r) == 0) {
            beach_ui.dirty = 0;
            app_say("PANEL", "SAVED");
        } else
            app_say("SAVE", "FAILED");
    } else if (button >= B_OCTDN) {
        beach_ui.octave = clamp(beach_ui.octave + (button == B_OCTDN ? -1 : 1), -2, 2);
        beach_ui.dirty = 1;
        app_say("OCTAVE", digits(beach_ui.octave, buf));
    } else {
        int id = switches[button];
        adjust(id, (beach[id] + 1) % (beach_max[id] + 1));
    }
}

static void panel_input(void)
{
    uint32_t buttons = plat_buttons(), keys = plat_keys();
    uint32_t pressed = buttons & ~beach_ui.buttons;
    if (pressed || keys) beach_ui.splash = 0;
    const uint32_t intro = (1u << B_HOME) | (1u << B_FX);
    if ((buttons & intro) == intro && (pressed & intro)) {
        intro_sound();
        pressed &= ~intro;
    }
    for (int i = 0; i < NB; i++)
        if (pressed >> i & 1u) panel_button(i);
    if (beach_ui.recFromKeys && !(buttons & (1u << B_REC))) {
        // Tap to stay in pads. Play while held for a temporary drum layer.
        if (beach_ui.recHit) {
            beach[KIT] = 0;
            beach_ui.page = beach_ui.returnPage;
            app_say("KEYS", voices[beach[VOICE]]);
        } else
            beach_ui.dirty = 1;
        beach_ui.recFromKeys = 0;
    }
    if ((beach_ui.buttons & (1u << B_SEQ)) && !beach_ui.longSeq) {
        if (plat_ms() - beach_ui.seqStart >= 500u) {
            beach_ui.longSeq = 1;
            adjust(FILL, !beach[FILL]);
        } else if (!(buttons & (1u << B_SEQ))) {
            adjust(RHYTHM_MUTE, !beach[RHYTHM_MUTE]);
        }
    }
    for (int i = 0; i < NE; i++) {
        int n = plat_enc(i);
        if (!n) continue;
        int id = i == EN_SELECT   ? TEMPO
                 : i == EN_ALGO   ? STYLE
                 : i == EN_PRESET ? (beach[KIT] ? ROOM_KIT : VOICE)
                                  : pages[beach_ui.page][i - EN_K1];
        if (id == STYLE || id == VOICE || id == ROOM_KIT) {
            int count = beach_max[id] + 1;
            adjust(id, (beach[id] + n % count + count) % count);
        } else
            adjust(id, beach[id] + n * (beach_max[id] == 100 ? 2 : 1));
    }
    for (int i = 0; i < NKEYS; i++) {
        if (!(((keys ^ beach_ui.keys) >> i) & 1u)) continue;
        int on = (keys >> i) & 1u;
        if (on) {
            int lower = (beach[ABC] || (beach[SYNC] && !beach[ARP])) && i < 12;
            beach_ui.drums[i] = beach[KIT];
            if (beach_ui.recFromKeys) beach_ui.recHit = 1;
            beach_ui.notes[i] = beach[KIT] ? beach_pads[i % PERCUSSION]
                                : lower    ? 41 + i
                                           : 53 + i + 12 * beach_ui.octave;
        }
        uint32_t status = (on ? 0x90u : 0x80u) | (beach_ui.drums[i] ? 9u : 0u);
        uint32_t packet =
            (status >> 4) | (status << 8) | ((uint32_t)beach_ui.notes[i] << 16) | (on ? 110u << 24 : 0);
        if (incoming - outgoing == 64)
            app_panic();
        else {
            events[incoming & 63] = packet;
            incoming++;
        }
        plat_midi_send(packet, TO_USB);
    }
    int playing = beach_arp_note - 53 - 12 * beach_ui.octave;
    uint32_t arpKey = (unsigned)playing < NKEYS ? 1u << playing : 0;
    if (keys != beach_ui.keys || arpKey != beach_ui.arpKey) beach_ui.draw = 1;
    beach_ui.arpKey = arpKey;
    beach_ui.keys = keys;
    beach_ui.buttons = buttons;
    uint32_t lit = (beach[BEACH_MODE] << B_FX) | (!!beach[ABC] << B_SEL) | (beach[SUSTAIN] << B_ENV) |
                   (beach[SYNC] << B_LFO) | (beach[MEMORY] << B_GLO) | (beach_ui.dirty << B_SAVE) |
                   (!!beach[ARP] << B_ARP) | (beach[RHYTHM_MUTE] << B_SEQ) | (beach_playing << B_PLAY) |
                   (beach[KIT] << B_REC);
    plat_glow(1);
    plat_leds(lit | buttons, beach[ARP] && !beach[ABC] && !beach[KIT] ? arpKey : keys);
}

#define C_SHELL RGB(236, 231, 213)
#define C_INK RGB(42, 43, 39)
#define C_SEA RGB(24, 111, 100)
#define C_SUN RGB(238, 174, 49)
#define C_WAVE RGB(58, 100, 147)
#define C_PUNCH RGB(196, 63, 37)

// 32 ms per frame. Hold the finished signature without redrawing it.
enum { ZEBRA_AT = 18, TITLE_AT = 36, TITLE_DONE = 54, PANEL_AT = 66 };

static uint16_t cover_mix(uint16_t a, uint16_t b, int amount)
{
    // Mix RGB565 in sixteenths. The gap between red and blue holds the carry.
    int rb = (a & 0xf81f) * (16 - amount) + (b & 0xf81f) * amount;
    int g = (a & 0x07e0) * (16 - amount) + (b & 0x07e0) * amount;
    return ((rb >> 4) & 0xf81f) | ((g >> 4) & 0x07e0);
}

static void draw_cover(int frame)
{
    const uint8_t *runs = splash_runs;
    const uint16_t *colours = splash_colours;
    uint16_t fade[16];
    int scale = 256;
    if (frame < TITLE_AT) {
        int lights = frame < ZEBRA_AT;
        runs = lights ? lights_runs : zebra_runs;
        colours = fade;
        scale = lights ? 256 + 4 * frame : 320;
        int white = clamp(16 - 3 * (lights ? ZEBRA_AT - frame : frame - ZEBRA_AT), 0, 16);
        int red = clamp(16 - 2 * (TITLE_AT - frame), 0, 16);
        for (int i = 0; i < 16; i++) {
            uint16_t c = lights ? lights_colours[i] : zebra_colours[i];
            fade[i] = cover_mix(cover_mix(c, zebra_colours[0], white), splash_colours[4], red);
        }
    }

    // Two transfers fit the strip canvas. Transform run endpoints, not individual pixels.
    for (int top = 0; top < 240; top += 120) {
        cv_begin(240, 120, colours[0]);
        for (int y = 0; y < 120; y++) {
            int row = top + y, pan = 0, zoom = scale;
            if (frame < ZEBRA_AT) {
                // Push through the lights, keeping the star below the horizon still.
                int src = row < 172 ? row + (172 - row) * frame / 72 : row;
                runs = lights_runs + lights_rows[src];
                if (row >= 172) zoom = 256;
            } else if (frame < TITLE_AT) {
                int t = frame - ZEBRA_AT, phase = (row + 6 * t) & 127;
                pan = 8 - 2 * t + phase * (128 - phase) / 256;
            }
            int x = 120 + pan - (120 * zoom >> 8);
            for (int src = 0; src < 240;) {
                uint8_t run = *runs++;
                int index = run & 15;
                src += (run >> 4) + 1;
                int end = 120 + pan + ((src - 120) * zoom >> 8);
                if (index) {
                    uint16_t ink = colours[index];
                    if (frame >= TITLE_AT && index >= 11) {
                        // Sign left to right, then bring up the year and the star.
                        int t = frame - TITLE_AT;
                        int strength = row < 144 ? 14 * t + 40 - x : row < 180 ? 4 * (t - 9) : 4 * (t - 14);
                        ink = cover_mix(colours[4], ink, clamp(strength, 0, 16));
                    }
                    cv_rect(x, y, end - x, 1, ink);
                }
                x = end;
            }
        }
        cv_blit(0, top);
    }
}

void app_splash(void) { draw_cover(0); }

static void rockers(int x, int y, int count, int selected, uint16_t colour)
{
    for (int i = 0; i < count; i++) {
        int left = x + i * 15, on = selected % count == i;
        cv_rect(left, y, 13, 23, C_INK);
        cv_rect(left + 1, y + 1, 11, on ? 20 : 17, on ? colour : C_WHITE);
        cv_rect(left + 3, y + (on ? 14 : 11), 7, 5, on ? C_WHITE : colour);
    }
    cv_rect(x + count * 15, y, 4, 23, selected >= count ? C_PUNCH : C_INK);
}

static void beach_draw(void)
{
    char buf[8];
    cv_begin(240, 130, C_SHELL);
    cv_text(10, 4, &FONT_M, APP_NAME, C_INK);
    cv_rect(157, 6, 68, 17, beach[BEACH_MODE] ? C_SEA : C_WAVE);
    cv_text(164, 7, &FONT_B, beach[BEACH_MODE] ? "FX BEACH" : "FX 1981", C_WHITE);
    cv_rect(10, 31, 220, 1, C_INK);
    int kit = beach[KIT], voice = beach[VOICE];
    const char *bank = kit ? "PRESET / DRUM KIT" : voice >= PLUCK ? "PRESET / LAZULI" : "PRESET / ORCHESTRA";
    cv_text(10, 35, &FONT_XS, bank, C_SEA);
    cv_text(10, 48, &FONT_M, kit ? value_label(ROOM_KIT, buf) : voices[voice], C_INK);
    if (kit)
        rockers(196, 43, 2, beach[ROOM_KIT], C_WAVE);
    else if (voice >= PLUCK)
        rockers(181, 43, 3, voice - PLUCK, C_WAVE);
    else
        rockers(151, 43, 5, voice, C_SEA);
    if (beach[RHYTHM_MUTE])
        cv_text(10, 76, &FONT_XS, "RHYTHM MUTED", C_PUNCH);
    else
        cv_text(10, 76, &FONT_XS, beach[ROOM_KIT] ? "ALGO / ROOM" : "ALGO / RHYTHM", C_WAVE);
    if (beach[FILL])
        cv_text(114, 70, &FONT_XS,
                beach_bar == 7 && beach_playing && !beach[RHYTHM_MUTE] ? "FILL NOW" : "8 BAR FILL", C_WAVE);
    cv_rect(221, 79, 8, 8, beach_light ? C_PUNCH : RGB(187, 182, 164));
    cv_text(10, 88, &FONT_M, rhythms[beach[STYLE]], C_INK);
    rockers(112, 85, 4, beach[STYLE], C_WAVE);
    cv_text(194, 76, &FONT_XS, "BPM", C_INK);
    cv_text(192, 88, &FONT_M, digits(beach[TEMPO], buf), C_INK);
    int steps = beach_steps(), division = beach_division(), step = beach_step;
    if (beach_playing) {
        char pos[] = "BAR 1/8";
        int bar = beach_bar;
        if (bar >= 0) pos[4] += bar;
        cv_text(10, 112, &FONT_XS, bar < 0 ? "NEXT" : pos, C_INK);
    } else
        cv_text(10, 112, &FONT_XS, beach[SYNC] ? "ARMED" : "STOP", C_WAVE);
    for (int i = 0; i < steps; i++) {
        int beat = i % division == 0;
        uint16_t colour = i == step                                      ? C_PUNCH
                          : step >= 0 && i / division == step / division ? C_SUN
                                                                         : RGB(187, 182, 164);
        cv_rect(61 + i * 170 / steps, beat ? 114 : 117, 170 / steps - 2, beat ? 10 : 7, colour);
    }
    cv_blit(0, 0);
    cv_begin(240, 110, C_SHELL);
    for (int i = 0; i < 4; i++) {
        int x = 10 + 56 * i, id = pages[beach_ui.page][i];
        static const char *const compact[PARAMS] = {[ABC] = "CHORD", [MULTI] = "MULTI", [ARP] = "ARP",
                                                    [RHYTHM_MUTE] = "MUTE", [ROOM_KIT] = "KIT"};
        cv_text(x, 0, &FONT_XS, compact[id] ? compact[id] : labels[id], C_INK);
        cv_rect(x, 16, 49, 5, C_INK);
        cv_rect(x + 40 * beach[id] / beach_max[id], 13, 9, 11, C_SUN);
        cv_text(x, 26, &FONT_XS, value_label(id, buf), C_INK);
    }
    cv_rect(0, 43, 240, 30, C_INK);
    if (beach_ui.until) {
        int x = cv_text(10, 49, &FONT_B, beach_ui.msg[0], C_WHITE);
        cv_text(x + 8, 49, &FONT_B, beach_ui.msg[1], C_SUN);
    } else if (beach[KIT])
        cv_text(10, 49, &FONT_B, "REC: BACK TO KEYS", C_SUN);
    else if (beach[ARP] && !beach[ABC]) {
        cv_text(10, 49, &FONT_B, beach[ARP] == 1 ? "ARP UP" : "ARP UP-DOWN", C_SUN);
        cv_text(108, 49, &FONT_B, beach[MEMORY] ? "LATCH" : "HOLD KEYS", C_WHITE);
        if (beach_playing) cv_text(189, 49, &FONT_B, "PLAY", C_WHITE);
    } else {
        cv_text(10, 49, &FONT_B, beach[SUSTAIN] ? "SUSTAIN" : "KEYS", C_SUN);
        cv_text(68, 49, &FONT_B, beach[ABC] ? abc_names[beach[ABC]] : "MANUAL", C_WHITE);
        cv_text(134, 49, &FONT_B,
                !beach_playing       ? "HOME+FX: INTRO"
                : beach[RHYTHM_MUTE] ? "SEQ: UNMUTE"
                                     : "SEQ: MUTE",
                C_WHITE);
    }
    if (kit) {
        static const char *const pads[][PERCUSSION] = {{"KICK", "SNR", "HAT", "LO", "HI", "BGO"},
                                                       {"PUFF", "SNR", "HAT", "TOM", "CLP", "WASH"}};
        for (int i = 0; i < PERCUSSION; i++) {
            int x = 8 + 38 * i;
            int held = 0;
            for (int k = i; k < NKEYS; k += PERCUSSION)
                if (beach_ui.drums[k] && (beach_ui.keys & (1u << k))) held = 1;
            cv_rect(x, 77, 35, 30, held ? C_SUN : C_WHITE);
            cv_text(x + 4, 77, &FONT_XS, digits(i + 1, buf), C_WAVE);
            cv_text(x + 4, 90, &FONT_XS, pads[beach[ROOM_KIT]][i], C_INK);
        }
        cv_blit(0, 130);
        return;
    }
    static const uint8_t white[] = PLAT_WHITE_KEYS, black[] = PLAT_BLACK_KEYS;
    for (int i = 0; i < 16; i++)
        cv_rect(8 + i * 14, 76, 13, 32,
                beach_ui.arpKey >> white[i] & 1 ? C_SEA
                : beach_ui.keys >> white[i] & 1 ? C_SUN
                                                : C_WHITE);
    for (int i = 0; i < 11; i++)
        cv_rect(17 + (black[i] - i - 1) * 14, 76, 9, 19,
                beach_ui.arpKey >> black[i] & 1 ? C_SEA
                : beach_ui.keys >> black[i] & 1 ? C_PUNCH
                                                : C_INK);
    cv_blit(0, 130);
}

void app_ui_init(void)
{
    if (beach_ui.splash) {
#ifdef PLAT_HOST
        // The simulator clears its framebuffer after app_init, unlike the device.
        app_splash();
#endif
        beach_ui.started = plat_ms();
    }
    beach_ui.draw = 1;
}
void app_input_only(void) { panel_input(); }
void app_frame(void)
{
    panel_input();
    ann_tick(plat_ms());
    if (beach_ui.splash) {
        uint32_t frame = (plat_ms() - beach_ui.started) / 32;
        if (frame < PANEL_AT) {
            if (frame > TITLE_DONE) frame = TITLE_DONE;
            if (frame + 1 != beach_ui.splash) {
                draw_cover(frame);
                beach_ui.splash = frame + 1;
            }
            return;
        }
        beach_ui.splash = 0;
    }
    if (beach_ui.until && (int32_t)(plat_ms() - beach_ui.until) >= 0) {
        beach_ui.until = 0;
        beach_ui.draw = 1;
    }
    for (int i = 0; i < PARAMS; i++)
        if (beach_ui.last[i] != beach[i]) {
            beach_ui.last[i] = beach[i];
            beach_ui.draw = 1;
        }
    if (beach_ui.lastStep != beach_step || beach_ui.lastLight != beach_light || beach_ui.lastBar != beach_bar) {
        beach_ui.lastStep = beach_step;
        beach_ui.lastLight = beach_light;
        beach_ui.lastBar = beach_bar;
        beach_ui.draw = 1;
    }
    if (beach_ui.draw) {
        beach_ui.draw = 0;
        beach_draw();
    }
}

#ifdef PLAT_WEB
// plat_host.c strips device attributes. Restore clang's exports for the worklet only.
#pragma push_macro("__attribute__")
#undef __attribute__
__attribute__((used, visibility("default"))) int beach_intro(void)
{
    intro_sound();
    return PARAMS;
}
__attribute__((used, visibility("default"))) void beach_set(int id, int v)
{
    if ((unsigned)id < PARAMS) adjust(id, v);
}
__attribute__((used, visibility("default"))) int beach_get(int id)
{
    if ((unsigned)id < PARAMS) return beach[id];
    return id == -1   ? beach_step
           : id == -2 ? beach_bar
           : id == -3 ? beach_arp_note
           : id == -5 ? beach_light
           : id == -6 ? web_aux_gain
                      : beach_playing;
}
#pragma pop_macro("__attribute__")
#endif

#ifdef PLAT_HOST
int app_expect(const char *what, int *got)
{
    if (!strcmp(what, "octave"))
        *got = beach_ui.octave;
    else if (!strcmp(what, "step"))
        *got = beach_step;
    else if (!strcmp(what, "bar"))
        *got = beach_bar;
    else if (!strcmp(what, "light"))
        *got = beach_light;
    else if (!strcmp(what, "arp_note"))
        *got = beach_arp_note;
    else if (!strcmp(what, "running"))
        *got = beach_playing;
    else if (!strncmp(what, "param", 5))
        *got = beach[atoi(what + 5) % PARAMS];
    else
        return 0;
    return 1;
}
#endif
