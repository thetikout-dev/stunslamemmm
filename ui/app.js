// app.js  –  iWaitX Mod
'use strict';

// ─── smooth app entry ────────────────────────────────────────────────────────
document.body.style.opacity = '0';
document.body.style.transition = 'opacity 0.4s cubic-bezier(0.4,0,0.2,1)';
window.addEventListener('load', () => requestAnimationFrame(() => {
  document.body.style.opacity = '1';
}));

// ─── THEMES ──────────────────────────────────────────────────────────────────
const THEMES = [
  { id: 'iwaitx',  name: 'iWaitX',      desc: 'Signature violet',  descPl: 'Signature violet',     accent: '#7c6cff', accentRgb: '124,108,255', swatches: ['#12102a','#7c6cff','#22d3ee'] },
  { id: 'gold',    name: 'Gold',        desc: 'Golden macro',      descPl: 'Złote makro',          accent: '#f5a623', accentRgb: '245,166,35',  swatches: ['#1a1508','#f5a623','#2a1e00'] },
  { id: 'dark',    name: 'Dark',        desc: 'Classic dark',      descPl: 'Klasyczna czerń',      accent: '#e8572a', accentRgb: '232,87,42',   swatches: ['#1a1a1e','#e8572a','#2a2a30'] },
  { id: 'purple',  name: 'Purple',      desc: 'Royal violet',      descPl: 'Królewski fiolet',     accent: '#9b5de5', accentRgb: '155,93,229',  swatches: ['#1a1a22','#9b5de5','#2a1a3a'] },
  { id: 'blue',    name: 'Blue',        desc: 'Premium cyan',      descPl: 'Cyjan premium',        accent: '#00b4d8', accentRgb: '0,180,216',   swatches: ['#0d1a2a','#00b4d8','#0a1e30'] },
  { id: 'green',   name: 'Green',       desc: 'Matrix emerald',    descPl: 'Szmaragd matrix',      accent: '#00c853', accentRgb: '0,200,83',   swatches: ['#0a1a0e','#00c853','#0a2010'] },
  { id: 'pink',    name: 'Pink',        desc: 'Hot magenta',       descPl: 'Gorąca magenta',       accent: '#f72585', accentRgb: '247,37,133',  swatches: ['#1a0a16','#f72585','#2a0a20'] },
  { id: 'orange',  name: 'Orange',      desc: 'Warm amber',        descPl: 'Ciepły bursztyn',      accent: '#ff7c1f', accentRgb: '255,124,31',  swatches: ['#1a1208','#ff7c1f','#2a1800'] },
  { id: 'dracula', name: 'Dracula',     desc: 'Legendary vampire', descPl: 'Legendarny wampir',    accent: '#bd93f9', accentRgb: '189,147,249', swatches: ['#282a36','#bd93f9','#44475a'] },
  { id: 'red',     name: 'Crimson',     desc: 'Deep red',          descPl: 'Głęboka czerwień',     accent: '#e53935', accentRgb: '229,57,53',   swatches: ['#1a0a0a','#e53935','#2a1010'] },
  { id: 'teal',    name: 'Teal',        desc: 'Ocean vibes',       descPl: 'Oceaniczny klimat',    accent: '#00bfa5', accentRgb: '0,191,165',   swatches: ['#08181a','#00bfa5','#0a2020'] },
  { id: 'rose',    name: 'Rose',        desc: 'Soft rose gold',    descPl: 'Delikatne różowe złoto', accent: '#f06292', accentRgb: '240,98,146', swatches: ['#1a0e12','#f06292','#2a1018'] },
  { id: 'ice',     name: 'Ice',         desc: 'Arctic white',      descPl: 'Arktyczna biel',       accent: '#80d8ff', accentRgb: '128,216,255', swatches: ['#0a1220','#80d8ff','#0a1830'] },
  { id: 'lime',    name: 'Lime',        desc: 'Acid green',        descPl: 'Kwasowa zieleń',       accent: '#c6ff00', accentRgb: '198,255,0',   swatches: ['#111a00','#c6ff00','#182200'] },
  { id: 'white',   name: 'White',       desc: 'Clean minimal',     descPl: 'Czysty minimalizm',    accent: '#e8e8ec', accentRgb: '232,232,236', swatches: ['#1a1a1e','#e8e8ec','#2a2a30'] },
];

// design v2: switch everyone to the new signature theme once (they can still pick any other)
try { if (localStorage.getItem('gm_design') !== '2') { localStorage.setItem('gm_theme', 'iwaitx'); localStorage.setItem('gm_design', '2'); } } catch {}
let activeThemeId = localStorage.getItem('gm_theme') || 'iwaitx';
let activeFontId = localStorage.getItem('gm_font') || 'inter';

function applyFont(id) {
  activeFontId = id === 'minecraft' ? 'minecraft' : 'inter';
  document.documentElement.classList.toggle('font-minecraft', activeFontId === 'minecraft');
  localStorage.setItem('gm_font', activeFontId);
  document.querySelectorAll('.font-option[data-font]').forEach(option =>
    option.classList.toggle('active', option.dataset.font === activeFontId));
}

function applyTheme(id) {
  const t = THEMES.find(x => x.id === id) || THEMES[0];
  activeThemeId = t.id;
  const r = document.documentElement;
  r.style.setProperty('--accent',     t.accent);
  r.style.setProperty('--accent-rgb', t.accentRgb);
  r.style.setProperty('--accent-dim', `rgba(${t.accentRgb},0.22)`);
  r.style.setProperty('--accent-glow',`rgba(${t.accentRgb},0.1)`);
  localStorage.setItem('gm_theme', id);
  document.querySelectorAll('.theme-card').forEach(c =>
    c.classList.toggle('active', c.dataset.theme === id));
}

// ─── I18N (Polski / English) ─────────────────────────────────────────────
// Module/theme NAMES stay English in both languages (shared identifiers).
// Everything else goes through t(). Static HTML uses data-i18n attributes.
const I18N = {
en: {
  'nav.categories': 'CATEGORIES', 'nav.other': 'OTHER',
  'nav.crystal': 'Crystal', 'nav.sword': 'Sword', 'nav.mace': 'Mace',
  'nav.modern': 'Modern', 'nav.cart': 'Cart', 'nav.settings': 'Settings',
  'nav.creator': 'Creator',
  'page.creator.title': 'Creator', 'page.creator.desc': 'Build your own macros from blocks. Up to 20 macros, 24 blocks each.',
  'creator.new': '+ New macro', 'creator.newTitle': 'New macro', 'creator.renameTitle': 'Rename macro',
  'creator.limit': 'Maximum 20 custom macros.',
  'creator.steplimit': 'Maximum 24 blocks per macro.',
  'creator.deleteAsk': 'Delete "{name}"?',
  'creator.trigger': 'Trigger',
  'creator.empty': 'No macros yet — hit "+ New macro" to build your first one.',
  'creator.add_key': '+ Key', 'creator.add_lclick': '+ L-Click', 'creator.add_rclick': '+ R-Click', 'creator.add_delay': '+ Delay',
  'creator.t_key': 'Key', 'creator.t_lclick': 'Left click', 'creator.t_rclick': 'Right click', 'creator.t_delay': 'Delay',
  'status.online': 'Online',
  'page.crystal.title': 'Crystal', 'page.crystal.desc': 'End-crystal PvP modules.',
  'page.sword.title': 'Sword', 'page.sword.desc': 'Sword PvP modules.',
  'page.mace.title': 'Mace', 'page.mace.desc': 'Mace PvP modules.',
  'page.modern.title': 'Modern', 'page.modern.desc': 'Modern PvP modules.',
  'page.cart.title': 'Cart', 'page.cart.desc': 'Minecart PvP modules.',
  'page.settings.title': 'Settings', 'page.settings.desc': 'Themes, profiles, and preferences.',
  'sec.language': 'LANGUAGE', 'sec.theme': 'THEME', 'sec.font': 'FONT',
  'sec.general': 'GENERAL', 'sec.profiles': 'PROFILES',
  'sec.humanize': 'HUMANIZE',
  'set.humanize.title': 'Humanize clicks',
  'set.humanize.desc': 'Randomizes click holds everywhere and adds small gaps in spam loops. One-shot combos stay exact.',
  'set.press.title': 'Press delay (ms)', 'set.press.desc': 'Random hold time per click, min – max.',
  'set.release.title': 'Release delay (ms)', 'set.release.desc': 'Random extra gap after spam clicks, min – max.',
  'sec.background': 'BACKGROUND',
  'bg.theme': 'Theme glow', 'bg.solid': 'Color', 'bg.gradient': 'Gradient', 'bg.image': 'Image',
  'bg.color.title': 'Background color', 'bg.color.desc': 'Flat color behind the whole app.',
  'bg.gradA.title': 'First color', 'bg.gradB.title': 'Second color', 'bg.angle.title': 'Angle',
  'bg.image.title': 'Image', 'bg.image.desc': 'JPG, PNG or GIF (animated OK), stored locally in the app.',
  'bg.choose': 'Choose', 'bg.remove': 'Remove', 'bg.blur.title': 'Blur', 'bg.dim.title': 'Dim',
  'bg.badfile': 'Please choose an image file.', 'bg.toolarge': 'That image is too large to store.',
  'bg.badload': 'Could not load that image.',
  'lang.pl.desc': 'Full Polish', 'lang.en.desc': 'Full English',
  'font.inter.desc': 'Current app font',
  'set.streamproof.title': 'Streamproof',
  'set.streamproof.desc': 'Hide the window from all screen capture, OBS, screenshots and recordings.',
  'set.mconly.title': 'Only in Minecraft',
  'set.mconly.desc': 'Macros only work when a Minecraft window is active (title contains "Minecraft" or GLFW class).',
  'set.chatpause.title': 'Chat pause',
  'set.chatpause.desc': 'Pause all macros when chat opens. The chat key still works normally in Minecraft.',
  'set.panickey.title': 'Panic key',
  'set.panickey.desc': 'One press kills all macros instantly. Press again to turn them back on.',
  'set.openkey.title': 'Open key',
  'set.openkey.desc': 'Default key to show and hide the client. You can change it to anything you want.',
  'set.logs.title': 'Logs',
  'set.logs.desc': 'Open a debug console window with technical info: triggered macros, executed sequence steps and timings.',
  'set.discord.title': 'Discord account (optional)',
  'set.discord.desc': 'Link your Discord account to display your avatar and name. Completely optional, all macros work without it.',
  'discord.link': 'Link Discord', 'discord.waiting': 'Waiting for Discord…',
  'discord.linked': 'Discord linked', 'discord.connectedAs': 'Connected as {name}.',
  'discord.fallbackName': 'Discord user',
  'btn.new': '+ New', 'btn.save': 'Save', 'btn.delete': 'Delete',
  'profiles.saved': 'Saved!', 'profiles.newTitle': 'New Profile',
  'profiles.newPh': 'Enter profile name…',
  'profiles.exists': 'A profile with that name already exists.',
  'profiles.noDelete': "Can't delete the Default profile.",
  'profiles.deleteAsk': 'Delete "{name}"?',
  'modal.ok': 'OK', 'modal.yes': 'Yes', 'modal.cancel': 'Cancel', 'modal.create': 'Create',
  'cap.title': 'Press any key or mouse button…', 'cap.hint': 'Esc clears (None)',
  'cap.unsupported': 'That key is not supported — try another (Esc cancels)',
  'cap.lpm': 'LPM cannot be a macro trigger — pick another key (Esc cancels)',
},
pl: {
  'nav.categories': 'KATEGORIE', 'nav.other': 'INNE',
  'nav.crystal': 'Kryształ', 'nav.sword': 'Miecz', 'nav.mace': 'Buława',
  'nav.modern': 'Nowoczesny', 'nav.cart': 'Wózek', 'nav.settings': 'Ustawienia',
  'nav.creator': 'Kreator',
  'page.creator.title': 'Kreator', 'page.creator.desc': 'Zbuduj własne makra z klocków. Maks 20 makr, 24 klocki na makro.',
  'creator.new': '+ Nowe makro', 'creator.newTitle': 'Nowe makro', 'creator.renameTitle': 'Zmień nazwę',
  'creator.limit': 'Maksymalnie 20 własnych makr.',
  'creator.steplimit': 'Maksymalnie 24 klocki na makro.',
  'creator.deleteAsk': 'Usunąć "{name}"?',
  'creator.trigger': 'Trigger',
  'creator.empty': 'Brak makr — kliknij "+ Nowe makro" żeby zbudować pierwsze.',
  'creator.add_key': '+ Klawisz', 'creator.add_lclick': '+ LPM', 'creator.add_rclick': '+ PPM', 'creator.add_delay': '+ Pauza',
  'creator.t_key': 'Klawisz', 'creator.t_lclick': 'Lewy klik', 'creator.t_rclick': 'Prawy klik', 'creator.t_delay': 'Pauza',
  'status.online': 'Online',
  'page.crystal.title': 'Kryształ', 'page.crystal.desc': 'Moduły PvP na end kryształy.',
  'page.sword.title': 'Miecz', 'page.sword.desc': 'Moduły PvP na miecz.',
  'page.mace.title': 'Buława', 'page.mace.desc': 'Moduły PvP na buławę.',
  'page.modern.title': 'Nowoczesny', 'page.modern.desc': 'Nowoczesne moduły PvP.',
  'page.cart.title': 'Wózek', 'page.cart.desc': 'Moduły PvP na wózki.',
  'page.settings.title': 'Ustawienia', 'page.settings.desc': 'Język, motywy, profile i preferencje.',
  'sec.language': 'JĘZYK', 'sec.theme': 'MOTYW', 'sec.font': 'CZCIONKA',
  'sec.general': 'OGÓLNE', 'sec.profiles': 'PROFILE',
  'sec.humanize': 'HUMANIZACJA',
  'set.humanize.title': 'Ludzkie kliki',
  'set.humanize.desc': 'Losuje czas przytrzymania klików i dokłada małe przerwy w spamie. Szybkie combo bez zmian.',
  'set.press.title': 'Wciśnięcie (ms)', 'set.press.desc': 'Losowy czas trzymania klika, min – maks.',
  'set.release.title': 'Puszczenie (ms)', 'set.release.desc': 'Losowa przerwa po klikach spamujących, min – maks.',
  'sec.background': 'TŁO',
  'bg.theme': 'Poświata motywu', 'bg.solid': 'Kolor', 'bg.gradient': 'Gradient', 'bg.image': 'Obraz',
  'bg.color.title': 'Kolor tła', 'bg.color.desc': 'Jednolity kolor za aplikacją.',
  'bg.gradA.title': 'Pierwszy kolor', 'bg.gradB.title': 'Drugi kolor', 'bg.angle.title': 'Kąt',
  'bg.image.title': 'Obraz', 'bg.image.desc': 'JPG, PNG lub GIF (może być animowany), zapisywane lokalnie w aplikacji.',
  'bg.choose': 'Wybierz', 'bg.remove': 'Usuń', 'bg.blur.title': 'Rozmycie', 'bg.dim.title': 'Przyciemnienie',
  'bg.badfile': 'Wybierz plik obrazu.', 'bg.toolarge': 'Ten obraz jest za duży do zapisania.',
  'bg.badload': 'Nie udało się wczytać obrazu.',
  'lang.pl.desc': 'Pełny język polski', 'lang.en.desc': 'Pełny angielski',
  'font.inter.desc': 'Obecny font aplikacji',
  'set.streamproof.title': 'Streamproof',
  'set.streamproof.desc': 'Ukrywa okno przed przechwytywaniem ekranu, OBS, screenami i nagraniami.',
  'set.mconly.title': 'Tylko w Minecraft',
  'set.mconly.desc': 'Makra działają tylko gdy aktywne jest okno Minecraft (tytuł zawiera „Minecraft” lub klasa GLFW).',
  'set.chatpause.title': 'Pauza na czat',
  'set.chatpause.desc': 'Wstrzymuje makra po otwarciu czatu. Klawisz czatu działa w Minecrafcie normalnie.',
  'set.panickey.title': 'Panik',
  'set.panickey.desc': 'Jeden klik i wszystkie makra gasną. Kliknij znowu żeby je włączyć.',
  'set.openkey.title': 'Klawisz otwierania',
  'set.openkey.desc': 'Domyślny klawisz pokazywania i ukrywania clienta. Możesz go zmienić na jaki tylko chcesz.',
  'set.logs.title': 'Logi',
  'set.logs.desc': 'Otwiera konsolę debug z informacjami technicznymi: wywołane makra, kroki sekwencji i czasy.',
  'set.discord.title': 'Konto Discord (opcjonalnie)',
  'set.discord.desc': 'Połącz konto Discord, aby wyświetlać awatar i nick. W pełni opcjonalne, makra działają bez tego.',
  'discord.link': 'Połącz Discord', 'discord.waiting': 'Łączenie z Discord…',
  'discord.linked': 'Połączono', 'discord.connectedAs': 'Połączono jako {name}.',
  'discord.fallbackName': 'Użytkownik Discorda',
  'btn.new': '+ Nowy', 'btn.save': 'Zapisz', 'btn.delete': 'Usuń',
  'profiles.saved': 'Zapisano!', 'profiles.newTitle': 'Nowy profil',
  'profiles.newPh': 'Wpisz nazwę profilu…',
  'profiles.exists': 'Profil o tej nazwie już istnieje.',
  'profiles.noDelete': 'Nie można usunąć profilu Default.',
  'profiles.deleteAsk': 'Usunąć "{name}"?',
  'modal.ok': 'OK', 'modal.yes': 'Tak', 'modal.cancel': 'Anuluj', 'modal.create': 'Utwórz',
  'cap.title': 'Naciśnij klawisz lub przycisk myszy…', 'cap.hint': 'Esc czyści (None)',
  'cap.unsupported': 'Ten klawisz nie jest obsługiwany — spróbuj inny (Esc anuluje)',
  'cap.lpm': 'LPM nie może odpalać makra — wybierz inny klawisz (Esc anuluje)',
}
};

