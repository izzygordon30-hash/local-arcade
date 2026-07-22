document.getElementById("rom-input").addEventListener("change", (e) => {
  const file = e.target.files[0];
  if (!file) return;

  // clean up any previous run before starting a new one
  if (window.EJS_emulator) {
    try { window.EJS_emulator.callEvent("exit"); } catch (err) {}
  }
  document.getElementById("chip8-screen").innerHTML = "";

  const url = URL.createObjectURL(file);

  window.EJS_player = "#chip8-screen";
  window.EJS_gameUrl = url;
  window.EJS_core = "segaMD";
  window.EJS_pathtodata = "https://cdn.emulatorjs.org/stable/data/";
  window.EJS_startOnLoaded = true;
  window.EJS_gameName = file.name;

  const s = document.createElement("script");
  s.src = "https://cdn.emulatorjs.org/stable/data/loader.js";
  document.body.appendChild(s);
});