# Beach, 1981

**Player’s manual · M-VAVE FM-1 and web keyboard**  
[Downloads](https://github.com/attractify-logan/beach-1981/releases/latest) · [Printable manual (PDF)](manual/Beach-1981.pdf) · [FM-1 controls](#fm-1-controls) · [Arpeggios](#arpeggios-and-accompaniment) · [Drums and MIDI](#rhythm-drums-and-midi) · [Setup](#playing-in-a-browser) · [PS-20 comparison](#compared-with-the-yamaha-ps-20)

Beach, 1981 puts a Yamaha PS-20-inspired keyboard, drum machine and backing band on the FM-1. Play the ten Orchestra sounds dry in **1981**, or switch to **Beach** for pitch drift, stereo chorus and reverb. Both browser instruments use the firmware’s sound engine.

![FM-1 emulator playing a latched Pluck arpeggio with Rock selected. The screen shows the bar, beat and four Mix controls.](manual/fm1.png)

### First play: a pluck, a beat and a free hand

1. Turn **MASTER** down, then bring it up as you play. Hold **HOME** and tap **FX**. In either browser instrument, choose **Load intro** instead (on the FM-1 emulator, **Switch on** first).
2. Choose **Rock** with **ALGORITHM** and set **94 BPM** with **SELECT**. Load intro keeps your current rhythm and tempo. It loads a sound, not a recording or a sequence.
3. Tap **ARP** once for **Up**, **GLO** for Memory, then **LFO** for Synchro. On the web keyboard choose **Up**, **Memory**, **Sync**.
4. Play the first, third and fifth white keys together, then lift your hand. In the FM-1 emulator use **Q E T**. On the web keyboard try **Z C B** instead. The notes repeat and the drums keep going. Play a new group to replace the old one.
5. Tap **SEQ** or **Mute rhythm** to drop the drums out. Tap again to bring them back in time. On the FM-1, knob 1 now sets drum volume.

**To end:** PLAY stops the rhythm, not a latched arpeggio or chord. Press **HOME** (browser: **Esc**) to silence the instrument and stop Synchro. External audio continues until you mute or disconnect it.

## FM-1 controls

The factory panel starts on **Organ 2**, **1981**, **Rock**, **94 BPM**. A saved panel takes precedence. The lit buttons show active functions; for controls with several positions, read the name on the screen.

| Control | What it does |
| --- | --- |
| MASTER · OCT− / OCT+ | Output volume · shift the playing keys up to two octaves either way. |
| PRESETS | Choose a voice, or switch between PS-20 and Room in pad mode. |
| ALGORITHM · SELECT | Choose a rhythm · set tempo from 40 to 220 BPM. |
| FX · ENV | Switch 1981 / Beach · lengthen the release of most voices. Vibraphone already rings out; Pluck keeps its short tail. |
| SEL · GLO | Cycle Auto Bass Chord: Off → Single → Fingered · toggle Memory. |
| ARP · LFO | Cycle Off → Up → Up-down · arm or disarm Synchro start. |
| PLAY | Start the rhythm immediately or stop it. Manual transport disarms Synchro. |
| SEQ | Tap to mute automatic drums. Hold for half a second to toggle the eight-bar fill. The light means **muted**, not fill enabled. |
| REC | Tap for pads; tap again for keys. Hold and strike a pad for a one-off hit. REC doesn’t record audio. |
| HOME · HOME + FX | Silence and return to Colour · load the Pluck setup and open Mix. |
| SAVE | Replace the single saved panel. Look for **PANEL SAVED**. |

### The four knobs

Press **EDIT** to cycle pages. Read the four labels from left to right. The web keyboard calls Mix **Balance**.

| Page | Knob 1 | Knob 2 | Knob 3 | Knob 4 |
| --- | --- | --- | --- | --- |
| Colour | Tone | Drift | Bloom | Space |
| Mix | Drums | Chord | Bass | Harp |
| Auto Bass | Chord mode | Memory | Multi Bass | Arpeggio |
| Live | Expression | Aux in | Drum kit | Rhythm mute |

**1981** is dry and mono, retaining each voice’s own modulation. **Beach** adds saturation and enables Colour: turn up **Tone** for brightness, **Drift** for wandering pitch, **Bloom** for stereo chorus and **Space** for reverb. Colour settings survive switching back to 1981 but have no effect there.

### Choosing and saving sounds

Turn PRESETS in this order. Numbers are zero-based MIDI Program Changes.

| Bank | Voices |
| --- | --- |
| Upper | 0 Organ 1 · 1 Trumpet · 2 Clarinet · 3 Piano · 4 Accordion |
| Lower | 5 Organ 2 · 6 String · 7 Oboe · 8 Harpsichord · 9 Vibraphone |
| Lazuli | 10 Pluck · 11 Strings · 12 Layer (Pluck over Strings) |

**String** is the vintage voice with delayed vibrato. **Strings** is the added ensemble. Load intro selects Pluck, PS-20 drums at 48 and Beach with Colour **44 / 6 / 24 / 8**. It stops playback and clears accompaniment mode, arp, Memory, Sustain, mute and fill.

**SAVE** remembers sound, mix, rhythm, tempo, switches, octave, kit and pad mode. It doesn’t store Expression, Aux in, notes or playback. Exit pads and check mute before saving. **GLO** holds a performance; it does not save settings.

## Arpeggios and accompaniment

**SEL decides what ARP plays.** With Auto Bass Chord off, ARP plays your actual keys in the selected voice. With Single or Fingered on, it adds a separate part to the backing band.

### Play the selected voice without drums

1. Press **HOME** to stop the clock. Set **SEL** to **Off**. On the web keyboard, click the active Single or Fingered switch to release it.
2. Choose a voice. Tap **ARP** for **Up** or again for **Up-down**. Hold any group of notes. You don’t need PLAY. SELECT sets the speed: two notes per beat.
3. Turn on **GLO / Memory** to latch. Lift **all** keys before playing the next group. Turn Memory off and release the keys and sustain pedal to stop the pattern. Cycle ARP to Off for ordinary playing.

Standalone ARP uses the main voice, not the Harp fader. A held MIDI sustain pedal collects notes instead of replacing them with each new group.

### Play melody over an automatic backing

1. Choose **Single** or **Fingered** with **SEL**. Start at octave 0. Use the leftmost **12 chromatic keys** on the FM-1 for accompaniment; the other keys play melody. On the 49-key web keyboard or MIDI use **C2–F♯3** (notes 36–54, marked in blue on the web keyboard).
2. Press **PLAY / Start** for a running beat, or arm **LFO / Sync** while stopped and play a lower key to begin on beat one. With Sync alone, releasing the last trigger key stops the rhythm unless Memory is on.
3. Play a chord below the split. Turn on **Memory** to keep it going while you play above the split. Turn up **Chord** and **Bass** on Mix. With the rhythm running, **Multi Bass** selects a second bass pattern for that style, using the notes of your chord.
4. Choose **Up** or **Up-down** and raise **Harp** for a two-octave broken chord. Pluck and Layer use the plucked sound here; other voices use a harp sound. The backing arpeggio needs both a chord and a running rhythm.

### Single-finger chord shapes

The highest held key in the lower section is the root. The extra keys are instructions, not literal chord notes. Try these with the **web keyboard’s** typing shortcuts:

| Chord | Hold | Example with D as root |
| --- | --- | --- |
| Major | Root alone | X |
| Minor | Root + any lower black key | X + S |
| Seventh | Root + any lower white key | X + Z |
| Minor seventh | Root + both kinds of lower key | X + S + Z |

**Fingered** uses the lowest four notes you actually hold, or fewer if you play fewer. It does not complete a triad for you. Choose **Off** for the full melody keyboard. Melody polyphony is ten notes normally or four with Auto Bass Chord active.

### Two ways to play without drums

- **Sustained:** Leave PLAY and Sync off. Hold a lower chord for continuous bass and chords. Turn Memory on, lift your hand, then play a new chord to replace it. To release, switch Memory off with the keys up, or press HOME.
- **Rhythmic:** With the chord held or memorized, press PLAY and tap SEQ. Bass, chords and harp keep moving. Stop with PLAY and a memorized chord returns to a continuous sound.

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

![The 49-key web panel with Single, Up/down and Sync selected. Blue marks identify the lower section.](manual/keyboard.png)

The **web keyboard** gives you the PS-20 layout. Click a voice or rhythm name directly, or use the red **Bank** switch to change rows. Drag across the keys to play. Find the extra voices, kits, pads, Colour and Balance below the keyboard. **Power** pauses audio; playing resumes it.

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
