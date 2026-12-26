// Monitor the system input locally, outside the synth and its expression pedal.
// The firmware supplies the same MASTER × AUX gain on both browser panels.
export function audioInput(button, startAudio, resetLevel) {
  let source,
    gain,
    stream,
    level = 0,
    muted = false,
    pending = false,
    generation = 0;
  function update() {
    if (gain) gain.gain.setTargetAtTime(muted ? 0 : level, gain.context.currentTime, 0.01);
  }
  function stop() {
    generation++;
    pending = false;
    source?.disconnect();
    gain?.disconnect();
    stream?.getTracks().forEach((track) => track.stop());
    source = gain = stream = null;
    button.textContent = "Audio in";
    button.setAttribute("aria-pressed", false);
  }
  button.title = "Monitor the default microphone or interface locally. Use headphones, then raise AUX IN.";
  button.onclick = async () => {
    if (stream || pending) return stop();
    pending = true;
    const request = ++generation;
    button.textContent = "Cancel input";
    try {
      const context = await startAudio();
      if (request !== generation) return;
      if (!navigator.mediaDevices?.getUserMedia) throw Error("Use HTTPS or localhost for audio input");
      const input = await navigator.mediaDevices.getUserMedia({
        audio: { echoCancellation: false, noiseSuppression: false, autoGainControl: false },
      });
      if (request !== generation) {
        input.getTracks().forEach((track) => track.stop());
        return;
      }
      stream = input;
      pending = false;
      stream.getAudioTracks()[0].onended = stop;
      resetLevel();
      level = 0;
      gain = context.createGain();
      gain.gain.value = 0;
      source = context.createMediaStreamSource(stream);
      source.connect(gain).connect(context.destination);
      button.setAttribute("aria-pressed", true);
      button.textContent = "Disconnect input";
    } catch (error) {
      if (request !== generation) return;
      stop();
      button.textContent =
        error.name === "NotAllowedError" ? "Input blocked · retry" : "Input unavailable · retry";
      button.title = error.message;
    }
  };
  window.addEventListener("pagehide", stop);
  return {
    stop,
    setLevel(value) {
      level = value;
      update();
    },
    mute(value) {
      muted = value;
      update();
    },
  };
}
