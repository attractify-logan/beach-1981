# Beach, 1981

**The sounds and rhythms of a 1981 Yamaha PS-20, reimagined for the M-VAVE FM-1 and the browser.**

**[Install via The Firmware Hub](https://thefirmwarehub.com/firmware/beach1981/)** · [Firmware download](https://github.com/attractify-logan/beach-1981/releases/latest/download/beach1981.fwsc) · [Browser instruments](https://github.com/attractify-logan/beach-1981/releases/latest/download/Beach-1981-web.zip) · [Player’s manual](manual/README.md) · [PDF](manual/Beach-1981.pdf)

<p align="center">
  <img src="manual/boot.gif" width="240" height="240" alt="Beach, 1981 starting up on the FM-1: a field of lights gives way to ivory zebra stripes, then a cream signature on cherry red.">
</p>

I started this because I wanted to play the opening of Beach House’s *Lazuli* on my FM-1. My Yamaha PS-20 was buried in the closet, but I knew I wanted more than the pluck and the drum sound. Half the fun of that keyboard is holding down one key with your left hand and hearing a whole band come in.

Beach, 1981 has its own take on all ten Orchestra voices and eight rhythm styles. Switch on **Memory** and the bass and chords keep playing when you lift your hand. Drop the drums out for a few bars and bring them back right on the beat.

## Choose your sound

Hold a chord on **Organ 2** and tap **FX** while it rings.

- **1981** is dry and mono. Try **String** and listen for the vibrato that creeps in after the note starts.
- **Beach** lets the pitch drift a little. Turn up **Bloom** to spread the sound across the stereo field, then add **Space** for a longer reverb tail.
- **Custom** starts dry. Turn up **Chorus**, **Reverb**, **Delay** and **Drive** separately. Press **EDIT** for Room, Hall or Plate, delay time, feedback and Soft or Hard clipping. Try Pluck with a 320 ms delay and a little Plate.

Each tap of **FX** moves from 1981 to Beach to Custom and back. In 1981 the knobs go straight to Mix. Switching modes keeps your edits; **SAVE** stores them on the FM-1.

Turn **PRESETS** past Vibraphone for three extra voices: **Pluck**, **Strings**, and **Layer**. On Layer, the pluck dies away and leaves the strings hanging underneath.

## Play your first pattern

Start with the volume low. **Load intro** sets up the sound. You play the notes. If you’re on a computer, [start the browser instruments](#play-in-a-browser) first.

| Step | FM-1 | Web keyboard |
| --- | --- | --- |
| Load Pluck and the PS-20 kit | Hold **HOME** and tap **FX** | Click **Load intro** |
| Set the beat | **ALGORITHM** → Rock, **SELECT** → 94 BPM | Choose **Rock** and set **Tempo** to 94 |
| Arm the arpeggio and drums | Tap **ARP**, **GLO**, then **LFO** | Click **Up**, **Memory**, then **Sync** |
| Play three notes together, then let go | First, third and fifth white keys | Press **Z C B** together |
| Mute or unmute the drums | Tap **SEQ** | Click **Mute rhythm** |
| Stop the beat and the arpeggio | **HOME** | **Esc** |

![FM-1 emulator with Pluck, Rock at 94 BPM, ARP UP and LATCH active. The lit keys show the three notes to play.](manual/fm1.png)

In the **FM-1 emulator**, click **Switch on**, then **Load intro**. Follow the FM-1 column using **Q E T** for the three notes. Use **PLAY** instead of **HOME** if you want to stop the beat but leave the arpeggio running.

For a **latched descending arp**, leave **SEL** off. From ARP off, tap **ARP** three times for **Down**, then tap **GLO**. Play a chord and lift your hand. The notes repeat from highest to lowest until you replace the chord or switch GLO off. On the web keyboard, choose **Down** and **Latch arp**.

To change the arp without speeding up the drums, press **EDIT** until **Levels** appears. K1 balances drums, K2 sets the synth level, K3 sets an independent arp tempo and K4 links it back to **SELECT**. On the web keyboard, use **Balance** and the **Arp BPM** slider that appears when you select an arpeggio.

Want your right hand free for a melody? Try [automatic bass and chords](manual/README.md#play-melody-over-an-automatic-backing). For a drum break, [play either kit by hand](manual/README.md#play-the-kits).

## Play in a browser

Both instruments run the firmware’s sound engine. You don’t need an FM-1.

![The Beach, 1981 web keyboard, with a 49-key split keyboard and rows of PS-20-style switches for chords, arpeggios, rhythms and voices.](manual/keyboard.png)

Unzip [Beach-1981-web.zip](https://github.com/attractify-logan/beach-1981/releases/latest/download/Beach-1981-web.zip). In the folder containing `index.html`, run:

```sh
python3 -m http.server 1981 --bind 127.0.0.1
```

Open the [49-key web keyboard](http://127.0.0.1:1981/) for the Yamaha layout or the [FM-1 emulator](http://127.0.0.1:1981/emu/) to learn the hardware controls. Keep the server running while you play. Opening `index.html` directly won’t load the audio engine.

## Build and install on the FM-1

**Back up your FM-1 first.** Installing replaces its firmware. Keep a recovery package handy. Beach, 1981 can’t read projects or samples from other firmware.

Connect the FM-1 over USB, open [Beach, 1981 on The Firmware Hub](https://thefirmwarehub.com/firmware/beach1981/) and choose **Install Beach, 1981 on the hub**. Keep the FM-1 connected until it restarts.

Prefer your own installer? Download [beach1981.fwsc](https://github.com/attractify-logan/beach-1981/releases/latest/download/beach1981.fwsc) and verify it against the checksums on the [GitHub release](https://github.com/attractify-logan/beach-1981/releases/latest). I tested v0.1.0 on a real FM-1, installing from stock V15 and custom firmware, then switching back to JIANT FM.

To build from source on Apple Silicon macOS or x86-64 Linux, install Git, Make and compiler tools. On macOS, start Docker or Podman for the device build. From the repository root:

```sh
make setup
make all
```

This runs the tests and builds `app/build/beach1981.fwsc`. Follow the [USB installation and identity checks](manual/README.md#build-and-install-on-the-fm-1) before flashing. For the browser instruments alone, use `make play` instead of `make all` after setup.

## Let me hear it

If you use Beach, 1981 in your band, I’d love to hear it. [Share a link to a recording](https://github.com/attractify-logan/beach-1981/issues/new?title=Made%20with%20Beach%2C%201981%3A%20) and tell me where to listen for the FM-1. A phone clip from rehearsal is just as welcome as a finished record.

Want to help tune a voice, fix a bug or add a feature? The [contribution guide](CONTRIBUTING.md) covers listening comparisons, local builds and pull requests.

## Where the sounds come from

The voices start with layers of square waves. Each register contributes a different octave, and the filter shapes the mix into an organ, an oboe or a string sound. Nine voices were tuned against isolated PS-20 notes. The percussion is synthesized too. There are no Yamaha samples or song recordings in the firmware.

[What matches the original](manual/README.md#compared-with-the-yamaha-ps-20) · [Sound references and credits](manual/README.md#sound-references) · [MIDI chart](manual/README.md#connect-a-controller)

Built by [Logan Guthrie](https://github.com/attractify-logan) on [fm1-base](https://github.com/charlesvestal/fm1-base) and [felucca-bsp](https://github.com/hugelton/felucca-bsp). Beach, 1981 is [MIT licensed](LICENSE). Third-party components retain their own licenses.
