import { audioInput } from "./monitor.js";
const $ = (id) => document.getElementById(id);
const state = [
  65, 18, 32, 34, 75, 70, 72, 65, 5, 5, 94, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 100, 0,
  0, 0, 0, 0, 0, 32, 38, 0, 100, 94, 1,
];
let arpKey,
  running = false;
const drums = [36, 38, 42, 64, 63, 60];
const voices = [
  "Organ 1",
  "Trumpet",
  "Clarinet",
  "Piano",
  "Accordion",
  "Organ 2",
  "String",
  "Oboe",
  "Harpsichord",
  "Vibraphone",
  "Pluck",
  "Strings",
  "Layer",
];
const rhythms = ["March", "Waltz", "Tango", "Rhumba", "Disco", "Rock", "Swing", "Samba"];
const directions = ["Up", "Up/down", "Down"];
const held = new Map(),
  refreshers = [],
  piano = new Map();
let context,
  node,
  loading,
  volume = 74;
const status = (text) => ($("status").textContent = text);
const post = (message) => node.port.postMessage({ type: "app", part: "beach", ...message });
const input = audioInput(
  $("audio-in"),
  async () => {
    send({ master: volume });
    await loading;
    return context;
  },
  () => set(24, 0),
);
let position = "";
function showPosition() {
  status(`${voices[state[8]]} / ${rhythms[state[9]]} · ${state[10]} BPM${position}`);
}

let lowKeys = 0, highKeys = 0;
function showLatch(low, high) {
  if (low === lowKeys && high === highKeys) return;
  lowKeys = low;
  highKeys = high;
  for (const [note, key] of piano) {
    const bit = note < 60 ? low >> (note - 36) : high >> (note - 60);
    key.classList.toggle("latched", !!(bit & 1));
  }
}

