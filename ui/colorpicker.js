// colorpicker.js  –  Custom HSV color picker
// Returns a DOM element. Calls onChange(hexString) on every change.
// No <input type="color"> used anywhere.

'use strict';

// ── HSV ↔ RGB / HEX helpers ──────────────────────────────────────────────────
function hsvToRgb(h, s, v) {
  h = h % 360;
  const c = v * s, x = c * (1 - Math.abs((h / 60) % 2 - 1)), m = v - c;
  let r, g, b;
  if      (h <  60) { r=c; g=x; b=0; }
  else if (h < 120) { r=x; g=c; b=0; }
  else if (h < 180) { r=0; g=c; b=x; }
  else if (h < 240) { r=0; g=x; b=c; }
  else if (h < 300) { r=x; g=0; b=c; }
  else              { r=c; g=0; b=x; }
  return [Math.round((r+m)*255), Math.round((g+m)*255), Math.round((b+m)*255)];
}

function rgbToHex(r, g, b) {
  return '#' + [r,g,b].map(n => n.toString(16).padStart(2,'0')).join('');
}

function hexToRgb(hex) {
  hex = hex.replace('#','');
  if (hex.length === 3) hex = hex.split('').map(c=>c+c).join('');
  const n = parseInt(hex, 16);
  return [(n>>16)&255, (n>>8)&255, n&255];
}

function rgbToHsv(r, g, b) {
  r/=255; g/=255; b/=255;
  const max=Math.max(r,g,b), min=Math.min(r,g,b), d=max-min;
  let h=0, s=max===0?0:d/max, v=max;
  if (d !== 0) {
    if      (max===r) h = ((g-b)/d + (g<b?6:0)) / 6;
    else if (max===g) h = ((b-r)/d + 2) / 6;
    else              h = ((r-g)/d + 4) / 6;
  }
  return [h*360, s, v];
}

