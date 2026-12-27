"""Exercise the real firmware through the host's MIDI input and stereo recorder."""
from array import array
from cmath import exp, tau
from pathlib import Path
from subprocess import run
from tempfile import TemporaryDirectory
import sys
import wave


def render(directory):
    commands = ['wait 600', 'master 3400']
    def record(name, *events):
        commands.extend(['tap HOME', 'wait 20', f'wav {name}.wav', *events, 'wavstop'])
    for i in range(10):
        record(f'voice{i}', f'midi C0 {i:02X} 00', 'midi 90 3C 70', 'wait 400', 'midi 80 3C 00',
               'wait 3000' if i == 9 else 'wait 250')
    for i in range(10, 13):
        record(f'voice{i}', f'midi C0 {i:02X} 00', 'midi 90 3C 70', 'wait 980', 'midi 80 3C 00', 'wait 750')
    record('modes', 'midi C0 05 00', 'midi 90 3C 70', 'wait 400', 'tap FX', 'wait 450',
           'tap FX', 'tap FX', 'wait 300', 'midi 80 3C 00', 'wait 260')
    record('openHat', 'midi 99 2E 7F', 'wait 1200')
    record('choke', 'midi 99 2E 7F', 'wait 100', 'midi 99 2A 7F', 'wait 380')
    for kit in ['drum', 'room']:
        for i, note in enumerate([36, 38, 42, 64, 63, 60]):
            record(f'{kit}{i}', f'midi 99 {note:02X} 7F', 'wait 340' if kit == 'drum' else 'wait 4800' if i == 5 else 'wait 880')
        record(f'{kit}beat', 'tap PLAY', 'wait 1200')
        commands.extend(['tap REC', 'spin PRESET 1', 'wait 30', 'tap REC'])
    commands.extend(['spin ALGO -5', 'spin SELECT 26', 'wait 30'])
    for i in range(8):
        record(f'beat{i}', 'tap PLAY', 'wait 1400')
        commands.extend(['spin ALGO 1', 'wait 30'])
    commands.extend(['spin ALGO 5', 'spin SELECT 100', 'wait 30'])
    commands.extend(['press SEQ', 'wait 600', 'release SEQ'])
    commands.append('tap SEQ')
    record('mute', 'tap PLAY', 'wait 8900', 'midi 99 24 7F', 'wait 450', 'tap SEQ', 'wait 900')
    commands.extend(['tap SEL', 'tap ARP', 'tap SEQ'])
    record('mutedABC', 'tap PLAY', 'midi 90 30 70', 'wait 1300')
    commands.extend(['tap SEQ','tap ARP','tap ARP','tap ARP','tap SEL','tap SEL'])
    commands.extend(['tap SEL','spin K1 -50','wait 30'])
    record('bass', 'tap PLAY','midi 90 30 66','wait 550','midi 80 30 00','wait 450')
    commands.extend(['tap SEL','tap ARP','tap GLO'])
    record('fingered', 'tap PLAY','midi 90 30 66','midi 90 33 66','wait 450','midi 80 30 00','midi 80 33 00','wait 800')
    commands.extend(['tap SEL', 'tap ARP', 'tap ARP', 'tap ARP', 'tap GLO', 'tap FX'])
    record('ambience','midi C0 05 00','midi 90 40 70','wait 220','midi 80 40 00','wait 600')
    record('pedal','midi B0 40 7F','midi 90 40 70','wait 60','midi 80 40 00','wait 400','midi B0 40 00','wait 900')
    commands.extend(['tap REC', 'spin PRESET 1', 'wait 30', 'press HOME', 'tap FX', 'release HOME'])
    record('intro', 'wait 200', 'midi 90 3C 70', 'wait 1100', 'midi 80 3C 00', 'wait 300',
           'midi 99 24 7F', 'wait 550')
    commands.extend(['tap FX', 'tap FX', 'spin SELECT -100', 'tap ARP', 'wait 30'])
    held_key = ('midi 90 41 70', 'wait 830', 'midi 80 41 00', 'wait 1200')
    record('standalone', *held_key)
    commands.append('tap SEQ')
    record('withClock', 'tap PLAY', *held_key)
    record('switch', 'midi C0 00 00', 'midi 90 43 70', 'wait 200', 'tap ARP', 'tap ARP', 'tap ARP',
           'wait 400', 'midi 80 43 00', 'wait 300')
    # Dry, muted rhythm. Isolate the bass, then check a held chord independently.
    commands.extend(['tap SEL', 'midi B0 19 00', 'midi B0 1A 7F'])
    record('steady', 'midi 90 30 70', 'wait 1400', 'midi 80 30 00', 'wait 380')
    commands.append('tap GLO')
    record('remember', 'midi 90 30 70', 'wait 100', 'midi 80 30 00', 'wait 500',
           'tap PLAY', 'wait 600', 'tap PLAY', 'wait 700', 'tap GLO', 'wait 350')
    commands.extend(['tap SEL', 'tap GLO', 'midi B0 19 7F', 'midi B0 1A 00'])
    record('heldChord', 'midi 90 30 70', 'midi 90 34 70', 'wait 240',
           'midi 80 34 00', 'wait 100', 'midi 80 30 00', 'wait 600',
           'midi 90 32 70', 'wait 200', 'midi 80 32 00', 'wait 320', 'tap GLO', 'wait 350')
    commands.extend(['midi B0 19 00', 'midi B0 1A 7F', 'spin ALGO 3'])
    # F2, A2, C3: keep all three notes below the split at G3.
    march = ('midi 90 29 70', 'midi 90 2D 70', 'midi 90 30 70', 'tap PLAY', 'wait 900')
    record('root', *march)
    commands.extend(['tap EDIT', 'spin K3 1', 'wait 40'])
    record('multi', *march)
    commands.extend(['tap SEL', 'tap SEQ'])
    record('expression', 'midi 90 3C 70', 'wait 300', 'midi B0 0B 40', 'wait 300',
           'midi B0 0B 00', 'wait 300', 'midi B0 0B 7F', 'wait 300')
    # Replay our isolated organ recording through the USB monitor. Channel 10
    # and the synth are silent; the recording tap must not feed back the input.
    record('aux', 'midi B0 0B 00', 'usb_rec return.wav', 'usb_play voice0.wav', 'wait 150',
           'tap EDIT', 'tap EDIT', 'spin K2 -50', 'wait 240', 'usb_play off', 'usb_recstop')
    commands.extend(['midi B0 0B 7F', 'spin SELECT 100', 'wait 30'])
    for i, beats in enumerate([2, 3, 4, 4, 4, 4, 4, 4]):
        length = round(8 * beats * 60000 / 220)
        record(f'normal{i}', 'tap PLAY', f'wait {length}')
        commands.extend(['press SEQ', 'wait 550', 'release SEQ'])
        record(f'variation{i}', 'tap PLAY', f'wait {length}')
        commands.extend(['press SEQ', 'wait 550', 'release SEQ', 'spin ALGO 1', 'wait 30'])
    # Compare identical inputs: Organ 1 has no free-running vibrato. Let the
    # master ramp settle after HOME before comparing individual samples.
    commands.extend(['reboot', 'master 3400', 'wait 600', 'midi C0 00 00'])
    organ = ('wait 150', 'midi 90 3C 70', 'wait 390', 'midi 80 3C 00', 'wait 200')
    record('dry', *organ)
    commands.extend(['tap FX', 'tap FX'])
    record('zero', *organ)
    commands.extend(['spin K1 40', 'wait 40'])
    record('chorus', *organ)
    commands.extend(['spin K1 -50', 'spin K4 50', 'wait 40'])
    record('soft', *organ)
    commands.extend(['tap EDIT', 'spin K4 1', 'wait 40'])
    record('hard', *organ)
    commands.extend(['spin K4 -50', 'spin K2 40', 'wait 40'])
    for kind in ['shortRoom', 'hall', 'plate']:
        record(kind, 'midi 99 26 7F', 'wait 1650')
        commands.extend(['tap EDIT', 'spin K1 1', 'wait 40'])
    commands.extend(['tap HOME', 'spin K2 -50', 'spin K3 50', 'wait 40'])
    record('echo', 'midi 99 24 7F', 'wait 1200')
    commands.extend(['tap EDIT', 'spin K2 60', 'spin K3 -60', 'wait 40'])
    record('singleEcho', 'midi 99 24 7F', 'wait 1850')
    record('cancelEcho', 'midi 99 24 7F', 'wait 160', 'tap HOME', 'wait 1060')
    record('bypassEcho', 'midi 99 24 7F', 'wait 180', 'tap FX', 'tap FX', 'tap FX', 'wait 950')
    commands.extend(['spin K1 50', 'spin K2 50', 'spin K4 50', 'wait 30', 'tap EDIT',
                     'spin K2 -90', 'spin K3 90', 'wait 30'])
    record('rack', 'midi 90 3C 70', 'wait 90', 'midi 80 3C 00', 'wait 210', 'tap EDIT',
           'spin K1 -1', 'spin K2 40', 'wait 250', 'tap HOME', 'wait 1000')
    # Isolate the two-octave chord arp. Release the chord before the second stroke.
    commands.extend(['reboot', 'master 3400', 'spin SELECT 26', 'tap SEL', 'tap GLO',
                     'tap ARP', 'tap ARP', 'tap ARP', 'midi B0 18 00', 'midi B0 19 00',
                     'midi B0 1A 00', 'midi B0 1B 7F', 'wait 40'])
    backing = ('midi 90 24 60', 'tap PLAY', 'midi 80 24 00', 'wait 1750')
    record('downBacking', *backing)
    # The drum clock halves in speed, but the free backing arp stays at 120.
    levels = ['tap EDIT', 'tap EDIT', 'tap EDIT']
    commands.extend(['tap HOME', *levels, 'spin K4 -1', 'spin SELECT -60', 'wait 40'])
    record('freeBacking', *backing)
    commands.extend(['tap HOME', *levels, 'spin K4 1', 'wait 40'])
    record('linkedBacking', *backing)
    commands.extend(['reboot', 'master 3400', *levels, 'spin K2 -50', 'wait 40'])
    parts = ('midi 90 3C 70', 'wait 300', 'midi 80 3C 00', 'wait 250', 'midi 99 24 7F', 'wait 320', 'tap PLAY', 'wait 450')
    record('drumsOnly', *parts)
    commands.extend(['tap HOME', *levels, 'spin K1 -50', 'spin K2 50', 'wait 40'])
    record('keysOnly', *parts)
    script = directory/'audio.txt'
    script.write_text('\n'.join(commands)+'\n')
    run([sys.argv[1],script,directory], check=True)


