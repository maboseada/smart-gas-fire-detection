/**
 * ESP32 Smart Safety System — Dashboard JavaScript
 * Handles: polling /data, /fan, /mode via fetch API
 * Author: Frontend Engineer
 */

'use strict';

// ─── Configuration ────────────────────────────────────────────────────────────
const CONFIG = {
  // Change this to your ESP32's IP address when deploying, e.g. 'http://192.168.1.50'
  // Leave empty ('') when this page is served directly from the ESP32
  ESP32_BASE_URL: 'http://10.81.245.191',

  POLL_INTERVAL_MS: 2000,    // How often to fetch /data (ms)

  // Thresholds must match firmware/SystemLogic.cpp:
  //   GAS_WARN_THRESHOLD   = 150
  //   GAS_DANGER_THRESHOLD = 300
  GAS_WARN_THRESHOLD: 150,
  GAS_DANGER_THRESHOLD: 300,
  GAS_ADC_MAX: 1000   // Adjusted for better visualization on the progress bar
};

// ─── State ────────────────────────────────────────────────────────────────────
const state = {
  connected: false,
  mode: 'AUTO',       // 'AUTO' | 'MANUAL'
  fanOn: false,
  fanSpeed: 0,        // 0-100 %
  gasValue: 0,
  fireDetected: false,
  lastUpdate: null,
  pollTimer: null
};

// ─── DOM Refs ─────────────────────────────────────────────────────────────────
const $ = id => document.getElementById(id);

const dom = {
  connDot: $('conn-dot'),
  connLabel: $('conn-label'),
  lastUpdate: $('last-update'),
  alertBanner: $('alert-banner'),
  alertMsg: $('alert-msg'),
  // Gas
  gasValue: $('gas-value'),
  gasUnit: $('gas-unit'),
  gasBadge: $('gas-badge'),
  gasBarFill: $('gas-bar-fill'),
  gasBarWrap: $('gas-bar-wrap'),
  // Fire
  fireRing: $('fire-ring'),
  fireEmoji: $('fire-emoji'),
  fireText: $('fire-text'),
  fireBadge: $('fire-badge'),
  // Mode
  btnAuto: $('btn-auto'),
  btnManual: $('btn-manual'),
  modeDescription: $('mode-description'),
  // Fan
  fanToggle: $('fan-toggle'),
  fanSpinner: $('fan-spinner'),
  fanStateText: $('fan-state-text'),
  fanSubText: $('fan-sub-text'),
  fanSpeedSlider: $('fan-speed-slider'),
  speedNumber: $('speed-number'),
  fanControlWrap: $('fan-control-wrap'),
  // Status bar
  statMode: $('stat-mode'),
  statFan: $('stat-fan'),
  statGas: $('stat-gas-level'),
};

// ─── Helpers ──────────────────────────────────────────────────────────────────
function buildUrl(path) {
  return CONFIG.ESP32_BASE_URL + path;
}

function now() {
  return new Date().toLocaleTimeString('en-GB', { hour: '2-digit', minute: '2-digit', second: '2-digit' });
}

function showToast(message, type = 'info', duration = 3000) {
  const container = document.getElementById('toast-container');
  const toast = document.createElement('div');
  toast.className = `toast ${type}`;
  const icon = type === 'success' ? '✓' : type === 'error' ? '✕' : 'ℹ';
  toast.innerHTML = `<span>${icon}</span><span>${message}</span>`;
  container.appendChild(toast);
  setTimeout(() => {
    toast.style.animation = 'toast-out 0.3s ease forwards';
    setTimeout(() => toast.remove(), 300);
  }, duration);
}

function gasLevelLabel(val) {
  if (val < CONFIG.GAS_WARN_THRESHOLD) return { label: 'SAFE', cls: 'badge-safe' };
  if (val < CONFIG.GAS_DANGER_THRESHOLD) return { label: 'WARNING', cls: 'badge-warning' };
  return { label: 'DANGER', cls: 'badge-danger' };
}

function updateSliderBackground(slider, value) {
  const pct = ((value - slider.min) / (slider.max - slider.min)) * 100;
  slider.style.background = `linear-gradient(90deg, var(--accent-blue) ${pct}%, rgba(255,255,255,0.08) ${pct}%)`;
}