// English only (language switcher removed).
const lang = 'en';

function t(key) {
  const d = I18N[lang] || I18N.en;
  if (d[key] !== undefined) return d[key];
  if (I18N.en[key] !== undefined) return I18N.en[key];
  return key;
}

function applyI18nStatic() {
  document.documentElement.lang = lang;
  document.querySelectorAll('[data-i18n]').forEach(el => {
    el.textContent = t(el.dataset.i18n);
  });
}

let lastDiscordProfile = null;

function buildThemeGrid() {
  const grid = document.getElementById('theme-grid');
  grid.innerHTML = '';
  THEMES.forEach(t => {
    const card = document.createElement('div');
    card.className = 'theme-card' + (t.id === activeThemeId ? ' active' : '');
    card.dataset.theme = t.id;

    const sw = document.createElement('div');
    sw.className = 'theme-swatch';
    t.swatches.forEach(c => {
      const s = document.createElement('span');
      s.style.background = c;
      sw.appendChild(s);
    });

    const nm = document.createElement('div');
    nm.className = 'theme-name';
    nm.textContent = t.name;

    const ds = document.createElement('div');
    ds.className = 'theme-desc';
    ds.textContent = lang === 'pl' ? (t.descPl || t.desc) : t.desc;

    card.append(sw, nm, ds);
    card.addEventListener('click', () => applyTheme(t.id));
    grid.appendChild(card);
  });
}

// ─── CUSTOM MODAL ─────────────────────────────────────────────────────────────
// All dialogs go through this – no browser prompt/alert/confirm ever used.

let _modalResolve = null;

const _overlay  = document.getElementById('modal-overlay');
const _mTitle   = document.getElementById('modal-title');
const _mBody    = document.getElementById('modal-body');
const _mInput   = document.getElementById('modal-input');
const _mOk      = document.getElementById('modal-ok');
const _mCancel  = document.getElementById('modal-cancel');

function _modalClose(value) {
  if (!_modalResolve) return;
  const resolve = _modalResolve;
  _modalResolve = null; // resolve exactly once, even if animationend never fires
  _overlay.classList.add('closing');
  let done = false;
  const finish = () => {
    if (done) return;
    done = true;
    _overlay.classList.remove('open', 'closing');
    resolve(value);
  };
  _overlay.addEventListener('animationend', finish, { once: true });
  setTimeout(finish, 300); // hard fallback: a missing animation must never wedge the modal
}

_mOk.addEventListener('click', () => _modalClose(_mInput.style.display !== 'none' ? _mInput.value.trim() : true));
_mCancel.addEventListener('click', () => _modalClose(null));

document.addEventListener('keydown', e => {
  if (!_overlay.classList.contains('open')) return;
  if (e.key === 'Enter' && document.activeElement !== _mCancel) {
    e.preventDefault();
    _mOk.click();
  }
  if (e.key === 'Escape') {
    e.preventDefault();
    _mCancel.click();
  }
});

function showModal({ title = '', body = '', showInput = false, placeholder = '', okText = 'OK', cancelText = '' }) {
  return new Promise(resolve => {
    _modalResolve = resolve;

    _mTitle.textContent  = title;
    _mBody.textContent   = body;
    _mBody.style.display = body ? '' : 'none';

    _mInput.style.display       = showInput ? '' : 'none';
    _mInput.value               = '';
    _mInput.placeholder         = placeholder;

    _mOk.textContent            = okText;
    _mCancel.style.display      = cancelText ? '' : 'none';
    _mCancel.textContent        = cancelText;

    _overlay.classList.remove('closing');
    _overlay.classList.add('open');

    if (showInput) setTimeout(() => _mInput.focus(), 60);
  });
}

const uiAlert   = (msg) => showModal({ title: msg, okText: t('modal.ok') });
const uiConfirm = (msg) => showModal({ title: msg, okText: t('modal.yes'), cancelText: t('modal.cancel') });
const uiPrompt  = (title, ph) => showModal({ title, showInput: true, placeholder: ph, okText: t('modal.create'), cancelText: t('modal.cancel') });

// ─── PROFILES ────────────────────────────────────────────────────────────────
const PROF_KEY   = 'gm_profiles';
const ACTIVE_KEY = 'gm_active_profile';

const loadAllProfiles = () => { try { return JSON.parse(localStorage.getItem(PROF_KEY)) || {}; } catch { return {}; } };
const saveAllProfiles = p  => localStorage.setItem(PROF_KEY, JSON.stringify(p));

let profiles      = loadAllProfiles();
let activeProfile = localStorage.getItem(ACTIVE_KEY) || 'Default';

if (!profiles['Default']) { profiles['Default'] = { modules: {} }; saveAllProfiles(profiles); }
if (!profiles[activeProfile]) activeProfile = 'Default';

function renderProfiles() {
  const list = document.getElementById('profiles-list');
  list.innerHTML = '';
  Object.keys(profiles).forEach(name => {
    const row = document.createElement('div');
    row.className = 'profile-row' + (name === activeProfile ? ' active' : '');
    row.textContent = name;
    row.addEventListener('click', () => applyProfile(name));
    list.appendChild(row);
  });
}

function applyProfile(name) {
  if (!profiles[name]) return;
  activeProfile = name;
  localStorage.setItem(ACTIVE_KEY, name);
  const saved = profiles[name].modules || {};
  Object.entries(moduleData).forEach(([cat, mods]) => {
    (saved[cat] || []).forEach(s => {
      const mod = mods.find(m => m.name === s.name);
      if (!mod) return;
      mod.enabled = s.enabled;
      if (s.settings) Object.entries(s.settings).forEach(([k, v]) => {
        const c = mod.controls.find(x => x.key === k);
        if (!c) return;
        // heal garbage binds saved by older versions (unmappable chars)
        if (c.type === 'bind' && v && v !== 'None' && !isSupportedBind(v)) v = 'None';
        c.value = v;
      });
    });
  });
  rebuildAllGrids();
  renderProfiles();
  pushStateToHost();
}

function pushStateToHost() {
  if (!window.chrome?.webview) return;
  Object.entries(moduleData).forEach(([, mods]) => {
    mods.forEach(mod => {
      window.chrome.webview.postMessage(`en:${mod.id}:${mod.enabled ? '1' : '0'}`);
      mod.controls.forEach(c => {
        let v = c.value;
        if (c.type === 'bind')   v = c.value || 'None';
        if (c.type === 'toggle') v = c.value ? '1' : '0';
        window.chrome.webview.postMessage(`set:${mod.id}:${c.key}:${v}`);
      });
    });
  });
}

function saveCurrentProfile() {
  if (!profiles[activeProfile]) profiles[activeProfile] = { modules: {} };
  const snap = {};
  Object.entries(moduleData).forEach(([cat, mods]) => {
    snap[cat] = mods.map(mod => ({
      name: mod.name, enabled: mod.enabled,
      settings: Object.fromEntries(mod.controls.map(c => [c.key, c.value]))
    }));
  });
  profiles[activeProfile].modules = snap;
  saveAllProfiles(profiles);
  pushStateToHost();
}

function flashBtn(btn, text) {
  const orig = btn.textContent;
  btn.textContent = text;
  setTimeout(() => btn.textContent = orig, 1400);
}

document.getElementById('btn-save-profile').addEventListener('click', () => {
  saveCurrentProfile();
  flashBtn(document.getElementById('btn-save-profile'), t('profiles.saved'));
});

document.getElementById('btn-new-profile').addEventListener('click', async () => {
  const name = await uiPrompt(t('profiles.newTitle'), t('profiles.newPh'));
  if (!name) return;
  if (profiles[name]) { await uiAlert(t('profiles.exists')); return; }
  profiles[name] = { modules: {} };
  saveAllProfiles(profiles);
  applyProfile(name);
});

document.getElementById('btn-delete-profile').addEventListener('click', async () => {
  if (activeProfile === 'Default') { await uiAlert(t('profiles.noDelete')); return; }
  const ok = await uiConfirm(t('profiles.deleteAsk').replace('{name}', activeProfile));
  if (!ok) return;
  delete profiles[activeProfile];
  saveAllProfiles(profiles);
  applyProfile('Default');
});