// ── factory ───────────────────────────────────────────────────────────────────
function createColorPicker(initialHex, onChange) {
  // state
  let [h, s, v] = rgbToHsv(...hexToRgb(initialHex || '#ff0000'));

  // ── DOM structure ──
  const root = document.createElement('div');
  root.className = 'cp-root';

  // saturation / value canvas
  const canvasWrap = document.createElement('div');
  canvasWrap.className = 'cp-canvas-wrap';
  const canvas = document.createElement('canvas');
  canvas.className = 'cp-canvas';
  canvas.width  = 240;
  canvas.height = 160;
  const canvasThumb = document.createElement('div');
  canvasThumb.className = 'cp-canvas-thumb';
  canvasWrap.append(canvas, canvasThumb);

  // hue strip
  const hueWrap = document.createElement('div');
  hueWrap.className = 'cp-hue-wrap';
  const hueTrack = document.createElement('div');
  hueTrack.className = 'cp-hue-track';
  const hueThumb = document.createElement('div');
  hueThumb.className = 'cp-hue-thumb';
  hueTrack.appendChild(hueThumb);
  hueWrap.appendChild(hueTrack);

  // preview + hex input row
  const bottomRow = document.createElement('div');
  bottomRow.className = 'cp-bottom';

  const preview = document.createElement('div');
  preview.className = 'cp-preview';

  const hexWrap = document.createElement('div');
  hexWrap.className = 'cp-hex-wrap';
  const hexLabel = document.createElement('span');
  hexLabel.className = 'cp-hex-label';
  hexLabel.textContent = 'HEX';
  const hexInput = document.createElement('input');
  hexInput.className = 'cp-hex-input';
  hexInput.type = 'text';
  hexInput.maxLength = 7;
  hexInput.spellcheck = false;
  hexWrap.append(hexLabel, hexInput);

  bottomRow.append(preview, hexWrap);
  root.append(canvasWrap, hueWrap, bottomRow);

  // ── rendering ──
  function drawCanvas() {
    const ctx = canvas.getContext('2d');
    const w = canvas.width, ht = canvas.height;

    // hue base
    const hueColor = rgbToHex(...hsvToRgb(h, 1, 1));
    ctx.clearRect(0, 0, w, ht);

    // white → hue (left to right = saturation)
    const gradS = ctx.createLinearGradient(0, 0, w, 0);
    gradS.addColorStop(0, '#ffffff');
    gradS.addColorStop(1, hueColor);
    ctx.fillStyle = gradS;
    ctx.fillRect(0, 0, w, ht);

    // transparent → black (top to bottom = value)
    const gradV = ctx.createLinearGradient(0, 0, 0, ht);
    gradV.addColorStop(0, 'rgba(0,0,0,0)');
    gradV.addColorStop(1, 'rgba(0,0,0,1)');
    ctx.fillStyle = gradV;
    ctx.fillRect(0, 0, w, ht);
  }

  function positionCanvasThumb() {
    const w = canvas.offsetWidth  || canvas.width;
    const ht = canvas.offsetHeight || canvas.height;
    const x = s * w;
    const y = (1 - v) * ht;
    canvasThumb.style.left = x + 'px';
    canvasThumb.style.top  = y + 'px';
    // thumb color to stay visible on any bg
    const luma = 0.2126*(hsvToRgb(h,s,v)[0]/255) + 0.7152*(hsvToRgb(h,s,v)[1]/255) + 0.0722*(hsvToRgb(h,s,v)[2]/255);
    canvasThumb.style.borderColor = luma > 0.4 ? 'rgba(0,0,0,0.6)' : 'rgba(255,255,255,0.8)';
  }

  function positionHueThumb() {
    hueThumb.style.left = (h / 360 * 100) + '%';
  }

  function currentHex() {
    return rgbToHex(...hsvToRgb(h, s, v));
  }

  function updateAll(skipHex) {
    drawCanvas();
    positionCanvasThumb();
    positionHueThumb();
    const hex = currentHex();
    preview.style.background = hex;
    if (!skipHex) hexInput.value = hex;
    onChange(hex);
  }

  // ── canvas drag ──
  function canvasPosFromEvent(e) {
    const rect = canvas.getBoundingClientRect();
    const cx = e.touches ? e.touches[0].clientX : e.clientX;
    const cy = e.touches ? e.touches[0].clientY : e.clientY;
    s = Math.max(0, Math.min(1, (cx - rect.left) / rect.width));
    v = Math.max(0, Math.min(1, 1 - (cy - rect.top) / rect.height));
  }

  let draggingCanvas = false;
  canvasWrap.addEventListener('mousedown', e => {
    draggingCanvas = true;
    canvasPosFromEvent(e);
    updateAll();
    document.addEventListener('mousemove', onCanvasMove);
    document.addEventListener('mouseup',   onCanvasUp);
  });
  function onCanvasMove(e) { if (!draggingCanvas) return; canvasPosFromEvent(e); updateAll(); }
  function onCanvasUp()    { draggingCanvas = false; document.removeEventListener('mousemove', onCanvasMove); document.removeEventListener('mouseup', onCanvasUp); }

  // ── hue drag ──
  function hueFromEvent(e) {
    const rect = hueTrack.getBoundingClientRect();
    const cx = e.touches ? e.touches[0].clientX : e.clientX;
    h = Math.max(0, Math.min(360, ((cx - rect.left) / rect.width) * 360));
  }

  let draggingHue = false;
  hueTrack.addEventListener('mousedown', e => {
    draggingHue = true;
    hueFromEvent(e);
    updateAll();
    document.addEventListener('mousemove', onHueMove);
    document.addEventListener('mouseup',   onHueUp);
  });
  function onHueMove(e) { if (!draggingHue) return; hueFromEvent(e); updateAll(); }
  function onHueUp()    { draggingHue = false; document.removeEventListener('mousemove', onHueMove); document.removeEventListener('mouseup', onHueUp); }

  // ── hex input ──
  hexInput.addEventListener('input', () => {
    let val = hexInput.value.trim();
    if (!val.startsWith('#')) val = '#' + val;
    if (/^#[0-9a-fA-F]{6}$/.test(val)) {
      [h, s, v] = rgbToHsv(...hexToRgb(val));
      updateAll(true);
    }
  });
  hexInput.addEventListener('keydown', e => e.stopPropagation()); // don't let keybind capture eat typing

  // also allow clicking hex label to focus input
  hexLabel.addEventListener('click', () => hexInput.focus());

  // ── wheel on hue ──
  hueTrack.addEventListener('wheel', e => {
    e.preventDefault();
    h = Math.max(0, Math.min(360, h + (e.deltaY < 0 ? 2 : -2)));
    updateAll();
  }, { passive: false });

  // ── init ──
  // use rAF so canvas has layout dimensions
  requestAnimationFrame(() => {
    updateAll();
  });

  return root;
}

window.createColorPicker = createColorPicker;