// ─── UI Updaters ──────────────────────────────────────────────────────────────

function setConnectionState(online) {
  state.connected = online;
  if (online) {
    dom.connDot.className = 'connection-dot';
    dom.connLabel.textContent = 'Connected';
  } else {
    dom.connDot.className = 'connection-dot offline';
    dom.connLabel.textContent = 'Offline';
  }
}

function renderGas(value) {
  state.gasValue = value;
  dom.gasValue.textContent = value;

  const { label, cls } = gasLevelLabel(value);
  // Scale progress bar against 12-bit ADC max (4095)
  const pct = Math.min((value / CONFIG.GAS_ADC_MAX) * 100, 100);

  // Badge
  dom.gasBadge.textContent = label;
  dom.gasBadge.className = 'card-badge ' + cls;

  // Bar
  dom.gasBarFill.style.width = pct + '%';
  // ARIA
  if (dom.gasBarWrap) {
    dom.gasBarWrap.setAttribute('aria-valuenow', value);
    dom.gasBarWrap.setAttribute('aria-valuemax', CONFIG.GAS_ADC_MAX);
  }

  // Bar colour
  if (value >= CONFIG.GAS_DANGER_THRESHOLD) {
    dom.gasBarFill.style.background = 'linear-gradient(90deg, var(--accent-amber), var(--accent-red))';
  } else if (value >= CONFIG.GAS_WARN_THRESHOLD) {
    dom.gasBarFill.style.background = 'linear-gradient(90deg, var(--accent-cyan), var(--accent-amber))';
  } else {
    dom.gasBarFill.style.background = 'linear-gradient(90deg, var(--accent-blue), var(--accent-cyan))';
  }

  // Status bar
  dom.statGas.textContent = label;

  // Card alert state
  const gasCard = document.getElementById('gas-card');
  gasCard.classList.toggle('alert-active', value >= CONFIG.GAS_DANGER_THRESHOLD);
}

function renderFire(detected) {
  state.fireDetected = detected;
  if (detected) {
    dom.fireRing.classList.add('fire-detected');
    dom.fireEmoji.textContent = '🔥';
    dom.fireText.textContent = 'FIRE DETECTED';
    dom.fireText.classList.add('fire-detected');
    dom.fireBadge.textContent = 'DANGER';
    dom.fireBadge.className = 'card-badge badge-danger';
    document.getElementById('fire-card').classList.add('alert-active');
  } else {
    dom.fireRing.classList.remove('fire-detected');
    dom.fireEmoji.textContent = '🛡️';
    dom.fireText.textContent = 'NO FIRE — SAFE';
    dom.fireText.classList.remove('fire-detected');
    dom.fireBadge.textContent = 'SAFE';
    dom.fireBadge.className = 'card-badge badge-safe';
    document.getElementById('fire-card').classList.remove('alert-active');
  }
}

function renderAlertBanner(gas, fire) {
  if (fire || gas >= CONFIG.GAS_DANGER_THRESHOLD) {
    dom.alertBanner.className = 'alert-banner visible danger';
    const msg = fire ? '🔥 FIRE DETECTED! Evacuate immediately!'
      : `⚠️ DANGEROUS GAS LEVEL (${gas} ppm)! Ventilate the area!`;
    dom.alertMsg.textContent = msg;
  } else if (gas >= CONFIG.GAS_WARN_THRESHOLD) {
    dom.alertBanner.className = 'alert-banner visible warning';
    dom.alertMsg.textContent = `Gas level elevated (${gas} ppm). Monitor closely.`;
  } else {
    dom.alertBanner.className = 'alert-banner';
  }
}

function renderMode(mode) {
  state.mode = mode;

  if (mode === 'AUTO') {
    dom.btnAuto.className = 'mode-btn active-auto';
    dom.btnManual.className = 'mode-btn';
    dom.modeDescription.innerHTML = `<span>AUTO mode:</span> The system automatically controls the fan and alarm based on live sensor readings.`;
    dom.fanControlWrap.classList.add('disabled-overlay');
  } else {
    dom.btnAuto.className = 'mode-btn';
    dom.btnManual.className = 'mode-btn active-manual';
    dom.modeDescription.innerHTML = `<span>MANUAL mode:</span> You have full control — toggle the fan and adjust speed from the panel below.`;
    dom.fanControlWrap.classList.remove('disabled-overlay');
  }

  dom.statMode.textContent = mode;
}