// ─── MODULE DATA ────────────────────────────────────────────────────────────────
// `id` + `key` map 1:1 to the C++ bridge protocol (`en:` / `set:`).
const moduleData = {
  crystal: [
    {
      id: 'single_anchor', name: 'Single Anchor', abbr: 'SA',
      desc: 'Drops the anchor, charges it with glowstone and blows it up — one key, full combo',
      descPl: 'Stawia anchor, ładuje go glowstone i od razu odpala — jeden klawisz i cała seria',
      enabled: true,
      controls: [
        { type: 'bind',   key: 'anchor',  label: 'Anchor',    value: 'None' },
        { type: 'bind',   key: 'glow',    label: 'Glowstone', value: 'None' },
        { type: 'bind',   key: 'explode', label: 'Explode', labelPl: 'Wybuch',   value: 'None' },
        { type: 'bind',   key: 'start',   label: 'Start',     value: 'None' },
        { type: 'delay',  key: 'delay',   label: 'Delay', labelPl: 'Opóźnienie',     value: 50,  unit: 'ms' },
      ]
    },
    {
      id: 'autohitcrystal', name: 'AutoHitCrystal', abbr: 'AHC',
      desc: 'Places obsidian once, then while held spams right-click to place and left-click to break — each at its own CPS.',
      descPl: 'Raz stawia obsydian, a potem dopóki trzymasz spamuje prawym stawianie i lewym zbijanie — każdy z własnym CPS.',
      enabled: true,
      controls: [
        { type: 'bind',   key: 'key',      label: 'Hold key', value: 'None' },
        { type: 'bind',   key: 'obsidian', label: 'Obsidian', value: '2' },
        { type: 'bind',   key: 'crystal',  label: 'Crystal',  value: '3' },
        { type: 'delay',  key: 'delay',    label: 'Delay', labelPl: 'Opóźnienie', value: 50, unit: 'ms' },
        { type: 'delay',  key: 'delay_max', label: 'Delay Max', labelPl: 'Opóźnienie Max', value: 62, unit: 'ms' },
      ]
    },
    {
      id: 'slowhitcrystal', name: 'Slow HitCrystal', abbr: 'SHC',
      desc: 'Same slots as HitCrystal but slower: re-swaps crystal every cycle and waits the full max delay.',
      descPl: 'Te same sloty co HitCrystal, ale wolniej: każdy cykl wraca na kryształ i czeka pełny max delay.',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',      label: 'Hold key', value: 'V' },
        { type: 'bind',   key: 'obsidian', label: 'Obsidian', value: '2' },
        { type: 'bind',   key: 'crystal',  label: 'Crystal',  value: '3' },
        { type: 'delay',  key: 'delay',    label: 'Delay', labelPl: 'Opóźnienie', value: 50, unit: 'ms' },
        { type: 'delay',  key: 'delay_max', label: 'Delay Max', labelPl: 'Opóźnienie Max', value: 62, unit: 'ms' },
      ]
    },
    {
      id: 'useandpray', name: 'OP HitCrystal', abbr: 'OPC',
      desc: 'Hold it down — calmly places the obsidian first, then spams crystals non-stop',
      descPl: 'Przytrzymaj — najpierw spokojnie stawia obsydian, a potem leci spam kryształami',
      enabled: false,
      controls: [
        { type: 'bind',  key: 'key',      label: 'Hold key', labelPl: 'Przytrzymaj', value: 'None' },
        { type: 'bind',  key: 'obsidian', label: 'Obsidian', labelPl: 'Obsydian', value: 'None' },
        { type: 'bind',  key: 'crystal',  label: 'Crystal', labelPl: 'Kryształ',  value: 'None' },
        { type: 'delay', key: 'swap',     label: 'Swap',     value: 50, unit: 'ms' },
        { type: 'delay', key: 'delay',    label: 'Spam',     value: 50, unit: 'ms' },
      ]
    },
    {
      id: 'autocrystal', name: 'AutoCrystal', abbr: 'AC',
      desc: 'Just hold — it places a crystal and hits it, over and over',
      descPl: 'Po prostu przytrzymaj — samo stawia kryształ i go zbija w kółko',
      enabled: false,
      controls: [
        { type: 'bind',  key: 'key',     label: 'Hold key', labelPl: 'Przytrzymaj',           value: 'None' },
        { type: 'bind',  key: 'crystal', label: 'Crystal (optional)', labelPl: 'Kryształ (opcjonalnie)', value: 'None' },
        { type: 'delay', key: 'delay',   label: 'Between clicks', labelPl: 'Między klikami',     value: 50, unit: 'ms' },
      ]
    },
    {
      id: 'fastexp', name: 'Fast EXP', abbr: 'EXP',
      desc: 'Holds right click for you at ~30 CPS — perfect for quick XP',
      descPl: 'Samo trzyma prawy przycisk, jakieś 30 CPS — idealne do szybkiego expienia',
      enabled: false,
      controls: [
        { type: 'bind', key: 'key', label: 'Keybind', labelPl: 'Klawisz', value: 'None' },
      ]
    },
    {
      id: 'hovertotem', name: 'HoverTotem', abbr: 'HT',
      desc: 'One press and the totem lands straight in your offhand',
      descPl: 'Jeden klik i totem ląduje od razu w drugiej ręce',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',     label: 'Keybind', labelPl: 'Klawisz', value: 'None' },
        { type: 'bind',   key: 'slot',    label: 'Slot',    value: 'None' },
        { type: 'bind',   key: 'offhand', label: 'Offhand', labelPl: 'Druga ręka', value: 'F' },
      ]
    },
    {
      id: 'offhandtotem', name: 'Offhand Hotbar Totem', abbr: 'OHT',
      desc: 'Taps the totem slot, then the swap-hands key — totem lands in offhand',
      descPl: 'Pyka slot totemu, potem klawisz zmiany rąk — totem ląduje w drugiej ręce',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',   label: 'Keybind', labelPl: 'Klawisz', value: 'None' },
        { type: 'bind',   key: 'totem', label: 'Totem Slot', labelPl: 'Slot totemu', value: '8' },
        { type: 'bind',   key: 'hands', label: 'Swap Hands', labelPl: 'Zmiana rąk', value: 'F' },
        { type: 'delay',  key: 'delay', label: 'Delay', labelPl: 'Opóźnienie', value: 50, unit: 'ms' },
        { type: 'delay',  key: 'delay_max', label: 'Delay Max', labelPl: 'Opóźnienie Max', value: 62, unit: 'ms' },
      ]
    },
    {
      id: 'double_anchor', name: 'Double Anchor', abbr: 'DA',
      desc: 'Two anchors in a row with a glowstone reload between them — way more damage',
      descPl: 'Dwa anchory pod rząd z doładowaniem glowstone pomiędzy — dużo większy damage',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',     label: 'Keybind', labelPl: 'Klawisz',  value: 'None' },
        { type: 'bind',   key: 'anchor',  label: 'Anchor',   value: 'None' },
        { type: 'bind',   key: 'glow',    label: 'Glowstone', value: 'None' },
        { type: 'bind',   key: 'explode', label: 'Explode', labelPl: 'Wybuch',  value: 'None' },
        { type: 'delay',  key: 'delay',   label: 'Delay', labelPl: 'Opóźnienie',    value: 50,  unit: 'ms' },
        { type: 'delay',  key: 'reload',  label: 'Reload', labelPl: 'Przeładowanie',   value: 50,  unit: 'ms' },
      ]
    },
    {
      id: 'anchor_dash', name: 'Anchor Dash', abbr: 'AD',
      desc: 'Full anchor combo on glowstone, then it throws a pearl so you get away clean',
      descPl: 'Pełna seria anchorem z glowstone, a na końcu samo rzuca perłę żebyś ładnie uciekł',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',     label: 'Keybind', labelPl: 'Klawisz',  value: 'None' },
        { type: 'bind',   key: 'anchor',  label: 'Anchor',   value: 'None' },
        { type: 'bind',   key: 'glow',    label: 'Glowstone', value: 'None' },
        { type: 'bind',   key: 'explode', label: 'Explode', labelPl: 'Wybuch',  value: 'None' },
        { type: 'bind',   key: 'pearl',   label: 'Pearl', labelPl: 'Perła',    value: 'None' },
        { type: 'delay',  key: 'delay',   label: 'Delay', labelPl: 'Opóźnienie',    value: 50,  unit: 'ms' },
      ]
    },
    {
      id: 'anchorpearl', name: 'Anchor Pearl', abbr: 'AP',
      desc: 'Places anchor, charges glowstone, then throws a pearl — one key escape combo',
      descPl: 'Stawia anchor, ładuje glowstone i rzuca perłę — cała ucieczka na jeden klawisz',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',    label: 'Keybind', labelPl: 'Klawisz', value: 'None' },
        { type: 'bind',   key: 'anchor', label: 'Anchor', value: '5' },
        { type: 'bind',   key: 'glow',   label: 'Glowstone', value: '6' },
        { type: 'bind',   key: 'pearl',  label: 'Pearl', labelPl: 'Perła', value: '8' },
        { type: 'delay',  key: 'delay',  label: 'Delay', labelPl: 'Opóźnienie', value: 50, unit: 'ms' },
        { type: 'delay',  key: 'delay_max', label: 'Delay Max', labelPl: 'Opóźnienie Max', value: 62, unit: 'ms' },
      ]
    },
    {
      id: 'safe_anchor', name: 'Safe Anchor', abbr: 'SFA',
      desc: 'Places anchor, charges it, then places the glowstone block — ends on totem, never explodes',
      descPl: 'Stawia anchor, ładuje go, potem stawia blok glowstone — koniec na totemie, nigdy nie wybucha',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',     label: 'Keybind', labelPl: 'Klawisz',  value: 'G' },
        { type: 'bind',   key: 'anchor',  label: 'Anchor',   value: 'Q' },
        { type: 'bind',   key: 'glow',    label: 'Glowstone', value: '5' },
        { type: 'bind',   key: 'totem',   label: 'Totem', labelPl: 'Totem',     value: 'MOUSE5' },
        { type: 'delay',  key: 'delay',   label: 'Delay', labelPl: 'Opóźnienie',       value: 75, unit: 'ms' },
        { type: 'delay',  key: 'delay_max', label: 'Delay Max', labelPl: 'Opóźnienie Max', value: 93, unit: 'ms' },
      ]
    },
    {
      id: 'crouch_safe_anchor', name: 'Crouch Safe Anchor', abbr: 'CSA',
      desc: 'Classic: place, charge, sneak-place glowstone, totem swap and detonate',
      descPl: 'Classic: stawia, ładuje, kuca + glowstone, totem i detonacja',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',     label: 'Keybind', labelPl: 'Klawisz',   value: 'None' },
        { type: 'bind',   key: 'anchor',  label: 'Anchor',    value: 'None' },
        { type: 'bind',   key: 'glow',    label: 'Glowstone', value: 'None' },
        { type: 'bind',   key: 'totem',   label: 'Totem', labelPl: 'Totem',     value: 'None' },
        { type: 'delay',  key: 'delay',   label: 'Tick delay', labelPl: 'Tick', value: 60, unit: 'ms' },
      ]
    },
    {
      id: 'inventory_totem', name: 'Inventory Totem', abbr: 'IT',
      desc: 'Notices you opening inventory and swaps to the totem slot a moment before',
      descPl: 'Wyczuwa że otwierasz EQ i chwilę wcześniej przełącza na slot z totemem',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'eq',     label: 'EQ bind', labelPl: 'Klawisz EQ',    value: 'None' },
        { type: 'bind',   key: 'totem',  label: 'Totem slot', labelPl: 'Slot totemu', value: 'None' },
        { type: 'delay',  key: 'delay',  label: 'Pre-swap (ms)', labelPl: 'Przed swapem', value: 10, unit: 'ms' },
      ]
    },
    {
      id: 'keypearl', name: 'KeyPearl', abbr: 'KP',
      desc: 'Swaps to the pearl slot, throws a pearl and swaps straight back',
      descPl: 'Przełącza na slot z perłą, rzuca perłę i od razu wraca',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',     label: 'Keybind', labelPl: 'Klawisz',       value: 'None' },
        { type: 'bind',   key: 'pearl',   label: 'Pearl Slot', labelPl: 'Slot perły',    value: 'None' },
        { type: 'bind',   key: 'return',  label: 'Return Slot', labelPl: 'Slot powrotu',   value: 'None' },
      ]
    },
  ],
  sword: [
    {
      id: 'autoshieldbreak', name: 'AutoShieldBreak', abbr: 'ASB',
      desc: 'Swaps to the axe, cracks the shield and swaps back before they even react',
      descPl: 'Przełącza na siekierę, zbija tarczę i wraca zanim oni w ogóle się ogarną',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',    label: 'Keybind', labelPl: 'Klawisz', value: 'None' },
        { type: 'bind',   key: 'axe',    label: 'Axe', labelPl: 'Siekiera',     value: 'None' },
        { type: 'bind',   key: 'return', label: 'Return', labelPl: 'Powrót',  value: 'None' },
        { type: 'delay',  key: 'delay',  label: 'Delay', labelPl: 'Opóźnienie',   value: 50,  unit: 'ms' },
      ]
    },
    {
      id: 'stunweb', name: 'Stun Web', abbr: 'SW',
      desc: 'Breaks the shield with the axe, then drops a cobweb right under their feet',
      descPl: 'Zbija tarczę siekierą i od razu rzuca pajęczynę prosto pod nogi',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',    label: 'Keybind', labelPl: 'Klawisz', value: 'None' },
        { type: 'bind',   key: 'axe',    label: 'Axe', labelPl: 'Siekiera',     value: 'None' },
        { type: 'bind',   key: 'web',    label: 'Web', labelPl: 'Pajęczyna',     value: 'None' },
        { type: 'bind',   key: 'return', label: 'Return', labelPl: 'Powrót',  value: 'None' },
        { type: 'delay',  key: 'delay',  label: 'Delay', labelPl: 'Opóźnienie',   value: 50,  unit: 'ms' },
      ]
    },
    {
      id: 'kbdisplace', name: 'KB Displace', abbr: 'KBD',
      desc: 'Quick 90° flick with a hit — they eat the knockback and you snap right back',
      descPl: 'Szybki obrót o 90° z biciem — oni jedzą knocka, a ty wracasz na miejsce',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',  label: 'Keybind', labelPl: 'Klawisz',  value: 'None' },
        { type: 'toggle', key: 'dir',  label: 'Right dir', labelPl: 'W prawo', value: false },
        { type: 'slider', key: 'sens', label: 'Sens (%)', labelPl: 'Czułość (%)',  value: 100, min: 1,   max: 200, step: 1 },
        { type: 'slider', key: 'hold', label: 'Hold (ms)', labelPl: 'Przytrzymanie', value: 120, min: 0,   max: 500, step: 1 },
      ]
    },
    {
      id: 'triggerbot', name: 'Triggerbot', abbr: 'TB',
      desc: 'Clicks for you when it spots the enemy color on the crosshair — put delays on 0 for the fastest hits',
      descPl: 'Samo klika jak zobaczy kolor wroga na celowniku — delaye daj na 0 to bije najszybciej',
      enabled: false,
      controls: [
        { type: 'toggle', key: 'critonly',   label: 'Blue only', labelPl: 'Tylko niebieski',    value: false },
        { type: 'toggle', key: 'both',       label: 'Both colors', labelPl: 'Oba kolory',  value: false },
        { type: 'toggle', key: 'fullcharge', label: 'Full charge', labelPl: 'Pełne ładowanie',  value: true },
        { type: 'toggle', key: 'wtap', label: 'W-tap', labelPl: 'W-tap', value: false },
        { type: 'toggle', key: 'stap', label: 'S-tap', labelPl: 'S-tap', value: false },
        { type: 'slider', key: 'tolerance',  label: 'Tolerance', labelPl: 'Tolerancja',    value: 20,  min: 0,   max: 100,  step: 1 },
        { type: 'slider', key: 'stable',  label: 'Stability (ms)', labelPl: 'Stabilnosc',    value: 25,  min: 0,   max: 200,  step: 1 },
        { type: 'slider', key: 'cooldown',   label: 'Cooldown (ms)', labelPl: 'Cooldown', value: 500, min: 100, max: 1000, step: 1 },
        { type: 'slider', key: 'critdelay',  label: 'Crit delay (ms)', labelPl: 'Kryt', value: 0, min: 0,  max: 500, step: 1 },
        { type: 'slider', key: 'bothdelay',  label: 'Both delay (ms)', labelPl: 'Oba', value: 0, min: 0,  max: 500, step: 1 },
        { type: 'slider', key: 'charge',     label: 'Full charge (ms)', labelPl: 'Ładowanie', value: 625, min: 100, max: 1000, step: 1 },
        { type: 'slider', key: 'taptime', label: 'Tap time (ms)', labelPl: 'Tap (ms)', value: 80, min: 20, max: 300, step: 1 },
        { type: 'color',  key: 'color',     label: 'Red color', labelPl: 'Kolor czerwony', value: '#ff3333' },
        { type: 'color',  key: 'critcolor', label: 'Blue color', labelPl: 'Kolor niebieski',   value: '#0082ff' },
      ]
    },
    {
      id: 'sprint', name: 'Sprint', abbr: 'SPR',
      desc: 'Hold the key and it holds sprint for you — release to stop',
      descPl: 'Przytrzymaj klawisz, a sprint trzyma się sam — puszczasz i staje',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',    label: 'Hold key', labelPl: 'Przytrzymaj', value: 'None' },
        { type: 'bind',   key: 'sprint', label: 'Sprint Key', labelPl: 'Klawisz sprintu', value: 'CTRL' },
      ]
    },
    {
      id: 'wtap', name: 'W Tap', abbr: 'WT',
      desc: 'One tap releases forward for a moment and presses it again — sprint reset',
      descPl: 'Jeden tap puszcza ruch na chwilę i wciska z powrotem — reset sprintu',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',     label: 'Keybind', labelPl: 'Klawisz', value: 'None' },
        { type: 'bind',   key: 'forward', label: 'Forward Key', labelPl: 'Klawisz ruchu', value: 'W' },
        { type: 'delay',  key: 'delay',   label: 'Delay', labelPl: 'Opóźnienie', value: 40, unit: 'ms' },
        { type: 'delay',  key: 'delay_max', label: 'Delay Max', labelPl: 'Opóźnienie Max', value: 52, unit: 'ms' },
      ]
    },
  ],
  mace: [
    {
      id: 'autopearlcatch', name: 'AutoPearlCatch', abbr: 'APC',
      desc: 'Throws the pearl and pops a wind charge under you to catch it mid-air',
      descPl: 'Rzuca perłę i podpala wind charge pod tobą żeby ją złapać w locie',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',    label: 'Keybind', labelPl: 'Klawisz', value: 'None' },
        { type: 'bind',   key: 'pearl',  label: 'Pearl', labelPl: 'Perła',   value: 'None' },
        { type: 'bind',   key: 'wind',   label: 'Wind',    value: 'None' },
        { type: 'bind',   key: 'return', label: 'Return', labelPl: 'Powrót',  value: 'None' },
        { type: 'delay',  key: 'delay',  label: 'Delay', labelPl: 'Opóźnienie',   value: 50,  unit: 'ms' },
      ]
    },
    {
      id: 'stunslam', name: 'Stun Slam', abbr: 'SS',
      desc: 'Stuns them with the axe, then slams the mace — classic one-two',
      descPl: 'Ogłusza siekierą i dobija buławą — klasyczne raz-dwa',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',    label: 'Keybind', labelPl: 'Klawisz', value: 'None' },
        { type: 'bind',   key: 'axe',    label: 'Axe', labelPl: 'Siekiera',     value: 'None' },
        { type: 'bind',   key: 'mace',   label: 'Mace', labelPl: 'Buława',    value: 'None' },
        { type: 'bind',   key: 'return', label: 'Return', labelPl: 'Powrót',  value: 'None' },
        { type: 'delay',  key: 'delay',  label: 'Delay', labelPl: 'Opóźnienie',   value: 50,  unit: 'ms' },
      ]
    },
    {
      id: 'spammace', name: 'Spam Mace', abbr: 'SM',
      desc: 'Just hold — spams mace hits at whatever CPS you set above',
      descPl: 'Po prostu przytrzymaj — spamuje buławą z takim CPS jaki ustawisz wyżej',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',  label: 'Hold key', labelPl: 'Przytrzymaj', value: 'None' },
        { type: 'bind',   key: 'mace', label: 'Mace slot', labelPl: 'Slot buławy', value: 'None' },
        { type: 'slider', key: 'cps',  label: 'CPS',      value: 20, min: 1, max: 100, step: 1 },
      ]
    },
    {
      id: 'breachswap', name: 'Breach Swap', abbr: 'BS',
      desc: 'Swaps to mace, hits with Breach and swaps straight back to sword',
      descPl: 'Przełącza na buławę, bije z Breach i od razu wraca na miecz',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',   label: 'Keybind', labelPl: 'Klawisz', value: 'None' },
        { type: 'bind',   key: 'mace',  label: 'Mace Slot', labelPl: 'Slot buławy', value: '5' },
        { type: 'bind',   key: 'sword', label: 'Sword Slot', labelPl: 'Slot miecza', value: '1' },
        { type: 'delay',  key: 'delay', label: 'Delay', labelPl: 'Opóźnienie', value: 50, unit: 'ms' },
        { type: 'delay',  key: 'delay_max', label: 'Delay Max', labelPl: 'Opóźnienie Max', value: 62, unit: 'ms' },
      ]
    },
    {
      id: 'spearswap', name: 'Spear Attribute Swap', abbr: 'SAS',
      desc: 'Swaps to spear, hits and swaps straight back to sword',
      descPl: 'Przełącza na włócznię, bije i od razu wraca na miecz',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',   label: 'Keybind', labelPl: 'Klawisz', value: 'None' },
        { type: 'bind',   key: 'spear', label: 'Spear Slot', labelPl: 'Slot włóczni', value: '6' },
        { type: 'bind',   key: 'sword', label: 'Sword Slot', labelPl: 'Slot miecza', value: '1' },
        { type: 'delay',  key: 'delay', label: 'Delay', labelPl: 'Opóźnienie', value: 50, unit: 'ms' },
        { type: 'delay',  key: 'delay_max', label: 'Delay Max', labelPl: 'Opóźnienie Max', value: 62, unit: 'ms' },
      ]
    },
  ],
  modern: [
    {
      id: 'creeper', name: 'Creeper Macro', abbr: 'CM',
      desc: 'Swaps to the creeper slot, looks down, places it and hits — everything on one press',
      descPl: 'Przełącza na slot z creeperem, patrzy w dół, stawia i bije — wszystko jednym klawiszem',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',     label: 'Keybind', labelPl: 'Klawisz',      value: 'None' },
        { type: 'bind',   key: 'slot',    label: 'Creeper Slot', labelPl: 'Slot creepera', value: 'None' },
        { type: 'bind',   key: 'return',  label: 'Return Slot', labelPl: 'Slot powrotu',  value: 'None' },
        { type: 'slider', key: 'pitch',   label: 'Pitch down (°)', labelPl: 'W dół (°)', value: 45, min: 10, max: 90, step: 1 },
        { type: 'delay',  key: 'place_delay', label: 'Place Delay (ms)', labelPl: 'Stawianie', value: 50, unit: 'ms' },
        { type: 'delay',  key: 'attack_delay', label: 'Attack Delay (ms)', labelPl: 'Atak', value: 50, unit: 'ms' },
        { type: 'delay',  key: 'delay',   label: 'Main Delay (ms)', labelPl: 'Główne', value: 50, unit: 'ms' },
      ]
    },
    {
      id: 'lungeswap', name: 'Lunge Swap', abbr: 'LS',
      desc: 'Taps fist slot, then spear, lunges with left click and swaps back — swap and lunge inside a single tick',
      descPl: 'Pyka slot pięści, potem włócznię, szarża lewym i powrót — swap i szarża w jednym ticku',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',     label: 'Keybind', labelPl: 'Klawisz',       value: 'None' },
        { type: 'bind',   key: 'fist',    label: 'Fist Slot', labelPl: 'Slot pięści',    value: 'None' },
        { type: 'bind',   key: 'spear',   label: 'Spear Slot', labelPl: 'Slot włóczni',    value: 'None' },
        { type: 'bind',   key: 'return',  label: 'Return Slot', labelPl: 'Slot powrotu',   value: 'None' },
      ]
    },
  ],
  cart: [
    {
      id: 'cartcrossbow', name: 'Crossbow', abbr: 'CB',
      desc: 'Lays the rail, drops the cart, lights it with flint and steel and fires the crossbow',
      descPl: 'Kładzie tory, stawia wózek, podpala krzesiwem i strzela z kuszy — całe combo samo',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',      label: 'Keybind', labelPl: 'Klawisz',       value: 'None' },
        { type: 'bind',   key: 'rail',     label: 'Rail Slot', labelPl: 'Slot torów',     value: 'None' },
        { type: 'bind',   key: 'cart',     label: 'Cart Slot', labelPl: 'Slot wózka',     value: 'None' },
        { type: 'bind',   key: 'flint',    label: 'Flint & Steel', labelPl: 'Krzesiwo', value: 'None' },
        { type: 'bind',   key: 'crossbow', label: 'Crossbow Slot', labelPl: 'Slot kuszy', value: 'None' },
        { type: 'delay',  key: 'delay',    label: 'Delay (ms)', labelPl: 'Opóźnienie',       value: 50, unit: 'ms' },
        { type: 'delay',  key: 'swap',     label: 'Swap Delay (ms)', labelPl: 'Swap',  value: 50, unit: 'ms' },
        { type: 'delay',  key: 'shoot',    label: 'Shoot Delay (ms)', labelPl: 'Strzał', value: 50, unit: 'ms' },
        { type: 'toggle', key: 'snap',    label: 'Snap (aim down/up)', labelPl: 'Snap (dół/góra)', value: false },
        { type: 'slider', key: 'snap_down', label: 'Snap down', labelPl: 'Snap w dół', value: 120, min: 0, max: 500, step: 1 },
        { type: 'slider', key: 'snap_up',   label: 'Snap up', labelPl: 'Snap w górę',   value: 30, min: 0, max: 500, step: 1 },
        { type: 'slider', key: 'snap_speed', label: 'Snap speed', labelPl: 'Szybkość', value: 10, min: 1, max: 50, step: 1 },
        { type: 'delay',  key: 'snap_delay', label: 'Snap Delay (ms)', labelPl: 'Snap', value: 50, unit: 'ms' },
        { type: 'delay',  key: 'return_delay', label: 'Return Delay (ms)', labelPl: 'Powrót', value: 350, unit: 'ms' },
      ]
    },
    {
      id: 'cartbasic', name: 'Cart', abbr: 'CART',
      desc: 'Lays rails, drops the TNT cart and shoots it with the bow',
      descPl: 'Kładzie tory, stawia wózek z TNT i strzela do niego z łuku',
      enabled: false,
      controls: [
        { type: 'bind',   key: 'key',   label: 'Keybind', labelPl: 'Klawisz', value: 'None' },
        { type: 'bind',   key: 'bow',   label: 'Bow Slot', labelPl: 'Slot łuku', value: '1' },
        { type: 'bind',   key: 'rails', label: 'Rails Slot', labelPl: 'Slot torów', value: '2' },
        { type: 'bind',   key: 'tnt',   label: 'TNT Minecart Slot', labelPl: 'Slot wózka TNT', value: '3' },
        { type: 'delay',  key: 'delay', label: 'Delay', labelPl: 'Opóźnienie', value: 175, unit: 'ms' },
        { type: 'delay',  key: 'delay_max', label: 'Delay Max', labelPl: 'Opóźnienie Max', value: 218, unit: 'ms' },
      ]
    },
  ],
};