def check(directory):
    def audio(name):
        with wave.open(str(directory/f'{name}.wav')) as w:
            assert (w.getframerate(),w.getnchannels(),w.getsampwidth()) == (44100,2,2)
            samples = array('h', w.readframes(w.getnframes()))
        assert 350 < max(map(abs,samples)) < 32767, name
        return samples
    for group, size in [('voice',13),('drum',6),('room',6),('beat',8)]:
        signals = [audio(f'{group}{i}') for i in range(size)]
        assert len({s.tobytes() for s in signals}) == size, group
        if group != 'beat':
            assert all(max(map(abs,s[-2048:])) < 15 for s in signals), group
    # Check the dry output, not internal oscillator tables. Include the
    # modulation sidebands by measuring short windows around the partials.
    def partial(samples, hz, start=.15, length=.055):
        frames = samples[2*round(44100*start):2*round(44100*(start+length)):2]
        step = -1j * tau * hz / 44100
        return abs(sum(x * exp(step * i) for i, x in enumerate(frames)))
    organ = audio('voice5')
    c4 = 261.625565
    root = partial(organ,c4)
    assert .25 < partial(organ,c4/2)/root < .55
    assert .60 < partial(organ,2*c4)/root < .95
    assert .60 < partial(organ,4*c4)/root < 1.1
    reed = audio('voice7')
    assert partial(reed,5*c4) > 3 * partial(reed,c4)
    kick = audio('drum0')
    assert partial(kick,152,0,.05) > 3 * partial(kick,65,0,.05)
    modes = audio('modes')
    for sec, stereo in [(.2,False),(.7,True),(1.1,False)]:
        i = int(sec*44100)*2
        window = modes[i:i+8000]
        assert max(map(abs, window)) > 350
        assert (window[::2] != window[1::2]) == stereo
    def from_downbeat(samples):
        # PLAY can arrive one 128-frame host render after the recorder opens.
        first = next(i for i, value in enumerate(samples) if value)
        return samples[first // 256 * 256:]
    def energy(s, sec):
        i = int(sec * 88200)
        return sum(map(abs,s[i:i+8000]))
    for drum, hz in [(3,173),(4,229),(5,611)]:
        hit = audio(f'drum{drum}')
        assert partial(hit,hz,0,.045) > 2 * partial(hit,hz+85,0,.045), drum
    open_hat, choke = audio('openHat'), audio('choke')
    assert energy(open_hat,.23) > 50000 and energy(open_hat,1.1) == 0
    assert energy(choke,.23) < energy(open_hat,.23)/50
    assert energy(audio('beat1'),1.17) > energy(audio('beat1'),.8) * 5, 'no long waltz hat'
    pick, strings, layer = [audio(f'voice{i}') for i in range(10, 13)]
    assert energy(pick,0) > 100 * energy(pick,.8)
    assert energy(strings,.7) > 500000 and energy(layer,.7) > 500000
    assert energy(layer,0) > energy(strings,0)
    assert audio('roombeat')[:40000] != audio('drumbeat')[:40000]
    for i in range(6):
        assert audio(f'room{i}')[:16000] != audio(f'drum{i}')[:16000]
    intro = audio('intro')
    assert energy(intro,0) == 0
    assert energy(intro,.2) > 100 * energy(intro,1.1)
    assert energy(intro,1.6) > 100 * energy(intro,1.96)
    wash = audio('room5')
    assert energy(wash,.25) > 2 * energy(wash,0)
    for i, beats in enumerate([2, 3, 4, 4, 4, 4, 4, 4]):
        a, b = (from_downbeat(audio(f'{kind}{i}')) for kind in ('normal', 'variation'))
        eighth = int(7 * beats * 60 / 220 * 44100) * 2
        assert a[:eighth] == b[:eighth], f'early variation {i}'
        assert a[eighth:eighth+8000] != b[eighth:eighth+8000], f'unchanged downbeat {i}'
        end = int(8 * beats * 60 / 220 * 44100) * 2
        assert a[end-8000:end] != b[end-8000:end], f'unchanged ending {i}'
    steady = audio('steady')
    assert energy(steady,1.22) > .75 * energy(steady,.15) > 50000
    assert energy(steady,1.6) < 500
    memory = audio('remember')
    assert min(energy(memory,t) for t in (.38, .7, 1.85)) > 50000
    assert energy(memory,2.28) < 500
    chord = audio('heldChord')
    assert partial(chord,329.63,.6) > 5 * partial(chord,329.63,1.25)
    assert energy(chord,1.25) > 50000 and energy(chord,1.65) < 500
    assert partial(audio('multi'),65.4,.71) > 5 * partial(audio('root'),65.4,.71)
    expression = audio('expression')
    full = energy(expression,.16)
    assert .44 < energy(expression,.44)/full < .56 and energy(expression,.74) < 500
    assert energy(expression,1.06) > .9 * full
    aux = audio('aux')
    assert energy(aux,.06) > 50000 and energy(aux,.48) == 0
    with wave.open(str(directory/'return.wav')) as w:
        assert w.getnframes() > 20000 and not any(w.readframes(w.getnframes())), 'USB input fed back to host'
    assert energy(audio('bass'),.85) < 2000
    assert energy(audio('fingered'),1.05) > 100000
    fx = audio('ambience')
    assert fx[::2] != fx[1::2] and energy(fx,.43) > 10000
    pedal = audio('pedal')
    assert energy(pedal,.3) > 20*energy(pedal,1.2)
    muted = audio('mute')
    assert not any(muted[:int(8.88*88200)]), 'automatic drums or 8-bar fill leaked through mute'
    assert energy(muted,8.95) > 50000, 'manual kick muted'
    assert energy(muted,9.65) + energy(muted,9.85) > 50000, 'no beat after unmute'
    assert energy(audio('mutedABC'),.55) > 50000, 'mute silenced accompaniment'
    for name in ('standalone','withClock'):
        signal = audio(name)
        onset = .08 if name == 'withClock' else 0  # host tap PLAY takes 80 ms
        for i in range(4):
            t = onset + .25 * i
            assert energy(signal,t) > 2 * energy(signal,t+.13), f'{name}: missing repeated attack at {t}'
        # Pluck rings after key-up, but there must be no fifth attack.
        assert energy(signal,onset+1) < energy(signal,onset+.88), 'arp continued after release'
        assert energy(signal,onset+1.9) == 0, 'pluck did not decay to silence'
    manual = audio('switch')
    # Three 80 ms taps cycle from Up through Up-down and Down back to manual.
    assert energy(manual,.60) > 500000 and energy(manual,.96) < 5000, 'manual voice did not resume or release'
    dry, zero, chorus, soft, hard = [from_downbeat(audio(k)) for k in ('dry','zero','chorus','soft','hard')]
    assert dry[:30000] == zero[:30000], 'zeroed custom effects must bypass processing'
    assert chorus[::2] != chorus[1::2] and energy(chorus,.2) > 50000
    assert all(s[::2] == s[1::2] for s in (soft, hard))
    assert len({s[9000:24000].tobytes() for s in (dry, soft, hard)}) == 3, 'drive shapes'
    room, hall, plate = [audio(k) for k in ('shortRoom','hall','plate')]
    assert all(s[::2] != s[1::2] and energy(s,.25) > 1000 for s in (room, hall, plate))
    assert energy(hall,.95) > energy(plate,.95) > energy(room,.95), 'reverb decay times'
    echo, single = audio('echo'), audio('singleEcho')
    assert energy(echo,.32) > energy(echo,.64) > energy(echo,.96) > 5000
    assert energy(single,.8) > 50000 and energy(single,.64) == energy(single,1.6) == 0
    for name in ('cancelEcho', 'bypassEcho', 'rack'):
        assert not any(audio(name)[int(.75*88200):]), f'{name}: stale tail'
    descending = (79, 76, 72, 67, 64, 60)
    for name, gap, count in [('downBacking', .25, 7), ('freeBacking', .25, 7), ('linkedBacking', .5, 4)]:
        backing = from_downbeat(audio(name))
        for i in range(count):
            start = gap*i + .012
            pitches = {note: partial(backing, 440 * 2 ** ((note - 69) / 12), start) for note in descending}
            assert energy(backing, start) > 50000 and max(pitches, key=pitches.get) == descending[i % 6], (name, i)
    drums, keys = audio('drumsOnly'), audio('keysOnly')
    assert energy(drums,.15) == 0 and energy(keys,.15) > 50000
    for t in (.55, .87):  # pad hit, then PLAY on the downbeat
        assert energy(drums,t) > 50000 and energy(keys,t) == 0
    print('Audio: 13 voices, register balance, kick resonance, 1981/Beach/Custom, chorus, 3 reverbs, echo, drive, 2 kits, 8 rhythms, descending and latched arp, free and linked clocks, drum/synth levels, mute, fills, ABC, memory, stereo and pedal passed')


with TemporaryDirectory() as path:
    render(Path(path))
    check(Path(path))
