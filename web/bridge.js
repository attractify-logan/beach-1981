import "./emu/app_worklet.js";

// Feed the ordinary firmware MIDI queue. Only UI state crosses back to the page.
globalThis.fm1Part({
  name: "beach",
  message(fm, msg) {
    const { ex } = fm;
    if (msg.intro) {
      const count = ex.beach_intro();
      fm.part("beach", { settings: Array.from({ length: count }, (_, i) => ex.beach_get(i)) });
    } else if (msg.midi) {
      const [s, a, b = 0] = msg.midi;
      ex.web_midi_in(0, (s >> 4) | (s << 8) | (a << 16) | (b << 24));
    } else ex.beach_set(msg.id, msg.value);
  },
  process(fm) {
    if ((fm.beachNext || 0) > currentTime) return;
    fm.beachNext = currentTime + 1 / 30;
    const step = fm.ex.beach_get(-1),
      bar = fm.ex.beach_get(-2),
      note = fm.ex.beach_get(-3),
      light = fm.ex.beach_get(-5),
      lowKeys = fm.ex.beach_get(-7),
      highKeys = fm.ex.beach_get(-8);
    if (fm.lastStep !== step || fm.lastBar !== bar || fm.lastNote !== note || fm.lastLight !== light ||
        fm.lowKeys !== lowKeys || fm.highKeys !== highKeys) {
      fm.lowKeys = lowKeys;
      fm.highKeys = highKeys;
      fm.lastLight = light;
      fm.lastNote = note;
      fm.lastStep = step;
      fm.lastBar = bar;
      fm.part("beach", { step, bar, note, light, lowKeys, highKeys });
    }
  },
});