// FULL GUI: wszystkie kategorie widoczne (przywrocono sprzed wersji triggerbot-only).

// ─── SMOOTH CUSTOM SLIDER ────────────────────────────────────────────────────
// Replaces <input type=range> with a fully custom drag-based slider.
// This gives pixel-perfect smooth values with no browser snapping.

function buildCustomSlider(ctrl, onChange) {
  const wrap = document.createElement('div');
  wrap.className = 'cslider-wrap';

  const track = document.createElement('div');
  track.className = 'cslider-track';

  const fill = document.createElement('div');
  fill.className = 'cslider-fill';

  const thumb = document.createElement('div');
  thumb.className = 'cslider-thumb';

  const valEl = document.createElement('span');
  valEl.className = 'ctrl-slider-val';

  track.append(fill, thumb);
  wrap.append(track, valEl);

  function pct() {
    return (ctrl.value - ctrl.min) / (ctrl.max - ctrl.min);
  }

  function updateVisual() {
    const p = pct() * 100;
    fill.style.width  = p + '%';
    thumb.style.left  = p + '%';
    const decimals = ctrl.step < 1 ? 1 : 0;
    valEl.textContent = parseFloat(ctrl.value).toFixed(decimals);
  }

  function setFromPx(clientX) {
    const rect = track.getBoundingClientRect();
    let ratio = (clientX - rect.left) / rect.width;
    ratio = Math.max(0, Math.min(1, ratio));
    // map to value range
    let raw = ctrl.min + ratio * (ctrl.max - ctrl.min);
    // snap to step
    raw = Math.round(raw / ctrl.step) * ctrl.step;
    raw = Math.max(ctrl.min, Math.min(ctrl.max, raw));
    raw = parseFloat(raw.toFixed(10)); // kill fp dust
    ctrl.value = raw;
    updateVisual();
    onChange(raw);
  }

  let dragging = false;

  thumb.addEventListener('mousedown', e => {
    e.preventDefault();
    dragging = true;
    document.addEventListener('mousemove', onMove);
    document.addEventListener('mouseup',   onUp);
    thumb.classList.add('active');
  });

  track.addEventListener('mousedown', e => {
    e.preventDefault();
    setFromPx(e.clientX);
    dragging = true;
    document.addEventListener('mousemove', onMove);
    document.addEventListener('mouseup',   onUp);
    thumb.classList.add('active');
  });

  function onMove(e) {
    if (!dragging) return;
    setFromPx(e.clientX);
  }
  function onUp() {
    dragging = false;
    document.removeEventListener('mousemove', onMove);
    document.removeEventListener('mouseup',   onUp);
    thumb.classList.remove('active');
    saveCurrentProfile();
  }

  // scroll wheel for fine control
  wrap.addEventListener('wheel', e => {
    e.preventDefault();
    const dir   = e.deltaY < 0 ? 1 : -1;
    let newVal  = ctrl.value + dir * ctrl.step;
    newVal      = parseFloat((Math.max(ctrl.min, Math.min(ctrl.max, newVal))).toFixed(10));
    ctrl.value  = newVal;
    updateVisual();
    onChange(newVal);
    saveCurrentProfile();
  }, { passive: false });

  updateVisual();
  return wrap;
}

// ─── COLLAPSED MODULES (hide settings, keep running) ───────────────────────
// A collapsed card shows only its header: the macro keeps working and can be
// toggled/triggered, but binds and sliders stay hidden until expanded.
let collapsedMods = [];
try {
  const raw = JSON.parse(localStorage.getItem('gm_collapsed'));
  if (Array.isArray(raw)) collapsedMods = raw.filter(x => typeof x === 'string');
} catch {}
function saveCollapsed() {
  try { localStorage.setItem('gm_collapsed', JSON.stringify(collapsedMods)); } catch {}
}
function isCollapsed(id) { return collapsedMods.includes(id); }
function setCollapsed(id, on, card) {
  const i = collapsedMods.indexOf(id);
  if (on && i < 0) collapsedMods.push(id);
  if (!on && i >= 0) collapsedMods.splice(i, 1);
  saveCollapsed();
  if (card) card.classList.toggle('collapsed', on);
}
function makeCollapseBtn(id, card) {
  const b = document.createElement('button');
  b.className = 'mod-collapse';
  b.innerHTML = `<svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"><path d="M6 9l6 6 6-6"/></svg>`;
  b.addEventListener('click', e => {
    e.stopPropagation();
    setCollapsed(id, !isCollapsed(id), card);
  });
  return b;
}

