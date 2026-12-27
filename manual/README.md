# Beach, 1981

**Player’s manual · M-VAVE FM-1 and web keyboard**  
[Downloads](https://github.com/attractify-logan/beach-1981/releases/latest) · [Printable manual (PDF)](Beach-1981.pdf) · [FM-1 controls](#fm-1-controls) · [Custom effects](#custom-effects) · [Arpeggios](#arpeggios-and-accompaniment) · [Drums and MIDI](#rhythm-drums-and-midi) · [Setup](#playing-in-a-browser) · [PS-20 comparison](#compared-with-the-yamaha-ps-20)

Beach, 1981 puts a Yamaha PS-20-inspired keyboard, drum machine and backing band on the FM-1. Play dry in **1981**, add drift and space with **Beach**, or build a **Custom** effects chain. Both browser instruments use the firmware’s sound engine.

![FM-1 emulator playing a latched Pluck arpeggio with Rock selected. The screen shows the bar, beat and four Mix controls.](fm1.png)

### First play: a pluck, a beat and a free hand

1. Turn **MASTER** down, then bring it up as you play. Hold **HOME** and tap **FX**. In either browser instrument, choose **Load intro** instead (on the FM-1 emulator, **Switch on** first).
2. Choose **Rock** with **ALGORITHM** and set **94 BPM** with **SELECT**. Load intro keeps your current rhythm and tempo. It loads a sound, not a recording or a sequence.
3. Tap **ARP** once for **Up**, **GLO** for Memory, then **LFO** for Synchro. On the web keyboard choose **Up**, **Memory**, **Sync**.
4. Play the first, third and fifth white keys together, then lift your hand. In the FM-1 emulator use **Q E T**. On the web keyboard try **Z C B** instead. The notes repeat and the drums keep going. Play a new group to replace the old one.
5. Tap **SEQ** or **Mute rhythm** to drop the drums out. Tap again to bring them back in time. On the FM-1, knob 1 now sets drum volume.

**To end:** PLAY stops the rhythm, not a latched arpeggio or chord. Press **HOME** (browser: **Esc**) to silence the instrument and stop Synchro. External audio continues until you mute or disconnect it.

## FM-1 controls

Without a saved panel, the FM-1 starts on **Organ 2**, **1981**, **Rock**, **94 BPM**. Lit buttons show active functions.

| Control | What it does |
| --- | --- |
| MASTER · OCT− / OCT+ | Output volume · shift the playing keys up to two octaves either way. |
| PRESETS | Choose a voice, or switch between PS-20 and Room in pad mode. |
| ALGORITHM · SELECT | Choose a rhythm · set tempo from 40 to 220 BPM. |
| FX · ENV | Cycle 1981 → Beach → Custom · lengthen most releases. |
| SEL · GLO | Cycle Off → Single → Fingered · latch arp or remember a backing chord. |
| ARP · LFO | Cycle Off → Up → Up-down → Down · arm or disarm Synchro start. |
| PLAY | Start the rhythm immediately or stop it. Manual transport disarms Synchro. |
| SEQ | Tap to mute drums (lit). Hold half a second to toggle the eight-bar fill. |
| REC | Tap for pads or keys. Hold and strike a pad for a one-off hit. |
| HOME · HOME + FX | Silence notes and tails, return to the mode’s first page · load Pluck and open Mix. |
| SAVE | Replace the single saved panel. Look for **PANEL SAVED**. |

### The four knobs

**EDIT** cycles Mix → Auto Bass → Live → Levels. **Beach** adds Colour before Mix; **Custom** adds two FX pages instead. **1981** starts on Mix, called **Balance** on the web keyboard.

| Page | Knob 1 | Knob 2 | Knob 3 | Knob 4 |
| --- | --- | --- | --- | --- |
| Beach only | Tone | Drift | Bloom | Space |
| Custom 1/2 | Chorus | Reverb | Delay | Drive |
| Custom 2/2 | Reverb type | Time (ms) | Feedback | Clip |
| Mix | Drums | Chord | Bass | Harp |
| Auto Bass | Chord mode | Memory | Multi Bass | Arpeggio |
| Live | Expression | Aux in | Drum kit | Rhythm mute |
| Levels | Drums | Synth | Arp BPM | Link |

**1981** is dry mono, retaining each voice’s own modulation. **Beach** adds saturation, Tone (brightness), Drift (pitch), Bloom (stereo chorus) and Space (reverb). Switching modes keeps your edits.

### Choosing and saving sounds

Turn PRESETS to select a voice. Numbers are zero-based MIDI Program Changes.

| Bank | Voices |
| --- | --- |
| Upper | 0 Organ 1 · 1 Trumpet · 2 Clarinet · 3 Piano · 4 Accordion |
| Lower | 5 Organ 2 · 6 String · 7 Oboe · 8 Harpsichord · 9 Vibraphone |
| Lazuli | 10 Pluck · 11 Strings · 12 Layer (Pluck over Strings) |

**String** has delayed vibrato. **Strings** is an ensemble. Load intro selects Pluck, drums at 48, Synth at 100, linked arp tempo and Beach **44 / 6 / 24 / 8**. It stops playback and clears the backing switches.

**SAVE** remembers both effects setups, mode, voice, mix, rhythm, tempo, switches, octave, kit and pads. It doesn’t store Expression, Aux in, notes or playback. **GLO** holds notes, not settings.

## Custom effects

Tap **FX** until the red **FX CUSTOM** badge appears. The four amounts start at zero. Raise just one and play a few short notes. Press **EDIT** once for the second page. On the web keyboard, choose **Custom** under Sound to see both pages at once.

### Shape the sound

| Knob on FX 1/2 | What you hear |
| --- | --- |
| 1 · Chorus | A moving stereo double. Try a little on Organ 2 or a wider wash on Strings. |
| 2 · Reverb | The room around each note. Raise this before comparing reverb types. |
| 3 · Delay | The level of the repeats. At zero the echo stops and its memory clears. |
| 4 · Drive | Push the sound into saturation or distortion. Bring MASTER down before turning it up. |

### Set the details

| Knob on FX 2/2 | What it changes |
| --- | --- |
| 1 · Verb | **Room** is short and close. **Hall** has a long, dark tail. **Plate** is brighter and denser. |
| 2 · Time ms | The gap between echoes, 50–800 ms in steps of 10 ms. This is independent of tempo. |
| 3 · Feedback | How much echo feeds the next repeat, 0–85%. At zero, a note repeats once. |
| 4 · Clip | **Soft** rounds off the peaks. **Hard** gives Drive a sharper edge. |

The signal runs through **Drive → Chorus → Delay → Reverb**. Keys, pads and accompaniment share the effects. Aux in stays separate. Turn an amount to zero to bypass that effect. **HOME** cuts all tails and returns to FX 1/2 without resetting your settings.

### Try it on Pluck

1. Hold **HOME** and tap **FX** to load Pluck in Beach mode. Tap **FX** again to enter Custom.
2. Try **20 / 18 / 32 / 0** on the first page. Play a single note and listen between repeats.
3. Press **EDIT**. Select **Plate**, **320 ms**, **30%** and **Soft**. At 94 BPM the echo falls close to an eighth note. Try Hall for a longer wash.
4. Tap **FX** to hear the dry version. Two more taps return to Custom. Press **SAVE** on the FM-1 to recall the setup at power-on.

## Arpeggios and accompaniment

**SEL decides what ARP plays.** With Auto Bass Chord off, ARP plays your actual keys in the selected voice. With Single or Fingered on, it adds a separate part to the backing band.

### Play the selected voice without drums

1. Press **HOME** to stop the clock. Set **SEL** to **Off**. On the web keyboard, click the active Single or Fingered switch to release it.
2. Choose a voice. From Off, tap **ARP** once for **Up**, twice for **Up-down**, three times for **Down**, or a fourth time for Off. Hold a group of notes. You don’t need PLAY.
3. Tap **GLO** to latch any direction. On the web keyboard, **Latch arp** and **Memory** are the same switch. Lift **all** keys before playing a replacement group. Turn latch off and release the keys and sustain pedal to stop, or press **HOME** to silence immediately.

Latched keys glow. The current note shines brighter and shows teal on screen. Pads light only on hits. ARP uses the main voice, not Harp. Hold the MIDI sustain pedal to collect notes.

### Separate the speed and levels

Press **EDIT** until **Levels**. **K1** sets drums and pads, **K2** all pitched parts. They share effects. **K3** frees the arp from SELECT: try **120** over a **90 BPM** beat. **K4** links it back. On the web, use **Balance** and, with ARP on, **Arp BPM** and **Link tempo**.

Free arp plays two evenly spaced notes per beat at its own **40–220 BPM**. Linked mode follows SELECT, including Swing’s lilt for backing arpeggios. SAVE remembers the levels, speed and link.

### Play melody over an automatic backing

1. Choose **Single** or **Fingered** with **SEL**. Start at octave 0. Use the leftmost **12 chromatic keys** on the FM-1 for accompaniment; the other keys play melody. On the 49-key web keyboard or MIDI use **C2–F♯3** (notes 36–54, marked in blue on the web keyboard).
2. Press **PLAY / Start** for a running beat, or arm **LFO / Sync** while stopped and play a lower key to begin on beat one. With Sync alone, releasing the last trigger key stops the rhythm unless Memory is on.
3. Play a chord below the split. Turn on **Memory** to keep it going while you play above the split. Turn up **Chord** and **Bass** on Mix. With the rhythm running, **Multi Bass** selects a second bass pattern for that style, using the notes of your chord.
4. Choose **Up**, **Up-down** or **Down** and raise **Harp** for a two-octave broken chord. Pluck and Layer use the plucked sound here; other voices use a harp sound. The backing arpeggio needs both a chord and a running rhythm.

### Single-finger chord shapes

The highest held key in the lower section is the root. The extra keys are instructions, not literal chord notes. Try these with the **web keyboard’s** typing shortcuts:

| Chord | Hold | Example with D as root |
| --- | --- | --- |
| Major | Root alone | X |
| Minor | Root + any lower black key | X + S |
| Seventh | Root + any lower white key | X + Z |
| Minor seventh | Root + both kinds of lower key | X + S + Z |

**Fingered** uses the lowest four notes you actually hold, or fewer if you play fewer. It does not complete a triad for you. Choose **Off** for the full melody keyboard. Melody polyphony is ten notes normally or four with Auto Bass Chord active.

**Without drums:** Leave PLAY and Sync off for sustained backing. For moving bass and chords, start PLAY and mute the rhythm with SEQ. Memory keeps the chord after you let go.

## Rhythm, drums and MIDI

**ALGORITHM** selects March (2/4), Waltz (3/4), Tango, Rhumba, Disco, Rock, Swing or Samba. The last six have four beats per bar; Swing uses triplet subdivisions. Changing style resets the pattern to bar one. **SELECT** changes speed without changing the style.

### Follow the clock

- **ARMED**: the lamp beside BPM (web: Start) pulses every quarter note. A lower key, or any key with standalone ARP, starts beat one immediately. During playback the lamp marks each downbeat.
- **8 BAR FILL** replaces the whole eighth drum bar, repeating every eight bars. Hold **SEQ** for half a second or click **8 bar**. When the switch engages in the first half, this bar counts as one; in the second half, **NEXT** means the next bar counts as one. Enabling before PLAY counts from the start.
- **RHYTHM MUTED** silences automatic drums and fills only. Manual hits still sound. **Drums** on Mix controls both, so setting it to zero silences the pads too.

### Play the kits

From normal keys, hold **REC**, strike a key, then release REC to return to your previous page. Tap REC without striking a key to stay in pads. The six sounds repeat chromatically from the left, counting both key colours. Turn PRESETS in pads to change the kit for **both** manual hits and the rhythm.

| Pad | PS-20 | Room | FM-1 emulator in pads | Web keyboard | MIDI channel 10 |
| --- | --- | --- | --- | --- | --- |
| 1 | Kick | Puff | Q | 1 | 36 |
| 2 | Snare | Snare | 1 | 4 | 38 |
| 3 | Closed hat | Hi-hat | W | 8 | 42 |
| 4 | Low conga | Tom | 2 | 9 | 64 |
| 5 | High conga | Clap | E | 0 | 63 |
| 6 | Bongo | Wash | 3 | Minus | 60 |

For an **open hat**, send note **46** on channel 10. A closed hat cuts it short. The open hat also appears in automatic patterns; it has no separate front-panel pad.

### Connect a controller

Use USB MIDI on the FM-1. In a Web MIDI browser use **Connect MIDI** on the keyboard (all inputs) or **MIDI ports** on the emulator (select an input). C4 = MIDI 60.

| Message | Destination |
| --- | --- |
| Notes on channels other than 10 | Playing keys, including the lower split. Note-on velocity sets level. |
| Program Change 0–12 | Voices in the FM-1 controls table. If your controller counts from 1, choose 1–13. |
| CC 20 / 21 / 22 / 23 | Tone / Drift / Bloom / Space. Switch to Beach to hear them. |
| CC 24 / 25 / 26 / 27 | Drums / Chord / Bass / Harp. Both groups scale 0–127 to 0–100. |
| CC 11 | Expression pedal, silent to full. CC 121 restores full expression. |
| CC 64 | Sustain pedal. Values 64–127 hold notes; 0–63 release. |
| CC 120 or 123 | Silence all parts and stop the clock. |

The FM-1 sends key presses over USB on channel 1 and pad strikes on channel 10. It sends your gestures, not the generated backing or arp notes. **Sync** is a key-triggered start, not MIDI Clock sync.

## Playing in a browser

![The 49-key web panel with Single, Up/down and Sync selected. Blue marks identify the lower section.](keyboard.png)

The **web keyboard** gives you the PS-20 layout. Click a voice or rhythm name directly, or use the red **Bank** switch to change rows. Drag across the keys to play. Find the extra voices, kits, pads, Sound and Balance below the keyboard. **Power** pauses audio; playing resumes it.

The **FM-1 emulator** mirrors the hardware. Click **Switch on**, leave **Keyboard shortcuts** checked and click inside the instrument to give it focus. The emulator’s **Mute** silences all output; **SEQ** drops only the automatic drums. SAVE uses this browser’s local storage, not your physical FM-1.

| Action | FM-1 emulator | Web keyboard |
| --- | --- | --- |
| Notes | White keys: `Q W E R T Y U I` then `A S D F G H J K`. Black keys: `1 2 3 4 5 6 7 8 9 0 -` | C3–B3: `Z S X D C V G B H N J M`. C4–C5: `Q 2 W 3 E R 5 T 6 Y 7 U I` |
| Start / stop | P | Space |
| Pads | O is REC. Hold O and tap Q for a kick. | `1 4 8 9 0 -` work alongside the keys. |
| Octave | Z / X | Use the full on-screen keyboard or MIDI. |
| Silence | Esc | Esc with the Controls dialog closed. |

### Run locally

For the quickest start, unzip **Beach-1981-web.zip** from [Downloads](https://github.com/attractify-logan/beach-1981/releases/latest), enter the folder containing `index.html`, then run `python3 -m http.server 1981 --bind 127.0.0.1`. No firmware installation is needed.

Or build from source on Apple Silicon macOS or x86-64 Linux. With Git, Make, compiler tools and internet access, fetch [fm1-base](https://github.com/charlesvestal/fm1-base) and serve both panels from the repository root:

```sh
make setup
make play
```

Open [the web keyboard](http://127.0.0.1:1981/) or [the FM-1 emulator](http://127.0.0.1:1981/emu/). Keep the server running. Opening the HTML file directly won’t load the audio engine. Stop the server with Ctrl+C.

### Build and install on the FM-1

**Installing replaces the current firmware.** Back up your work using the current firmware’s tools and keep a known-good recovery package. The browser needs no installation. For a device build, start Docker or Podman on macOS. After setup, run `make all` to test and build `app/build/beach1981.fwsc`.

Connect the FM-1 by USB, close other MIDI clients and use [uv](https://docs.astral.sh/uv/) to prepare the installer. Check the detected model and port before running the install command.

```sh
(cd .base && uv sync --frozen --group device)
.base/.venv/bin/python .base/tools/fm1_install.py --info
```

Only for the intended FM-1, run `.base/.venv/bin/python .base/tools/fm1_install.py app/build/beach1981.fwsc`. Keep power and USB connected through restart and the installer’s identity check. Tested on a physical FM-1. Beach, 1981 cannot load projects or samples from other firmwares.

## Compared with the Yamaha PS-20

The ten Orchestra selections and eight rhythm names are all present. The links below open scans of the [Yamaha PS-20 / PS-10 owner’s manual](https://www.manualslib.com/manual/4123334/Yamaha-Ps-20.html).

### Live: pedal and external audio

Press **EDIT** until **LIVE** appears. The first two knobs are independent, so you can fade the instrument over another source without turning that source down.

- **Expression (K1):** use a MIDI controller that sends CC 11. It changes the keys, drums and accompaniment together. If the instrument is unexpectedly silent, raise Expression. CC 64 is sustain, not volume.
- **Aux in (K2), FM-1:** lower MASTER, then choose the FM-1 as your computer’s USB audio output. Aux starts at 100. USB playback goes to the FM-1 output, not back into the USB recording. MASTER controls the combined level.
- **Aux in, browser:** use headphones to prevent feedback. Choose the default input on your computer, click **Audio in** and allow access. Slowly raise Aux in from zero. Monitoring stays local. Click **Disconnect input** when finished. Permission requires localhost or HTTPS.

### Original controls and their equivalents

| Yamaha behavior | Beach, 1981 behavior |
| --- | --- |
| [Continuous bass and chord](https://www.manualslib.com/manual/4123334/Yamaha-Ps-20.html?page=17) and [Memory](https://www.manualslib.com/manual/4123334/Yamaha-Ps-20.html?page=19) | Use Single or Fingered with the rhythm off. GLO retains both parts. |
| [Eight-bar variation](https://www.manualslib.com/manual/4123334/Yamaha-Ps-20.html?page=15) | Full-bar alternatives with Yamaha’s half-bar counting rule. The drum arrangements are original. |
| [Tempo light](https://www.manualslib.com/manual/4123334/Yamaha-Ps-20.html?page=16) | Quarter notes on standby, downbeats while playing. |
| [Keyboard and split](https://www.manualslib.com/manual/4123334/Yamaha-Ps-20.html?page=32): 49 keys, with the bottom 19 available for accompaniment. | The web panel and MIDI support all 19 lower notes. The FM-1 maps its first 12 keys to F2–E3 in split mode. |
| [Accompaniment levels](https://www.manualslib.com/manual/4123334/Yamaha-Ps-20.html?page=20) share one bass/chord slider. The [arp slider](https://www.manualslib.com/manual/4123334/Yamaha-Ps-20.html?page=21) also turns the part on. | Bass and Chord have separate levels. Select an ARP pattern as well as raising Harp. To return to Yamaha’s Normal mode, set SEL to Off. |
| [Expression pedal](https://www.manualslib.com/manual/4123334/Yamaha-Ps-20.html?page=24) and [AUX IN](https://www.manualslib.com/manual/4123334/Yamaha-Ps-20.html?page=22) | Digital equivalents, not new analog jacks. Use MIDI for expression and USB audio or a browser input for monitoring. |

### What Beach adds

Standalone arpeggiation, three extra voices, two manually playable kits, a dedicated rhythm mute, separate bass and chord levels, saved panel settings, MIDI controls and the stereo Beach effects are extensions. Use **1981**, a voice from the first two banks and the **PS-20** kit for the closest starting point.

### Sound references

The instruments are synthesized, not sampled. Nine Orchestra voices were tuned against isolated notes in [Yung5s’ PS-20 pack](https://op1.fun/users/yung5s/packs/yamaha-ps-20). Piano and the percussion filters are estimates informed by the [service manual](https://synthxl.com/wp-content/uploads/2024/10/Yamaha-PS-20-Service-Manual.pdf). Drum tuning also draws on waveform and spectrum displays from [trivorak’s PS-20 pack](https://freesound.org/people/trivorak/packs/13838/) ([CC BY 3.0](https://creativecommons.org/licenses/by/3.0/)). The rhythm, fill, bass and arpeggio patterns are approximations, not transcriptions of Yamaha’s pattern data.
