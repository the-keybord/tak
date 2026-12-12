#pragma once
#include <pgmspace.h>

static const char COCKPIT_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
  <title>ESP32 FPV Cockpit — BLE + Live Camera</title>
  <style>
    :root {
      --bg-color: #0b0f19;
      --surface-color: #131b2e;
      --surface-border: #1e293b;
      --text-primary: #f8fafc;
      --text-secondary: #94a3b8;
      --accent-cyan: #00f0ff;
      --accent-cyan-glow: rgba(0, 240, 255, 0.35);
      --accent-purple: #8b5cf6;
      --status-green: #10b981;
      --status-red: #ef4444;
      --status-amber: #f59e0b;
      --key-base: #1e293b;
      --key-border: #334155;
      --key-shadow: #090d16;
      --key-text: #e2e8f0;
      --key-active-bg: #00f0ff;
      --key-active-text: #020617;
      --key-active-shadow: #0099aa;
    }

    * { box-sizing: border-box; margin: 0; padding: 0; user-select: none; -webkit-user-select: none; }

    body {
      font-family: 'Segoe UI', system-ui, -apple-system, sans-serif;
      background-color: var(--bg-color);
      background-image:
        radial-gradient(circle at 12% 18%, rgba(139, 92, 246, 0.12) 0%, transparent 45%),
        radial-gradient(circle at 88% 82%, rgba(0, 240, 255, 0.10) 0%, transparent 45%);
      color: var(--text-primary);
      height: 100vh;
      overflow: hidden;
      display: flex;
      flex-direction: column;
      padding: 0.65rem 0.9rem;
      gap: 0.65rem;
    }

    .topbar {
      max-width: 1240px;
      width: 100%;
      margin: 0 auto;
      display: flex;
      flex-wrap: wrap;
      justify-content: space-between;
      align-items: center;
      gap: 0.75rem;
      padding: 0.75rem 1.15rem;
      background: rgba(19, 27, 46, 0.85);
      border: 1px solid var(--surface-border);
      border-radius: 16px;
    }

    .brand h1 {
      font-size: 1.1rem;
      font-weight: 800;
      letter-spacing: 0.06em;
      background: linear-gradient(90deg, #fff, var(--accent-cyan));
      -webkit-background-clip: text;
      -webkit-text-fill-color: transparent;
    }
    .brand span {
      font-size: 0.72rem;
      color: var(--text-secondary);
      text-transform: uppercase;
      letter-spacing: 0.1em;
    }

    .bar-controls {
      display: flex;
      flex-wrap: wrap;
      align-items: center;
      gap: 0.65rem;
    }

    .status-group {
      display: flex;
      align-items: center;
      gap: 0.45rem;
      padding: 0.35rem 0.7rem;
      background: rgba(2, 6, 23, 0.65);
      border: 1px solid var(--surface-border);
      border-radius: 10px;
      font-size: 0.75rem;
      color: var(--text-secondary);
      font-family: Consolas, monospace;
    }

    .status-dot {
      width: 9px; height: 9px; border-radius: 50%;
      background: var(--status-red);
      box-shadow: 0 0 8px var(--status-red);
      transition: all 0.25s ease;
    }
    .status-dot.active { background: var(--status-green); box-shadow: 0 0 10px var(--status-green); }
    .status-dot.connecting { background: var(--status-amber); box-shadow: 0 0 10px var(--status-amber); }

    .btn {
      display: inline-flex; align-items: center; gap: 0.4rem;
      padding: 0.5rem 0.9rem;
      border-radius: 10px;
      font-size: 0.82rem; font-weight: 700;
      cursor: pointer; border: 1px solid var(--key-border);
      background: var(--key-base); color: var(--text-primary);
      transition: all 0.15s ease;
    }
    .btn:hover { border-color: var(--accent-cyan); }
    .btn-ble { background: linear-gradient(135deg, #2563eb, #1d4ed8); border-color: #3b82f6; }
    .btn-ble.connected { background: rgba(239, 68, 68, 0.18); border-color: var(--status-red); color: #fca5a5; }
    .btn-cam { background: linear-gradient(135deg, #059669, #047857); border-color: #10b981; }
    .btn-cam.connected { background: rgba(239, 68, 68, 0.18); border-color: var(--status-red); color: #fca5a5; }
    .btn-flash.on { background: rgba(245, 158, 11, 0.22); border-color: var(--status-amber); color: #fde68a; }

    .ip-input {
      background: #020617;
      border: 1px solid var(--key-border);
      border-radius: 9px;
      color: var(--accent-cyan);
      font-family: Consolas, monospace;
      font-size: 0.82rem;
      padding: 0.46rem 0.65rem;
      width: 132px;
      user-select: text;
      -webkit-user-select: text;
    }
    .ip-input:focus { outline: none; border-color: var(--accent-cyan); }

    .notice-banner {
      max-width: 1240px; width: 100%; margin: 0 auto;
      background: rgba(245, 158, 11, 0.12);
      border: 1px solid rgba(245, 158, 11, 0.35);
      color: #fde68a;
      padding: 0.65rem 1rem;
      border-radius: 12px;
      font-size: 0.82rem;
      display: none;
    }

    .cockpit {
      max-width: 1280px;
      width: 100%;
      margin: 0 auto;
      display: grid;
      grid-template-columns: minmax(0, 1fr) 330px;
      gap: 0.85rem;
      flex: 1;
      min-height: 0;
      align-items: stretch;
    }

    /* Mobile overrides placed at end of stylesheet so they cleanly override desktop rules */

    /* FPV Video Panel */
    .fpv-panel {
      background: rgba(19, 27, 46, 0.72);
      border: 1px solid var(--surface-border);
      border-radius: 18px;
      padding: 0.75rem;
      display: flex;
      flex-direction: column;
      gap: 0.6rem;
      min-height: 0;
    }

    .fpv-toolbar {
      display: flex;
      flex-wrap: wrap;
      justify-content: space-between;
      align-items: center;
      gap: 0.45rem;
    }

    .fpv-viewport {
      position: relative;
      width: 100%;
      flex: 1;
      min-height: 240px;
      background: #020617;
      border: 1px solid var(--surface-border);
      border-radius: 14px;
      overflow: hidden;
      display: flex;
      align-items: center;
      justify-content: center;
    }

    #fpvStream {
      width: 100%;
      height: 100%;
      object-fit: contain;
      display: none;
      transition: transform 0.2s ease;
    }
    #fpvStream.flipped { transform: rotate(180deg); }

    .fpv-placeholder {
      text-align: center;
      color: var(--text-secondary);
      padding: 1.5rem;
      display: flex;
      flex-direction: column;
      gap: 0.5rem;
      align-items: center;
    }
    .fpv-placeholder strong { color: var(--text-primary); font-size: 1rem; }
    .fpv-placeholder code {
      background: rgba(255,255,255,0.06);
      padding: 2px 7px; border-radius: 6px;
      color: var(--accent-cyan);
      font-family: Consolas, monospace;
    }

    .hud-crosshair {
      position: absolute; inset: 0;
      pointer-events: none;
      display: flex; align-items: center; justify-content: center;
      opacity: 0.45;
    }
    .hud-crosshair.hidden { display: none; }

    .hud-badge {
      position: absolute; top: 10px; left: 10px;
      background: rgba(2, 6, 23, 0.72);
      border: 1px solid rgba(0, 240, 255, 0.35);
      color: var(--accent-cyan);
      font-family: Consolas, monospace;
      font-size: 0.72rem; font-weight: 700;
      padding: 4px 10px; border-radius: 999px;
      pointer-events: none;
    }

    /* Right Control Column */
    .control-col {
      display: flex;
      flex-direction: column;
      gap: 0.65rem;
      min-height: 0;
    }

    .monitor-panel {
      background: rgba(2, 6, 23, 0.9);
      border: 1px solid var(--surface-border);
      border-radius: 14px;
      overflow: hidden;
      flex: 0 0 116px;
      height: 116px;
      max-height: 116px;
      display: flex;
      flex-direction: column;
    }
    .monitor-header {
      display: flex; justify-content: space-between; align-items: center;
      padding: 0.35rem 0.75rem;
      background: rgba(19, 27, 46, 0.85);
      border-bottom: 1px solid var(--surface-border);
      flex: 0 0 auto;
    }
    .monitor-label {
      font-size: 0.72rem; font-weight: 700;
      text-transform: uppercase; letter-spacing: 0.08em;
      color: var(--text-secondary);
    }
    .btn-clear {
      background: transparent; border: 1px solid var(--key-border);
      color: var(--text-secondary); border-radius: 6px;
      padding: 0.15rem 0.5rem; font-size: 0.7rem; cursor: pointer;
    }
    .monitor-screen {
      flex: 1 1 0;
      min-height: 0;
      padding: 0.45rem 0.75rem;
      font-family: Consolas, monospace;
      font-size: 0.76rem; line-height: 1.38;
      color: #67e8f9;
      overflow-y: auto;
      white-space: pre-wrap; word-break: break-word;
    }

    .keypad-container {
      position: relative;
      background: rgba(19, 27, 46, 0.68);
      border: 1px solid var(--surface-border);
      border-radius: 18px;
      padding: 0.75rem;
    }

    .lock-overlay {
      position: absolute; inset: 0;
      background: rgba(11, 15, 25, 0.88);
      border-radius: 18px; z-index: 50;
      display: flex; flex-direction: column;
      align-items: center; justify-content: center; gap: 0.6rem;
      opacity: 0; pointer-events: none; transition: opacity 0.2s ease;
    }
    .lock-overlay.active { opacity: 1; pointer-events: all; }
    .lock-spinner {
      width: 40px; height: 40px;
      border: 3px solid rgba(255,255,255,0.1);
      border-top-color: var(--accent-cyan);
      border-radius: 50%; animation: spin 0.8s linear infinite;
    }
    @keyframes spin { to { transform: rotate(360deg); } }

    .motor-cal-bar {
      display: grid;
      grid-template-columns: repeat(3, 1fr);
      gap: 0.4rem;
      margin-bottom: 0.5rem;
    }
    .btn-cal {
      padding: 0.34rem 0.4rem;
      font-size: 0.72rem;
      font-family: Consolas, monospace;
      justify-content: center;
      border-radius: 8px;
    }
    .btn-cal.on {
      background: rgba(0, 240, 255, 0.2);
      border-color: var(--accent-cyan);
      color: var(--accent-cyan);
    }

    .grid-4x4 {
      display: grid;
      grid-template-columns: repeat(4, 1fr);
      gap: 0.5rem;
      touch-action: none;
    }
    .grid-4x4.locked { filter: grayscale(0.6); opacity: 0.3; pointer-events: none !important; }

    .key-btn {
      aspect-ratio: 1 / 1;
      background: var(--key-base);
      border: 1px solid var(--key-border);
      border-radius: 11px;
      color: var(--key-text);
      font-family: Consolas, monospace;
      font-size: 1.15rem; font-weight: 700;
      cursor: pointer;
      display: flex; align-items: center; justify-content: center;
      box-shadow: 0 4px 0 var(--key-shadow);
      transition: transform 0.05s ease, background-color 0.05s ease;
      touch-action: none;
    }
    .key-btn[data-key="W"], .key-btn[data-key="A"],
    .key-btn[data-key="D"], .key-btn[data-key="X"] {
      border-color: rgba(0, 240, 255, 0.48);
      color: #ffffff;
    }
    .key-btn[data-key="Q"], .key-btn[data-key="E"],
    .key-btn[data-key="Z"], .key-btn[data-key="C"] {
      border-color: rgba(16, 185, 129, 0.48);
      color: #a7f3d0;
    }
    .key-btn[data-key="S"] {
      border-color: rgba(239, 68, 68, 0.65);
      color: #fca5a5;
    }
    .key-btn[data-key="2"] {
      border-color: rgba(245, 158, 11, 0.6);
      color: #fde68a;
    }
    .key-btn.active, .key-btn:active {
      transform: translateY(4px);
      background: var(--key-active-bg);
      color: var(--key-active-text);
      border-color: #ffffff;
      box-shadow: 0 1px 0 var(--key-active-shadow), 0 0 18px var(--accent-cyan-glow);
    }

    @media (max-width: 760px) {
      body {
        height: auto;
        min-height: 100vh;
        overflow-y: auto;
        overflow-x: hidden;
        padding: 0.45rem 0.55rem 236px 0.55rem;
        gap: 0.45rem;
      }
      .topbar { padding: 0.5rem 0.65rem; gap: 0.4rem; border-radius: 12px; }
      .brand h1 { font-size: 0.9rem; }
      .brand span { display: none; }
      .bar-controls { gap: 0.35rem; }
      .status-group { padding: 0.25rem 0.45rem; font-size: 0.68rem; }
      .btn { padding: 0.38rem 0.65rem; font-size: 0.74rem; }
      .ip-input { width: 112px; font-size: 0.76rem; padding: 0.36rem 0.5rem; }
      .cockpit { grid-template-columns: 1fr; gap: 0.45rem; flex: none; }
      .fpv-panel { padding: 0.5rem; gap: 0.45rem; border-radius: 14px; }
      .fpv-viewport { min-height: 200px; max-height: 35vh; }
      .monitor-panel { height: 70px; max-height: 70px; flex: 0 0 70px; }
      .monitor-screen { font-size: 0.72rem; padding: 0.35rem 0.6rem; }
      .keypad-container {
        position: fixed;
        left: 0;
        right: 0;
        bottom: 0;
        z-index: 40;
        border-radius: 18px 18px 0 0;
        padding: 0.55rem 0.65rem calc(0.55rem + env(safe-area-inset-bottom));
        background: rgba(11, 15, 25, 0.96);
        border: none;
        border-top: 1px solid var(--surface-border);
        box-shadow: 0 -8px 24px rgba(0, 0, 0, 0.55);
      }
      .motor-cal-bar {
      display: grid;
      grid-template-columns: repeat(3, 1fr);
      gap: 0.4rem;
      margin-bottom: 0.5rem;
    }
    .btn-cal {
      padding: 0.34rem 0.4rem;
      font-size: 0.72rem;
      font-family: Consolas, monospace;
      justify-content: center;
      border-radius: 8px;
    }
    .btn-cal.on {
      background: rgba(0, 240, 255, 0.2);
      border-color: var(--accent-cyan);
      color: var(--accent-cyan);
    }

    .grid-4x4 { gap: 0.4rem; max-width: 400px; margin: 0 auto; }
      .key-btn {
        aspect-ratio: auto;
        width: 100%;
        height: 44px;
        font-size: 1rem;
        border-radius: 10px;
        box-shadow: 0 3px 0 var(--key-shadow);
      }
    }
  </style>
</head>
<body>

  <header class="topbar">
    <div class="brand">
      <h1>ESP32 FPV COCKPIT</h1>
      <span>BLE Robot Control + Live Wi-Fi Camera</span>
    </div>

    <div class="bar-controls">
      <div class="status-group">
        <div class="status-dot" id="camDot"></div>
        <span>CAM</span>
      </div>
      <div class="status-group">
        <div class="status-dot" id="statusDot"></div>
        <span>BLE</span>
      </div>
      <button id="connectBtn" class="btn btn-ble" type="button">
        <span id="connectBtnText">Connect BLE</span>
      </button>
    </div>
  </header>

  <div id="noticeBanner" class="notice-banner"></div>

  <div class="cockpit">
    <!-- LEFT: LIVE FPV VIDEO FEED -->
    <section class="fpv-panel">
      <div class="fpv-toolbar">
        <div style="display:flex; align-items:center; gap:0.5rem; flex-wrap:wrap;">
          <input id="camIpInput" class="ip-input" type="text" value="192.168.4.1" title="ESP32-CAM IP Address" />
          <button id="camConnectBtn" class="btn btn-cam" type="button">Connect Camera</button>
        </div>
        <div style="display:flex; align-items:center; gap:0.45rem;">
          <button id="flashBtn" class="btn btn-flash" type="button">Flash: OFF</button>
          <button id="flipBtn" class="btn" type="button">Flip 180°</button>
          <button id="hudBtn" class="btn" type="button">HUD</button>
        </div>
      </div>

      <div class="fpv-viewport">
        <img id="fpvStream" alt="Live ESP32-CAM FPV Stream" />
        <div class="fpv-placeholder" id="fpvPlaceholder">
          <strong>FPV Camera Disconnected</strong>
          <div>1. Connect Windows Wi-Fi to <code>FPV_01</code> (pass: <code>12345678</code>)</div>
          <div>2. Click <strong>Connect Camera</strong> above</div>
        </div>
        <div class="hud-crosshair" id="hudCrosshair">
          <svg width="70" height="70" viewBox="0 0 70 70" fill="none">
            <circle cx="35" cy="35" r="18" stroke="#00f0ff" stroke-width="1.5" stroke-dasharray="4 4"/>
            <line x1="35" y1="5" x2="35" y2="23" stroke="#00f0ff" stroke-width="1.5"/>
            <line x1="35" y1="47" x2="35" y2="65" stroke="#00f0ff" stroke-width="1.5"/>
            <line x1="5" y1="35" x2="23" y2="35" stroke="#00f0ff" stroke-width="1.5"/>
            <line x1="47" y1="35" x2="65" y2="35" stroke="#00f0ff" stroke-width="1.5"/>
          </svg>
        </div>
        <div class="hud-badge" id="hudBadge">FPV OFFLINE</div>
      </div>
    </section>

    <!-- RIGHT: SERIAL MONITOR + 4x4 BLE KEYPAD -->
    <div class="control-col">
      <section class="monitor-panel">
        <div class="monitor-header">
          <span class="monitor-label">BLE Serial Monitor</span>
          <button id="clearMonitorBtn" class="btn-clear" type="button">Clear</button>
        </div>
        <div class="monitor-screen" id="monitor"></div>
      </section>

      <main class="keypad-container">
        <div class="lock-overlay" id="lockOverlay">
          <div class="lock-spinner"></div>
          <div id="lockTitle" style="font-weight:800; letter-spacing:0.05em;">PROGRAM RUNNING</div>
          <div style="font-size:0.75rem; color:#94a3b8;">Buttons paused until program finishes</div>
        </div>

        <div class="motor-cal-bar">
          <button id="calSwapBtn" class="btn btn-cal" type="button">⇄ Swap L/R</button>
          <button id="calInvLBtn" class="btn btn-cal" type="button">⇅ Inv L</button>
          <button id="calInvRBtn" class="btn btn-cal" type="button">⇅ Inv R</button>
        </div>

        <div class="grid-4x4" id="keypadGrid">
          <button class="key-btn" data-key="1">1</button>
          <button class="key-btn" data-key="2">2</button>
          <button class="key-btn" data-key="3">3</button>
          <button class="key-btn" data-key="4">4</button>

          <button class="key-btn" data-key="Q">Q</button>
          <button class="key-btn" data-key="W">W</button>
          <button class="key-btn" data-key="E">E</button>
          <button class="key-btn" data-key="R">R</button>

          <button class="key-btn" data-key="A">A</button>
          <button class="key-btn" data-key="S">S</button>
          <button class="key-btn" data-key="D">D</button>
          <button class="key-btn" data-key="F">F</button>

          <button class="key-btn" data-key="Z">Z</button>
          <button class="key-btn" data-key="X">X</button>
          <button class="key-btn" data-key="C">C</button>
          <button class="key-btn" data-key="V">V</button>
        </div>
      </main>
    </div>
  </div>

  <script>
    // ================== CAMERA (WI-FI HTTP) ==================
    const camIpInput = document.getElementById('camIpInput');
    const camConnectBtn = document.getElementById('camConnectBtn');
    const camDot = document.getElementById('camDot');
    const fpvStream = document.getElementById('fpvStream');
    const fpvPlaceholder = document.getElementById('fpvPlaceholder');
    const hudBadge = document.getElementById('hudBadge');
    const flashBtn = document.getElementById('flashBtn');
    const flipBtn = document.getElementById('flipBtn');
    const hudBtn = document.getElementById('hudBtn');
    const hudCrosshair = document.getElementById('hudCrosshair');

    let camConnected = false;
    let flashOn = false;

    function toggleCamera() {
      if (camConnected) {
        fpvStream.src = '';
        fpvStream.style.display = 'none';
        fpvPlaceholder.style.display = 'flex';
        camConnected = false;
        camDot.className = 'status-dot';
        camConnectBtn.classList.remove('connected');
        camConnectBtn.textContent = 'Connect Camera';
        hudBadge.textContent = 'FPV OFFLINE';
        appendMonitorLine('[CAM] Disconnected');
        return;
      }

      const ip = camIpInput.value.trim() || ((location.hostname && location.hostname !== 'localhost' && location.hostname !== '127.0.0.1') ? location.hostname : '192.168.4.1');
      const streamUrl = `http://${ip}:81/stream?t=${Date.now()}`;
      camDot.className = 'status-dot connecting';
      hudBadge.textContent = `CONNECTING ${ip}...`;
      appendMonitorLine(`[CAM] Connecting to ${streamUrl}`);

      fpvStream.onload = () => {
        camConnected = true;
        fpvPlaceholder.style.display = 'none';
        fpvStream.style.display = 'block';
        camDot.className = 'status-dot active';
        camConnectBtn.classList.add('connected');
        camConnectBtn.textContent = 'Disconnect Cam';
        hudBadge.textContent = `FPV LIVE • ${ip}`;
      };
      fpvStream.onerror = () => {
        camConnected = false;
        fpvStream.style.display = 'none';
        fpvPlaceholder.style.display = 'flex';
        camDot.className = 'status-dot';
        camConnectBtn.classList.remove('connected');
        camConnectBtn.textContent = 'Connect Camera';
        hudBadge.textContent = 'CAM ERROR — CHECK WI-FI';
        appendMonitorLine('[CAM] Stream failed. Check Wi-Fi connection to FPV_XX.');
      };
      fpvStream.src = streamUrl;
    }

    async function toggleFlash() {
      const ip = camIpInput.value.trim() || ((location.hostname && location.hostname !== 'localhost' && location.hostname !== '127.0.0.1') ? location.hostname : '192.168.4.1');
      flashOn = !flashOn;
      flashBtn.classList.toggle('on', flashOn);
      flashBtn.textContent = flashOn ? 'Flash: ON' : 'Flash: OFF';
      try {
        await fetch(`http://${ip}/flash?on=${flashOn ? 1 : 0}`, { mode: 'no-cors' });
      } catch (e) {
        appendMonitorLine('[CAM] Could not reach /flash endpoint.');
      }
    }

    camConnectBtn.addEventListener('click', toggleCamera);
    flashBtn.addEventListener('click', toggleFlash);
    flipBtn.addEventListener('click', () => fpvStream.classList.toggle('flipped'));
    hudBtn.addEventListener('click', () => hudCrosshair.classList.toggle('hidden'));

    // ================== ROBOT (WEB BLUETOOTH BLE) ==================
    const SERVICE_UUID = '6e400001-b5a3-f393-e0a9-e50e24dcca9e';
    const RX_CHAR_UUID = '6e400002-b5a3-f393-e0a9-e50e24dcca9e';
    const TX_CHAR_UUID = '6e400003-b5a3-f393-e0a9-e50e24dcca9e';

    let bleDevice = null;
    let rxCharacteristic = null;
    let isConnected = false;
    let isProgramLocked = false;

    const activeKeys = new Set();
    const ongoingTouches = new Map();

    const connectBtn = document.getElementById('connectBtn');
    const connectBtnText = document.getElementById('connectBtnText');
    const statusDot = document.getElementById('statusDot');
    const monitorEl = document.getElementById('monitor');
    const clearMonitorBtn = document.getElementById('clearMonitorBtn');
    const noticeBanner = document.getElementById('noticeBanner');
    const keypadButtons = document.querySelectorAll('.key-btn');
    const keypadGrid = document.getElementById('keypadGrid');
    const lockOverlay = document.getElementById('lockOverlay');
    const lockTitle = document.getElementById('lockTitle');

    function appendMonitor(text) {
      if (!text) return;
      let current = monitorEl.textContent + text;
      if (current.length > 8000) current = current.slice(current.length - 8000);
      monitorEl.textContent = current;
      monitorEl.scrollTop = monitorEl.scrollHeight;
    }

    function appendMonitorLine(line) {
      const c = monitorEl.textContent;
      appendMonitor(((c.length > 0 && !c.endsWith('\n')) ? '\n' : '') + line + '\n');
    }

    clearMonitorBtn.addEventListener('click', () => { monitorEl.textContent = ''; });

    function showLockOverlay(progName) {
      isProgramLocked = true;
      activeKeys.forEach(k => {
        const btn = document.querySelector(`.key-btn[data-key="${k}"]`);
        if (btn) btn.classList.remove('active');
      });
      activeKeys.clear();
      ongoingTouches.clear();
      lockTitle.textContent = (progName || 'PROGRAM') + ' RUNNING';
      lockOverlay.classList.add('active');
      keypadGrid.classList.add('locked');
    }

    function hideLockOverlay() {
      isProgramLocked = false;
      lockOverlay.classList.remove('active');
      keypadGrid.classList.remove('locked');
    }

    function copyTextFallback(text, btnEl, doneLabel) {
      const ta = document.createElement('textarea');
      ta.value = text;
      ta.style.position = 'fixed';
      ta.style.opacity = '0';
      document.body.appendChild(ta);
      ta.select();
      try { document.execCommand('copy'); } catch (e) {}
      document.body.removeChild(ta);
      if (btnEl) {
        const prev = btnEl.textContent;
        btnEl.textContent = doneLabel;
        setTimeout(() => { btnEl.textContent = prev; }, 1600);
      }
    }

    function checkPrerequisites() {
      const isLocal = (window.location.hostname === 'localhost' || window.location.hostname === '127.0.0.1');
      const isHttps = (window.location.protocol === 'https:');
      if (!navigator.bluetooth) {
        noticeBanner.style.display = 'block';
        if (window.location.protocol === 'file:') {
          noticeBanner.innerHTML = '⚠️ <strong>Opened as file://</strong> — Launch via <code>START_FPV.bat</code> (<code>http://localhost:8080</code>) to enable Web Bluetooth.';
        } else if (!isHttps && !isLocal) {
          const originUrl = 'http://' + window.location.hostname;
          const flagUrl = 'chrome://flags/#unsafely-treat-insecure-origin-as-secure';
          noticeBanner.innerHTML =
            '<div style="display:flex;flex-wrap:wrap;align-items:center;gap:0.55rem;">' +
            '<span>⚠️ <strong>Enable BLE in Chrome (1-time, PC &amp; Android):</strong></span>' +
            '<button id="copyFlagBtn" class="btn" style="padding:0.28rem 0.65rem;font-size:0.76rem;border-color:#f59e0b;color:#fde68a;" type="button">1. Copy chrome://flags URL</button>' +
            '<button id="copyOriginBtn" class="btn" style="padding:0.28rem 0.65rem;font-size:0.76rem;border-color:#00f0ff;color:#67e8f9;" type="button">2. Copy ' + originUrl + '</button>' +
            '<span style="font-size:0.76rem;color:#cbd5e1;">Paste URL in a new tab → paste IP → Enabled → Relaunch (or use <b>Bluefy</b> on iPhone)</span>' +
            '</div>';
          document.getElementById('copyFlagBtn').addEventListener('click', (e) => copyTextFallback(flagUrl, e.target, '✓ Copied! Paste in new tab'));
          document.getElementById('copyOriginBtn').addEventListener('click', (e) => copyTextFallback(originUrl, e.target, '✓ Copied ' + originUrl));
        } else {
          noticeBanner.innerHTML = '⚠️ <strong>Web Bluetooth not supported</strong> in this browser. Use Chrome/Edge (PC/Android) or <b>Bluefy</b> (iPhone).';
        }
        connectBtn.disabled = true;
        connectBtn.style.opacity = '0.5';
      }
    }

    async function toggleConnection() {
      if (isConnected) {
        if (bleDevice && bleDevice.gatt.connected) bleDevice.gatt.disconnect();
        setDisconnectedState();
      } else {
        await connectToEsp();
      }
    }

    async function connectToEsp() {
      try {
        statusDot.className = 'status-dot connecting';
        connectBtnText.textContent = 'Connecting...';
        bleDevice = await navigator.bluetooth.requestDevice({
          filters: [
            { services: [SERVICE_UUID] },
            { namePrefix: 'ESP32' },
            { namePrefix: 'BBC' },
            { namePrefix: 'micro:bit' }
          ],
          optionalServices: [SERVICE_UUID]
        });
        bleDevice.addEventListener('gattserverdisconnected', setDisconnectedState);

        const server = await bleDevice.gatt.connect();
        const service = await server.getPrimaryService(SERVICE_UUID);
        rxCharacteristic = await service.getCharacteristic(RX_CHAR_UUID);
        const txCharacteristic = await service.getCharacteristic(TX_CHAR_UUID);

        await txCharacteristic.startNotifications();
        txCharacteristic.addEventListener('characteristicvaluechanged', (event) => {
          const message = new TextDecoder('utf-8').decode(event.target.value);
          if (message === 'CLEAR') monitorEl.textContent = '';
          else if (message.startsWith('LOCK:')) showLockOverlay(message.substring(5).trim());
          else if (message === 'UNLOCK') hideLockOverlay();
          else if (message.startsWith('M:')) appendMonitor(message.substring(2));
          else appendMonitorLine(message);
        });

        setConnectedState();
      } catch (error) {
        console.error('BLE error:', error);
        setDisconnectedState();
      }
    }

    function setConnectedState() {
      isConnected = true;
      statusDot.className = 'status-dot active';
      connectBtn.classList.add('connected');
      connectBtnText.textContent = 'Disconnect BLE';
      appendMonitorLine('[BLE] Connected to Robot ESP32');
      sendMotorCal();
    }

    function setDisconnectedState() {
      const was = isConnected;
      isConnected = false;
      rxCharacteristic = null;
      statusDot.className = 'status-dot';
      connectBtn.classList.remove('connected');
      connectBtnText.textContent = 'Connect BLE';
      if (was) appendMonitorLine('[BLE] Disconnected');
      hideLockOverlay();
      activeKeys.forEach(k => {
        const btn = document.querySelector(`.key-btn[data-key="${k}"]`);
        if (btn) btn.classList.remove('active');
      });
      activeKeys.clear();
      ongoingTouches.clear();
    }

    // Serialized BLE write queue — guarantees NO release/stop packet is ever dropped!
    const bleWriteQueue = [];
    let bleWriting = false;

    async function flushBleQueue() {
      if (bleWriting || !rxCharacteristic || !isConnected) return;
      bleWriting = true;
      while (bleWriteQueue.length > 0 && rxCharacteristic && isConnected) {
        const payload = bleWriteQueue.shift();
        try {
          const data = new TextEncoder().encode(payload);
          if (rxCharacteristic.properties.writeWithoutResponse) {
            await rxCharacteristic.writeValueWithoutResponse(data);
          } else {
            await rxCharacteristic.writeValue(data);
          }
        } catch (err) {
          console.error('BLE send error:', err);
        }
      }
      bleWriting = false;
    }

    function sendRawCommand(cmd) {
      if (!rxCharacteristic || !isConnected) return;
      if (bleWriteQueue.length > 16) bleWriteQueue.shift();
      bleWriteQueue.push(cmd);
      flushBleQueue();
    }

    function sendKeyCommand(action, keyChar) {
      sendRawCommand(action + keyChar);
    }

    function pressKey(keyChar, btn) {
      if (isProgramLocked || activeKeys.has(keyChar)) return;
      activeKeys.add(keyChar);
      if (btn) btn.classList.add('active');
      sendKeyCommand('+', keyChar);
    }

    function releaseKey(keyChar, btn) {
      if (isProgramLocked || !activeKeys.has(keyChar)) return;
      activeKeys.delete(keyChar);
      if (btn) btn.classList.remove('active');
      sendKeyCommand('-', keyChar);
    }

    const DRIVE_KEYS = new Set(['Q', 'W', 'E', 'A', 'S', 'D', 'Z', 'X', 'C']);
    let mouseHeldDrive = null;

    function hasAnyDriveKeyHeld() {
      for (const k of activeKeys) {
        if (DRIVE_KEYS.has(k)) return true;
      }
      return false;
    }

    function syncAllReleasedIfIdle() {
      if (!hasAnyDriveKeyHeld()) {
        sendRawCommand('!');
      }
    }

    function isKeyHeldByAnotherTouch(keyChar, ignoreTouchId) {
      for (const [id, td] of ongoingTouches.entries()) {
        if (id !== ignoreTouchId && td.keyChar === keyChar) return true;
      }
      return false;
    }

    keypadButtons.forEach(button => {
      const keyChar = button.getAttribute('data-key');

      button.addEventListener('mousedown', (e) => {
        e.preventDefault();
        pressKey(keyChar, button);
        if (DRIVE_KEYS.has(keyChar)) mouseHeldDrive = { keyChar, button };
      });

      button.addEventListener('mouseenter', (e) => {
        if (e.buttons === 1 && mouseHeldDrive && DRIVE_KEYS.has(keyChar) && mouseHeldDrive.keyChar !== keyChar) {
          const prev = mouseHeldDrive;
          mouseHeldDrive = { keyChar, button };
          pressKey(keyChar, button);
          releaseKey(prev.keyChar, prev.button);
        }
      });

      button.addEventListener('mouseup', (e) => {
        e.preventDefault();
        if (mouseHeldDrive) {
          releaseKey(mouseHeldDrive.keyChar, mouseHeldDrive.button);
          mouseHeldDrive = null;
          syncAllReleasedIfIdle();
        } else {
          releaseKey(keyChar, button);
          if (DRIVE_KEYS.has(keyChar)) syncAllReleasedIfIdle();
        }
      });

      button.addEventListener('mouseleave', (e) => {
        if (mouseHeldDrive && e.buttons === 1 && DRIVE_KEYS.has(keyChar)) return;
        if (activeKeys.has(keyChar)) {
          releaseKey(keyChar, button);
          if (DRIVE_KEYS.has(keyChar)) syncAllReleasedIfIdle();
        }
      });

      button.addEventListener('touchstart', (e) => {
        e.preventDefault();
        for (const t of e.changedTouches) {
          ongoingTouches.set(t.identifier, { keyChar, button });
          pressKey(keyChar, button);
        }
      }, { passive: false });
    });

    window.addEventListener('mouseup', () => {
      if (mouseHeldDrive) {
        releaseKey(mouseHeldDrive.keyChar, mouseHeldDrive.button);
        mouseHeldDrive = null;
        syncAllReleasedIfIdle();
      }
    });

    // Seamless slide-to-steer across 3x3 joystick (Q W E / A S D / Z X C)
    keypadGrid.addEventListener('touchmove', (e) => {
      e.preventDefault();
      for (const t of e.changedTouches) {
        const td = ongoingTouches.get(t.identifier);
        if (!td || !DRIVE_KEYS.has(td.keyChar)) continue;

        const el = document.elementFromPoint(t.clientX, t.clientY);
        const targetBtn = el ? el.closest('.key-btn') : null;
        if (!targetBtn) continue;

        const newKey = targetBtn.getAttribute('data-key');
        if (DRIVE_KEYS.has(newKey) && newKey !== td.keyChar) {
          const oldKey = td.keyChar;
          const oldBtn = td.button;
          ongoingTouches.set(t.identifier, { keyChar: newKey, button: targetBtn });
          pressKey(newKey, targetBtn);
          if (!isKeyHeldByAnotherTouch(oldKey, t.identifier)) {
            releaseKey(oldKey, oldBtn);
          }
        }
      }
    }, { passive: false });

    function handleTouchEnd(e) {
      e.preventDefault();
      for (const t of e.changedTouches) {
        const td = ongoingTouches.get(t.identifier);
        if (td) {
          ongoingTouches.delete(t.identifier);
          if (!isKeyHeldByAnotherTouch(td.keyChar, t.identifier)) {
            releaseKey(td.keyChar, td.button);
          }
        }
      }
      if (ongoingTouches.size === 0) syncAllReleasedIfIdle();
    }
    keypadGrid.addEventListener('touchend', handleTouchEnd, { passive: false });
    keypadGrid.addEventListener('touchcancel', handleTouchEnd, { passive: false });

    const validKeys = new Set(['1','2','3','4','Q','W','E','R','A','S','D','F','Z','X','C','V']);
    window.addEventListener('keydown', (e) => {
      if (e.repeat || document.activeElement.tagName === 'INPUT') return;
      const upper = e.key.toUpperCase();
      if (validKeys.has(upper)) {
        pressKey(upper, document.querySelector(`.key-btn[data-key="${upper}"]`));
      }
    });
    window.addEventListener('keyup', (e) => {
      if (document.activeElement.tagName === 'INPUT') return;
      const upper = e.key.toUpperCase();
      if (validKeys.has(upper)) {
        releaseKey(upper, document.querySelector(`.key-btn[data-key="${upper}"]`));
        if (DRIVE_KEYS.has(upper)) syncAllReleasedIfIdle();
      }
    });
    window.addEventListener('blur', () => {
      activeKeys.forEach(k => {
        const btn = document.querySelector(`.key-btn[data-key="${k}"]`);
        if (btn) btn.classList.remove('active');
      });
      activeKeys.clear();
      ongoingTouches.clear();
      mouseHeldDrive = null;
      sendRawCommand('!');
    });

    // ================== MOTOR DIRECTION CALIBRATION ==================
    const calSwapBtn = document.getElementById('calSwapBtn');
    const calInvLBtn = document.getElementById('calInvLBtn');
    const calInvRBtn = document.getElementById('calInvRBtn');

    let motorCal = { swap: false, invL: false, invR: false };
    try {
      const saved = JSON.parse(localStorage.getItem('fpv_motor_cal') || 'null');
      if (saved) motorCal = { swap: !!saved.swap, invL: !!saved.invL, invR: !!saved.invR };
    } catch (e) {}

    function renderMotorCal() {
      calSwapBtn.classList.toggle('on', motorCal.swap);
      calInvLBtn.classList.toggle('on', motorCal.invL);
      calInvRBtn.classList.toggle('on', motorCal.invR);
    }

    async function sendMotorCal() {
      if (!rxCharacteristic || !isConnected) return;
      const cmd = 'C' + (motorCal.swap ? '1' : '0') + (motorCal.invL ? '1' : '0') + (motorCal.invR ? '1' : '0');
      try {
        const data = new TextEncoder().encode(cmd);
        if (rxCharacteristic.properties.writeWithoutResponse) {
          await rxCharacteristic.writeValueWithoutResponse(data);
        } else {
          await rxCharacteristic.writeValue(data);
        }
      } catch (err) {
        console.error('Motor cal send error:', err);
      }
    }

    function toggleMotorCal(field) {
      motorCal[field] = !motorCal[field];
      try { localStorage.setItem('fpv_motor_cal', JSON.stringify(motorCal)); } catch (e) {}
      renderMotorCal();
      sendMotorCal();
    }

    calSwapBtn.addEventListener('click', () => toggleMotorCal('swap'));
    calInvLBtn.addEventListener('click', () => toggleMotorCal('invL'));
    calInvRBtn.addEventListener('click', () => toggleMotorCal('invR'));
    renderMotorCal();

    connectBtn.addEventListener('click', toggleConnection);
    checkPrerequisites();
    appendMonitorLine('[System] Ready. Connect Wi-Fi to FPV_XX, then click Connect Camera & Connect BLE.');
  </script>
</body>
</html>

)rawliteral";