// ─── BUILD MODULE CARD ───────────────────────────────────────────────────────
function buildModCard(mod) {
  const card = document.createElement('div');
  card.className = 'mod-card' + (mod.enabled ? ' enabled' : '');

  // ── header ──
  const hdr = document.createElement('div');
  hdr.className = 'mod-header';

  const abbr = document.createElement('div');
  abbr.className = 'mod-abbr';
  abbr.textContent = mod.abbr;

  const info = document.createElement('div');
  info.className = 'mod-info';
  const modDesc = lang === 'pl' ? (mod.descPl || mod.desc) : mod.desc;
  info.innerHTML = `<div class="mod-name">${mod.name}</div><div class="mod-sub">${modDesc}</div>`;

  const power = document.createElement('button');
  power.className = 'mod-power';
  power.innerHTML = `<svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round"><path d="M18.36 6.64A9 9 0 1 1 5.64 5.64"/><line x1="12" y1="2" x2="12" y2="12"/></svg>`;
  power.addEventListener('click', e => {
    e.stopPropagation();
    mod.enabled = !mod.enabled;
    card.classList.toggle('enabled', mod.enabled);
    saveCurrentProfile();
  });

  hdr.append(abbr, info, power);

  // ── controls ──
  const ctrls = document.createElement('div');
  ctrls.className = 'mod-controls';

  mod.controls.forEach(ctrl => {
    const row = document.createElement('div');
    row.className = 'ctrl-row';

    const lbl = document.createElement('div');
    lbl.className = 'ctrl-label';
    lbl.textContent = lang === 'pl' ? (ctrl.labelPl || ctrl.label) : ctrl.label;
    row.appendChild(lbl);

    if (ctrl.type === 'bind') {
      const pill = document.createElement('div');
      pill.className = 'ctrl-bind';
      pill.textContent = ctrl.value || 'None';
      pill.addEventListener('click', () => {
        // startCapture FIRST: it snapshots current text for Esc-restore
        startCapture(key => {
          if (key) { ctrl.value = key; pill.textContent = key; }
          pill.classList.remove('listening');
          saveCurrentProfile();
        }, pill);
        pill.textContent = '…';
        pill.classList.add('listening');
      });
      row.appendChild(pill);

    } else if (ctrl.type === 'toggle') {
      const wrap = document.createElement('div');
      wrap.className = 'toggle-pill';
      wrap.dataset.on = ctrl.value ? 'true' : 'false';
      wrap.classList.toggle('active', !!ctrl.value);
      wrap.innerHTML = '<div class="toggle-knob"></div>';
      wrap.addEventListener('click', () => {
        ctrl.value = !ctrl.value;
        wrap.dataset.on = ctrl.value ? 'true' : 'false';
        wrap.classList.toggle('active', !!ctrl.value);
        saveCurrentProfile();
      });
      row.appendChild(wrap);

    } else if (ctrl.type === 'delay') {
      const wrap = document.createElement('div');
      wrap.className = 'ctrl-number-wrap';
      const input = document.createElement('input');
      input.type = 'number'; input.className = 'ctrl-number';
      input.value = ctrl.value; input.min = 0; input.max = 9999;
      input.addEventListener('change', () => { ctrl.value = parseInt(input.value) || 0; saveCurrentProfile(); });
      const unit = document.createElement('span');
      unit.className = 'ctrl-unit';
      unit.textContent = ctrl.unit || 'ms';
      wrap.append(input, unit);
      row.appendChild(wrap);

    } else if (ctrl.type === 'slider') {
      row.appendChild(buildCustomSlider(ctrl, () => {}));

    } else if (ctrl.type === 'color') {
      // ── custom HSV color picker (popup) ──
      const wrap = document.createElement('div');
      wrap.className = 'ctrl-color-wrap';

      const swatchBtn = document.createElement('div');
      swatchBtn.className = 'cp-swatch-btn';
      swatchBtn.style.background = ctrl.value;
      swatchBtn.title = 'Pick color';

      const hexDisp = document.createElement('span');
      hexDisp.className = 'cp-hex-display';
      hexDisp.textContent = ctrl.value.toUpperCase();

      let activePopup = null;

      function closePopup() {
        if (!activePopup) return;
        activePopup.classList.add('closing');
        activePopup.addEventListener('animationend', () => {
          if (activePopup) { activePopup.remove(); activePopup = null; }
        }, { once: true });
        document.removeEventListener('mousedown', onOutside);
      }

      function onOutside(e) {
        if (activePopup && !activePopup.contains(e.target) &&
            e.target !== swatchBtn && e.target !== hexDisp) {
          closePopup();
        }
      }

      function openPopup() {
        if (activePopup) { closePopup(); return; }

        activePopup = document.createElement('div');
        activePopup.className = 'cp-popup';

        // build the picker
        const picker = createColorPicker(ctrl.value, (hex) => {
          ctrl.value = hex;
          swatchBtn.style.background = hex;
          hexDisp.textContent = hex.toUpperCase();
          saveCurrentProfile();
        });
        activePopup.appendChild(picker);
        document.body.appendChild(activePopup);

        // position next to swatch, stay inside viewport
        const r = swatchBtn.getBoundingClientRect();
        const pw = 270, ph = 270;
        let left = r.left;
        let top  = r.bottom + 8;
        if (left + pw > window.innerWidth  - 8) left = window.innerWidth  - pw - 8;
        if (top  + ph > window.innerHeight - 8) top  = r.top - ph - 8;
        if (left < 8) left = 8;
        if (top  < 8) top  = 8;
        activePopup.style.left = left + 'px';
        activePopup.style.top  = top  + 'px';

        setTimeout(() => document.addEventListener('mousedown', onOutside), 30);
      }

      swatchBtn.addEventListener('click', openPopup);
      hexDisp.addEventListener('click',  openPopup);
      wrap.append(swatchBtn, hexDisp);
      row.appendChild(wrap);
    }

    ctrls.appendChild(row);
  });

  card.append(hdr, ctrls);
  return card;
}

// ─── KEYBIND CAPTURE ─────────────────────────────────────────────────────────
let captureCallback = null;
let captureEl = null;
let capturePrevText = '';
const kbOverlay = document.getElementById('keybind-overlay');

function startCapture(cb, el) {
  captureCallback = cb;
  captureEl = el || null;
  capturePrevText = el ? el.textContent : '';
  kbOverlay.classList.remove('hidden');
}

function endCapture(key) {
  const cb = captureCallback;
  const el = captureEl;
  captureCallback = null;
  captureEl = null;
  kbOverlay.classList.add('hidden');
  if (el && key == null) el.textContent = capturePrevText; // Esc -> restore
  if (cb) cb(key);
}

// Physical key position (e.code), NOT the printed character (e.key):
// on PL/DE/etc. layouts AltGr combos produce ą ę € …, which the native
// engine cannot map (VK) and the pixel font cannot draw. e.code gives the
// latin name of the physical key on every layout.
function codeToBindName(code) {
  if (!code) return null;
  let m;
  if ((m = /^Key([A-Z])$/.exec(code))) return m[1];
  if ((m = /^Digit([0-9])$/.exec(code))) return m[1];
  if ((m = /^F(\d{1,2})$/.exec(code))) {
    const n = parseInt(m[1], 10);
    if (n >= 1 && n <= 24) return 'F' + n;
    return null;
  }
  if ((m = /^Numpad([0-9])$/.exec(code))) return 'Numpad' + m[1];
  switch (code) {
    case 'Space': return 'Space';
    case 'Enter': return 'Enter';
    case 'Tab': return 'Tab';
    case 'Backspace': return 'Backspace';
    case 'CapsLock': return 'CapsLock';
    case 'Insert': return 'Insert';
    case 'Delete': return 'Delete';
    case 'Home': return 'Home';
    case 'End': return 'End';
    case 'PageUp': return 'PageUp';
    case 'PageDown': return 'PageDown';
    case 'ShiftLeft': case 'ShiftRight': return 'Shift';
    case 'ControlLeft': case 'ControlRight': return 'Control';
    case 'AltLeft': case 'AltRight': return 'Alt';
    case 'ArrowUp': return 'ArrowUp';
    case 'ArrowDown': return 'ArrowDown';
    case 'ArrowLeft': return 'ArrowLeft';
    case 'ArrowRight': return 'ArrowRight';
    case 'NumpadAdd': return 'Numpad+';
    case 'NumpadSubtract': return 'Numpad-';
    case 'NumpadMultiply': return 'Numpad*';
    case 'NumpadDivide': return 'Numpad/';
    case 'NumpadDecimal': return 'Numpad.';
    case 'NumpadEnter': return 'Enter';
    case 'Minus': return '-';
    case 'Equal': return '=';
    case 'BracketLeft': return '[';
    case 'BracketRight': return ']';
    case 'Backslash': return '\\';
    case 'Semicolon': return ';';
    case 'Quote': return "'";
    case 'Comma': return ',';
    case 'Period': return '.';
    case 'Slash': return '/';
    case 'Backquote': return '`';
    default: return null;
  }
}

function flashCaptureHint(text) {
  const hint = kbOverlay.querySelector('.keybind-hint');
  if (!hint) return;
  const orig = hint.textContent;
  hint.textContent = text;
  setTimeout(() => { hint.textContent = orig; }, 1200);
}

document.addEventListener('keydown', e => {
  if (_overlay.classList.contains('open')) return; // let modal handle it
  if (!captureCallback) return;
  e.preventDefault();
  // Escape clears the bind to None (there is no other way to unbind a key).
  if (e.code === 'Escape') { endCapture('None'); return; }
  const key = codeToBindName(e.code);
  if (!key) { flashCaptureHint(t('cap.unsupported')); return; } // keep listening
  endCapture(key);
});

// mouse buttons can be bound too: RMB (2), Mouse4 (3), Mouse5 (4)
// LPM (0) is NOT allowed as a macro trigger: the macro itself clicks LMB
// (break/hit), so LPM would self-trigger in a loop. Reject and keep listening.
document.addEventListener('mousedown', e => {
  if (!captureCallback) return;
  if (e.button === 0) {
    e.preventDefault();
    flashCaptureHint(t('cap.lpm'));
    return; // keep listening, do not accept LPM
  }
  let key = null;
  if (e.button === 2) key = 'RMB';
  else if (e.button === 3) key = 'Mouse4';
  else if (e.button === 4) key = 'Mouse5';
  if (!key) return;
  e.preventDefault();
  endCapture(key);
});
// right click would otherwise open a menu while binding RMB
document.addEventListener('contextmenu', e => {
  if (captureCallback) e.preventDefault();
});