function renderFanState(on, speed) {
  state.fanOn = on;
  state.fanSpeed = speed;

  dom.fanToggle.checked = on;

  if (on) {
    dom.fanSpinner.classList.add('spinning');
    dom.fanStateText.textContent = 'Fan ON';
    dom.fanSubText.textContent = `Running at ${speed}%`;
  } else {
    dom.fanSpinner.classList.remove('spinning');
    dom.fanStateText.textContent = 'Fan OFF';
    dom.fanSubText.textContent = 'Idle';
  }

  dom.fanSpeedSlider.value = speed;
  dom.speedNumber.textContent = speed;
  updateSliderBackground(dom.fanSpeedSlider, speed);
  dom.statFan.textContent = on ? `ON — ${speed}%` : 'OFF';
}

// ─── API Calls ────────────────────────────────────────────────────────────────

async function fetchData() {
  try {
    const res = await fetch(buildUrl('/data'), { signal: AbortSignal.timeout(3000) });
    if (!res.ok) throw new Error('HTTP ' + res.status);
    // Expected: { gas: int, fire: bool, mode: "AUTO"|"MANUAL", fanSpeed: 0-100 }
    const json = await res.json();
    setConnectionState(true);
    dom.lastUpdate.textContent = 'Updated ' + now();

    renderGas(json.gas ?? 0);
    renderFire(json.fire ?? false);
    renderAlertBanner(json.gas ?? 0, json.fire ?? false);

    // Sync mode and fan speed from ESP32 state (authoritative source of truth)
    if (json.mode && json.mode !== state.mode) renderMode(json.mode);
    const speed = json.fanSpeed ?? 0;
    renderFanState(speed > 0, speed);

  } catch (err) {
    setConnectionState(false);
    dom.lastUpdate.textContent = 'Failed at ' + now();
    console.warn('[fetchData] error:', err.message);
  }
}

async function sendFanCommand(on, speed) {
  try {
    // Optimistic UI: update immediately to feel responsive
    const oldOn = state.fanOn;
    const oldSpeed = state.fanSpeed;
    renderFanState(on, speed);

    const res = await fetch(buildUrl('/fan'), {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ state: on ? 'on' : 'off', speed }),
      signal: AbortSignal.timeout(3000)
    });
    if (!res.ok) throw new Error('HTTP ' + res.status);
    const json = await res.json();
    showToast(`Fan ${on ? 'ON' : 'OFF'} at ${speed}%`, 'success');
    /* Final sync with confirmed state from ESP32 */
    renderFanState(json.state === 'on', json.speed ?? speed);
  } catch (err) {
    showToast('Fan command failed — check connection', 'error');
    console.warn('[sendFanCommand] error:', err.message);
    // Revert on failure
    renderFanState(state.fanOn, state.fanSpeed);
  }
}

async function sendModeCommand(mode) {
  try {
    // Firmware reads the "val" key from the JSON body
    const res = await fetch(buildUrl('/mode'), {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ val: mode }),
      signal: AbortSignal.timeout(3000)
    });
    if (!res.ok) throw new Error('HTTP ' + res.status);
    const json = await res.json();
    showToast(`Switched to ${json.mode} mode`, 'success');
    renderMode(json.mode);
  } catch (err) {
    showToast('Mode switch failed — check connection', 'error');
    console.warn('[sendModeCommand] error:', err.message);
  }
}

// ─── Event Listeners ──────────────────────────────────────────────────────────