async function boot() {
  context = new AudioContext({ sampleRate: 44100, latencyHint: "interactive" });
  await context.resume();
  const response = await fetch("emu/app.wasm");
  if (!response.ok) throw Error("Could not load firmware");
  const wasm = await response.arrayBuffer();
  await context.audioWorklet.addModule("bridge.js");
  await context.audioWorklet.addModule("emu/worklet.js");
  node = new AudioWorkletNode(context, "fm1", { outputChannelCount: [2] });
  node.connect(context.destination);
  await new Promise((resolve, reject) => {
    const timer = setTimeout(() => reject(Error("Firmware did not start")), 10000);
    node.onprocessorerror = () => {
      status("Audio stopped — reload to retry");
      reject(Error("Audio error"));
    };
    node.port.onmessage = ({ data }) => {
      if (data.type === "ready") {
        clearTimeout(timer);
        resolve();
      }
      if (data.type === "aux") input.setLevel(data.level);
      if (data.part === "beach") {
        if (data.settings) {
          Object.assign(state, data.settings);
          refresh();
          return;
        }
        showLatch(data.lowKeys, data.highKeys);
        arpKey?.classList.remove("sounding");
        arpKey = piano.get(data.note);
        arpKey?.classList.add("sounding");
        running = data.step >= 0;
        $("start").setAttribute("aria-pressed", running);
        const beat = state[9] === 6 ? 3 : 4;
        $("start").classList.toggle("pulse", !!data.light);
        const bar = data.bar < 0 ? "Next bar" : `Bar ${data.bar + 1}/8`;
        position = running ? ` · ${bar} · Beat ${1 + Math.floor(data.step / beat)}` : "";
        showPosition();
      }
    };
    node.port.postMessage({ type: "load", wasm, master: Math.round(volume * 40.96) }, [wasm]);
  });
  $("power").setAttribute("aria-pressed", true);
}
function send(message) {
  if (!loading)
    loading = boot().catch((error) => {
      status(error.message);
      throw error;
    });
  else if (context.state === "suspended") {
    context.resume();
    $("power").setAttribute("aria-pressed", true);
  }
  loading.then(
    () => {
      if (message.master !== undefined)
        node.port.postMessage({ type: "master", value: Math.round(message.master * 40.96) });
      else post(message);
    },
    () => {},
  );
}
function refresh() {
  for (const update of refreshers) update();
  for (const [note, key] of piano) key.classList.toggle("lower", !!state[12] && note < 55);
  $("dry").hidden = state[18] !== 0;
  $("colour").hidden = state[18] !== 1;
  $("effects").hidden = $("details").hidden = state[18] !== 2;
  $("mute").setAttribute("aria-pressed", !!state[22]);
  $("mute").textContent = state[22] ? "Unmute rhythm" : "Mute rhythm";
  $("arpMode").textContent = state[15]
    ? `${state[12] ? "Chord arp" : "ARP"} · ${directions[state[15] - 1]}`
    : "";
  $("latch").hidden = !state[15] || !!state[12];
  $("latch").setAttribute("aria-pressed", !!state[13]);
  $("arpSpeed").hidden = !state[15];
  $("arpLink").setAttribute("aria-pressed", !!state[35]);
  showPosition();
}
function set(id, value) {
  state[id] = value;
  if (id === 20) state[17] = 0;
  if (id === 34) state[35] = 0;
  if ((id === 10 || id === 35) && state[35]) state[34] = state[10];
  send({ id, value });
  refresh();
}
function element(parent, tag, text, cls) {
  const el = document.createElement(tag);
  if (cls) el.className = cls;
  if (text) el.textContent = text;
  parent.append(el);
  return el;
}
function rocker(parent, title, active, click, cls = "") {
  const div = element($(parent), "div", null, "unit");
  if (typeof title === "string") element(div, "span", title);
  else title(div);
  const button = element(div, "button", null, "rocker " + cls);
  button.setAttribute("aria-label", div.textContent);
  button.onclick = click;
  refreshers.push(() => button.setAttribute("aria-pressed", !!active()));
  return button;
}
function toggle(parent, title, id, cls = "", value = 1) {
  return rocker(
    parent,
    title,
    () => state[id] === value,
    () => set(id, state[id] === value ? 0 : value),
    cls,
  );
}
function bank(parent, names, id) {
  const size = names.length / 2;
  for (let i = 0; i < size; i++) {
    rocker(
      parent,
      (div) => {
        const labels = element(div, "div", null, "names");
        for (const index of [i, i + size]) {
          const choice = element(labels, "button", names[index]);
          choice.onclick = () => set(id, index);
          refreshers.push(() => choice.setAttribute("aria-pressed", index === state[id]));
        }
      },
      () => state[id] < names.length && state[id] % size === i,
      () => set(id, i + (state[id] < names.length && state[id] >= size ? size : 0)),
    );
  }
  rocker(
    parent,
    "Bank",
    () => state[id] < names.length && state[id] >= size,
    () => set(id, state[id] < names.length ? (state[id] + size) % names.length : 0),
    "bank",
  );
}
function fader(parent, name, id, min = 0, max = 100) {
  const panel = parent === "rhythm" || parent === "master";
  const box = panel ? element($(parent), "div", null, "fader") : $(parent);
  const label = element(box, "label", name);
  const slider = element(panel ? box : label, "input");
  slider.type = "range";
  slider.id = label.htmlFor = "fader" + id;
  slider.min = min;
  slider.max = max;
  const reading = ["effects", "echo", "arpSpeed", "mix"].includes(parent) ? element(label, "span") : null;
  if (reading) reading.setAttribute("aria-hidden", "true");
  slider.oninput = () => {
    const v = Number(slider.value);
    if (id === -1) {
      volume = v;
      slider.title = `${name}: ${v}`;
      send({ master: v });
    } else set(id, v);
  };
  refreshers.push(() => {
    const v = id === -1 ? volume : state[id];
    slider.value = v;
    const text = id === 30 ? `${v * 10} ms` : id === 31 ? `${v}%` : String(v);
    slider.title = `${name}: ${text}`;
    if (reading) {
      reading.textContent = text;
      slider.setAttribute("aria-valuetext", text);
    }
  });
}
fader("master", "Volume", -1);
toggle("auto", "Single", 12);
toggle("auto", "Fingered", 12, "", 2);
toggle("auto", "Memory", 13);
toggle("auto", "Multi", 14);
directions.forEach((name, i) => toggle("harp", name, 15, "", i + 1));
$("latch").onclick = () => set(13, 1 - state[13]);
$("arpLink").onclick = () => set(35, 1 - state[35]);
fader("arpSpeed", "Arp BPM", 34, 40, 220);
fader("rhythm", "Tempo", 10, 40, 220);
bank("rhythm", rhythms, 9);
toggle("rhythm", "8 bar", 16, "black");
toggle("rhythm", "Sync", 17, "black");
function transport() {
  set(20, running || state[20] ? 0 : 1);
}
rocker("rhythm", "Start", () => running || state[20], transport, "black").id = "start";
bank("orchestra", voices.slice(0, 10), 8);
function selector(parent, names, id, first) {
  names.forEach((name, i) => {
    const button = element($(parent), "button", name);
    button.onclick = () => set(id, first + i);
    refreshers.push(() => button.setAttribute("aria-pressed", state[id] === first + i));
  });
}
selector("patches", voices.slice(10), 8, 10);
selector("kits", ["PS-20", "Room"], 21, 0);
$("intro").onclick = () => {
  for (const source of held.keys()) noteOff(source);
  send({ intro: true });
};
toggle("orchestra", "Sustain", 11, "black");
["Tone", "Drift", "Bloom", "Space"].forEach((name, i) => fader("colour", name, i));
fader("mix", "Drums", 4);
fader("mix", "Synth", 33);
["Chord", "Bass", "Harp"].forEach((name, i) => fader("mix", name, 5 + i));
selector("mode", ["1981", "Beach", "Custom"], 18, 0);
["Chorus", "Reverb", "Delay", "Drive"].forEach((name, i) => fader("effects", name, 25 + i));
selector("verb", ["Room", "Hall", "Plate"], 29, 0);
fader("echo", "Delay time", 30, 5, 80);
fader("echo", "Feedback", 31, 0, 85);
selector("clip", ["Soft", "Hard"], 32, 0);
fader("live", "Expression", 23);
fader("live", "Aux in", 24);
$("mute").onclick = () => set(22, 1 - state[22]);