// Anything the native engine can map (heals garbage saved by older versions).
// NOTE: LPM intentionally excluded — it cannot trigger macros (self-trigger loop
// with the macro's own LMB clicks), old LPM binds heal to None on profile load.
const BIND_RE = /^(None|Space|Enter|Tab|Backspace|CapsLock|Insert|Delete|Home|End|PageUp|PageDown|Shift|Control|Alt|ArrowUp|ArrowDown|ArrowLeft|ArrowRight|RMB|Mouse4|Mouse5|Numpad[0-9]|Numpad[+\-*/.]|[-=\[\]\\;',./`]|F([1-9]|1[0-9]|2[0-4])|[A-Z0-9])$/;
function isSupportedBind(v) {
  return typeof v === 'string' && BIND_RE.test(v);
}

// ─── GRIDS ───────────────────────────────────────────────────────────────────
function buildGrid(cat) {
  const grid = document.getElementById('grid-' + cat);
  if (!grid) return;
  grid.innerHTML = '';
  (moduleData[cat] || []).forEach((mod, i) => {
    const card = buildModCard(mod);
    card.style.animationDelay = `${i * 0.07}s`;
    grid.appendChild(card);
  });
}

function rebuildAllGrids() {
  Object.keys(moduleData).forEach(buildGrid);
}

// ─── NAV / PAGE SWITCHING ───
const navItems = document.querySelectorAll('.nav-item');
let activeCat = 'sword';

navItems.forEach(item => {
  item.addEventListener('click', () => {
    const cat = item.dataset.cat;
    if (!cat || cat === activeCat) return;

    activeCat = cat;
    navItems.forEach(n => n.classList.toggle('active', n.dataset.cat === cat));

    // Switch synchronously: kill every stale transition class/listener and
    // show only the target page. Stale animationend listeners from an exit
    // animation could previously hide the freshly-activated page (blank tab).
    document.querySelectorAll('.page').forEach(p => {
      p.classList.remove('page-enter', 'page-exit');
      p.classList.toggle('hidden', p.id !== 'page-' + cat);
    });

    const next = document.getElementById('page-' + cat);
    if (next) {
      void next.offsetWidth; // restart enter animation from scratch
      next.classList.add('page-enter');
      next.addEventListener('animationend', () => {
        if (activeCat === cat) next.classList.remove('page-enter');
      }, { once: true });
    }

    const content = document.getElementById('content');
    if (content) content.scrollTop = 0;
  });
});

const btnClose = document.getElementById('btn-close');
if (btnClose) btnClose.addEventListener('click', () => {
  if (window.chrome?.webview) window.chrome.webview.postMessage('close');
});
const btnMin = document.getElementById('btn-min');
if (btnMin) btnMin.addEventListener('click', () => {
  if (window.chrome?.webview) window.chrome.webview.postMessage('minimize');
});

// window dragging (WebView2 ignores -webkit-app-region, so we bridge it)
const titlebarEl = document.getElementById('titlebar');
if (titlebarEl) {
  titlebarEl.addEventListener('mousedown', e => {
    if (e.button !== 0) return;
    if (e.target.closest('.tb-btn, .titlebar-actions')) return;
    if (window.chrome?.webview) window.chrome.webview.postMessage('drag:start');
  });
}

// ─── DISCORD PFP ─────────────────────────────────────────────────────────────
window.setDiscordPfp = url => {
  const img = document.getElementById('pfp-img');
  if (!img || !url) return;
  const prev = img.src;
  img.onerror = () => img.src = prev;
  img.src = url;
};
window.setDiscordUsername = name => {
  const el = document.getElementById('profile-name-display');
  if (el && name) el.textContent = name;
};

function resetDiscordRow() {
  const desc = document.getElementById('discord-account-desc');
  const button = document.getElementById('btn-discord-login');
  if (desc) desc.textContent = t('set.discord.desc');
  if (button) { button.textContent = t('discord.link'); button.disabled = false; }
}

function applyDiscordProfile(profile) {
  if (!profile) return;
  lastDiscordProfile = profile;
  const name = profile.name || profile.username || t('discord.fallbackName');
  window.setDiscordUsername(name);
  window.setDiscordPfp(profile.avatar || '');
  const desc = document.getElementById('discord-account-desc');
  const button = document.getElementById('btn-discord-login');
  if (desc) desc.textContent = t('discord.connectedAs').replace('{name}', name);
  if (button) { button.textContent = t('discord.linked'); button.disabled = true; }
}

const discordLoginButton = document.getElementById('btn-discord-login');
if (discordLoginButton) discordLoginButton.addEventListener('click', () => {
  discordLoginButton.textContent = t('discord.waiting');
  discordLoginButton.disabled = true;
  if (window.chrome?.webview) window.chrome.webview.postMessage('discord:login');
});

if (window.chrome?.webview) {
  window.chrome.webview.addEventListener('message', event => {
    const message = event.data;
    if (!message || typeof message.type !== 'string') return;
    if (message.type === 'discord-profile') {
      applyDiscordProfile(message.profile);
      return;
    }
    if (message.type === 'host-ready') {
      // Natywny host dopiero teraz slucha. Wyslij pelny stan modulow
      // ponownie, bo wiadomosci z inicjalizacji mogly przepasc
      // (wczesniej Navigate szedl przed rejestracja handlera w C++).
      try { pushStateToHost(); } catch {}
      try { applyOpenKey(openKey); } catch {}
      try { applyStreamproof(streamproofOn); } catch {}
      try { applyMinecraftOnly(minecraftOnlyOn); } catch {}
      try { applyChatPause(); } catch {}
      try { applyPanicKey(); } catch {}
      try { applyHumanize(); } catch {}
      try { pushCustomAll(); } catch {}
      try { applyAppName(appName, false); } catch {}
      try { window.chrome.webview.postMessage('discord:load-profile'); } catch {}
      return;
    }
  });
  window.chrome.webview.postMessage('discord:load-profile');
}

// ─── OPEN KEY (changeable in Settings) ──────────────────────────────────
let openKey = localStorage.getItem('gm_open_key') || 'Insert';
if (!isSupportedBind(openKey)) openKey = 'Insert'; // heal garbage from old versions

function applyOpenKey(key) {
  openKey = key || 'Insert';
  localStorage.setItem('gm_open_key', openKey);
  const bind = document.getElementById('bind-open-key');
  if (bind) bind.textContent = openKey;
  const fk = document.getElementById('footer-openkey');
  if (fk) fk.textContent = openKey;
  if (window.chrome?.webview)
    window.chrome.webview.postMessage('openkey:' + openKey);
}

const openKeyBind = document.getElementById('bind-open-key');
if (openKeyBind) {
  openKeyBind.addEventListener('click', () => {
    startCapture(key => {
      openKeyBind.classList.remove('listening');
      // The open key is the GUI lifeline: Escape (None) cancels instead of
      // unbinding, so the window can never become unopenable.
      if (key && key !== 'None') applyOpenKey(key);
      else applyOpenKey(openKey);
    }, openKeyBind);
    openKeyBind.textContent = '\u2026';
    openKeyBind.classList.add('listening');
  });
}
applyOpenKey(openKey);

// ─── STREAMPROOF TOGGLE ──────────────────────────────────
let streamproofOn = localStorage.getItem('gm_streamproof') === 'true';
function applyStreamproof(on) {
  streamproofOn = on;
  localStorage.setItem('gm_streamproof', on);
  const t = document.getElementById('toggle-streamproof');
  if (t) {
    t.dataset.on = on ? 'true' : 'false';
    t.classList.toggle('active', on);
  }
  if (window.chrome?.webview)
    window.chrome.webview.postMessage(on ? 'streamproof:on' : 'streamproof:off');
}

const spToggle = document.getElementById('toggle-streamproof');
if (spToggle) {
  spToggle.addEventListener('click', () => applyStreamproof(!streamproofOn));
  applyStreamproof(streamproofOn); // restore saved state
}

// ─── ONLY IN MINECRAFT ───────────────────────────────────────────────────────
let _mcRaw = localStorage.getItem('gm_minecraft_only');
let minecraftOnlyOn = _mcRaw === null ? true : _mcRaw === 'true'; // domyĹ›lnie ON — ma dziaĹ‚aÄ‡ TYLKO w MC

function applyMinecraftOnly(on) {
  minecraftOnlyOn = on;
  localStorage.setItem('gm_minecraft_only', on ? 'true' : 'false');
  const t = document.getElementById('toggle-minecraft-only');
  if (t) {
    t.dataset.on = on ? 'true' : 'false';
    t.classList.toggle('active', on);
  }
  if (window.chrome?.webview)
    window.chrome.webview.postMessage(on ? 'minecraft_only:on' : 'minecraft_only:off');
}

const mcToggle = document.getElementById('toggle-minecraft-only');
if (mcToggle) {
  mcToggle.addEventListener('click', () => applyMinecraftOnly(!minecraftOnlyOn));
  applyMinecraftOnly(minecraftOnlyOn); // restore saved state
}

// ─── CHAT PAUSE ──────────────────────────────────────────────────────────────
let chatPauseKey = localStorage.getItem('gm_chat_pause_key') || '';
if (chatPauseKey && !isSupportedBind(chatPauseKey)) chatPauseKey = '';
let chatPauseDuration = parseInt(localStorage.getItem('gm_chat_pause_duration') || '1', 10);
// Older profiles stored milliseconds; convert them to seconds once.
if (chatPauseDuration > 60) chatPauseDuration = Math.round(chatPauseDuration / 1000);
let chatPauseOn = localStorage.getItem('gm_chat_pause_on') === 'true';
if (!Number.isFinite(chatPauseDuration)) chatPauseDuration = 1000;

function applyChatPause() {
  const bind = document.getElementById('bind-chat-pause');
  const input = document.getElementById('chat-pause-duration');
  const toggle = document.getElementById('toggle-chat-pause');
  if (bind) bind.textContent = chatPauseKey || 'None';
  const value = document.getElementById('chat-pause-duration-value');
  if (input) input.value = chatPauseDuration;
  if (value) value.textContent = chatPauseDuration + ' s';
  if (toggle) {
    toggle.dataset.on = chatPauseOn ? 'true' : 'false';
    toggle.classList.toggle('active', chatPauseOn);
  }
  if (window.chrome?.webview) {
    window.chrome.webview.postMessage('en:chat_pause:' + (chatPauseOn ? '1' : '0'));
    window.chrome.webview.postMessage('set:chat_pause:key:' + chatPauseKey);
    window.chrome.webview.postMessage('set:chat_pause:duration:' + (chatPauseDuration * 1000));
  }
}

const chatToggle = document.getElementById('toggle-chat-pause');
if (chatToggle) chatToggle.addEventListener('click', () => {
  chatPauseOn = !chatPauseOn;
  localStorage.setItem('gm_chat_pause_on', chatPauseOn ? 'true' : 'false');
  applyChatPause();
});

const chatBind = document.getElementById('bind-chat-pause');
if (chatBind) chatBind.addEventListener('click', () => {
  startCapture(key => {
    chatBind.classList.remove('listening');
    if (key) {
      chatPauseKey = key;
      localStorage.setItem('gm_chat_pause_key', key);
    }
    applyChatPause();
  }, chatBind);
  chatBind.textContent = '…';
  chatBind.classList.add('listening');
});

const chatDurationInput = document.getElementById('chat-pause-duration');
if (chatDurationInput) chatDurationInput.addEventListener('input', () => {
  chatPauseDuration = Math.max(1, Math.min(60, parseInt(chatDurationInput.value, 10) || 1));
  localStorage.setItem('gm_chat_pause_duration', String(chatPauseDuration));
  applyChatPause();
});

applyChatPause();

// ─── PANIC KEY (one press kills all macros, press again to re-enable) ───────
let panicKey = localStorage.getItem('gm_panic_key') || '';
if (panicKey && !isSupportedBind(panicKey)) panicKey = '';
let panicOn = localStorage.getItem('gm_panic_on') === 'true';

function applyPanicKey() {
  const bind = document.getElementById('bind-panic-key');
  const toggle = document.getElementById('toggle-panic-key');
  if (bind) bind.textContent = panicKey || 'None';
  if (toggle) {
    toggle.dataset.on = panicOn ? 'true' : 'false';
    toggle.classList.toggle('active', panicOn);
  }
  if (window.chrome?.webview) {
    window.chrome.webview.postMessage('en:panickey:' + (panicOn ? '1' : '0'));
    window.chrome.webview.postMessage('set:panickey:key:' + panicKey);
  }
}

const panicToggle = document.getElementById('toggle-panic-key');
if (panicToggle) panicToggle.addEventListener('click', () => {
  panicOn = !panicOn;
  localStorage.setItem('gm_panic_on', panicOn ? 'true' : 'false');
  applyPanicKey();
});

const panicBind = document.getElementById('bind-panic-key');
if (panicBind) panicBind.addEventListener('click', () => {
  startCapture(key => {
    panicBind.classList.remove('listening');
    if (key) {
      panicKey = key;
      localStorage.setItem('gm_panic_key', key);
    }
    applyPanicKey();
  }, panicBind);
  panicBind.textContent = '…';
  panicBind.classList.add('listening');
});

applyPanicKey();

// ─── HUMANIZE (random press/release delays) ───────────────────────────────
let humanizeOn = localStorage.getItem('gm_humanize_on') === 'true';
let humanizePressMin = parseInt(localStorage.getItem('gm_humanize_press_min') || '8', 10);
let humanizePressMax = parseInt(localStorage.getItem('gm_humanize_press_max') || '18', 10);
let humanizeRelMin = parseInt(localStorage.getItem('gm_humanize_rel_min') || '0', 10);
let humanizeRelMax = parseInt(localStorage.getItem('gm_humanize_rel_max') || '8', 10);
if (!Number.isFinite(humanizePressMin)) humanizePressMin = 8;
if (!Number.isFinite(humanizePressMax)) humanizePressMax = 18;
if (!Number.isFinite(humanizeRelMin)) humanizeRelMin = 0;
if (!Number.isFinite(humanizeRelMax)) humanizeRelMax = 8;

function applyHumanize() {
  const toggle = document.getElementById('toggle-humanize');
  if (toggle) {
    toggle.dataset.on = humanizeOn ? 'true' : 'false';
    toggle.classList.toggle('active', humanizeOn);
  }
  const pmn = document.getElementById('humanize-press-min');
  const pmx = document.getElementById('humanize-press-max');
  const rmn = document.getElementById('humanize-rel-min');
  const rmx = document.getElementById('humanize-rel-max');
  if (pmn) pmn.value = humanizePressMin;
  if (pmx) pmx.value = humanizePressMax;
  if (rmn) rmn.value = humanizeRelMin;
  if (rmx) rmx.value = humanizeRelMax;
  try {
    localStorage.setItem('gm_humanize_on', humanizeOn ? 'true' : 'false');
    localStorage.setItem('gm_humanize_press_min', String(humanizePressMin));
    localStorage.setItem('gm_humanize_press_max', String(humanizePressMax));
    localStorage.setItem('gm_humanize_rel_min', String(humanizeRelMin));
    localStorage.setItem('gm_humanize_rel_max', String(humanizeRelMax));
  } catch {}
  if (window.chrome?.webview) {
    window.chrome.webview.postMessage('en:humanize:' + (humanizeOn ? '1' : '0'));
    window.chrome.webview.postMessage('set:humanize:press_min:' + humanizePressMin);
    window.chrome.webview.postMessage('set:humanize:press_max:' + humanizePressMax);
    window.chrome.webview.postMessage('set:humanize:rel_min:' + humanizeRelMin);
    window.chrome.webview.postMessage('set:humanize:rel_max:' + humanizeRelMax);
  }
}

function readHumanizeInputs() {
  const num = (id, fb, lo, hi) => {
    const el = document.getElementById(id);
    let v = el ? parseInt(el.value, 10) : fb;
    if (!Number.isFinite(v)) v = fb;
    return Math.max(lo, Math.min(hi, v));
  };
  humanizePressMin = num('humanize-press-min', 8, 1, 200);
  humanizePressMax = num('humanize-press-max', 18, 1, 200);
  humanizeRelMin = num('humanize-rel-min', 0, 0, 200);
  humanizeRelMax = num('humanize-rel-max', 8, 0, 200);
  applyHumanize();
}

const humanizeToggle = document.getElementById('toggle-humanize');
if (humanizeToggle) humanizeToggle.addEventListener('click', () => {
  humanizeOn = !humanizeOn;
  applyHumanize();
});
['humanize-press-min', 'humanize-press-max', 'humanize-rel-min', 'humanize-rel-max'].forEach(id => {
  const el = document.getElementById(id);
  if (el) el.addEventListener('change', readHumanizeInputs);
});
applyHumanize();

// ─── LOGS / DEBUG CONSOLE TOGGLE ─────────────────────────────────────────────
// Session-only: console does not auto-reopen on app start.
let logsOn = false;

function applyLogs(on) {
  logsOn = on;
  const t = document.getElementById('toggle-logs');
  if (t) {
    t.dataset.on = on ? 'true' : 'false';
    t.classList.toggle('active', on);
  }
  if (window.chrome?.webview)
    window.chrome.webview.postMessage(on ? 'logs:on' : 'logs:off');
}

const logsToggle = document.getElementById('toggle-logs');
if (logsToggle) logsToggle.addEventListener('click', () => applyLogs(!logsOn));

// ─── CUSTOM BACKGROUND (Settings → BACKGROUND) ───────────────────────────
// Modes: theme glow (default CSS) / flat color / linear gradient / image.
// Everything persists in localStorage; images are downscaled to JPEG so they
// fit the storage quota.
let bgMode   = localStorage.getItem('gm_bg_mode') || 'theme';
let bgColor  = localStorage.getItem('gm_bg_color') || '#08080a';
let bgGradA  = localStorage.getItem('gm_bg_grada') || '#f5a623';
let bgGradB  = localStorage.getItem('gm_bg_gradb') || '#6d28d9';
let bgAngle  = parseInt(localStorage.getItem('gm_bg_angle') || '135', 10);
let bgImage  = localStorage.getItem('gm_bg_image') || '';
let bgBlur   = parseInt(localStorage.getItem('gm_bg_blur') || '14', 10);
let bgDim    = parseInt(localStorage.getItem('gm_bg_dim') || '55', 10);
if (!['theme', 'solid', 'gradient', 'image'].includes(bgMode)) bgMode = 'theme';
if (!Number.isFinite(bgAngle)) bgAngle = 135;
if (!Number.isFinite(bgBlur)) bgBlur = 14;
if (!Number.isFinite(bgDim)) bgDim = 55;

const bgAngleCtrl = { value: bgAngle, min: 0, max: 360, step: 1 };
const bgBlurCtrl  = { value: bgBlur,  min: 0, max: 30,  step: 1 };
const bgDimCtrl   = { value: bgDim,   min: 0, max: 90,  step: 1 };

function applyBackground() {
  const el = document.getElementById('bg-gradient');
  if (!el) return;
  // reset to the theme-glow CSS, then override per mode
  el.style.background = '';
  el.style.backgroundImage = '';
  el.style.backgroundSize = '';
  el.style.backgroundPosition = '';
  el.style.filter = '';
  el.style.animation = '';
  el.style.transform = '';

  let mode = bgMode;
  if (mode === 'image' && !bgImage) mode = 'theme'; // nothing picked yet
  if (mode === 'solid') {
    el.style.background = bgColor;
  } else if (mode === 'gradient') {
    el.style.background = `linear-gradient(${bgAngle}deg, ${bgGradA}, ${bgGradB})`;
  } else if (mode === 'image') {
    el.style.backgroundImage = `url("${bgImage}")`;
    el.style.backgroundSize = 'cover';
    el.style.backgroundPosition = 'center';
    el.style.filter = `blur(${bgBlur}px) brightness(${100 - bgDim}%)`;
    el.style.animation = 'none'; // gradPulse animates transform — take over manually
    el.style.transform = 'scale(1.1)'; // hide blurred edges
  }

  try {
    localStorage.setItem('gm_bg_mode', bgMode);
    localStorage.setItem('gm_bg_color', bgColor);
    localStorage.setItem('gm_bg_grada', bgGradA);
    localStorage.setItem('gm_bg_gradb', bgGradB);
    localStorage.setItem('gm_bg_angle', String(bgAngle));
    localStorage.setItem('gm_bg_blur', String(bgBlur));
    localStorage.setItem('gm_bg_dim', String(bgDim));
  } catch {}

  // settings UI state
  document.querySelectorAll('.bg-mode[data-bgmode]').forEach(b =>
    b.classList.toggle('active', b.dataset.bgmode === bgMode));
  document.body.classList.toggle('bg-custom', mode !== 'theme');
  const show = id => { const r = document.getElementById(id); if (r) r.style.display = ''; };
  const hide = id => { const r = document.getElementById(id); if (r) r.style.display = 'none'; };
  bgMode === 'solid' ? show('bg-rows-solid') : hide('bg-rows-solid');
  bgMode === 'gradient' ? show('bg-rows-gradient') : hide('bg-rows-gradient');
  bgMode === 'image' ? show('bg-rows-image') : hide('bg-rows-image');

  const solidPrev = document.getElementById('bg-prev-solid');
  if (solidPrev) solidPrev.style.background = bgColor;
  const gradPrev = document.getElementById('bg-prev-gradient');
  if (gradPrev) gradPrev.style.background = `linear-gradient(135deg, ${bgGradA}, ${bgGradB})`;
  const imgPrev = document.getElementById('bg-prev-image');
  if (imgPrev) {
    imgPrev.style.backgroundImage = bgImage ? `url("${bgImage}")` : '';
    const svg = imgPrev.querySelector('svg');
    if (svg) svg.style.display = bgImage ? 'none' : '';
  }
  const sw = document.getElementById('bg-color-swatch');
  if (sw) sw.style.background = bgColor;
  const hx = document.getElementById('bg-color-hex');
  if (hx) hx.textContent = bgColor.toUpperCase();
  const sa = document.getElementById('bg-grada-swatch');
  if (sa) sa.style.background = bgGradA;
  const ha = document.getElementById('bg-grada-hex');
  if (ha) ha.textContent = bgGradA.toUpperCase();
  const sb = document.getElementById('bg-gradb-swatch');
  if (sb) sb.style.background = bgGradB;
  const hb = document.getElementById('bg-gradb-hex');
  if (hb) hb.textContent = bgGradB.toUpperCase();
  const prev = document.getElementById('bg-image-preview');
  if (prev) {
    prev.src = bgImage || '';
    prev.style.display = bgImage ? '' : 'none';
    const row = document.getElementById('bg-image-preview-row');
    if (row) row.style.display = bgImage ? '' : 'none';
  }
}

function setBgMode(mode) {
  bgMode = mode;
  applyBackground();
  if (mode === 'image' && !bgImage) {
    const fi = document.getElementById('bg-file-input');
    if (fi) fi.click();
  }
}

// color swatch + hex pair wired to the shared HSV picker popup
function bgColorField(swatchId, hexId, get, set) {
  const swatchBtn = document.getElementById(swatchId);
  const hexDisp = document.getElementById(hexId);
  if (!swatchBtn || !hexDisp) return;
  let activePopup = null;
  function closePopup() {
    if (!activePopup) return;
    activePopup.classList.add('closing');
    activePopup.addEventListener('animationend', () => {
      if (activePopup) { activePopup.remove(); activePopup = null; }
    }, { once: true });
    document.removeEventListener('mousedown', onOutside);
  }
  function onOutside(e) {
    if (activePopup && !activePopup.contains(e.target) &&
        e.target !== swatchBtn && e.target !== hexDisp) closePopup();
  }
  function openPopup() {
    if (activePopup) { closePopup(); return; }
    activePopup = document.createElement('div');
    activePopup.className = 'cp-popup';
    activePopup.appendChild(createColorPicker(get(), hex => { set(hex); applyBackground(); }));
    document.body.appendChild(activePopup);
    const r = swatchBtn.getBoundingClientRect();
    const pw = 270, ph = 270;
    let left = r.left, top = r.bottom + 8;
    if (left + pw > window.innerWidth - 8) left = window.innerWidth - pw - 8;
    if (top + ph > window.innerHeight - 8) top = r.top - ph - 8;
    if (left < 8) left = 8;
    if (top < 8) top = 8;
    activePopup.style.left = left + 'px';
    activePopup.style.top = top + 'px';
    setTimeout(() => document.addEventListener('mousedown', onOutside), 30);
  }
  swatchBtn.addEventListener('click', openPopup);
  hexDisp.addEventListener('click', openPopup);
}

// ── background image storage: localStorage (fast, sync) + IndexedDB (big) ──
// localStorage caps at ~5 MB — large GIFs go to IndexedDB instead, which holds
// orders of magnitude more. New picks always try localStorage first; the other
// tier is cleared so the two can never disagree.
function bgIdbOpen() {
  return new Promise((resolve, reject) => {
    let req;
    try {
      if (!window.indexedDB) throw new Error('noidb');
      req = indexedDB.open('goldenmacro', 1);
    } catch (e) { reject(e); return; }
    req.onupgradeneeded = () => { try { req.result.createObjectStore('kv'); } catch {} };
    req.onsuccess = () => resolve(req.result);
    req.onerror = () => reject(req.error || new Error('idb'));
  });
}
function bgIdbSet(val) {
  return bgIdbOpen().then(db => new Promise((resolve, reject) => {
    let tx;
    try { tx = db.transaction('kv', 'readwrite'); }
    catch (e) { try { db.close(); } catch {} reject(e); return; }
    try { tx.objectStore('kv').put(val, 'bg_image'); }
    catch (e) { try { db.close(); } catch {} reject(e); return; }
    tx.oncomplete = () => { try { db.close(); } catch {} resolve(); };
    tx.onerror = () => { try { db.close(); } catch {} reject(tx.error || new Error('idb')); };
  }));
}
function bgIdbGet() {
  return bgIdbOpen().then(db => new Promise((resolve, reject) => {
    let tx;
    try { tx = db.transaction('kv', 'readonly'); }
    catch (e) { try { db.close(); } catch {} reject(e); return; }
    let rq;
    try { rq = tx.objectStore('kv').get('bg_image'); }
    catch (e) { try { db.close(); } catch {} reject(e); return; }
    rq.onsuccess = () => { try { db.close(); } catch {} resolve(String(rq.result || '')); };
    rq.onerror = () => { try { db.close(); } catch {} reject(rq.error || new Error('idb')); };
  }));
}
function bgIdbDel() {
  return bgIdbOpen().then(db => new Promise(resolve => {
    const done = () => { try { db.close(); } catch {} resolve(); };
    let tx;
    try { tx = db.transaction('kv', 'readwrite'); }
    catch { done(); return; }
    try { tx.objectStore('kv').delete('bg_image'); } catch { done(); return; }
    tx.oncomplete = done;
    tx.onerror = done;
  })).catch(() => {});
}

function bgPersistImage(dataUrl) {
  try {
    localStorage.setItem('gm_bg_image', dataUrl);
    bgIdbDel();
    return Promise.resolve(true);
  } catch {}
  return bgIdbSet(dataUrl).then(() => {
    try { localStorage.removeItem('gm_bg_image'); } catch {}
    return true;
  }).catch(() => false);
}

function initBackground() {
  document.querySelectorAll('.bg-mode[data-bgmode]').forEach(b =>
    b.addEventListener('click', () => setBgMode(b.dataset.bgmode)));

  bgColorField('bg-color-swatch', 'bg-color-hex', () => bgColor, v => { bgColor = v; });
  bgColorField('bg-grada-swatch', 'bg-grada-hex', () => bgGradA, v => { bgGradA = v; });
  bgColorField('bg-gradb-swatch', 'bg-gradb-hex', () => bgGradB, v => { bgGradB = v; });

  const angleHost = document.getElementById('bg-angle-slider');
  if (angleHost) angleHost.appendChild(buildCustomSlider(bgAngleCtrl, v => { bgAngle = v; applyBackground(); }));
  const blurHost = document.getElementById('bg-blur-slider');
  if (blurHost) blurHost.appendChild(buildCustomSlider(bgBlurCtrl, v => { bgBlur = v; applyBackground(); }));
  const dimHost = document.getElementById('bg-dim-slider');
  if (dimHost) dimHost.appendChild(buildCustomSlider(bgDimCtrl, v => { bgDim = v; applyBackground(); }));

  const chooseBtn = document.getElementById('btn-bg-choose');
  const removeBtn = document.getElementById('btn-bg-remove');
  const fileInput = document.getElementById('bg-file-input');
  if (chooseBtn && fileInput) chooseBtn.addEventListener('click', () => fileInput.click());
  if (removeBtn) removeBtn.addEventListener('click', () => {
    bgImage = '';
    try { localStorage.removeItem('gm_bg_image'); } catch {}
    bgIdbDel();
    applyBackground();
  });
  if (fileInput) fileInput.addEventListener('change', () => {
    const f = fileInput.files && fileInput.files[0];
    fileInput.value = '';
    if (!f) return;
    if (!f.type || !f.type.startsWith('image/')) { uiAlert(t('bg.badfile')); return; }
    // Animated GIFs bypass the canvas (it would flatten them to one frame):
    // store the original bytes so the animation survives. localStorage is
    // ~5 MB, so cap GIFs at ~3.5 MB of dataURL.
    if (f.type === 'image/gif') {
      const reader = new FileReader();
      reader.onload = () => {
        const dataUrl = String(reader.result || '');
        if (!dataUrl || dataUrl.length > 25000000) { uiAlert(t('bg.toolarge')); return; }
        bgPersistImage(dataUrl).then(ok => {
          if (!ok) { uiAlert(t('bg.toolarge')); return; }
          bgImage = dataUrl;
          if (bgMode !== 'image') bgMode = 'image';
          applyBackground();
        });
      };
      reader.onerror = () => uiAlert(t('bg.badload'));
      reader.readAsDataURL(f);
      return;
    }
    const url = URL.createObjectURL(f);
    const img = new Image();
    img.onload = () => {
      URL.revokeObjectURL(url);
      const maxW = 1280;
      const scale = Math.min(1, maxW / (img.naturalWidth || maxW));
      const cw = Math.max(1, Math.round((img.naturalWidth || maxW) * scale));
      const chh = Math.max(1, Math.round((img.naturalHeight || maxW) * scale));
      const cv = document.createElement('canvas');
      cv.width = cw; cv.height = chh;
      cv.getContext('2d').drawImage(img, 0, 0, cw, chh);
      let dataUrl = '';
      try {
        dataUrl = cv.toDataURL('image/jpeg', 0.85);
      } catch { uiAlert(t('bg.toolarge')); return; }
      if (!dataUrl) { uiAlert(t('bg.badload')); return; }
      bgPersistImage(dataUrl).then(ok => {
        if (!ok) { uiAlert(t('bg.toolarge')); return; }
        bgImage = dataUrl;
        if (bgMode !== 'image') bgMode = 'image';
        applyBackground();
      });
    };
    img.onerror = () => { URL.revokeObjectURL(url); uiAlert(t('bg.badload')); };
    img.src = url;
  });

  applyBackground();

  // big-file tier: if localStorage holds nothing, adopt the IndexedDB copy
  try {
    if (!localStorage.getItem('gm_bg_image')) {
      bgIdbGet().then(v => {
        let current = '';
        try { current = localStorage.getItem('gm_bg_image') || ''; } catch {}
        if (v && !current) { bgImage = v; applyBackground(); }
      }).catch(() => {});
    }
  } catch {}
}

// ─── MACRO CREATOR (custom block macros, engine slots custom1..8) ─────────
const CUSTOM_KEY = 'gm_custom_macros';
const MAX_CUSTOM = 20;
const MAX_CUSTOM_STEPS = 24;
const CUSTOM_TYPES = ['key', 'lclick', 'rclick', 'delay'];

function sanitizeCustomStep(s) {
  s = s || {};
  const type = CUSTOM_TYPES.includes(s.t) ? s.t : 'delay';
  let p = s.p;
  if (type === 'key') p = isSupportedBind(p) ? p : 'None';
  else if (type === 'delay') {
    p = parseInt(p, 10);
    if (!Number.isFinite(p)) p = 50;
    p = Math.max(0, Math.min(10000, p));
  } else p = '';
  return { t: type, p };
}

let customMacros = [];
try {
  const raw = JSON.parse(localStorage.getItem(CUSTOM_KEY));
  if (Array.isArray(raw)) customMacros = raw;
} catch {}
customMacros = customMacros.slice(0, MAX_CUSTOM).map((m, i) => ({
  id: String((m && m.id) || ('c' + Math.random().toString(36).slice(2, 10))),
  name: String((m && m.name) || ('Macro ' + (i + 1))).slice(0, 24),
  trigger: isSupportedBind(m && m.trigger) ? m.trigger : 'None',
  enabled: !!(m && m.enabled),
  steps: Array.isArray(m && m.steps)
    ? m.steps.slice(0, MAX_CUSTOM_STEPS).map(sanitizeCustomStep) : []
}));

function saveCustom() {
  try { localStorage.setItem(CUSTOM_KEY, JSON.stringify(customMacros)); } catch {}
}

// Push every slot to the host; empty slots are explicitly cleared so a deleted
// macro can never keep firing from stale native state.
function pushCustomAll() {
  if (!window.chrome?.webview) return;
  for (let i = 0; i < MAX_CUSTOM; i++) {
    const slot = 'custom' + (i + 1);
    const m = customMacros[i];
    if (!m) {
      window.chrome.webview.postMessage(`en:${slot}:0`);
      window.chrome.webview.postMessage(`set:${slot}:steps:0`);
      continue;
    }
    window.chrome.webview.postMessage(`set:${slot}:trigger:${m.trigger || 'None'}`);
    window.chrome.webview.postMessage(`set:${slot}:steps:${m.steps.length}`);
    m.steps.forEach((s, si) => {
      const param = s.t === 'key' ? (s.p || 'None') : (s.t === 'delay' ? s.p : '-');
      window.chrome.webview.postMessage(`set:${slot}:s${si}:${s.t}:${param}`);
    });
    window.chrome.webview.postMessage(`en:${slot}:${m.enabled ? '1' : '0'}`);
  }
}

function mutateCustom(fn) {
  fn();
  saveCustom();
  renderCreator();
  pushCustomAll();
}

function buildCustomCard(m, idx) {
  const card = document.createElement('div');
  const cid = 'custom:' + m.id;
  card.className = 'mod-card' + (m.enabled ? ' enabled' : '') + (isCollapsed(cid) ? ' collapsed' : '');

  const hdr = document.createElement('div');
  hdr.className = 'mod-header';
  hdr.addEventListener('click', () => setCollapsed(cid, !isCollapsed(cid), card));

  const abbr = document.createElement('div');
  abbr.className = 'mod-abbr';
  abbr.textContent = 'C' + (idx + 1);

  const info = document.createElement('div');
  info.className = 'mod-info';
  const nm = document.createElement('div');
  nm.className = 'mod-name custom-name';
  nm.textContent = m.name;
  nm.title = t('creator.renameTitle');
  nm.addEventListener('click', async e => {
    e.stopPropagation();
    const name = await uiPrompt(t('creator.renameTitle'), m.name);
    if (name) mutateCustom(() => { m.name = String(name).slice(0, 24); });
  });
  const trig = document.createElement('div');
  trig.className = 'mod-sub';
  trig.textContent = t('creator.trigger') + ': ' + (m.trigger || 'None');
  info.append(nm, trig);

  const bind = document.createElement('div');
  bind.className = 'ctrl-bind';
  bind.textContent = m.trigger || 'None';
  bind.addEventListener('click', e => {
    e.stopPropagation();
    startCapture(key => {
      bind.classList.remove('listening');
      if (key) mutateCustom(() => { m.trigger = key; });
      else bind.textContent = m.trigger || 'None';
    }, bind);
    bind.textContent = '…';
    bind.classList.add('listening');
  });

  const power = document.createElement('button');
  power.className = 'mod-power';
  power.innerHTML = `<svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round"><path d="M18.36 6.64A9 9 0 1 1 5.64 5.64"/><line x1="12" y1="2" x2="12" y2="12"/></svg>`;
  power.addEventListener('click', e => {
    e.stopPropagation();
    mutateCustom(() => { m.enabled = !m.enabled; });
  });

  const del = document.createElement('button');
  del.className = 'creator-del';
  del.textContent = '×';
  del.addEventListener('click', async e => {
    e.stopPropagation();
    const ok = await uiConfirm(t('creator.deleteAsk').replace('{name}', m.name));
    if (ok) mutateCustom(() => { customMacros.splice(idx, 1); });
  });

  hdr.append(abbr, info, bind, makeCollapseBtn(cid, card), power, del);

  const ctrls = document.createElement('div');
  ctrls.className = 'mod-controls';

  m.steps.forEach((s, si) => {
    const row = document.createElement('div');
    row.className = 'ctrl-row';

    const num = document.createElement('div');
    num.className = 'step-num';
    num.textContent = si + 1;

    const lbl = document.createElement('div');
    lbl.className = 'ctrl-label';
    lbl.textContent = t('creator.t_' + s.t);
    row.append(num, lbl);

    if (s.t === 'key') {
      const pill = document.createElement('div');
      pill.className = 'ctrl-bind';
      pill.textContent = s.p || 'None';
      pill.addEventListener('click', () => {
        startCapture(key => {
          pill.classList.remove('listening');
          if (key) mutateCustom(() => { s.p = key; });
          else pill.textContent = s.p || 'None';
        }, pill);
        pill.textContent = '…';
        pill.classList.add('listening');
      });
      row.appendChild(pill);
    } else if (s.t === 'delay') {
      const wrap = document.createElement('div');
      wrap.className = 'ctrl-number-wrap';
      const input = document.createElement('input');
      input.type = 'number'; input.className = 'ctrl-number';
      input.value = s.p; input.min = 0; input.max = 10000;
      input.addEventListener('change', () => {
        mutateCustom(() => {
          let v = parseInt(input.value, 10);
          if (!Number.isFinite(v)) v = 50;
          s.p = Math.max(0, Math.min(10000, v));
        });
      });
      const unit = document.createElement('span');
      unit.className = 'ctrl-unit';
      unit.textContent = 'ms';
      wrap.append(input, unit);
      row.appendChild(wrap);
    } else {
      const st = document.createElement('div');
      st.className = 'step-static';
      st.textContent = s.t === 'lclick' ? 'LMB' : 'RMB';
      row.appendChild(st);
    }

    const btns = document.createElement('div');
    btns.className = 'step-btns';
    const up = document.createElement('button');
    up.className = 'mini-btn'; up.textContent = '↑'; up.disabled = si === 0;
    up.addEventListener('click', () => mutateCustom(() => {
      const tmp = m.steps[si - 1]; m.steps[si - 1] = m.steps[si]; m.steps[si] = tmp;
    }));
    const dn = document.createElement('button');
    dn.className = 'mini-btn'; dn.textContent = '↓'; dn.disabled = si === m.steps.length - 1;
    dn.addEventListener('click', () => mutateCustom(() => {
      const tmp = m.steps[si + 1]; m.steps[si + 1] = m.steps[si]; m.steps[si] = tmp;
    }));
    const rm = document.createElement('button');
    rm.className = 'mini-btn danger'; rm.textContent = '×';
    rm.addEventListener('click', () => mutateCustom(() => { m.steps.splice(si, 1); }));
    btns.append(up, dn, rm);
    row.appendChild(btns);

    ctrls.appendChild(row);
  });

  const addbar = document.createElement('div');
  addbar.className = 'creator-addbar';
  [['key', 'creator.add_key'], ['lclick', 'creator.add_lclick'],
   ['rclick', 'creator.add_rclick'], ['delay', 'creator.add_delay']].forEach(([type, label]) => {
    const b = document.createElement('button');
    b.className = 'btn-action';
    b.textContent = t(label);
    b.addEventListener('click', async () => {
      if (m.steps.length >= MAX_CUSTOM_STEPS) { await uiAlert(t('creator.steplimit')); return; }
      mutateCustom(() => {
        m.steps.push(type === 'key' ? { t: 'key', p: 'None' }
          : type === 'delay' ? { t: 'delay', p: 50 } : { t: type, p: '' });
      });
    });
    addbar.appendChild(b);
  });
  ctrls.appendChild(addbar);

  card.append(hdr, ctrls);
  return card;
}

function renderCreator() {
  const list = document.getElementById('creator-list');
  if (!list) return;
  list.innerHTML = '';
  if (!customMacros.length) {
    const empty = document.createElement('div');
    empty.className = 'creator-empty';
    empty.textContent = t('creator.empty');
    list.appendChild(empty);
  }
  customMacros.forEach((m, i) => list.appendChild(buildCustomCard(m, i)));
  const count = document.getElementById('creator-count');
  if (count) count.textContent = `${customMacros.length}/${MAX_CUSTOM}`;
  const btn = document.getElementById('btn-new-custom');
  if (btn) btn.disabled = customMacros.length >= MAX_CUSTOM;
}

const btnNewCustom = document.getElementById('btn-new-custom');
if (btnNewCustom) btnNewCustom.addEventListener('click', async () => {
  if (customMacros.length >= MAX_CUSTOM) { await uiAlert(t('creator.limit')); return; }
  const name = await uiPrompt(t('creator.newTitle'), 'Macro ' + (customMacros.length + 1));
  if (!name) return;
  mutateCustom(() => {
    customMacros.push({ id: 'c' + Math.random().toString(36).slice(2, 10), name: String(name).slice(0, 24), trigger: 'None', enabled: false, steps: [] });
  });
});

// ─── FIRST-RUN ONBOARDING ("How to use macro") ────────────────────────────
// Blurred intro over the live GUI, shown once on first launch.
// Reopen anytime with the "?" button in the titlebar.
const ONB_KEY = 'gm_onboarding_seen';
const onbOverlay = document.getElementById('onboarding-overlay');

function openOnboarding() {
  if (!onbOverlay) return;
  // re-trigger entrance animations on every open
  const card = onbOverlay.querySelector('.onb-card');
  onbOverlay.classList.remove('hidden', 'leaving');
  onbOverlay.setAttribute('aria-hidden', 'false');
  if (card) {
    card.style.animation = 'none';
    void card.offsetWidth;
    card.style.animation = '';
  }
}

function closeOnboarding() {
  if (!onbOverlay || onbOverlay.classList.contains('hidden')) return;
  try { localStorage.setItem(ONB_KEY, '1'); } catch {}
  onbOverlay.classList.add('leaving');
  onbOverlay.setAttribute('aria-hidden', 'true');
  setTimeout(() => {
    onbOverlay.classList.add('hidden');
    onbOverlay.classList.remove('leaving');
  }, 330);
}

const onbOk = document.getElementById('btn-onboarding-ok');
if (onbOk) onbOk.addEventListener('click', closeOnboarding);
const btnHelp = document.getElementById('btn-help');
if (btnHelp) btnHelp.addEventListener('click', openOnboarding);

let _onbSeen = false;
try { _onbSeen = !!localStorage.getItem(ONB_KEY); } catch {}
if (!_onbSeen) {
  // let the app fade in first, then pop the intro card
  setTimeout(openOnboarding, 450);
}


// ─── APP NAME (editable from Settings) ──────────────────────────────────────
const DEFAULT_APP_NAME = 'iWaitX Mod';
let appName = (localStorage.getItem('gm_app_name') || DEFAULT_APP_NAME).trim() || DEFAULT_APP_NAME;
function applyAppName(name, persist) {
  name = (name || '').trim().slice(0, 24) || DEFAULT_APP_NAME;
  appName = name;
  if (persist) { try { localStorage.setItem('gm_app_name', name); } catch {} }
  const el = document.getElementById('app-title-text');
  if (el) el.textContent = name;
  document.title = name;
  const inp = document.getElementById('app-name-input');
  if (inp && document.activeElement !== inp) inp.value = name;
  try { if (window.chrome?.webview) window.chrome.webview.postMessage('apptitle:' + name); } catch {}
}
(function initAppName() {
  const inp = document.getElementById('app-name-input');
  const save = document.getElementById('btn-app-name-save');
  const reset = document.getElementById('btn-app-name-reset');
  if (inp) {
    inp.value = appName;
    inp.addEventListener('keydown', e => { e.stopPropagation(); if (e.key === 'Enter') { applyAppName(inp.value, true); inp.blur(); } });
  }
  if (save) save.addEventListener('click', () => applyAppName(inp ? inp.value : appName, true));
  if (reset) reset.addEventListener('click', () => { if (inp) inp.value = DEFAULT_APP_NAME; applyAppName(DEFAULT_APP_NAME, true); });
  applyAppName(appName, false);
})();

// ─── CLICK SOUND (synthesized, no audio files) ──────────────────────────────
let clickSoundOn  = localStorage.getItem('gm_click_sound') !== 'false';
let clickVolume   = parseInt(localStorage.getItem('gm_click_vol') || '40', 10);
if (!(clickVolume >= 0 && clickVolume <= 100)) clickVolume = 40;
let _audioCtx = null;
function playClick() {
  if (!clickSoundOn || clickVolume <= 0) return;
  try {
    _audioCtx = _audioCtx || new (window.AudioContext || window.webkitAudioContext)();
    if (_audioCtx.state === 'suspended') _audioCtx.resume();
    const now = _audioCtx.currentTime;
    const osc = _audioCtx.createOscillator();
    const gain = _audioCtx.createGain();
    osc.type = 'triangle';
    osc.frequency.setValueAtTime(1100, now);
    osc.frequency.exponentialRampToValueAtTime(380, now + 0.05);
    const peak = 0.25 * (clickVolume / 100);
    gain.gain.setValueAtTime(0.0001, now);
    gain.gain.exponentialRampToValueAtTime(Math.max(peak, 0.0002), now + 0.004);
    gain.gain.exponentialRampToValueAtTime(0.0001, now + 0.07);
    osc.connect(gain); gain.connect(_audioCtx.destination);
    osc.start(now); osc.stop(now + 0.08);
  } catch {}
}
document.addEventListener('pointerdown', e => {
  if (e.button !== 0) return;
  if (e.target.closest('button, .nav-item, .toggle-pill, .theme-card, .font-option, .bg-mode, .ctrl-bind, .tb-btn')) playClick();
}, true);
(function initClickSound() {
  const tog = document.getElementById('toggle-click-sound');
  const vol = document.getElementById('click-volume');
  const volVal = document.getElementById('click-volume-value');
  const paint = () => {
    if (tog) { tog.dataset.on = clickSoundOn ? 'true' : 'false'; tog.classList.toggle('active', clickSoundOn); }
    if (vol) vol.value = clickVolume;
    if (volVal) volVal.textContent = clickVolume + '%';
  };
  paint();
  if (tog) tog.addEventListener('click', () => {
    clickSoundOn = !clickSoundOn;
    try { localStorage.setItem('gm_click_sound', clickSoundOn ? 'true' : 'false'); } catch {}
    paint();
    if (clickSoundOn) playClick();
  });
  if (vol) {
    vol.addEventListener('input', () => { clickVolume = parseInt(vol.value, 10) || 0; paint(); });
    vol.addEventListener('change', () => {
      try { localStorage.setItem('gm_click_vol', String(clickVolume)); } catch {}
      playClick();
    });
  }
})();


// ─── POLISH: ripple, card spotlight, toasts, active counter ─────────────────
function playTone(f1, f2, dur) {
  if (!clickSoundOn || clickVolume <= 0) return;
  try {
    _audioCtx = _audioCtx || new (window.AudioContext || window.webkitAudioContext)();
    if (_audioCtx.state === 'suspended') _audioCtx.resume();
    const now = _audioCtx.currentTime + 0.03;
    const osc = _audioCtx.createOscillator(), gain = _audioCtx.createGain();
    osc.type = 'sine';
    osc.frequency.setValueAtTime(f1, now);
    osc.frequency.exponentialRampToValueAtTime(f2, now + dur);
    const peak = 0.22 * (clickVolume / 100);
    gain.gain.setValueAtTime(0.0001, now);
    gain.gain.exponentialRampToValueAtTime(Math.max(peak, 0.0002), now + 0.01);
    gain.gain.exponentialRampToValueAtTime(0.0001, now + dur + 0.04);
    osc.connect(gain); gain.connect(_audioCtx.destination);
    osc.start(now); osc.stop(now + dur + 0.06);
  } catch {}
}

document.addEventListener('pointerdown', e => {
  if (e.button !== 0 || !e.target.closest) return;
  const el = e.target.closest('.btn-action, .modal-btn, .onb-cta, .mod-power, .tb-btn, .nav-item, .mini-btn');
  if (!el) return;
  el.classList.add('has-ripple');
  const r = el.getBoundingClientRect();
  const d = Math.max(r.width, r.height) * 2;
  const s = document.createElement('span');
  s.className = 'ripple';
  s.style.cssText = `width:${d}px;height:${d}px;left:${e.clientX - r.left - d / 2}px;top:${e.clientY - r.top - d / 2}px`;
  el.appendChild(s);
  setTimeout(() => s.remove(), 600);
}, true);

let _spRaf = 0, _spX = 0, _spY = 0, _spCard = null;
document.addEventListener('mousemove', e => {
  const c = e.target.closest && e.target.closest('.mod-card');
  if (!c) return;
  _spCard = c; _spX = e.clientX; _spY = e.clientY;
  if (_spRaf) return;
  _spRaf = requestAnimationFrame(() => {
    _spRaf = 0;
    const r = _spCard.getBoundingClientRect();
    _spCard.style.setProperty('--mx', (_spX - r.left) + 'px');
    _spCard.style.setProperty('--my', (_spY - r.top) + 'px');
  });
});

function showToast(text, on) {
  const host = document.getElementById('toast-host');
  if (!host) return;
  const t = document.createElement('div');
  t.className = 'toast ' + (on ? 'on' : 'off');
  const dot = document.createElement('i');
  const msg = document.createElement('span');
  msg.textContent = text;
  t.append(dot, msg);
  host.appendChild(t);
  while (host.children.length > 3) host.firstChild.remove();
  setTimeout(() => t.classList.add('leaving'), 1800);
  setTimeout(() => t.remove(), 2200);
}

(function initModuleWatch() {
  const content = document.getElementById('content');
  if (!content) return;
  const state = new WeakMap();
  const chipN = document.getElementById('active-chip-n');
  const chip = document.getElementById('active-chip');
  const refresh = () => {
    const n = document.querySelectorAll('.mod-card.enabled').length;
    if (chipN) chipN.textContent = n;
    if (chip) chip.classList.toggle('on', n > 0);
  };
  const seed = root => (root.querySelectorAll ? root.querySelectorAll('.mod-card') : []).forEach(c => state.set(c, c.classList.contains('enabled')));
  seed(content); refresh();
  new MutationObserver(muts => {
    const flips = [];
    muts.forEach(m => {
      if (m.type === 'childList') { m.addedNodes.forEach(n => { if (n.nodeType === 1) { if (n.classList.contains('mod-card')) state.set(n, n.classList.contains('enabled')); seed(n); } }); return; }
      const c = m.target;
      if (!c.classList || !c.classList.contains('mod-card')) return;
      const on = c.classList.contains('enabled');
      const prev = state.get(c);
      state.set(c, on);
      if (prev !== undefined && prev !== on) flips.push({ c, on });
    });
    refresh();
    if (!flips.length) return;
    const on = flips[flips.length - 1].on;
    if (flips.length === 1) {
      const nm = flips[0].c.querySelector('.mod-name');
      showToast((nm ? nm.textContent : 'Module') + (on ? '  ON' : '  OFF'), on);
    } else {
      showToast(flips.length + ' modules ' + (on ? 'ON' : 'OFF'), on);
    }
    on ? playTone(620, 1040, 0.09) : playTone(760, 380, 0.1);
  }).observe(content, { subtree: true, childList: true, attributes: true, attributeFilter: ['class'] });
})();
(function initFooterKey() {
  const fk = document.getElementById('footer-openkey');
  if (fk) fk.textContent = openKey;
})();

// ─── INIT ────────────────────────────────────────────────────────────────────
applyTheme(activeThemeId);
document.querySelectorAll('.font-option[data-font]').forEach(option =>
  option.addEventListener('click', () => applyFont(option.dataset.font)));
applyFont(activeFontId);
applyI18nStatic();
initBackground();
buildThemeGrid();
applyProfile(activeProfile);
renderProfiles();
renderCreator();
pushCustomAll();