function attachEvents() {

  /* Mode buttons */
  dom.btnAuto.addEventListener('click', () => {
    if (state.mode !== 'AUTO') sendModeCommand('AUTO');
  });

  dom.btnManual.addEventListener('click', () => {
    if (state.mode !== 'MANUAL') sendModeCommand('MANUAL');
  });

  /* Fan ON/OFF toggle */
  dom.fanToggle.addEventListener('change', () => {
    if (state.mode !== 'MANUAL') {
      dom.fanToggle.checked = state.fanOn; // revert
      showToast('Switch to MANUAL mode to control the fan', 'info');
      return;
    }
    sendFanCommand(dom.fanToggle.checked, state.fanSpeed);
  });

  /* Fan speed slider — update display live, send on release */
  dom.fanSpeedSlider.addEventListener('input', (e) => {
    const val = parseInt(e.target.value, 10);
    dom.speedNumber.textContent = val;
    updateSliderBackground(e.target, val);
    if (state.fanOn) dom.fanSubText.textContent = `Running at ${val}%`;
    dom.statFan.textContent = state.fanOn ? `ON — ${val}%` : 'OFF';
  });

  dom.fanSpeedSlider.addEventListener('change', (e) => {
    if (state.mode !== 'MANUAL') {
      showToast('Switch to MANUAL mode to adjust speed', 'info');
      dom.fanSpeedSlider.value = state.fanSpeed;
      updateSliderBackground(dom.fanSpeedSlider, state.fanSpeed);
      return;
    }
    const val = parseInt(e.target.value, 10);
    state.fanSpeed = val;
    sendFanCommand(state.fanOn, val);
  });
}

// ─── Polling ──────────────────────────────────────────────────────────────────

function startPolling() {
  fetchData(); // immediate first fetch
  state.pollTimer = setInterval(fetchData, CONFIG.POLL_INTERVAL_MS);
}

// ─── Demo Mode (no ESP32 connected) ──────────────────────────────────────────
// Simulates sensor data so the UI can be tested in the browser.
// Remove or comment out this block when connecting to a real ESP32.

(function injectDemoMode() {
  // Demo mode simulates ESP32 responses for browser-only testing.
  // Set CONFIG.ESP32_BASE_URL to a real IP to disable demo interception.
  let demoGas = 120;
  let demoFire = false;
  let demoMode = 'AUTO';
  let demoFanSpeed = 0;

  const origFetch = window.fetch.bind(window);

  window.fetch = async function (url, opts) {
    const path = typeof url === 'string' ? url : url.toString();

    // Only intercept when no real ESP32 URL is configured
    if (CONFIG.ESP32_BASE_URL !== '') return origFetch(url, opts);

    if (path === '/data') {
      // Simulate slowly rising gas (12-bit ADC scale 0-4095)
      demoGas = Math.min(4095, demoGas + Math.floor(Math.random() * 80 - 20));
      if (demoGas < 0) demoGas = 0;
      demoFire = demoGas > 2500 && Math.random() > 0.6;
      // Auto mode drives fan speed
      if (demoMode === 'AUTO') {
        if (demoFire || demoGas > CONFIG.GAS_DANGER_THRESHOLD) demoFanSpeed = 100;
        else if (demoGas > CONFIG.GAS_WARN_THRESHOLD) demoFanSpeed = 50;
        else demoFanSpeed = 0;
      }
      return new Response(
        JSON.stringify({ gas: demoGas, fire: demoFire, mode: demoMode, fanSpeed: demoFanSpeed }),
        { status: 200, headers: { 'Content-Type': 'application/json' } }
      );
    }

    if (path === '/fan') {
      const body = JSON.parse(opts?.body ?? '{}');
      demoFanSpeed = body.state === 'on' ? (body.speed ?? 0) : 0;
      return new Response(
        JSON.stringify({ state: body.state ?? 'off', speed: demoFanSpeed }),
        { status: 200, headers: { 'Content-Type': 'application/json' } }
      );
    }

    if (path === '/mode') {
      const body = JSON.parse(opts?.body ?? '{}');
      // Firmware reads 'val' key; mirror that here
      demoMode = body.val ?? 'AUTO';
      return new Response(
        JSON.stringify({ status: 'success', mode: demoMode }),
        { status: 200, headers: { 'Content-Type': 'application/json' } }
      );
    }

    return origFetch(url, opts);
  };
})();

// ─── Init ─────────────────────────────────────────────────────────────────────

document.addEventListener('DOMContentLoaded', () => {
  attachEvents();
  // Set initial slider background
  updateSliderBackground(dom.fanSpeedSlider, 0);
  startPolling();
});