function noteOff(source) {
  const note = held.get(source);
  if (note === undefined) return;
  held.delete(source);
  if ([...held.values()].includes(note)) return;
  piano.get(note)?.classList.remove("down");
  send({ midi: [0x80, note, 0] });
}
function noteOn(source, note) {
  if (held.get(source) === note) return;
  noteOff(source);
  if (note === undefined) return;
  if (![...held.values()].includes(note)) send({ midi: [0x90, note, 110] });
  held.set(source, note);
  piano.get(note)?.classList.add("down");
}
function silence() {
  if (!loading) return;
  for (const source of held.keys()) noteOff(source);
  state[17] = state[20] = 0;
  send({ midi: [0xb0, 120, 0] });
  showLatch(0, 0);
  arpKey?.classList.remove("sounding");
  refresh();
}
$("power").onclick = async () => {
  if (!loading) {
    send({ master: volume });
    return;
  }
  await loading;
  if (context.state === "running") {
    silence();
    input.stop();
    await context.suspend();
    $("power").setAttribute("aria-pressed", false);
    status("Audio paused · play to resume");
  } else {
    await context.resume();
    $("power").setAttribute("aria-pressed", true);
    refresh();
  }
};
const pitches = ["C", "C♯", "D", "D♯", "E", "F", "F♯", "G", "G♯", "A", "A♯", "B"];
let whites = 0;
for (let n = 36; n <= 84; n++) {
  const pitch = pitches[n % 12],
    sharp = pitch.includes("♯");
  const key = element($("keys"), "button", null, sharp ? "key sharp" : "key");
  key.setAttribute("aria-label", pitch + (Math.floor(n / 12) - 1));
  key.dataset.note = n;
  if (sharp) key.style.left = `${(100 * whites) / 29 - 1.085}%`;
  else whites++;
  key.onpointerdown = (e) => {
    key.setPointerCapture(e.pointerId);
    noteOn(e.pointerId, n);
  };
  key.onpointermove = (e) => {
    if (!key.hasPointerCapture(e.pointerId)) return;
    const next = document.elementFromPoint(e.clientX, e.clientY)?.dataset.note;
    noteOn(e.pointerId, next ? Number(next) : undefined);
  };
  key.onlostpointercapture = (e) => noteOff(e.pointerId);
  key.onkeydown = (e) => {
    if (e.key === "Enter") noteOn(key, n);
  };
  key.onkeyup = key.onblur = () => noteOff(key);
  piano.set(n, key);
}
function strike(i) {
  send({ midi: [0x99, drums[i], 118] });
}
const roomPads = ["Puff", "Snare", "Hi-hat", "Tom", "Clap", "Wash"];
["Kick", "Snare", "Hi-hat", "Low conga", "High conga", "Bongo"].forEach((name, i) => {
  const pad = element($("pads"), "button", name);
  refreshers.push(() => {
    pad.textContent = state[21] ? roomPads[i] : name;
  });
  pad.onpointerdown = () => strike(i);
  pad.onclick = (e) => {
    if (!e.detail) strike(i);
  };
});
const notes = new Map();
[..."zsxdcvgbhnjm"].forEach((k, i) => notes.set(k, 48 + i));
[..."q2w3er5t6y7ui"].forEach((k, i) => notes.set(k, 60 + i));
const dialog = document.querySelector("dialog");
window.onkeydown = (e) => {
  if (e.repeat || e.metaKey || e.ctrlKey || e.altKey || dialog.open) return;
  const key = e.key.toLowerCase();
  if (key === " ") {
    e.preventDefault();
    transport();
  } else if (key === "escape") silence();
  else if (notes.has(key)) noteOn(e.code, notes.get(key));
  else if ("14890-".includes(key)) strike("14890-".indexOf(key));
};
window.onkeyup = (e) => noteOff(e.code);
window.onblur = () => {
  for (const source of held.keys()) noteOff(source);
};
$("guide").onclick = () => dialog.showModal();
$("close").onclick = () => dialog.close();
$("midi").onclick = async () => {
  try {
    if (!navigator.requestMIDIAccess) throw Error("Web MIDI requires a compatible browser");
    send({ master: volume });
    const midi = await navigator.requestMIDIAccess();
    const connect = () => {
      $("midi").textContent = `${midi.inputs.size} MIDI inputs`;
      for (const input of midi.inputs.values())
        input.onmidimessage = ({ data }) => {
          const [s, a, b] = data;
          if (s >= 0xf0) return;
          if ((s & 240) === 192 && a < voices.length) set(8, a);
          else if ((s & 240) === 176 && (a === 11 || a === 121))
            set(23, a === 121 ? 100 : Math.round((b * 100) / 127));
          else if ((s & 240) === 176 && a >= 20 && a < 28) set(a - 20, Math.round((b * 100) / 127));
          else send({ midi: data });
        };
    };
    midi.onstatechange = () => {
      silence();
      connect();
    };
    connect();
  } catch (error) {
    status(error.message);
  }
};
refresh();
status("Play a key to start audio");
