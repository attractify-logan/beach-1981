// fm1-base's page extension: keep the stock panel and its real keyboard events.
import { audioInput } from "../monitor.js";
export function attach({ node, ac }) {
  const panel = document.getElementById("controls");
  const header = document.querySelector("body > header");
  const style = document.createElement("style");
  style.textContent = `
    #device { container-type: inline-size; }
    .bar .midi [hidden] { display: none; }
    #controls [data-cap]::after {
      content: attr(data-cap); position: absolute; pointer-events: none;
      width: 100%; text-align: center; bottom: 10%; color: #3b4146;
      font: 600 1.55cqw 'Barlow Semi Condensed', sans-serif;
    }
    #controls [data-action]::after {
      content: attr(data-action); position: absolute; pointer-events: none;
      top: 100%; left: -7%; width: 114%; text-align: center; color: #ffd59d;
      font: 600 1.08cqw/1.2 'Barlow Semi Condensed', sans-serif; text-transform: uppercase;
    }
    #intro-sound { background: var(--teal); color: var(--ground); font: inherit;
      border: 0; border-radius: 6px; padding: .22em .8em; cursor: pointer; }
    #intro-sound:disabled { opacity: .6; }
    body > header { margin-bottom: .55rem; align-items: center; }
    body > header a { margin-left: auto; }
    body:has(#shortcuts:not(:checked)) [data-cap]::after { display: none; }
  `;
  document.head.append(style);
  const actions = {
    FX: "Sound",
    SEL: "Chords",
    ENV: "Sustain",
    LFO: "Sync",
    EDIT: "Knobs",
    GLO: "Latch",
    HOME: "Silence",
    SAVE: "Panel",
    ARP: "Pattern",
    SEQ: "Mute",
    PLAY: "Play / P",
    REC: "Pads / O",
  };
  const tips = {
    SEQ: "Tap to mute drums; hold for 8-bar variation",
    REC: "Tap for pads, or hold while playing a drum hit",
    FX: "1981 → Beach → Custom. In Custom, press EDIT for reverb type, delay time, feedback and clipping.",
    ARP: "Off → Up → Up-down → Down. GLO latches notes. EDIT to Levels for independent arp tempo.",
    EDIT: "Cycle controls. Levels: drums, synth, arp BPM, link to rhythm.",
    GLO: "Latch the arpeggio, or remember the backing chord with Auto Bass Chord on.",
  };
  for (const [name, action] of Object.entries(actions)) {
    const button = panel.querySelector(`.hit[aria-label="${name}"]`);
    button.dataset.action = action;
    button.title = tips[name] || action;
    button.setAttribute("aria-description", button.title);
  }
  for (const [group, caps] of [
    ["White keys", "QWERTYUIASDFGHJK"],
    ["Black keys", "1234567890-"],
  ]) {
    panel.querySelectorAll(`[aria-label="${group}"] .hit`).forEach((key, i) => {
      key.dataset.cap = caps[i];
      key.setAttribute("aria-keyshortcuts", caps[i]);
    });
  }
  const auxButton = document.createElement("button");
  auxButton.id = "audio-in";
  auxButton.textContent = "Audio in";
  auxButton.disabled = true;
  const mute = document.getElementById("mute");
  mute.after(auxButton);
  const input = audioInput(
    auxButton,
    async () => {
      await ac.resume();
      return ac;
    },
    () => node.port.postMessage({ type: "app", resetAux: true }),
  );
  const syncMute = () => input.mute(mute.getAttribute("aria-pressed") === "true");
  syncMute();
  new MutationObserver(syncMute).observe(mute, { attributes: true, attributeFilter: ["aria-pressed"] });
  const intro = document.createElement("button");
  intro.id = "intro-sound";
  intro.textContent = "Load intro";
  intro.title = "HOME + FX · Pluck, PS-20 drums and Mix controls. Keeps your rhythm and tempo.";
  intro.disabled = true;
  node.port.addEventListener("message", ({ data }) => {
    if (data.type === "ready") intro.disabled = auxButton.disabled = false;
    if (data.type === "aux") input.setLevel(data.level);
  });
  intro.onclick = () => {
    node.port.postMessage({ type: "app", intro: true });
    panel.querySelector(".knob").focus({ preventScroll: true });
  };
  const hint = document.createElement("p");
  hint.textContent = "HOME + FX on FM-1 · SELECT tempo · ALGORITHM rhythm";
  const link = document.createElement("a");
  link.href = "../";
  link.textContent = "PS-20 keyboard";
  header.append(intro, hint, link);
}
