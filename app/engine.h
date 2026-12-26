#pragma once
#include <stdint.h>

// The panel and WebAssembly share this order. CC 20..27 address the eight faders.
enum {
    TONE,
    DRIFT,
    BLOOM,
    SPACE,
    DRUMS,
    CHORD,
    BASS,
    HARP,
    VOICE,
    STYLE,
    TEMPO,
    SUSTAIN,
    ABC,
    MEMORY,
    MULTI,
    ARP,
    FILL,
    SYNC,
    BEACH_MODE,
    KIT,
    RUN,
    ROOM_KIT,
    RHYTHM_MUTE,
    EXPRESSION,
    AUX,
    PARAMS
};
enum { PLUCK = 10, STRINGS, LAYER };
enum { KICK, SNARE, HAT, LOW, HIGH, BONGO, PERCUSSION };
extern const uint8_t beach_max[PARAMS];
extern const uint8_t beach_min[PARAMS];
extern const uint8_t beach_pads[PERCUSSION];
extern volatile uint8_t beach[PARAMS];
extern volatile int beach_step, beach_bar, beach_playing, beach_light;
extern volatile int beach_arp_note;
int beach_steps(void);
int beach_division(void);
void beach_init(void);
void beach_panic(void);
void beach_midi(int status, int note, int velocity);
void beach_render(int32_t *lr, uint32_t n, uint32_t gain);
