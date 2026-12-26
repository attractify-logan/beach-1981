"""Bake filtered square-wave registers into flash, not the audio interrupt."""
from bisect import bisect_left
from math import sin, tau, exp, log2, sqrt


def registers(levels, h):
    # The table repeats at 16' (half the key frequency). Only odd harmonics
    # of each square register occur; the four harmonic series don't overlap.
    j = (h & -h).bit_length() - 1
    return levels[j] / (h >> j) if j < 4 else 0


def measured(key, levels, peaks):
    """Remove the register mix to estimate a fixed filter, not a transposed sample."""
    root = 220 * 2 ** ((key - 69) / 12)
    frequencies = [h * root for h in peaks]
    gains = [level / registers(levels, h) for h, level in peaks.items()]

    def amplitude(h, hz):
        raw = registers(levels, h)
        i = bisect_left(frequencies, hz)
        if not i:
            return raw * gains[0]
        if i == len(gains):
            return raw * gains[-1] * (frequencies[-1] / hz) ** 2
        fraction = (hz - frequencies[i - 1]) / (frequencies[i] - frequencies[i - 1])
        return raw * (gains[i - 1] + fraction * (gains[i] - gains[i - 1]))

    return amplitude


def shaped(source, knee, formant, amount):
    def amplitude(h, hz):
        resonance = 1 + amount * exp(-4 * log2(hz / formant) ** 2)
        return source(h) * resonance / sqrt(1 + (hz / knee) ** 4)

    return amplitude


def pulse(h):
    return 0 if h % 2 else sin(tau * h / 16) / h


def ensemble(h):
    return 0 if h % 2 else (1 + 1.16 * (h % 4 == 0)) / h


# Reference: https://op1.fun/users/yung5s/packs/yamaha-ps-20 (isolated keys).
# Estimated MIDI key, relative 16'/8'/4'/2' drive, measured partial peaks
# in thousandths of the strongest. Organ 1's 8' is ~522 Hz; the weaker
# ~261 Hz component is treated as leakage. No source audio is embedded.
voices = [
    measured(72, (.08, 1, .83, .08),  # Organ 1
             {1: 83, 2: 1000, 4: 576, 6: 152, 8: 29, 10: 47, 12: 48, 14: 19, 18: 9, 20: 11}),
    measured(60, (0, 1, .55, .30),  # Trumpet
             {2: 1000, 4: 610, 6: 513, 8: 408, 10: 420, 12: 315, 14: 222, 18: 89, 20: 56, 24: 28, 30: 14}),
    measured(60, (0, 1, .025, 0),  # Clarinet
             {2: 1000, 4: 24, 6: 295, 10: 137, 14: 76, 18: 48, 22: 32, 26: 23, 34: 13, 42: 9}),
    # Piano has no isolated capture. Approximate the PF gate's three paths
    # (PS-20 circuit diagram, FET8): organ low-pass, octave mix and reed filter.
    shaped(lambda h: registers((0, 1, .59, .25), h), 1050, 500, .22),
    measured(57, (0, 1, .54, .26),  # Accordion
             {2: 1000, 4: 616, 6: 510, 8: 364, 10: 380, 12: 452, 14: 390, 18: 148,
              20: 125, 22: 82, 24: 70, 30: 65, 36: 54, 42: 46, 54: 40}),
    measured(60, (.39, 1, .95, 1.45),  # Organ 2
             {1: 390, 2: 1000, 3: 139, 4: 774, 5: 70, 6: 172, 7: 39, 8: 907, 9: 24,
              10: 56, 12: 101, 14: 30, 18: 23, 20: 35, 24: 96, 40: 23}),
    measured(57, (0, 1, .46, .21),  # String
             {2: 1000, 4: 496, 6: 369, 8: 236, 10: 217, 12: 162, 14: 152, 18: 111,
              24: 66, 30: 56, 38: 39, 46: 28, 54: 21}),
    measured(57, (0, 1, .68, .28),  # Oboe
             {2: 116, 4: 166, 6: 211, 8: 370, 10: 513, 12: 1000, 14: 663, 18: 304,
              20: 305, 22: 172, 24: 150, 28: 127, 30: 79, 36: 71, 42: 37, 50: 23}),
    measured(60, (0, 1, .47, .22),  # Harpsichord
             {2: 1000, 4: 636, 6: 579, 8: 487, 10: 537, 12: 409, 14: 295, 18: 366,
              22: 410, 28: 360, 34: 390, 42: 382, 50: 358, 60: 285, 70: 274, 82: 245, 92: 196}),
    measured(60, (0, 1, .04, .19),  # Vibraphone
             {2: 1000, 4: 26, 6: 66, 8: 101, 10: 14, 14: 5, 24: 15, 40: 5}),
    shaped(pulse, 6200, 970, .12),
    shaped(ensemble, 5600, 2100, .45),
    *(shaped(pulse, knee, 640, .2) for knee in (420, 1700, 3400)),  # Bass, chord, harp
]

size = 512
sines = [sin(tau * i / size) for i in range(size)]

def table(samples):
    scale = 32760 / max(map(abs, samples))
    print('{' + ','.join(str(round(x * scale)) for x in samples + samples[:1]) + '},')

print('static const int16_t sine_wave[1][513] = {')
table(sines)
print('};')
# Keep narrow resonances in three-semitone bands through C7. Above C7
# there are fewer audible harmonics, so use half-octaves to save flash.
centres = [*range(33, 97, 3), *range(102, 127, 6)]
bands = [min(range(len(centres)), key=lambda i: abs(note - centres[i])) for note in range(128)]
print('static const uint8_t wave_band[128] = {' + ','.join(map(str, bands)) + '};')
print(f'static const int16_t wave[][{len(centres)}][513] = {{')
limits = [max(n for n, band in enumerate(bands) if band == i) for i in range(len(centres))]
for amplitude in voices:
    print('{')
    for key, highest in zip(centres, limits):
        base = 220 * 2 ** ((key - 69) / 12)
        top = 220 * 2 ** ((highest - 69) / 12)
        samples = [0.] * size
        for h in range(1, min(256, int(20500 / top) + 1)):
            gain = amplitude(h, base * h)
            if not gain:
                continue
            for i in range(size):
                samples[i] += gain * sines[i * h % size]
        table(samples)
    print('},')
print('};')
