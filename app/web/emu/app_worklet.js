globalThis.fm1App = {
  message(fm, message) {
    if (message.intro) fm.ex.beach_intro();
    if (message.resetAux) fm.ex.beach_set(24, 0);
  },
  process(fm) {
    const gain = fm.ex.beach_get(-6);
    if (fm.auxGain !== gain) {
      fm.auxGain = gain;
      fm.port.postMessage({ type: "aux", level: gain / (4096 * 100) });
    }
  },
};
