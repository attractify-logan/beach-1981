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
           'tap FX', 'wait 300', 'midi 80 3C 00', 'wait 260')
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
    record('plain', 'tap PLAY', 'wait 8800')
    commands.extend(['press SEQ', 'wait 600', 'release SEQ'])
    record('fill', 'tap PLAY', 'wait 8800')
    commands.append('tap SEQ')
    record('mute', 'tap PLAY', 'wait 8900', 'midi 99 24 7F', 'wait 450', 'tap SEQ', 'wait 900')
    commands.extend(['tap SEL', 'tap ARP', 'tap SEQ'])
    record('mutedABC', 'tap PLAY', 'midi 90 30 70', 'wait 1300')
    commands.extend(['tap SEQ','tap ARP','tap ARP','tap SEL','tap SEL'])
    commands.extend(['tap SEL','spin K1 -10','tap EDIT','spin K1 -50','wait 30'])
    record('bass', 'tap PLAY','midi 90 30 66','wait 550','midi 80 30 00','wait 450')
    commands.extend(['tap SEL','tap ARP','tap GLO'])
    record('fingered', 'tap PLAY','midi 90 30 66','midi 90 33 66','wait 450','midi 80 30 00','midi 80 33 00','wait 800')
    commands.extend(['tap SEL', 'tap ARP', 'tap ARP', 'tap GLO', 'tap FX'])
    record('ambience','midi C0 05 00','midi 90 40 70','wait 220','midi 80 40 00','wait 600')
    record('pedal','midi B0 40 7F','midi 90 40 70','wait 60','midi 80 40 00','wait 400','midi B0 40 00','wait 900')
    commands.extend(['tap REC', 'spin PRESET 1', 'wait 30', 'press HOME', 'tap FX', 'release HOME'])
    record('intro', 'wait 200', 'midi 90 3C 70', 'wait 1100', 'midi 80 3C 00', 'wait 300',
           'midi 99 24 7F', 'wait 550')
    commands.extend(['tap FX', 'spin SELECT -100', 'tap ARP', 'wait 30'])
    held_key = ('midi 90 41 70', 'wait 830', 'midi 80 41 00', 'wait 1200')
    record('standalone', *held_key)
    commands.append('tap SEQ')
    record('withClock', 'tap PLAY', *held_key)
    record('switch', 'midi C0 00 00', 'midi 90 43 70', 'wait 200', 'tap ARP', 'tap ARP',
           'wait 400', 'midi 80 43 00', 'wait 300')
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
    plain, fill = audio('plain'), audio('fill')
    # The last two beats of the eighth Rock bar at 220 bpm are varied.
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
    assert abs(energy(plain,4)-energy(fill,4)) < 500000
    assert energy(fill,8.60) > energy(plain,8.60)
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
    assert energy(manual,.52) > 500000 and energy(manual,.88) < 5000, 'manual voice did not resume or release'
    print('Audio: 13 voices, register balance, kick resonance, 1981/Beach switching, 2 kits, 8 rhythms, arp, mute, fills, ABC, memory, stereo and pedal passed')


with TemporaryDirectory() as path:
    render(Path(path))
    check(Path(path))
