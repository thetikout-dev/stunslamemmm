// main.cpp  –  iWaitX Mod GUI + Macro Engine  [baza 17.08.2026; C++ z 12-13.09 (FIXED) utracony, do dorobienia: host-ready/cart/spammace/fixed-runtime]
// Win32 + WebView2, always-on-top, no taskbar, Insert to hide/show, streamproof toggle.
// Macro engine (mods / SendInput / runners / hooks) ported from golden-macro-master.

#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <windowsx.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <wrl.h>
#include <wil/com.h>
#include "WebView2.h"

#include <string>
#include <sstream>
#include <fstream>
#include <filesystem>
#include <atomic>
#include <thread>
#include <vector>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwctype>
#include <mmsystem.h>
#include "resource.h"

#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "winmm.lib")

using namespace Microsoft::WRL;

// ── macro engine: settings ────────────────────────────────────────────────────
namespace mods {
    // crystalpvp
    bool anchor_en = true;   int anchor_key = 0;     int anchor_mode = 0;
    bool glow_en = true;     int glow_key = 0;       int glow_mode = 0;
    bool explode_en = true;  int explode_key = 0;    int explode_mode = 0;
    bool trigger_en = true;  int trigger_key = 0;    int trigger_mode = 0;
    int  delay = 50;

    // AutoHitCrystal (1:1 z 198 Macros Hit Crystal: delay 50 / delayMax 62,
    // sloty Obsidian=2, Crystal=3 — jeden delay losowany MIN-MAX na kazda akcje)
    bool hitc_en = true;       int hitc_key = 0;        int hitc_mode = 0;
    int  obsidian_key = 0;     int obsidian_mode = 0;
    int  crystal_key = 0;      int crystal_mode = 0;
    int  hitc_swap_delay = 50;   // 198 MIN (ms)
    int  hitc_delay_max = 62;    // 198 MAX (ms): kazdy odstep = rand(MIN, MAX)
    int  hitc_place_cps = 15;    // legacy (stare configi) — runner juz nie uzywa
    int  hitc_break_cps = 6;     // legacy (stare configi) — runner juz nie uzywa
    std::atomic<bool> hitc_held{ false };
    int  hitc_explode_delay = 50;

    // 198-parity modules (opcje 1:1 z 198 Macros: keybind + sloty + delay MIN-MAX)
    // Breach Swap (Mace 5, Sword 1, 50-62)
    bool breachswap_en = false; int breachswap_key = 0; int breachswap_mode = 0;
    int  breachswap_mace_key = 0; int breachswap_mace_mode = 0;
    int  breachswap_sword_key = 0; int breachswap_sword_mode = 0;
    int  breachswap_delay = 50; int breachswap_delay_max = 62;
    // Spear Attribute Swap (Spear 6, Sword 1, 50-62)
    bool spearswap_en = false; int spearswap_key = 0; int spearswap_mode = 0;
    int  spearswap_spear_key = 0; int spearswap_spear_mode = 0;
    int  spearswap_sword_key = 0; int spearswap_sword_mode = 0;
    int  spearswap_delay = 50; int spearswap_delay_max = 62;
    // Offhand Hotbar Totem (Totem 8, Swap Hands F, 50-62)
    bool offhandtotem_en = false; int offhandtotem_key = 0; int offhandtotem_mode = 0;
    int  offhandtotem_totem_key = 0; int offhandtotem_totem_mode = 0;
    int  offhandtotem_hands_key = 0; int offhandtotem_hands_mode = 0;
    int  offhandtotem_delay = 50; int offhandtotem_delay_max = 62;
    // Anchor Pearl (Anchor 5, Glow 6, Pearl 8, 50-62; 198 keybind ESC -> domyslnie None)
    bool anchorpearl_en = false; int anchorpearl_key = 0; int anchorpearl_mode = 0;
    int  anchorpearl_anchor_key = 0; int anchorpearl_anchor_mode = 0;
    int  anchorpearl_glow_key = 0; int anchorpearl_glow_mode = 0;
    int  anchorpearl_pearl_key = 0; int anchorpearl_pearl_mode = 0;
    int  anchorpearl_delay = 50; int anchorpearl_delay_max = 62;
    // Cart basic (Bow 1, Rails 2, TNT 3, 175-218)
    bool cartbasic_en = false; int cartbasic_key = 0; int cartbasic_mode = 0;
    int  cartbasic_bow_key = 0; int cartbasic_bow_mode = 0;
    int  cartbasic_rail_key = 0; int cartbasic_rail_mode = 0;
    int  cartbasic_tnt_key = 0; int cartbasic_tnt_mode = 0;
    int  cartbasic_delay = 175; int cartbasic_delay_max = 218;
    // Sprint (Sprint Key CTRL; 198 keybind W -> domyslnie None zeby nie zjadac W)
    bool sprint_en = false; int sprint_key = 0; int sprint_mode = 0;
    int  sprint_sprint_key = 0; int sprint_sprint_mode = 0;
    std::atomic<bool> sprint_held{ false };
    // W Tap (Forward W, 40-52)
    bool wtap_en = false; int wtap_key = 0; int wtap_mode = 0;
    int  wtap_forward_key = 0; int wtap_forward_mode = 0;
    int  wtap_delay = 40; int wtap_delay_max = 52;
    // Slow Hit Crystal (te same opcje co Hit Crystal: V, 2, 3, 50-62; wolniejszy timing)
    bool slowhit_en = false; int slowhit_key = 0; int slowhit_mode = 0;
    int  slowhit_obsidian_key = 0; int slowhit_obsidian_mode = 0;
    int  slowhit_crystal_key = 0; int slowhit_crystal_mode = 0;
    int  slowhit_delay = 50; int slowhit_delay_max = 62;
    std::atomic<bool> slowhit_held{ false };

    // totem
    bool totem_en = false;       int totem_key = 0;       int totem_mode = 0;
    int  totem_slot_key = 0;     int totem_slot_mode = 0;
    int  totem_swap_key = 'F';  int totem_swap_mode = 0;
    int  totem_delay = 50;

    // double anchor
    bool danchor_en = false;     int danchor_key = 0;       int danchor_mode = 0;
    int  danchor_delay = 50;
    int  danchor_reload_delay = 50;
    int  danchor_anchor_key = 0; int danchor_anchor_mode = 0;
    int  danchor_glow_key = 0;   int danchor_glow_mode = 0;
    int  danchor_explode_key = 0; int danchor_explode_mode = 0;

    // anchor dash
    bool dash_en = false;         int dash_key = 0;          int dash_mode = 0;
    int  dash_delay = 50;
    int  dash_anchor_key = 0;     int dash_anchor_mode = 0;
    int  dash_glow_key = 0;       int dash_glow_mode = 0;
    int  dash_explode_key = 0;    int dash_explode_mode = 0;
    int  dash_pearl_key = 0;      int dash_pearl_mode = 0;

    // sword
    bool autocrit_en = true;   int autocrit_delay = 180; int autocrit_key = 0;  int autocrit_mode = 0;
    bool autoblock_en = false; int autoblock_delay = 60; int autoblock_key = 0; int autoblock_mode = 0;
    bool reach_en = false;     int reach_dist = 3;       int reach_key = 0;     int reach_mode = 0;

    // auto shield break (sword tab)
    bool shieldbreak_en = false; int shieldbreak_key = 0;           int shieldbreak_mode = 0;
    int shieldbreak_axe_key = 0; int shieldbreak_axe_mode = 0;
    int shieldbreak_return_key = 0; int shieldbreak_return_mode = 0;
    int shieldbreak_delay = 50;

    // kb displace (sword tab)
    bool kbdisplace_en = false; int kbdisplace_key = 0;           int kbdisplace_mode = 0;
    bool kbdisplace_dir = false; // false = left, true = right
    int kbdisplace_sens = 100;
    int kbdisplace_hold = 120;
    int kbdisplace_delay = 0;

    // triggerbot (sword tab)
    bool triggerbot_en = false;
    bool triggerbot_crit_only = false;
    bool triggerbot_both = false;
    int triggerbot_r = 255; int triggerbot_g = 51; int triggerbot_b = 51;
    int triggerbot_cr = 0; int triggerbot_cg = 130; int triggerbot_cb = 255;
    int triggerbot_tolerance = 20;
    int triggerbot_cooldown = 500;
    int triggerbot_crit_delay = 94;
    int triggerbot_both_delay = 94;
    bool triggerbot_full_charge = true;
    int triggerbot_charge_ms = 625;
    bool triggerbot_wtap = false;   // W-tap: release W briefly, then hold again before each hit
    bool triggerbot_stap = false;   // S-tap: quick S press before each hit
    int triggerbot_tap_ms = 80;     // tap length in ms

    // mace
    bool wind_en = false;  int wind_delay = 150; int wind_key = 0;  int wind_mode = 0;
    bool jump_en = true;   int jump_delay = 100; int jump_key = 0;      int jump_mode = 0;
    bool boost_en = false; int boost_dist = 8;   int boost_key = 0;     int boost_mode = 0;

    // auto pearl catch (mace tab)
    bool pearlcatch_en = false; int pearlcatch_key = 0;              int pearlcatch_mode = 0;
    int pearlcatch_pearl_key = 0; int pearlcatch_pearl_mode = 0;
    int pearlcatch_wind_key = 0;  int pearlcatch_wind_mode = 0;
    int pearlcatch_return_key = 0; int pearlcatch_return_mode = 0;
    int pearlcatch_delay = 50;

    // stun slam (mace tab)
    bool stunslam_en = false; int stunslam_key = 0;              int stunslam_mode = 0;
    int stunslam_axe_key = 0; int stunslam_axe_mode = 0;
    int stunslam_mace_key = 0; int stunslam_mace_mode = 0;
    int stunslam_return_key = 0; int stunslam_return_mode = 0;
    int stunslam_delay = 50;

    // creeper macro (modern tab)
    bool creeper_en = false;       int creeper_key = 0;           int creeper_mode = 0;
    int creeper_slot_key = 0;      int creeper_slot_mode = 0;
    int creeper_return_key = 0;    int creeper_return_mode = 0;
    int creeper_pitch_down = 45;   // degrees to look down
    int creeper_place_delay = 50;  // delay before place
    int creeper_attack_delay = 50; // delay before attack
    int creeper_delay = 50;        // main delay

    // lunge swap (modern tab) - spear lunge
    bool lungeswap_en = false;     int lungeswap_key = 0;         int lungeswap_mode = 0;
    int lungeswap_spear_key = 0;   int lungeswap_spear_mode = 0;
    int lungeswap_return_key = 0;  int lungeswap_return_mode = 0;
    int lungeswap_fist_key = 0;    int lungeswap_fist_mode = 0;
    std::atomic<bool> lungeswap_pending{ false };
    int lungeswap_dash_delay = 50; // delay after dash
    int lungeswap_delay = 50;      // main delay

    // fast exp (crystal tab) - hold: spam RMB ~30 CPS
    bool fastxp_en = false;       int fastxp_key = 0;   int fastxp_mode = 0;
    std::atomic<bool> fastxp_held{ false };

    // auto crystal (crystal tab) - hold: place (RMB) + hit (LMB) in a loop
    bool autocry_en = false;      int autocry_key = 0;            int autocry_mode = 0;
    int  autocry_crystal_key = 0; int autocry_crystal_mode = 0;
    int  autocry_delay = 50;
    std::atomic<bool> autocry_held{ false };

    // OP hitcrystal = useandpray (crystal tab) - hold: obsidian once, then crystal spam
    bool opch_en = false;         int opch_key = 0;               int opch_mode = 0;
    int  opch_obsidian_key = 0;   int opch_obsidian_mode = 0;
    int  opch_crystal_key = 0;    int opch_crystal_mode = 0;
    int  opch_swap_delay = 50;
    int  opch_spam_delay = 50;
    std::atomic<bool> opch_held{ false };

    // spam mace (mace tab) - hold: LMB spam at selected CPS
    bool spammace_en = false;     int spammace_key = 0;           int spammace_mode = 0;
    int  spammace_mace_key = 0;   int spammace_mace_mode = 0;
    int  spammace_cps = 20;
    std::atomic<bool> spammace_held{ false };

    // stun web (sword tab) - one-shot: axe break shield, web place, return
    bool stunweb_en = false;      int stunweb_key = 0;            int stunweb_mode = 0;
    int  stunweb_axe_key = 0;     int stunweb_axe_mode = 0;
    int  stunweb_web_key = 0;     int stunweb_web_mode = 0;
    int  stunweb_return_key = 0;  int stunweb_return_mode = 0;
    int  stunweb_delay = 50;

    // safe anchor (crystal tab) - one-shot: place, charge, look down + charge,
    // look back up, end on totem. NO explode.
    bool safeanchor_en = false;   int safeanchor_key = 0;         int safeanchor_mode = 0;
    int  safeanchor_anchor_key = 0; int safeanchor_anchor_mode = 0;
    int  safeanchor_glow_key = 0;   int safeanchor_glow_mode = 0;
    int  safeanchor_totem_key = 0;  int safeanchor_totem_mode = 0;
    int  safeanchor_flick_dist = 300;       // smooth flick distance (mouse counts)
    int  safeanchor_flick_steps = 5;        // flick smoothing steps
    int  safeanchor_flick_step_delay = 2;   // ms between flick steps (legacy)
    int  safeanchor_delay = 75;               // 198 MIN (ms)
    int  safeanchor_delay_max = 93;           // 198 MAX (ms)

    // crouch safe anchor (crystal tab) - one-shot: place, charge, sneak-place
    // glowstone, end on return. NO explode.
    bool canchor_en = false;      int canchor_key = 0;          int canchor_mode = 0;
    int  canchor_anchor_key = 0;  int canchor_anchor_mode = 0;
    int  canchor_glow_key = 0;    int canchor_glow_mode = 0;
    int  canchor_totem_key = 0;   int canchor_totem_mode = 0;
    int  canchor_delay = 60;      // one MC tick per step (clamped 10..500 in runner)

    // inventory totem (crystal tab) - passive: pre-swap to totem right before EQ opens
    bool invtotem_en = false;
    int  invtotem_eq_key = 0;     int invtotem_eq_mode = 0;
    int  invtotem_totem_key = 0;  int invtotem_totem_mode = 0;
    int  invtotem_delay = 10;

    // key pearl (crystal tab) - one-shot: swap to pearl slot, throw, swap back
    bool keypearl_en = false;       int keypearl_key = 0;             int keypearl_mode = 0;
    int  keypearl_pearl_key = 0;    int keypearl_pearl_mode = 0;
    int  keypearl_return_key = 0;   int keypearl_return_mode = 0;
    bool cart_en = false;         int cart_key = 0;               int cart_mode = 0;
    int  cart_rail_key = 0;       int cart_rail_mode = 0;
    int  cart_cart_key = 0;       int cart_cart_mode = 0;
    int  cart_flint_key = 0;      int cart_flint_mode = 0;
    int  cart_crossbow_key = 0;   int cart_crossbow_mode = 0;
    int  cart_delay = 50;         int cart_swap_delay = 50;       int cart_shoot_delay = 50;
    bool cart_snap = false;
    int  cart_snap_down = 120;    int cart_snap_up = 30;          int cart_snap_speed = 10;
    int  cart_snap_delay = 50;    int cart_return_delay = 350;

    // panic attack (settings)
    bool panic_en = false;
    int panic_key1 = 0;            // primary bind
    int panic_key2 = 0;            // optional second key (both must be pressed together)
    bool panic_active = false;     // currently in panic state

    // chat pause (settings): opening chat pauses all macros for a moment
    bool chatpause_en = false;
    int chatpause_key = 0;         // chat open bind (usually T)
    int chatpause_duration_ms = 1000;

    // panic key (settings): one press kills ALL macros, press again to re-enable
    bool panickey_en = false;
    int panickey_key = 0;

    // humanize (settings): randomize click holds + gaps so spam looks human.
    // Holds vary everywhere; extra gaps only in spam loops so one-shot combos
    // (lunge/anchor tick windows) stay sample-exact.
    bool humanize_en = false;
    int humanize_press_min = 8;
    int humanize_press_max = 18;
    int humanize_rel_min = 0;
    int humanize_rel_max = 8;

    // custom block macros (creator page): 20 slots x 24 steps.
    // step type: 0 = key tap (param VK), 1 = left click, 2 = right click, 3 = delay ms.
    struct CustomStep { int type = -1; int param = 0; };
    struct CustomMacro { bool en = false; int trigger = 0; int nsteps = 0; CustomStep steps[24]; };
    CustomMacro customs[20];
}

static std::atomic<bool> g_running{ false };
static std::atomic<bool> g_macro_enabled{ true };
static HWND g_hwnd = nullptr;
// "Only in Minecraft" (Settings, default ON like the GUI). Updated via
// WebView message "minecraft_only:on/off". When true, macros only fire while
// a Minecraft window is focused (title contains "Minecraft" or GLFW class).
static bool g_minecraft_only = true;

static bool IsMinecraftForeground() {
    HWND fg = GetForegroundWindow();
    if (!fg) return false;
    wchar_t title[256] = {};
    GetWindowTextW(fg, title, (int)(sizeof(title) / sizeof(title[0])));
    for (wchar_t* p = title; *p; ++p) *p = (wchar_t)towlower(*p);
    if (wcsstr(title, L"minecraft")) return true;
    wchar_t cls[128] = {};
    GetClassNameW(fg, cls, (int)(sizeof(cls) / sizeof(cls[0])));
    for (wchar_t* p = cls; *p; ++p) *p = (wchar_t)towlower(*p);
    if (wcsstr(cls, L"glfw")) return true;
    return false;
}

HHOOK g_hook = nullptr;
HHOOK g_mouseHook = nullptr;

// ── macro engine: input helpers ───────────────────────────────────────────────
static LARGE_INTEGER g_freq;
static bool g_freq_ready = false;

static double NowMs() {
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart * 1000.0 / (double)g_freq.QuadPart;
}

// ── chat pause: opening chat freezes all macros for chatpause_duration_ms ────
static double g_chatpause_until = 0.0;

static bool ChatPaused() {
    return mods::chatpause_en && mods::chatpause_key != 0
        && NowMs() < g_chatpause_until;
}

// ── hold-to-repeat: keep one-shot macros firing while the trigger is held ───
// Windows stops auto-repeating a held key as soon as ANY other key is pressed,
// so one-shot macros (anchor, pearl catch, ...) silently "stopped" when the user
// touched movement keys. Runners now re-check the PHYSICAL trigger state when a
// sequence finishes and hand the next burst to a fresh thread. Tapping still
// fires exactly once; holding repeats until release. Repeats also re-check the
// kill-switches, chat pause and MC focus, so alt-tabbing mid-hold can't spray
// inputs onto the desktop.
// Trigger VK of the currently running macro (set at the hook site that fired it;
// the low-level hook callbacks all run on one thread, so a plain int is fine).
static int g_running_trigger_vk = 0;

static bool ShouldRepeatFire(int triggerVk, bool enabledFlag) {
    if (!enabledFlag || triggerVk == 0) return false;
    if (!g_macro_enabled.load() || ChatPaused()) return false;
    if ((GetAsyncKeyState(triggerVk) & 0x8000) == 0) return false; // physically released
    if (GetForegroundWindow() == g_hwnd) return false;
    if (g_minecraft_only && !IsMinecraftForeground()) return false;
    return true;
}

static void PreciseSleep(double ms) {
    if (!g_freq_ready) {
        QueryPerformanceFrequency(&g_freq);
        g_freq_ready = true;
    }
    double start = NowMs();
    double target = start + ms;
    if (ms > 1.0)
        Sleep((DWORD)(ms - 1.0));
    while (NowMs() < target) {
        if ((target - NowMs()) > 0.2)
            SwitchToThread();
    }
}

static int TickJitter() {
    return rand() % 2;
}

static void SleepTicks(int ticks) {
    if (ticks < 1) ticks = 1;
    PreciseSleep((double)ticks * 5.0 + (double)TickJitter());
}

static int MsToTicks(int ms) {
    if (ms <= 0) return 1;
    return (ms + 4) / 5;
}

static constexpr double MIN_HOLD_MS = 16.0;   // ~1 frame @60Hz, bezpieczne dla wszystkich systemów

void SendScanKey(WORD vk, bool down) {
    INPUT in = {};
    in.type = INPUT_KEYBOARD;
    in.ki.wScan = (WORD)MapVirtualKeyW(vk, MAPVK_VK_TO_VSC);
    in.ki.dwFlags = KEYEVENTF_SCANCODE;
    if (!down) in.ki.dwFlags |= KEYEVENTF_KEYUP;
    switch (vk) {
        case VK_RSHIFT: case VK_RCONTROL: case VK_RMENU:
        case VK_INSERT: case VK_DELETE: case VK_HOME: case VK_END:
        case VK_PRIOR: case VK_NEXT: case VK_UP: case VK_DOWN:
        case VK_LEFT: case VK_RIGHT: case VK_LWIN: case VK_RWIN:
            in.ki.dwFlags |= KEYEVENTF_EXTENDEDKEY; break;
        default: break;
    }
    SendInput(1, &in, sizeof(INPUT));
}

void SendVkPress(WORD vk) {
    if (vk == VK_XBUTTON1 || vk == VK_XBUTTON2) {
        DWORD data = (vk == VK_XBUTTON2) ? XBUTTON2 : XBUTTON1;
        INPUT in = {};
        in.type = INPUT_MOUSE;
        in.mi.dwFlags = MOUSEEVENTF_XDOWN;
        in.mi.mouseData = data;
        SendInput(1, &in, sizeof(INPUT));
        PreciseSleep(MIN_HOLD_MS);
        in.mi.dwFlags = MOUSEEVENTF_XUP;
        SendInput(1, &in, sizeof(INPUT));
        return;
    }
    SendScanKey(vk, true);
    PreciseSleep(MIN_HOLD_MS);
    SendScanKey(vk, false);
}

void SendMouseClick(DWORD down, DWORD up) {
    INPUT in = {};
    in.type = INPUT_MOUSE;
    in.mi.dwFlags = down;
    SendInput(1, &in, sizeof(INPUT));
    PreciseSleep(MIN_HOLD_MS);
    in.mi.dwFlags = up;
    SendInput(1, &in, sizeof(INPUT));
}

// Humanized click hold: fixed base when humanize is off, otherwise a random
// hold in [press_min, press_max]ms. (MSVC rand() is thread-safe.)
static int HumanHoldMs(int baseMs) {
    if (!mods::humanize_en) return baseMs;
    int lo = mods::humanize_press_min;
    int hi = mods::humanize_press_max;
    if (hi < lo) hi = lo;
    if (lo < 1) lo = 1;
    if (hi < 1) hi = 1;
    return (hi > lo) ? (lo + (rand() % (hi - lo + 1))) : lo;
}

// Extra human gap after a spam click. Called ONLY in spam loops (never in
// one-shot combo sequences) so tick-exact macros can't drift.
static void HumanizeGap() {
    if (!mods::humanize_en) return;
    int lo = mods::humanize_rel_min;
    int hi = mods::humanize_rel_max;
    if (hi < lo) hi = lo;
    if (lo < 0) lo = 0;
    int g = (hi > lo) ? (lo + (rand() % (hi - lo + 1))) : lo;
    if (g > 0) PreciseSleep((double)g);
}

static void SendKeyTapFast(WORD vk) {
    if (vk == VK_XBUTTON1 || vk == VK_XBUTTON2) {
        DWORD data = (vk == VK_XBUTTON2) ? XBUTTON2 : XBUTTON1;
        INPUT in = {};
        in.type = INPUT_MOUSE;
        in.mi.dwFlags = MOUSEEVENTF_XDOWN;
        in.mi.mouseData = data;
        SendInput(1, &in, sizeof(INPUT));
        PreciseSleep(MIN_HOLD_MS);
        in.mi.dwFlags = MOUSEEVENTF_XUP;
        SendInput(1, &in, sizeof(INPUT));
        return;
    }
    SendScanKey(vk, true);
    PreciseSleep(MIN_HOLD_MS);
    SendScanKey(vk, false);
}

static void SendMouseTapFast(DWORD down, DWORD up) {
    INPUT in = {};
    in.type = INPUT_MOUSE;
    in.mi.dwFlags = down;
    SendInput(1, &in, sizeof(INPUT));
    PreciseSleep((double)HumanHoldMs((int)MIN_HOLD_MS));
    in.mi.dwFlags = up;
    SendInput(1, &in, sizeof(INPUT));
}

// Short click pulse for high-rate spam loops: the standard 16ms hold caps
// achievable CPS and smears per-button timing, so spam loops use ~4ms.
static void SendMouseTapShort(DWORD down, DWORD up) {
    INPUT in = {};
    in.type = INPUT_MOUSE;
    in.mi.dwFlags = down;
    SendInput(1, &in, sizeof(INPUT));
    PreciseSleep((double)HumanHoldMs(4));
    in.mi.dwFlags = up;
    SendInput(1, &in, sizeof(INPUT));
}

// Crystal placement/breaking needs a short input pulse, not a frame-long hold.
static void SendKeyTapHold(WORD vk) {
    if (vk == VK_XBUTTON1 || vk == VK_XBUTTON2) {
        DWORD data = (vk == VK_XBUTTON2) ? XBUTTON2 : XBUTTON1;
        INPUT in = {};
        in.type = INPUT_MOUSE;
        in.mi.dwFlags = MOUSEEVENTF_XDOWN;
        in.mi.mouseData = data;
        SendInput(1, &in, sizeof(INPUT));
        PreciseSleep(MIN_HOLD_MS);
        in.mi.dwFlags = MOUSEEVENTF_XUP;
        SendInput(1, &in, sizeof(INPUT));
        return;
    }
    INPUT in = {};
    in.type = INPUT_KEYBOARD;
    in.ki.wScan = (WORD)MapVirtualKeyW(vk, MAPVK_VK_TO_VSC);
    in.ki.dwFlags = KEYEVENTF_SCANCODE;
    switch (vk) {
        case VK_RSHIFT: case VK_RCONTROL: case VK_RMENU:
        case VK_INSERT: case VK_DELETE: case VK_HOME: case VK_END:
        case VK_PRIOR: case VK_NEXT: case VK_UP: case VK_DOWN:
        case VK_LEFT: case VK_RIGHT: case VK_LWIN: case VK_RWIN:
            in.ki.dwFlags |= KEYEVENTF_EXTENDEDKEY; break;
        default: break;
    }
    SendInput(1, &in, sizeof(INPUT));
    PreciseSleep(MIN_HOLD_MS);
    in.ki.dwFlags |= KEYEVENTF_KEYUP;
    SendInput(1, &in, sizeof(INPUT));
}

// ── debug log console ──────────────────────────────────────────────────────
static bool g_log_console = false;

static void LogMsg(const char* fmt, ...) {
    if (!g_log_console) return;
    SYSTEMTIME st;
    GetLocalTime(&st);
    fprintf(stdout, "[%02d:%02d:%02d.%03d] ", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
    va_list args;
    va_start(args, fmt);
    vfprintf(stdout, fmt, args);
    va_end(args);
    fprintf(stdout, "\n");
    fflush(stdout);
}

static void ToggleLogConsole(bool on) {
    if (on && !g_log_console) {
        AllocConsole();
        FILE* f = nullptr;
        freopen_s(&f, "CONOUT$", "w", stdout);
        freopen_s(&f, "CONOUT$", "w", stderr);
        SetConsoleTitleA("iWaitX Mod - Debug Logs");
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode = 0;
        GetConsoleMode(hOut, &mode);
        SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        g_log_console = true;
        LogMsg("=== Debug console opened ===");
    } else if (!on && g_log_console) {
        g_log_console = false;
        FreeConsole();
    }
}

// ── macro engine: runners ─────────────────────────────────────────────────────
// BACKUP: backup_single_anchor_20260916_205848\main.cpp.bak (oryginalny wolny RunMacro)
// FAST: zero SleepTicks, back-to-back tap + click, delay=0 = prawdziwe 0.
// Forward declarations (hold-to-repeat handoff at the end of each runner starts
// the next burst through these, so the next run re-checks its preconditions).
void StartMacroThread();
void StartDoubleAnchorMacroThread();
void StartDashMacroThread();
void StartShieldBreakMacroThread();
void StartPearlCatchMacroThread();
void StartStunSlamMacroThread();
void StartKeyPearlMacroThread();
void StartCreeperMacroThread();
void StartTotemMacroThread();
void StartKBDisplaceMacroThread();
void StartStunWebMacroThread();
void StartSafeAnchorMacroThread();
void StartCrouchSafeAnchorMacroThread();
void StartCartMacroThread();
void StartHitCrystalMacroThread();
void StartBreachSwapMacroThread();
void StartSpearSwapMacroThread();
void StartOffhandTotemMacroThread();
void StartAnchorPearlMacroThread();
void StartCartBasicMacroThread();
void StartSprintMacroThread();
void StartWTapMacroThread();
void StartSlowHitMacroThread();
void StartCustomMacroThread(int idx);
void RunMacro(int delay) {
    const bool anchor  = mods::anchor_en  && mods::anchor_key;
    const bool glow    = mods::glow_en    && mods::glow_key;
    const bool explode = mods::explode_en && mods::explode_key;

    if (!anchor && !glow && !explode) { g_running = false; return; }

    LogMsg("[Single Anchor FAST] delay=%d  anchor=%s  glow=%s  explode=%s",
           delay, anchor ? "ON" : "off", glow ? "ON" : "off", explode ? "ON" : "off");
    double t0 = NowMs();

    if (anchor) {
        LogMsg("  -> anchor key=0x%02X", mods::anchor_key);
        SendKeyTapFast((WORD)mods::anchor_key);
        PreciseSleep(2.0);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    }
    if (!g_running.load()) { g_running = false; return; }
    if (delay > 0) PreciseSleep((double)delay);
    if (glow) {
        LogMsg("  -> glow key=0x%02X", mods::glow_key);
        SendKeyTapFast((WORD)mods::glow_key);
        PreciseSleep(2.0);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    }
    if (!g_running.load()) { g_running = false; return; }
    if (delay > 0) PreciseSleep((double)delay);
    if (explode) {
        LogMsg("  -> explode key=0x%02X", mods::explode_key);
        SendKeyTapFast((WORD)mods::explode_key);
        PreciseSleep(2.0);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    }
    LogMsg("[Single Anchor FAST] done  total=%.1fms", NowMs() - t0);
    // Hold-to-repeat (see ShouldRepeatFire): trigger still physically held ->
    // next burst via a fresh thread (re-checks preconditions). Tap = one shot.
    if (ShouldRepeatFire(mods::trigger_key, mods::trigger_en)) { StartMacroThread(); return; }
    g_running = false;
}

static FILE* OpenDebugLog(const char* name) {
    char path[MAX_PATH];
    GetTempPathA(MAX_PATH, path);
    strcat_s(path, MAX_PATH - strlen(path), name);
    FILE* f = nullptr;
    fopen_s(&f, path, "a");
    return f;
}

static void TotemDebug(const char* msg) {
    FILE* f = OpenDebugLog("gm_totem_dbg.txt");
    if (f) { fprintf(f, "%s\n", msg); fclose(f); }
}

// AutoHitCrystal 1:1 z 198 Macros Hit Crystal.
// "Places obsidian once, then while held spams right-click to place and
//  left-click to break" — jeden delay losowany MIN-MAX (50-62) na kazdy odstep.
// Opcje: Hold key + Obsidian slot + Crystal slot + Delay + DelayMax. Bez suwakow CPS.
// 198 defaults: keybind V, Obsidian Slot 2, Crystal Slot 3.
static int HitcRand(int loMs, int hiMs) {
    if (loMs < 0) loMs = 0; if (hiMs < 0) hiMs = 0;
    if (loMs > 1000) loMs = 1000; if (hiMs > 1000) hiMs = 1000;
    if (hiMs < loMs) hiMs = loMs;
    return (hiMs > loMs) ? (loMs + (rand() % (hiMs - loMs + 1))) : loMs;
}
void RunHitCrystalMacro() {
    if (!mods::hitc_en || !mods::obsidian_key || !mods::crystal_key) { g_running = false; return; }
    double t0 = NowMs();
    int lo = mods::hitc_swap_delay;
    int hi = mods::hitc_delay_max;
    if (hi < lo) hi = lo;
    LogMsg("[HitCrystal] obsidian=0x%02X crystal=0x%02X delay=%d-%d",
           mods::obsidian_key, mods::crystal_key, lo, hi);

    // 1. obsidian slot + place once
    SendKeyTapFast((WORD)mods::obsidian_key);
    PreciseSleep(3.0);
    if (!g_running.load() || !mods::hitc_held.load()) { g_running = false; return; }
    SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP); // place obsidian
    // 2. swap wait (198: ten sam delay MIN-MAX)
    PreciseSleep((double)HitcRand(lo, hi));
    if (!g_running.load() || !mods::hitc_held.load()) { g_running = false; return; }
    // 3. crystal slot, potem petla place/break na jednym delayu
    SendKeyTapFast((WORD)mods::crystal_key);
    PreciseSleep(3.0);
    while (g_running.load() && mods::hitc_en && mods::hitc_held.load()) {
        // Stop spamming when alt-tabbed out with "Only in Minecraft" on.
        if (g_minecraft_only && !IsMinecraftForeground()) break;
        SendMouseTapShort(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP); // place
        PreciseSleep((double)HitcRand(lo, hi));
        if (!g_running.load() || !mods::hitc_held.load()) break;
        SendMouseTapShort(MOUSEEVENTF_LEFTDOWN, MOUSEEVENTF_LEFTUP);   // break
        PreciseSleep((double)HitcRand(lo, hi));
        if (!g_running.load() || !mods::hitc_held.load()) break;
    }
    LogMsg("[HitCrystal] done  total=%.1fms", NowMs() - t0);
    g_running = false;
}

void RunTotemMacro(int delay) {
    LogMsg("[Totem] slot=0x%02X  swap=0x%02X  delay=%d", mods::totem_slot_key, mods::totem_swap_key, delay);
    if (mods::totem_slot_key) {
        LogMsg("  -> slot key=0x%02X", mods::totem_slot_key);
        SendKeyTapFast((WORD)mods::totem_slot_key);
        SleepTicks(MsToTicks(mods::totem_delay));
    }
    if (mods::totem_swap_key) {
        LogMsg("  -> swap key=0x%02X", mods::totem_swap_key);
        SendKeyTapFast((WORD)mods::totem_swap_key);
    }
    LogMsg("[Totem] done");
    // Hold-to-repeat (see ShouldRepeatFire): trigger still physically held ->
    // next burst via a fresh thread (re-checks preconditions). Tap = one shot.
    if (ShouldRepeatFire(mods::totem_key, mods::totem_en)) { StartTotemMacroThread(); return; }
    g_running = false;
}

void RunDoubleAnchorMacro(int delay) {
    int ak = mods::danchor_anchor_key ? mods::danchor_anchor_key : mods::anchor_key;
    int gk = mods::danchor_glow_key ? mods::danchor_glow_key : mods::glow_key;
    int ek = mods::danchor_explode_key ? mods::danchor_explode_key : ak;

    if (!mods::danchor_en || (!ak && !gk && !ek)) { g_running = false; return; }
    double t0 = NowMs();
    LogMsg("[DoubleAnchor] delay=%d  reload=%d  anchor=0x%02X  glow=0x%02X  explode=0x%02X",
           delay, mods::danchor_reload_delay, ak, gk, ek);

    if (ak) {
        LogMsg("  -> anchor place #1");
        SendKeyTapFast((WORD)ak);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    }
    if (!g_running.load()) { g_running = false; return; }
    SleepTicks(MsToTicks(delay));
    if (gk) {
        LogMsg("  -> glow place");
        SendKeyTapFast((WORD)gk);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    }
    if (!g_running.load()) { g_running = false; return; }
    SleepTicks(MsToTicks(delay));
    if (ak) {
        LogMsg("  -> anchor place #2 + reload");
        SendKeyTapFast((WORD)ak);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    }
    if (!g_running.load()) { g_running = false; return; }

    SleepTicks(MsToTicks(mods::danchor_reload_delay));
    if (gk) {
        LogMsg("  -> glow reload");
        SendKeyTapFast((WORD)gk);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    }
    if (!g_running.load()) { g_running = false; return; }
    SleepTicks(MsToTicks(delay));
    if (ek) {
        LogMsg("  -> explode");
        SendKeyTapFast((WORD)ek);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    }
    LogMsg("[DoubleAnchor] done  total=%.1fms", NowMs() - t0);
    // Hold-to-repeat (see ShouldRepeatFire): trigger still physically held ->
    // next burst via a fresh thread (re-checks preconditions). Tap = one shot.
    if (ShouldRepeatFire(mods::danchor_key, mods::danchor_en)) { StartDoubleAnchorMacroThread(); return; }
    g_running = false;
}

void StartMacroThread() {
    std::thread t(RunMacro, mods::delay);
    t.detach();
}

void StartDoubleAnchorMacroThread() {
    std::thread t(RunDoubleAnchorMacro, mods::danchor_delay);
    t.detach();
}

void StartHitCrystalMacroThread() {
    std::thread t(RunHitCrystalMacro);
    t.detach();
}

void StartTotemMacroThread() {
    std::thread t(RunTotemMacro, mods::totem_delay);
    t.detach();
}

void RunAnchorDashMacro(int delay) {
    int ak = mods::dash_anchor_key ? mods::dash_anchor_key : mods::anchor_key;
    int gk = mods::dash_glow_key ? mods::dash_glow_key : mods::glow_key;
    int ek = mods::dash_explode_key ? mods::dash_explode_key : mods::explode_key;
    const bool pl = mods::dash_pearl_key != 0;

    if (!mods::dash_en || (!ak && !gk && !ek && !pl)) { g_running = false; return; }
    double t0 = NowMs();
    LogMsg("[AnchorDash] delay=%d  anchor=0x%02X  glow=0x%02X  explode=0x%02X  pearl=0x%02X",
           delay, ak, gk, ek, mods::dash_pearl_key);

    if (ak) {
        LogMsg("  -> anchor");
        SendKeyTapFast((WORD)ak);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    }
    if (!g_running.load()) { g_running = false; return; }
    SleepTicks(MsToTicks(delay));
    if (gk) {
        LogMsg("  -> glow");
        SendKeyTapFast((WORD)gk);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    }
    if (!g_running.load()) { g_running = false; return; }
    SleepTicks(MsToTicks(delay));
    if (ek) {
        LogMsg("  -> explode");
        SendKeyTapFast((WORD)ek);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    }
    if (!g_running.load()) { g_running = false; return; }
    SleepTicks(MsToTicks(delay));
    if (pl) {
        LogMsg("  -> pearl");
        SendKeyTapFast((WORD)mods::dash_pearl_key);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    }
    LogMsg("[AnchorDash] done  total=%.1fms", NowMs() - t0);
    // Hold-to-repeat (see ShouldRepeatFire): trigger still physically held ->
    // next burst via a fresh thread (re-checks preconditions). Tap = one shot.
    if (ShouldRepeatFire(mods::dash_key, mods::dash_en)) { StartDashMacroThread(); return; }
    g_running = false;
}

void StartDashMacroThread() {
    std::thread t(RunAnchorDashMacro, mods::dash_delay);
    t.detach();
}

void RunShieldBreakMacro(int delay) {
    if (!mods::shieldbreak_axe_key) { g_running = false; return; }
    LogMsg("[ShieldBreak] axe=0x%02X  return=0x%02X  delay=%d",
           mods::shieldbreak_axe_key, mods::shieldbreak_return_key, delay);
    SendKeyTapFast((WORD)mods::shieldbreak_axe_key);
    SendMouseTapFast(MOUSEEVENTF_LEFTDOWN, MOUSEEVENTF_LEFTUP);
    if (!g_running.load()) { g_running = false; return; }
    SleepTicks(MsToTicks(delay));
    if (mods::shieldbreak_return_key) {
        LogMsg("  -> return to slot 0x%02X", mods::shieldbreak_return_key);
        SendKeyTapFast((WORD)mods::shieldbreak_return_key);
    }
    LogMsg("[ShieldBreak] done");
    // Hold-to-repeat (see ShouldRepeatFire): trigger still physically held ->
    // next burst via a fresh thread (re-checks preconditions). Tap = one shot.
    if (ShouldRepeatFire(mods::shieldbreak_key, mods::shieldbreak_en)) { StartShieldBreakMacroThread(); return; }
    g_running = false;
}

void StartShieldBreakMacroThread() {
    std::thread t(RunShieldBreakMacro, mods::shieldbreak_delay);
    t.detach();
}

void RunPearlCatchMacro(int delay) {
    const bool pl = mods::pearlcatch_pearl_key != 0;
    const bool wd = mods::pearlcatch_wind_key != 0;
    if (!pl && !wd) { g_running = false; return; }
    LogMsg("[PearlCatch] pearl=0x%02X  wind=0x%02X  return=0x%02X",
           mods::pearlcatch_pearl_key, mods::pearlcatch_wind_key, mods::pearlcatch_return_key);

    if (pl) {
        LogMsg("  -> pearl");
        SendKeyTapFast((WORD)mods::pearlcatch_pearl_key);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    }
    if (!g_running.load()) { g_running = false; return; }
    SleepTicks(MsToTicks(delay));
    if (wd) {
        LogMsg("  -> wind burst");
        SendKeyTapFast((WORD)mods::pearlcatch_wind_key);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    }
    if (!g_running.load()) { g_running = false; return; }
    SleepTicks(MsToTicks(delay));
    if (mods::pearlcatch_return_key) {
        LogMsg("  -> return");
        SendKeyTapFast((WORD)mods::pearlcatch_return_key);
    }
    LogMsg("[PearlCatch] done");
    // Hold-to-repeat (see ShouldRepeatFire): trigger still physically held ->
    // next burst via a fresh thread (re-checks preconditions). Tap = one shot.
    if (ShouldRepeatFire(mods::pearlcatch_key, mods::pearlcatch_en)) { StartPearlCatchMacroThread(); return; }
    g_running = false;
}

void StartPearlCatchMacroThread() {
    std::thread t(RunPearlCatchMacro, mods::pearlcatch_delay);
    t.detach();
}

// ── 198-parity: Breach Swap (mace -> hit -> sword) ──────────────────────────
void RunBreachSwapMacro() {
    if (!mods::breachswap_en || !mods::breachswap_mace_key || !mods::breachswap_sword_key) { g_running = false; return; }
    int lo = mods::breachswap_delay, hi = mods::breachswap_delay_max;
    if (hi < lo) hi = lo;
    LogMsg("[BreachSwap] mace=0x%02X sword=0x%02X delay=%d-%d",
           mods::breachswap_mace_key, mods::breachswap_sword_key, lo, hi);
    SendKeyTapFast((WORD)mods::breachswap_mace_key);
    SendMouseTapFast(MOUSEEVENTF_LEFTDOWN, MOUSEEVENTF_LEFTUP);
    if (!g_running.load()) { g_running = false; return; }
    PreciseSleep((double)HitcRand(lo, hi));
    SendKeyTapFast((WORD)mods::breachswap_sword_key);
    LogMsg("[BreachSwap] done");
    if (ShouldRepeatFire(mods::breachswap_key, mods::breachswap_en)) { StartBreachSwapMacroThread(); return; }
    g_running = false;
}

void StartBreachSwapMacroThread() {
    std::thread t(RunBreachSwapMacro);
    t.detach();
}

// ── 198-parity: Spear Attribute Swap (spear -> hit -> sword) ─────────────────
void RunSpearSwapMacro() {
    if (!mods::spearswap_en || !mods::spearswap_spear_key || !mods::spearswap_sword_key) { g_running = false; return; }
    int lo = mods::spearswap_delay, hi = mods::spearswap_delay_max;
    if (hi < lo) hi = lo;
    LogMsg("[SpearSwap] spear=0x%02X sword=0x%02X delay=%d-%d",
           mods::spearswap_spear_key, mods::spearswap_sword_key, lo, hi);
    SendKeyTapFast((WORD)mods::spearswap_spear_key);
    SendMouseTapFast(MOUSEEVENTF_LEFTDOWN, MOUSEEVENTF_LEFTUP);
    if (!g_running.load()) { g_running = false; return; }
    PreciseSleep((double)HitcRand(lo, hi));
    SendKeyTapFast((WORD)mods::spearswap_sword_key);
    LogMsg("[SpearSwap] done");
    if (ShouldRepeatFire(mods::spearswap_key, mods::spearswap_en)) { StartSpearSwapMacroThread(); return; }
    g_running = false;
}

void StartSpearSwapMacroThread() {
    std::thread t(RunSpearSwapMacro);
    t.detach();
}

// ── 198-parity: Offhand Hotbar Totem (totem slot -> swap-hands) ──────────────
void RunOffhandTotemMacro() {
    if (!mods::offhandtotem_en || !mods::offhandtotem_totem_key || !mods::offhandtotem_hands_key) { g_running = false; return; }
    int lo = mods::offhandtotem_delay, hi = mods::offhandtotem_delay_max;
    if (hi < lo) hi = lo;
    LogMsg("[OffhandTotem] totem=0x%02X hands=0x%02X delay=%d-%d",
           mods::offhandtotem_totem_key, mods::offhandtotem_hands_key, lo, hi);
    SendKeyTapFast((WORD)mods::offhandtotem_totem_key);
    PreciseSleep((double)HitcRand(lo, hi));
    if (!g_running.load()) { g_running = false; return; }
    SendKeyTapFast((WORD)mods::offhandtotem_hands_key);
    LogMsg("[OffhandTotem] done");
    if (ShouldRepeatFire(mods::offhandtotem_key, mods::offhandtotem_en)) { StartOffhandTotemMacroThread(); return; }
    g_running = false;
}

void StartOffhandTotemMacroThread() {
    std::thread t(RunOffhandTotemMacro);
    t.detach();
}

// ── 198-parity: Anchor Pearl (anchor -> glow -> pearl) ───────────────────────
void RunAnchorPearlMacro() {
    if (!mods::anchorpearl_en || !mods::anchorpearl_anchor_key || !mods::anchorpearl_glow_key) { g_running = false; return; }
    int lo = mods::anchorpearl_delay, hi = mods::anchorpearl_delay_max;
    if (hi < lo) hi = lo;
    LogMsg("[AnchorPearl] anchor=0x%02X glow=0x%02X pearl=0x%02X delay=%d-%d",
           mods::anchorpearl_anchor_key, mods::anchorpearl_glow_key, mods::anchorpearl_pearl_key, lo, hi);
    SendKeyTapFast((WORD)mods::anchorpearl_anchor_key);
    SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    if (!g_running.load()) { g_running = false; return; }
    PreciseSleep((double)HitcRand(lo, hi));
    SendKeyTapFast((WORD)mods::anchorpearl_glow_key);
    SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    if (!g_running.load()) { g_running = false; return; }
    PreciseSleep((double)HitcRand(lo, hi));
    if (mods::anchorpearl_pearl_key) {
        SendKeyTapFast((WORD)mods::anchorpearl_pearl_key);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    }
    LogMsg("[AnchorPearl] done");
    if (ShouldRepeatFire(mods::anchorpearl_key, mods::anchorpearl_en)) { StartAnchorPearlMacroThread(); return; }
    g_running = false;
}

void StartAnchorPearlMacroThread() {
    std::thread t(RunAnchorPearlMacro);
    t.detach();
}

// ── 198-parity: Cart basic (rails -> tnt cart -> bow) ────────────────────────
void RunCartBasicMacro() {
    if (!mods::cartbasic_en || !mods::cartbasic_rail_key || !mods::cartbasic_tnt_key) { g_running = false; return; }
    int lo = mods::cartbasic_delay, hi = mods::cartbasic_delay_max;
    if (hi < lo) hi = lo;
    LogMsg("[CartBasic] rail=0x%02X tnt=0x%02X bow=0x%02X delay=%d-%d",
           mods::cartbasic_rail_key, mods::cartbasic_tnt_key, mods::cartbasic_bow_key, lo, hi);
    SendKeyTapFast((WORD)mods::cartbasic_rail_key);
    SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    if (!g_running.load()) { g_running = false; return; }
    PreciseSleep((double)HitcRand(lo, hi));
    SendKeyTapFast((WORD)mods::cartbasic_tnt_key);
    SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    if (!g_running.load()) { g_running = false; return; }
    PreciseSleep((double)HitcRand(lo, hi));
    if (mods::cartbasic_bow_key) {
        SendKeyTapFast((WORD)mods::cartbasic_bow_key);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    }
    LogMsg("[CartBasic] done");
    if (ShouldRepeatFire(mods::cartbasic_key, mods::cartbasic_en)) { StartCartBasicMacroThread(); return; }
    g_running = false;
}

void StartCartBasicMacroThread() {
    std::thread t(RunCartBasicMacro);
    t.detach();
}

// ── 198-parity: Sprint (trzymaj trigger -> trzyma sprint key) ────────────────
void RunSprintMacro() {
    if (!mods::sprint_en || !mods::sprint_sprint_key) { g_running = false; return; }
    LogMsg("[Sprint] hold sprint=0x%02X", mods::sprint_sprint_key);
    SendScanKey((WORD)mods::sprint_sprint_key, true);
    while (g_running.load() && mods::sprint_en && mods::sprint_held.load()) {
        if (g_minecraft_only && !IsMinecraftForeground()) break;
        PreciseSleep(10.0);
    }
    SendScanKey((WORD)mods::sprint_sprint_key, false);
    LogMsg("[Sprint] done");
    g_running = false;
}

void StartSprintMacroThread() {
    std::thread t(RunSprintMacro);
    t.detach();
}

// ── 198-parity: W Tap (pusc W na delay, wcisnij z powrotem) ──────────────────
void RunWTapMacro() {
    if (!mods::wtap_en || !mods::wtap_forward_key) { g_running = false; return; }
    int lo = mods::wtap_delay, hi = mods::wtap_delay_max;
    if (hi < lo) hi = lo;
    LogMsg("[WTap] forward=0x%02X delay=%d-%d", mods::wtap_forward_key, lo, hi);
    SendScanKey((WORD)mods::wtap_forward_key, false);
    PreciseSleep((double)HitcRand(lo, hi));
    if (!g_running.load()) { g_running = false; return; }
    SendScanKey((WORD)mods::wtap_forward_key, true);
    LogMsg("[WTap] done");
    if (ShouldRepeatFire(mods::wtap_key, mods::wtap_en)) { StartWTapMacroThread(); return; }
    g_running = false;
}

void StartWTapMacroThread() {
    std::thread t(RunWTapMacro);
    t.detach();
}

// ── 198-parity: Slow Hit Crystal (obsidian raz, potem wolna petla place/break)
// 198 daje Hit i Slow identyczny config (V, 2, 3, 50-62) — roznica siedzi w
// timingu: tu kazdy cykl wraca na slot krysztalu i czeka MAX (rowniej/wolniej).
void RunSlowHitMacro() {
    if (!mods::slowhit_en || !mods::slowhit_obsidian_key || !mods::slowhit_crystal_key) { g_running = false; return; }
    double t0 = NowMs();
    int lo = mods::slowhit_delay, hi = mods::slowhit_delay_max;
    if (hi < lo) hi = lo;
    LogMsg("[SlowHit] obsidian=0x%02X crystal=0x%02X delay=%d-%d",
           mods::slowhit_obsidian_key, mods::slowhit_crystal_key, lo, hi);
    SendKeyTapFast((WORD)mods::slowhit_obsidian_key);
    PreciseSleep(3.0);
    if (!g_running.load() || !mods::slowhit_held.load()) { g_running = false; return; }
    SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP); // place obsidian
    PreciseSleep((double)HitcRand(lo, hi));
    if (!g_running.load() || !mods::slowhit_held.load()) { g_running = false; return; }
    while (g_running.load() && mods::slowhit_en && mods::slowhit_held.load()) {
        if (g_minecraft_only && !IsMinecraftForeground()) break;
        SendKeyTapFast((WORD)mods::slowhit_crystal_key);
        PreciseSleep((double)hi);
        if (!g_running.load() || !mods::slowhit_held.load()) break;
        SendMouseTapShort(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP); // place
        PreciseSleep((double)hi);
        if (!g_running.load() || !mods::slowhit_held.load()) break;
        SendMouseTapShort(MOUSEEVENTF_LEFTDOWN, MOUSEEVENTF_LEFTUP);   // break
        PreciseSleep((double)hi);
    }
    LogMsg("[SlowHit] done  total=%.1fms", NowMs() - t0);
    g_running = false;
}

void StartSlowHitMacroThread() {
    std::thread t(RunSlowHitMacro);
    t.detach();
}

void RunStunSlamMacro(int delay) {
    const bool axe  = mods::stunslam_axe_key != 0;
    const bool mace = mods::stunslam_mace_key != 0;
    if (!axe && !mace) { g_running = false; return; }
    LogMsg("[StunSlam] axe=0x%02X  mace=0x%02X  return=0x%02X",
           mods::stunslam_axe_key, mods::stunslam_mace_key, mods::stunslam_return_key);

    if (axe) {
        LogMsg("  -> axe stun");
        SendKeyTapHold((WORD)mods::stunslam_axe_key);
        SendMouseTapFast(MOUSEEVENTF_LEFTDOWN, MOUSEEVENTF_LEFTUP);
    }
    if (!g_running.load()) { g_running = false; return; }
    SleepTicks(1);
    if (mace) {
        LogMsg("  -> mace slam");
        SendKeyTapHold((WORD)mods::stunslam_mace_key);
        SendMouseTapFast(MOUSEEVENTF_LEFTDOWN, MOUSEEVENTF_LEFTUP);
    }
    if (mods::stunslam_return_key) {
        LogMsg("  -> return");
        SendKeyTapHold((WORD)mods::stunslam_return_key);
    }
    LogMsg("[StunSlam] done");
    // Hold-to-repeat (see ShouldRepeatFire): trigger still physically held ->
    // next burst via a fresh thread (re-checks preconditions). Tap = one shot.
    if (ShouldRepeatFire(mods::stunslam_key, mods::stunslam_en)) { StartStunSlamMacroThread(); return; }
    g_running = false;
}

void StartStunSlamMacroThread() {
    std::thread t(RunStunSlamMacro, mods::stunslam_delay);
    t.detach();
}

// key pearl: swap to pearl slot, throw it (right click), swap back to return.
static void SendSlotTap(WORD vk, double holdMs); // defined below (lunge swap)
void RunKeyPearlMacro() {
    if (!mods::keypearl_pearl_key) { g_running = false; return; }
    double t0 = NowMs();
    LogMsg("[KeyPearl] pearl=0x%02X  return=0x%02X",
           mods::keypearl_pearl_key, mods::keypearl_return_key);
    SendSlotTap((WORD)mods::keypearl_pearl_key, 25.0);
    PreciseSleep(40.0);
    if (!g_running.load()) { g_running = false; return; }
    LogMsg("  -> throw pearl (right click)");
    SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    PreciseSleep(40.0);
    if (!g_running.load()) { g_running = false; return; }
    if (mods::keypearl_return_key) {
        LogMsg("  -> swap back to return slot");
        SendSlotTap((WORD)mods::keypearl_return_key, 25.0);
    }
    LogMsg("[KeyPearl] done  total=%.1fms", NowMs() - t0);
    // Hold-to-repeat (see ShouldRepeatFire): trigger still physically held ->
    // next burst via a fresh thread (re-checks preconditions). Tap = one shot.
    if (ShouldRepeatFire(mods::keypearl_key, mods::keypearl_en)) { StartKeyPearlMacroThread(); return; }
    g_running = false;
}

void StartKeyPearlMacroThread() {
    std::thread t(RunKeyPearlMacro);
    t.detach();
}

// creeper macro
static void SendMouseMoveRelPitch(int dy) {
    INPUT in = {};
    in.type = INPUT_MOUSE;
    in.mi.dx = 0;
    in.mi.dy = dy;
    in.mi.dwFlags = MOUSEEVENTF_MOVE;
    SendInput(1, &in, sizeof(INPUT));
}

void RunCreeperMacro(int delay) {
    if (!mods::creeper_slot_key || !mods::creeper_return_key) { g_running = false; return; }
    double t0 = NowMs();
    LogMsg("[Creeper] slot=0x%02X  return=0x%02X  pitch=%d  place=%d  attack=%d",
           mods::creeper_slot_key, mods::creeper_return_key,
           mods::creeper_pitch_down, mods::creeper_place_delay, mods::creeper_attack_delay);

    // 1. Swap to creeper slot
    SendKeyTapFast((WORD)mods::creeper_slot_key);
    SleepTicks(MsToTicks(delay));
    if (!g_running.load()) { g_running = false; return; }

    // 2. Look down (pitch)
    int pitch_counts = mods::creeper_pitch_down * 10; // ~10 counts per degree
    LogMsg("  -> look down %d counts", pitch_counts);
    SendMouseMoveRelPitch(pitch_counts);
    SleepTicks(MsToTicks(mods::creeper_place_delay));
    if (!g_running.load()) { g_running = false; return; }

    // 3. Place creeper (right click)
    LogMsg("  -> place creeper");
    SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    SleepTicks(MsToTicks(delay));
    if (!g_running.load()) { g_running = false; return; }

    // 4. Look back up (restore pitch)
    SendMouseMoveRelPitch(-pitch_counts);
    SleepTicks(MsToTicks(delay));
    if (!g_running.load()) { g_running = false; return; }

    // 5. Swap back to return slot
    SendKeyTapFast((WORD)mods::creeper_return_key);
    SleepTicks(MsToTicks(mods::creeper_attack_delay));
    if (!g_running.load()) { g_running = false; return; }

    // 6. Attack (left click)
    LogMsg("  -> attack");
    SendMouseTapFast(MOUSEEVENTF_LEFTDOWN, MOUSEEVENTF_LEFTUP);
    LogMsg("[Creeper] done  total=%.1fms", NowMs() - t0);
    // Hold-to-repeat (see ShouldRepeatFire): trigger still physically held ->
    // next burst via a fresh thread (re-checks preconditions). Tap = one shot.
    if (ShouldRepeatFire(mods::creeper_key, mods::creeper_en)) { StartCreeperMacroThread(); return; }
    g_running = false;
}

void StartCreeperMacroThread() {
    std::thread t(RunCreeperMacro, mods::creeper_delay);
    t.detach();
}

// lunge swap (spear lunge)
// Human-like sequence: tap spear slot, WAIT for the switch to register,
// then click. The old hold-through-click raced the slot switch (~50% fail
// on low FPS/lag) and broke completely for Mouse4/5 slot binds.
static void SendSlotTap(WORD vk, double holdMs) {
    if (vk == VK_XBUTTON1 || vk == VK_XBUTTON2) {
        DWORD data = (vk == VK_XBUTTON2) ? XBUTTON2 : XBUTTON1;
        INPUT in = {};
        in.type = INPUT_MOUSE;
        in.mi.dwFlags = MOUSEEVENTF_XDOWN;
        in.mi.mouseData = data;
        SendInput(1, &in, sizeof(INPUT));
        PreciseSleep(holdMs);
        in.mi.dwFlags = MOUSEEVENTF_XUP;
        SendInput(1, &in, sizeof(INPUT));
        return;
    }
    SendScanKey(vk, true);
    PreciseSleep(holdMs);
    SendScanKey(vk, false);
}

// Concurrent slot+click: the
// slot key DOWN and the mouse DOWN go out in ONE SendInput batch so both land
// in the same GLFW poll cycle. Sequential tap-then-click can straddle a cycle
// and miss the slot switch when spammed. Key hold 17ms (> one 60fps frame).
static void SendSlotClickFast(WORD vk, DWORD mdown, DWORD mup) {
    if (vk == VK_XBUTTON1 || vk == VK_XBUTTON2) {
        // Two mouse buttons can't go down in one batch — fall back to sequential.
        SendKeyTapFast(vk);
        PreciseSleep(2.0);
        SendMouseTapFast(mdown, mup);
        return;
    }
    INPUT ins[2] = {};
    ins[0].type = INPUT_KEYBOARD;
    ins[0].ki.wScan = (WORD)MapVirtualKeyW(vk, MAPVK_VK_TO_VSC);
    ins[0].ki.dwFlags = KEYEVENTF_SCANCODE;
    switch (vk) {
        case VK_RSHIFT: case VK_RCONTROL: case VK_RMENU:
        case VK_INSERT: case VK_DELETE: case VK_HOME: case VK_END:
        case VK_PRIOR: case VK_NEXT: case VK_UP: case VK_DOWN:
        case VK_LEFT: case VK_RIGHT: case VK_LWIN: case VK_RWIN:
            ins[0].ki.dwFlags |= KEYEVENTF_EXTENDEDKEY; break;
        default: break;
    }
    ins[1].type = INPUT_MOUSE;
    ins[1].mi.dwFlags = mdown;
    SendInput(2, ins, sizeof(INPUT));
    PreciseSleep(17.0);
    ins[0].ki.dwFlags |= KEYEVENTF_KEYUP;
    ins[1].mi.dwFlags = mup;
    SendInput(2, ins, sizeof(INPUT));
}

// Smooth flick: distribute (dx,dy)
// over N steps with remainder accumulation so it lands exactly on target.
// steps=1 is an instant snap.
static void SendMouseMoveRel(int dx, int dy); // defined below (kb displace)
static void SendMouseFlick(int dx, int dy, int steps, int stepDelayMs) {
    if (steps <= 1) { SendMouseMoveRel(dx, dy); return; }
    int movedX = 0, movedY = 0;
    for (int i = 1; i <= steps; ++i) {
        int tx = (int)((long long)dx * i / steps);
        int ty = (int)((long long)dy * i / steps);
        int sdx = tx - movedX, sdy = ty - movedY;
        if (sdx || sdy) SendMouseMoveRel(sdx, sdy);
        movedX = tx;
        movedY = ty;
        if (i < steps && stepDelayMs > 0) PreciseSleep((double)stepDelayMs);
    }
}

// Vanilla eats attacks fired sooner than ~200ms after the previous one
// (missTime): no swing at all, looks like a macro fail. Space bursts so
// EVERY one actually swings. Single press after idle fires instantly.
static double g_lunge_last_click = 0.0;
static constexpr double LUNGE_MIN_GAP_MS = 250.0;

void RunLungeSwapMacro(int delay) {
    (void)delay; // one-tick macro: fixed micro-timing, no configurable gaps.
    if (!mods::lungeswap_spear_key || !mods::lungeswap_return_key) { g_running = false; return; }
    for (int burst = 0; burst < 5; ++burst) {
    // Wait out the game's attack block (checked every loop so queued refires space out too).
    for (;;) {
        double wait = LUNGE_MIN_GAP_MS - (NowMs() - g_lunge_last_click);
        if (wait <= 0) break;
        if (wait > 20.0) wait = 20.0; // sleep in slices so cancel stays responsive
        PreciseSleep(wait);
        if (!g_running.load()) { mods::lungeswap_pending = false; g_running = false; return; }
    }
    double t0 = NowMs();
    LogMsg("[LungeSwap] fist=0x%02X  spear=0x%02X  return=0x%02X  (one-tick, burst %d)",
           mods::lungeswap_fist_key, mods::lungeswap_spear_key, mods::lungeswap_return_key, burst);

    // Fist -> spear -> click must land inside ONE 50ms game tick: tap-tap-click
    // back to back, no waiting. OS input events are queued in order, so the
    // game still sees fist -> spear -> hit in the right sequence. Runs every time.
    // 6ms holds / 3ms gaps (~19ms to click-down): verified working window,
    // anything slower gets rejected. Keep it FAST.
    if (mods::lungeswap_fist_key) {
        LogMsg("  -> fist slot");
        SendSlotTap((WORD)mods::lungeswap_fist_key, 6.0);
        PreciseSleep(3.0);
        if (!g_running.load()) { g_running = false; return; }
    }

    LogMsg("  -> spear slot");
    SendSlotTap((WORD)mods::lungeswap_spear_key, 6.0);
    PreciseSleep(3.0);
    if (!g_running.load()) { g_running = false; return; }

    LogMsg("  -> lunge (left click)");
    SendMouseTapFast(MOUSEEVENTF_LEFTDOWN, MOUSEEVENTF_LEFTUP);
    g_lunge_last_click = NowMs();

    // Short beat so the lunge registers, then swap back to the return slot.
    PreciseSleep(40.0);
    if (!g_running.load()) { g_running = false; return; }
    LogMsg("  -> swap back to return slot");
    SendSlotTap((WORD)mods::lungeswap_return_key, 6.0);
    LogMsg("[LungeSwap] done  total=%.1fms", NowMs() - t0);

    // A press that landed mid-burst was queued -> fire it now (up to 5 chained
    // bursts so mashing never eats a press). Single press = single burst.
    if (mods::lungeswap_pending.exchange(false) && mods::lungeswap_en && g_macro_enabled.load() && !ChatPaused() && burst + 1 < 5) {
        LogMsg("[LungeSwap] refire queued press");
        continue;
    }
    break;
    }
    mods::lungeswap_pending = false;
    g_running = false;
}

void StartLungeSwapMacroThread() {
    std::thread t(RunLungeSwapMacro, mods::lungeswap_delay);
    t.detach();
}

static void SendMouseMoveRel(int dx, int dy) {
    INPUT in = {};
    in.type = INPUT_MOUSE;
    in.mi.dx = dx;
    in.mi.dy = dy;
    in.mi.dwFlags = MOUSEEVENTF_MOVE;
    SendInput(1, &in, sizeof(INPUT));
}

void RunKBDisplaceMacro(int delay) {
    int dir = mods::kbdisplace_dir ? 1 : -1;
    double sens = (double)mods::kbdisplace_sens / 200.0;
    double deg_per_count = pow(sens * 0.6 + 0.2, 3.0) * 8.0 * 0.15;
    int px = (int)std::ceil(90.0 / deg_per_count);
    LogMsg("[KBDisplace] dir=%s  sens=%d  px=%d", mods::kbdisplace_dir ? "right" : "left",
           mods::kbdisplace_sens, px);

    SendMouseMoveRel(dir * px, 0);
    double settle = (double)mods::kbdisplace_hold;
    if (settle < 30.0) settle = 30.0;
    PreciseSleep(settle);
    SendMouseTapFast(MOUSEEVENTF_LEFTDOWN, MOUSEEVENTF_LEFTUP);
    PreciseSleep(10.0);
    SendMouseMoveRel(-dir * px, 0);
    LogMsg("[KBDisplace] done");
    // Hold-to-repeat (see ShouldRepeatFire): trigger still physically held ->
    // next burst via a fresh thread (re-checks preconditions). Tap = one shot.
    if (ShouldRepeatFire(mods::kbdisplace_key, mods::kbdisplace_en)) { StartKBDisplaceMacroThread(); return; }
    g_running = false;
}

void StartKBDisplaceMacroThread() {
    std::thread t(RunKBDisplaceMacro, mods::kbdisplace_delay);
    t.detach();
}

// ── missing UI modules: runners ─────────────────────────────────────────────

// Fast EXP: hold -> spam RMB at ~30 CPS (16ms hold + 17ms gap).
void RunFastExpMacro() {
    if (!mods::fastxp_en) { g_running = false; return; }
    LogMsg("[FastExp] hold RMB spam ~30 CPS");
    while (g_running.load() && mods::fastxp_en && mods::fastxp_held.load()) {
        if (g_minecraft_only && !IsMinecraftForeground()) break;
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
        HumanizeGap();
        PreciseSleep(17.0);
    }
    LogMsg("[FastExp] done");
    g_running = false;
}

void StartFastExpMacroThread() {
    std::thread t(RunFastExpMacro);
    t.detach();
}

// AutoCrystal: hold -> loop place (RMB) + hit (LMB) with delay between clicks.
void RunAutoCrystalMacro(int delay) {
    if (!mods::autocry_crystal_key) { g_running = false; return; }
    LogMsg("[AutoCrystal] delay=%d", delay);
    SendKeyTapFast((WORD)mods::autocry_crystal_key);
    PreciseSleep(2.0);
    while (g_running.load() && mods::autocry_en && mods::autocry_held.load()) {
        if (g_minecraft_only && !IsMinecraftForeground()) break;
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP); // place
        HumanizeGap();
        if (!g_running.load() || !mods::autocry_held.load()) break;
        SendMouseTapFast(MOUSEEVENTF_LEFTDOWN, MOUSEEVENTF_LEFTUP);   // hit
        HumanizeGap();
        if (delay > 0) PreciseSleep((double)delay);
    }
    LogMsg("[AutoCrystal] done");
    g_running = false;
}

void StartAutoCrystalMacroThread() {
    std::thread t(RunAutoCrystalMacro, mods::autocry_delay);
    t.detach();
}

// OP HitCrystal (useandpray): hold -> obsidian once (swap wait), then crystal spam.
void RunOPHitCrystalMacro(int spam) {
    const bool obs = mods::opch_obsidian_key != 0;
    const bool cry = mods::opch_crystal_key != 0;
    if (!obs && !cry) { g_running = false; return; }
    LogMsg("[OPHitCrystal] swap=%d spam=%d", mods::opch_swap_delay, spam);
    if (obs && mods::opch_held.load()) {
        SendKeyTapFast((WORD)mods::opch_obsidian_key);
        PreciseSleep(2.0);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
        if (mods::opch_swap_delay > 0) PreciseSleep((double)mods::opch_swap_delay);
    }
    if (cry && g_running.load() && mods::opch_held.load()) {
        SendKeyTapFast((WORD)mods::opch_crystal_key);
        PreciseSleep(2.0);
    }
    while (g_running.load() && mods::opch_en && mods::opch_held.load() && cry) {
        if (g_minecraft_only && !IsMinecraftForeground()) break;
        for (int i = 0; i < 2 && g_running.load() && mods::opch_held.load(); ++i) {
            SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP); // place x2
            HumanizeGap();
        }
        if (!g_running.load() || !mods::opch_held.load()) break;
        SendMouseTapFast(MOUSEEVENTF_LEFTDOWN, MOUSEEVENTF_LEFTUP);       // break
        HumanizeGap();
        if (spam > 0) PreciseSleep((double)spam);
    }
    LogMsg("[OPHitCrystal] done");
    g_running = false;
}

void StartOPHitCrystalMacroThread() {
    std::thread t(RunOPHitCrystalMacro, mods::opch_spam_delay);
    t.detach();
}

// Spam Mace: hold -> LMB spam at selected CPS.
void RunSpamMaceMacro(int cps) {
    if (cps < 1) cps = 1;
    if (cps > 100) cps = 100;
    LogMsg("[SpamMace] cps=%d", cps);
    if (mods::spammace_mace_key && mods::spammace_held.load()) {
        SendKeyTapFast((WORD)mods::spammace_mace_key);
        PreciseSleep(2.0);
    }
    double gap = 1000.0 / (double)cps - MIN_HOLD_MS;
    if (gap < 0) gap = 0;
    while (g_running.load() && mods::spammace_en && mods::spammace_held.load()) {
        if (g_minecraft_only && !IsMinecraftForeground()) break;
        SendMouseTapFast(MOUSEEVENTF_LEFTDOWN, MOUSEEVENTF_LEFTUP);
        HumanizeGap();
        if (gap > 0) PreciseSleep(gap);
    }
    LogMsg("[SpamMace] done");
    g_running = false;
}

void StartSpamMaceMacroThread() {
    std::thread t(RunSpamMaceMacro, mods::spammace_cps);
    t.detach();
}

// Stun Web: one-shot axe shield-break, web place, return.
void RunStunWebMacro(int delay) {
    if (!mods::stunweb_axe_key || !mods::stunweb_web_key) { g_running = false; return; }
    LogMsg("[StunWeb] axe=0x%02X web=0x%02X ret=0x%02X delay=%d",
           mods::stunweb_axe_key, mods::stunweb_web_key, mods::stunweb_return_key, delay);
    SendKeyTapFast((WORD)mods::stunweb_axe_key);
    PreciseSleep(2.0);
    SendMouseTapFast(MOUSEEVENTF_LEFTDOWN, MOUSEEVENTF_LEFTUP); // break shield
    if (!g_running.load()) { g_running = false; return; }
    if (delay > 0) PreciseSleep((double)delay);
    SendKeyTapFast((WORD)mods::stunweb_web_key);
    PreciseSleep(2.0);
    SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP); // place web
    if (!g_running.load()) { g_running = false; return; }
    if (delay > 0) PreciseSleep((double)delay);
    if (mods::stunweb_return_key)
        SendKeyTapFast((WORD)mods::stunweb_return_key);
    LogMsg("[StunWeb] done");
    // Hold-to-repeat (see ShouldRepeatFire): trigger still physically held ->
    // next burst via a fresh thread (re-checks preconditions). Tap = one shot.
    if (ShouldRepeatFire(mods::stunweb_key, mods::stunweb_en)) { StartStunWebMacroThread(); return; }
    g_running = false;
}

void StartStunWebMacroThread() {
    std::thread t(RunStunWebMacro, mods::stunweb_delay);
    t.detach();
}

// Safe Anchor - gracz sam celuje w dol, makro tylko klika: place -> charge -> totem.
// place glowstone -> end on totem (select only, never explodes).
// Safe Anchor 1:1 z 198 Macros (G, Q, 5, MOUSE5, 75-93):
// stawia anchor -> laduje go -> po chwili wraca na glowstone i stawia blok ->
// koniec na totemie (select only, nigdy nie wybucha). W dol celuje gracz.
void RunSafeAnchorMacro() {
    int ak = mods::safeanchor_anchor_key;
    int gk = mods::safeanchor_glow_key;
    int tk = mods::safeanchor_totem_key;
    if (!ak || !gk || !tk) { g_running = false; return; }
    int lo = mods::safeanchor_delay, hi = mods::safeanchor_delay_max;
    if (hi < lo) hi = lo;
    LogMsg("[SafeAnchor] anchor=0x%02X glow=0x%02X totem=0x%02X delay=%d-%d",
           ak, gk, tk, lo, hi);
    // 1. stawia anchor
    SendSlotClickFast((WORD)ak, MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    if (!g_running.load()) { g_running = false; return; }
    PreciseSleep((double)HitcRand(lo, hi));
    if (!g_running.load()) { g_running = false; return; }
    // 2. laduje anchora glowstone
    SendSlotClickFast((WORD)gk, MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    if (!g_running.load()) { g_running = false; return; }
    PreciseSleep((double)HitcRand(lo, hi));
    if (!g_running.load()) { g_running = false; return; }
    // 3. wraca na glowstone i stawia blok (gracz wczesniej celuje w dol)
    SendSlotClickFast((WORD)gk, MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    if (!g_running.load()) { g_running = false; return; }
    PreciseSleep((double)HitcRand(lo, hi));
    if (!g_running.load()) { g_running = false; return; }
    // 4. koniec na totemie (select only — nigdy nie klika, nigdy nie wybucha)
    SendKeyTapFast((WORD)tk);
    LogMsg("[SafeAnchor] done");
    // Hold-to-repeat (see ShouldRepeatFire): trigger still physically held ->
    // next burst via a fresh thread (re-checks preconditions). Tap = one shot.
    if (ShouldRepeatFire(mods::safeanchor_key, mods::safeanchor_en)) { StartSafeAnchorMacroThread(); return; }
    g_running = false;
}

void StartSafeAnchorMacroThread() {
    std::thread t(RunSafeAnchorMacro);
    t.detach();
}

// Crouch Safe Anchor - classic mode: place -> charge -> sneak + place
// glowstone block -> totem swap -> uncrouch -> detonate. One full tick+ per step.
void RunCrouchSafeAnchorMacro(int delay) {
    int ak = mods::canchor_anchor_key;
    int gk = mods::canchor_glow_key;
    int tk = mods::canchor_totem_key;
    if (!ak || !gk || !tk) { g_running = false; return; }
    int tick = delay;
    if (tick < 10) tick = 10;   if (tick > 500) tick = 500; // 50ms = one MC tick
    int warmup = tick > 60 ? tick : 60;
    warmup += 30; // sneak pose/physics needs ~90ms to settle, always
    LogMsg("[CrouchSafeAnchor] anchor=0x%02X glow=0x%02X totem=0x%02X tick=%d",
           ak, gk, tk, tick);
    // 1. place anchor
    SendKeyTapFast((WORD)ak);
    SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    if (tick > 0) PreciseSleep((double)tick);
    if (!g_running.load()) { g_running = false; return; }
    // 2. charge with glowstone
    SendKeyTapFast((WORD)gk);
    SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    if (tick > 0) PreciseSleep((double)tick);
    if (!g_running.load()) { g_running = false; return; }
    // 3. sneak + place glowstone block (the "safe" part)
    SendScanKey(VK_LSHIFT, true); // released on EVERY exit below (try/finally style)
    PreciseSleep((double)warmup);
    if (!g_running.load()) { SendScanKey(VK_LSHIFT, false); g_running = false; return; }
    SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
    if (tick > 0) PreciseSleep((double)tick);
    if (!g_running.load()) { SendScanKey(VK_LSHIFT, false); g_running = false; return; }
    // 4. totem swap (still sneaking), uncrouch, detonate
    SendKeyTapFast((WORD)tk);
    PreciseSleep(20.0);
    SendScanKey(VK_LSHIFT, false);
    PreciseSleep(30.0);
    if (!g_running.load()) { g_running = false; return; }
    SendMouseTapFast(MOUSEEVENTF_LEFTDOWN, MOUSEEVENTF_LEFTUP); // detonate
    LogMsg("[CrouchSafeAnchor] done");
    // Hold-to-repeat (see ShouldRepeatFire): trigger still physically held ->
    // next burst via a fresh thread (re-checks preconditions). Tap = one shot.
    if (ShouldRepeatFire(mods::canchor_key, mods::canchor_en)) { StartCrouchSafeAnchorMacroThread(); return; }
    g_running = false;
}

void StartCrouchSafeAnchorMacroThread() {
    std::thread t(RunCrouchSafeAnchorMacro, mods::canchor_delay);
    t.detach();
}

// Cart crossbow: one-shot rail, cart, ignite, shoot (optional snap aim).
void RunCartMacro() {
    LogMsg("[Cart] rail=0x%02X cart=0x%02X flint=0x%02X xbow=0x%02X snap=%d",
           mods::cart_rail_key, mods::cart_cart_key, mods::cart_flint_key,
           mods::cart_crossbow_key, mods::cart_snap ? 1 : 0);
    if (mods::cart_rail_key) {
        SendKeyTapFast((WORD)mods::cart_rail_key);
        PreciseSleep(2.0);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP); // rail
    }
    if (!g_running.load()) { g_running = false; return; }
    if (mods::cart_swap_delay > 0) PreciseSleep((double)mods::cart_swap_delay);
    if (mods::cart_cart_key) {
        SendKeyTapFast((WORD)mods::cart_cart_key);
        PreciseSleep(2.0);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP); // cart
    }
    if (!g_running.load()) { g_running = false; return; }
    if (mods::cart_swap_delay > 0) PreciseSleep((double)mods::cart_swap_delay);
    if (mods::cart_flint_key) {
        SendKeyTapFast((WORD)mods::cart_flint_key);
        PreciseSleep(2.0);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP); // ignite
    }
    if (!g_running.load()) { g_running = false; return; }
    if (mods::cart_delay > 0) PreciseSleep((double)mods::cart_delay);
    if (mods::cart_crossbow_key) {
        SendKeyTapFast((WORD)mods::cart_crossbow_key);
        PreciseSleep(2.0);
    }
    if (!g_running.load()) { g_running = false; return; }
    if (mods::cart_shoot_delay > 0) PreciseSleep((double)mods::cart_shoot_delay);
    if (mods::cart_snap) {
        int steps = (mods::cart_snap_speed > 0) ? mods::cart_snap_speed : 1;
        int per = mods::cart_snap_down / steps;
        int rem = mods::cart_snap_down % steps;
        for (int i = 0; i < steps && g_running.load(); ++i)
            SendMouseMoveRel(0, per + (i == 0 ? rem : 0)); // aim down
        if (!g_running.load()) { g_running = false; return; }
        if (mods::cart_snap_delay > 0) PreciseSleep((double)mods::cart_snap_delay);
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP); // shoot
        SendMouseMoveRel(0, -mods::cart_snap_up); // aim back up
    } else {
        SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP); // shoot
    }
    if (mods::cart_return_delay > 0) PreciseSleep((double)mods::cart_return_delay);
    LogMsg("[Cart] done");
    // Hold-to-repeat (see ShouldRepeatFire): trigger still physically held ->
    // next burst via a fresh thread (re-checks preconditions). Tap = one shot.
    if (ShouldRepeatFire(mods::cart_key, mods::cart_en)) { StartCartMacroThread(); return; }
    g_running = false;
}

void StartCartMacroThread() {
    std::thread t(RunCartMacro);
    t.detach();
}

// Custom block macros (creator page): generic step executor over slots 0..7.
void RunCustomMacro(int idx) {
    if (idx < 0 || idx >= 20) { g_running = false; return; }
    mods::CustomMacro m = mods::customs[idx]; // snapshot: edits mid-run can't corrupt it
    if (!m.en || !m.trigger || m.nsteps <= 0) { g_running = false; return; }
    LogMsg("[Custom%d] %d steps", idx + 1, m.nsteps);
    for (int i = 0; i < m.nsteps; ++i) {
        if (!g_running.load()) { g_running = false; return; }
        const mods::CustomStep& s = m.steps[i];
        switch (s.type) {
            case 0: // key tap
                if (s.param) SendKeyTapFast((WORD)s.param);
                break;
            case 1: // left click
                SendMouseTapFast(MOUSEEVENTF_LEFTDOWN, MOUSEEVENTF_LEFTUP);
                break;
            case 2: // right click
                SendMouseTapFast(MOUSEEVENTF_RIGHTDOWN, MOUSEEVENTF_RIGHTUP);
                break;
            case 3: // delay ms
                if (s.param > 0) PreciseSleep((double)(s.param > 10000 ? 10000 : s.param));
                break;
            default: break;
        }
    }
    LogMsg("[Custom%d] done", idx + 1);
    // Hold-to-repeat like the other one-shots: trigger still held -> again.
    if (ShouldRepeatFire(m.trigger, m.en)) { StartCustomMacroThread(idx); return; }
    g_running = false;
}

void StartCustomMacroThread(int idx) {
    std::thread t(RunCustomMacro, idx);
    t.detach();
}

void TriggerbotLoop() {
    double last_hit = 0.0;
    HDC hdcScreen = GetDC(nullptr);
    HDC hdcMem = CreateCompatibleDC(hdcScreen);
    HBITMAP hbm = CreateCompatibleBitmap(hdcScreen, 1, 1);
    HGDIOBJ hOld = SelectObject(hdcMem, hbm);
    int ticks = 0;
    while (true) {
        if (g_macro_enabled.load() && mods::triggerbot_en && !g_running.load() && !ChatPaused() && GetForegroundWindow() != g_hwnd
            && (!g_minecraft_only || IsMinecraftForeground())) {
            POINT pt;
            GetCursorPos(&pt);
            BitBlt(hdcMem, 0, 0, 1, 1, hdcScreen, pt.x, pt.y, SRCCOPY | CAPTUREBLT);
            COLORREF col = GetPixel(hdcMem, 0, 0);
            int r = GetRValue(col), g = GetGValue(col), b = GetBValue(col);
            int tol = mods::triggerbot_tolerance;
            bool is_player = abs(r - mods::triggerbot_r) <= tol &&
                             abs(g - mods::triggerbot_g) <= tol &&
                             abs(b - mods::triggerbot_b) <= tol;
            bool is_crit = abs(r - mods::triggerbot_cr) <= tol &&
                           abs(g - mods::triggerbot_cg) <= tol &&
                           abs(b - mods::triggerbot_cb) <= tol;
            bool match = false;
            if (mods::triggerbot_both)
                match = is_player || is_crit;
            else if (mods::triggerbot_crit_only)
                match = is_crit;
            else
                match = is_player;
            if (match) {
                double now = NowMs();
                double min_interval = mods::triggerbot_cooldown;
                if (mods::triggerbot_full_charge && mods::triggerbot_charge_ms > min_interval)
                    min_interval = mods::triggerbot_charge_ms;
                if (now - last_hit >= min_interval) {
                    last_hit = now;
                    if (mods::triggerbot_both)
                        PreciseSleep((double)mods::triggerbot_both_delay);
                    else if (mods::triggerbot_crit_only)
                        PreciseSleep((double)mods::triggerbot_crit_delay);
                    // S-tap / W-tap footwork right before the click: sprint reset
                    // so every triggerbot hit lands with fresh knockback.
                    // States are preserved: W-tap only fires while W is physically
                    // held (ends holding it again), S-tap only when S is free.
                    int tapMs = mods::triggerbot_tap_ms;
                    if (tapMs < 0) tapMs = 0;
                    if (tapMs > 500) tapMs = 500;
                    if (mods::triggerbot_wtap && (GetAsyncKeyState('W') & 0x8000)) {
                        SendScanKey('W', false);  // release...
                        if (tapMs > 0) PreciseSleep((double)tapMs);
                        SendScanKey('W', true);   // ...and hold again
                        LogMsg("[Triggerbot] W-tap %dms", tapMs);
                    }
                    if (mods::triggerbot_stap && !(GetAsyncKeyState('S') & 0x8000)) {
                        SendScanKey('S', true);   // quick backpedal...
                        if (tapMs > 0) PreciseSleep((double)tapMs);
                        SendScanKey('S', false);  // ...release, held W keeps going
                        LogMsg("[Triggerbot] S-tap %dms", tapMs);
                    }
                    SendMouseTapFast(MOUSEEVENTF_LEFTDOWN, MOUSEEVENTF_LEFTUP);
                    HumanizeGap();
                }
            }
        }
        ticks++;
        Sleep(2);
    }
    SelectObject(hdcMem, hOld);
    DeleteObject(hbm);
    DeleteDC(hdcMem);
    ReleaseDC(nullptr, hdcScreen);
}

// ── key name -> VK (used by JS bridge for keybinds) ───────────────────────────
static int KeyNameToVk(const std::wstring& s) {
    if (s.empty() || s == L"None" || s == L"none") return 0;
    if (s.length() == 1) {
        wchar_t c = s[0];
        if ((c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9')) return c;
        if (c >= L'a' && c <= L'z') return c - 32;
        // OEM punctuation (same set the GUI capture offers: -=[]\;',./` ).
        // Without these the bind silently mapped to 0 (unbound) — e.g. backtick
        // could never fire a macro.
        switch (c) {
            case L'-':  return VK_OEM_MINUS;   // 0xBD
            case L'=':  return VK_OEM_PLUS;    // 0xBB
            case L'[':  return VK_OEM_4;       // 0xDB
            case L']':  return VK_OEM_6;       // 0xDD
            case L'\\': return VK_OEM_5;       // 0xDC
            case L';':  return VK_OEM_1;       // 0xBA
            case L'\'': return VK_OEM_7;       // 0xDE
            case L',':  return VK_OEM_COMMA;   // 0xBC
            case L'.':  return VK_OEM_PERIOD;  // 0xBE
            case L'/':  return VK_OEM_2;       // 0xBF
            case L'`':  return VK_OEM_3;       // 0xC0
            default: break;
        }
    }
    // Numpad keys (GUI offers Numpad0-9 and Numpad+-*/.) — also mapped to 0 before.
    if (s.rfind(L"Numpad", 0) == 0 && s.size() > 6) {
        std::wstring tail = s.substr(6);
        if (tail.size() == 1 && tail[0] >= L'0' && tail[0] <= L'9')
            return VK_NUMPAD0 + (tail[0] - L'0');
        if (tail == L"+") return VK_ADD;
        if (tail == L"-") return VK_SUBTRACT;
        if (tail == L"*") return VK_MULTIPLY;
        if (tail == L"/") return VK_DIVIDE;
        if (tail == L".") return VK_DECIMAL;
    }
    if (s.size() >= 2 && (s[0] == L'F' || s[0] == L'f')) {
        int n = _wtoi(s.substr(1).c_str());
        if (n >= 1 && n <= 24) return VK_F1 + (n - 1);
    }
    struct { const wchar_t* name; int vk; } map[] = {
        { L"ArrowUp", VK_UP }, { L"ArrowDown", VK_DOWN },
        { L"ArrowLeft", VK_LEFT }, { L"ArrowRight", VK_RIGHT },
        { L"Enter", VK_RETURN }, { L"Tab", VK_TAB }, { L"Space", VK_SPACE },
        { L"Backspace", VK_BACK }, { L"Delete", VK_DELETE }, { L"Insert", VK_INSERT },
        { L"Home", VK_HOME }, { L"End", VK_END }, { L"PageUp", VK_PRIOR },
        { L"PageDown", VK_NEXT }, { L"Shift", VK_SHIFT }, { L"Control", VK_CONTROL },
        { L"Alt", VK_MENU }, { L"Escape", VK_ESCAPE }, { L"CapsLock", VK_CAPITAL },
        { L"RMB", VK_RBUTTON },
        { L"Mouse4", VK_XBUTTON1 }, { L"Mouse5", VK_XBUTTON2 },
        // aliasy wielkoliterowe (nazwy 1:1 z 198 Macros: SHIFT, MOUSE5, CTRL...)
        { L"SHIFT", VK_SHIFT }, { L"CONTROL", VK_CONTROL }, { L"CTRL", VK_CONTROL },
        { L"ALT", VK_MENU }, { L"ESC", VK_ESCAPE }, { L"SPACE", VK_SPACE },
        { L"ENTER", VK_RETURN }, { L"MOUSE4", VK_XBUTTON1 }, { L"MOUSE5", VK_XBUTTON2 },
    };
    for (auto& m : map)
        if (s == m.name) return m.vk;
    return 0;
}

// ── JS bridge: apply a setting from the GUI ───────────────────────────────────
// Protocol (pipe-delimited):
//   set:<mod>:<field>:<value>        value = int  OR key name for bind fields
//   en:<mod>:<0|1>                    enable/disable module
static std::vector<std::wstring> SplitW(const std::wstring& s, wchar_t sep) {
    std::vector<std::wstring> out;
    std::wstring cur;
    for (wchar_t c : s) {
        if (c == sep) { out.push_back(cur); cur.clear(); }
        else cur += c;
    }
    out.push_back(cur);
    return out;
}

static bool ApplySetting(const std::wstring& mod, const std::wstring& field, const std::wstring& value) {    auto setI = [&](int* p) { *p = _wtoi(value.c_str()); return true; };
    auto setK = [&](int* p) { *p = KeyNameToVk(value); return true; };

    // single anchor
    if (mod == L"single_anchor") {
        if (field == L"delay") return setI(&mods::delay);
        if (field == L"anchor") return setK(&mods::anchor_key);
        if (field == L"glow") return setK(&mods::glow_key);
        if (field == L"explode") return setK(&mods::explode_key);
        if (field == L"start") return setK(&mods::trigger_key);
    }
    // autohitcrystal (1:1 z 198: key + obsidian + crystal + delay + delayMax)
    if (mod == L"autohitcrystal") {
        if (field == L"delay") return setI(&mods::hitc_swap_delay);
        if (field == L"delay_max") return setI(&mods::hitc_delay_max);
        if (field == L"delaymax") return setI(&mods::hitc_delay_max);
        if (field == L"random") return setI(&mods::hitc_delay_max);
        if (field == L"swap") return setI(&mods::hitc_swap_delay);
        if (field == L"swap_max") return setI(&mods::hitc_delay_max);
        if (field == L"place_cps") return setI(&mods::hitc_place_cps); // legacy
        if (field == L"break_cps") return setI(&mods::hitc_break_cps); // legacy
        if (field == L"explode") return setI(&mods::hitc_explode_delay);
        if (field == L"key") return setK(&mods::hitc_key);
        if (field == L"obsidian") return setK(&mods::obsidian_key);
        if (field == L"crystal") return setK(&mods::crystal_key);
    }
    // 198-parity modules
    if (mod == L"breachswap") {
        if (field == L"delay") return setI(&mods::breachswap_delay);
        if (field == L"delay_max") return setI(&mods::breachswap_delay_max);
        if (field == L"delaymax") return setI(&mods::breachswap_delay_max);
        if (field == L"key") return setK(&mods::breachswap_key);
        if (field == L"mace") return setK(&mods::breachswap_mace_key);
        if (field == L"sword") return setK(&mods::breachswap_sword_key);
    }
    if (mod == L"spearswap") {
        if (field == L"delay") return setI(&mods::spearswap_delay);
        if (field == L"delay_max") return setI(&mods::spearswap_delay_max);
        if (field == L"delaymax") return setI(&mods::spearswap_delay_max);
        if (field == L"key") return setK(&mods::spearswap_key);
        if (field == L"spear") return setK(&mods::spearswap_spear_key);
        if (field == L"sword") return setK(&mods::spearswap_sword_key);
    }
    if (mod == L"offhandtotem") {
        if (field == L"delay") return setI(&mods::offhandtotem_delay);
        if (field == L"delay_max") return setI(&mods::offhandtotem_delay_max);
        if (field == L"delaymax") return setI(&mods::offhandtotem_delay_max);
        if (field == L"key") return setK(&mods::offhandtotem_key);
        if (field == L"totem") return setK(&mods::offhandtotem_totem_key);
        if (field == L"hands") return setK(&mods::offhandtotem_hands_key);
    }
    if (mod == L"anchorpearl") {
        if (field == L"delay") return setI(&mods::anchorpearl_delay);
        if (field == L"delay_max") return setI(&mods::anchorpearl_delay_max);
        if (field == L"delaymax") return setI(&mods::anchorpearl_delay_max);
        if (field == L"key") return setK(&mods::anchorpearl_key);
        if (field == L"anchor") return setK(&mods::anchorpearl_anchor_key);
        if (field == L"glow") return setK(&mods::anchorpearl_glow_key);
        if (field == L"pearl") return setK(&mods::anchorpearl_pearl_key);
    }
    if (mod == L"cartbasic") {
        if (field == L"delay") return setI(&mods::cartbasic_delay);
        if (field == L"delay_max") return setI(&mods::cartbasic_delay_max);
        if (field == L"delaymax") return setI(&mods::cartbasic_delay_max);
        if (field == L"key") return setK(&mods::cartbasic_key);
        if (field == L"bow") return setK(&mods::cartbasic_bow_key);
        if (field == L"rails") return setK(&mods::cartbasic_rail_key);
        if (field == L"tnt") return setK(&mods::cartbasic_tnt_key);
    }
    if (mod == L"sprint") {
        if (field == L"key") return setK(&mods::sprint_key);
        if (field == L"sprint") return setK(&mods::sprint_sprint_key);
    }
    if (mod == L"wtap") {
        if (field == L"delay") return setI(&mods::wtap_delay);
        if (field == L"delay_max") return setI(&mods::wtap_delay_max);
        if (field == L"delaymax") return setI(&mods::wtap_delay_max);
        if (field == L"key") return setK(&mods::wtap_key);
        if (field == L"forward") return setK(&mods::wtap_forward_key);
    }
    if (mod == L"slowhitcrystal") {
        if (field == L"delay") return setI(&mods::slowhit_delay);
        if (field == L"delay_max") return setI(&mods::slowhit_delay_max);
        if (field == L"delaymax") return setI(&mods::slowhit_delay_max);
        if (field == L"key") return setK(&mods::slowhit_key);
        if (field == L"obsidian") return setK(&mods::slowhit_obsidian_key);
        if (field == L"crystal") return setK(&mods::slowhit_crystal_key);
    }
    // hovertotem
    if (mod == L"hovertotem") {
        if (field == L"key") return setK(&mods::totem_key);
        if (field == L"slot") return setK(&mods::totem_slot_key);
        if (field == L"offhand") return setK(&mods::totem_swap_key);
    }
    // double anchor
    if (mod == L"double_anchor") {
        if (field == L"delay") return setI(&mods::danchor_delay);
        if (field == L"reload") return setI(&mods::danchor_reload_delay);
        if (field == L"key") return setK(&mods::danchor_key);
        if (field == L"anchor") return setK(&mods::danchor_anchor_key);
        if (field == L"glow") return setK(&mods::danchor_glow_key);
        if (field == L"explode") return setK(&mods::danchor_explode_key);
    }
    // anchor dash
    if (mod == L"anchor_dash") {
        if (field == L"delay") return setI(&mods::dash_delay);
        if (field == L"key") return setK(&mods::dash_key);
        if (field == L"anchor") return setK(&mods::dash_anchor_key);
        if (field == L"glow") return setK(&mods::dash_glow_key);
        if (field == L"explode") return setK(&mods::dash_explode_key);
        if (field == L"pearl") return setK(&mods::dash_pearl_key);
    }
    // glowstone
    if (mod == L"glowstone") {
        if (field == L"key") return setK(&mods::glow_key);
    }
    // explode
    if (mod == L"explode") {
        if (field == L"key") return setK(&mods::explode_key);
    }
    // hotkey (start)
    if (mod == L"hotkey") {
        if (field == L"key") return setK(&mods::trigger_key);
    }
    // autoshieldbreak
    if (mod == L"autoshieldbreak") {
        if (field == L"delay") return setI(&mods::shieldbreak_delay);
        if (field == L"key") return setK(&mods::shieldbreak_key);
        if (field == L"axe") return setK(&mods::shieldbreak_axe_key);
        if (field == L"return") return setK(&mods::shieldbreak_return_key);
    }
    // kbdisplace
    if (mod == L"kbdisplace") {
        if (field == L"key") return setK(&mods::kbdisplace_key);
        if (field == L"sens") return setI(&mods::kbdisplace_sens);
        if (field == L"hold") return setI(&mods::kbdisplace_hold);
        if (field == L"dir") { mods::kbdisplace_dir = (value == L"1"); return true; }
    }
    // triggerbot
    if (mod == L"triggerbot") {
        if (field == L"tolerance") return setI(&mods::triggerbot_tolerance);
        if (field == L"cooldown") return setI(&mods::triggerbot_cooldown);
        if (field == L"critdelay") return setI(&mods::triggerbot_crit_delay);
        if (field == L"bothdelay") return setI(&mods::triggerbot_both_delay);
        if (field == L"charge") return setI(&mods::triggerbot_charge_ms);
        if (field == L"critonly") { mods::triggerbot_crit_only = (value == L"1"); return true; }
        if (field == L"both") { mods::triggerbot_both = (value == L"1"); return true; }
        if (field == L"fullcharge") { mods::triggerbot_full_charge = (value == L"1"); return true; }
        if (field == L"wtap") { mods::triggerbot_wtap = (value == L"1"); return true; }
        if (field == L"stap") { mods::triggerbot_stap = (value == L"1"); return true; }
        if (field == L"taptime") return setI(&mods::triggerbot_tap_ms);
        if (field == L"color") {
            std::wstring hex = value;
            if (hex[0] == L'#') hex.erase(0, 1);
            int n = (int)wcstol(hex.c_str(), nullptr, 16);
            mods::triggerbot_r = (n >> 16) & 0xFF;
            mods::triggerbot_g = (n >> 8) & 0xFF;
            mods::triggerbot_b = n & 0xFF;
            return true;
        }
        if (field == L"critcolor") {
            std::wstring hex = value;
            if (hex[0] == L'#') hex.erase(0, 1);
            int n = (int)wcstol(hex.c_str(), nullptr, 16);
            mods::triggerbot_cr = (n >> 16) & 0xFF;
            mods::triggerbot_cg = (n >> 8) & 0xFF;
            mods::triggerbot_cb = n & 0xFF;
            return true;
        }
    }
    // autopearlcatch
    if (mod == L"autopearlcatch") {
        if (field == L"delay") return setI(&mods::pearlcatch_delay);
        if (field == L"key") return setK(&mods::pearlcatch_key);
        if (field == L"pearl") return setK(&mods::pearlcatch_pearl_key);
        if (field == L"wind") return setK(&mods::pearlcatch_wind_key);
        if (field == L"return") return setK(&mods::pearlcatch_return_key);
    }
    // stunslam
    if (mod == L"stunslam") {
        if (field == L"delay") return setI(&mods::stunslam_delay);
        if (field == L"key") return setK(&mods::stunslam_key);
        if (field == L"axe") return setK(&mods::stunslam_axe_key);
        if (field == L"mace") return setK(&mods::stunslam_mace_key);
        if (field == L"return") return setK(&mods::stunslam_return_key);
    }
    // creeper macro
    if (mod == L"creeper") {
        if (field == L"delay") return setI(&mods::creeper_delay);
        if (field == L"key") return setK(&mods::creeper_key);
        if (field == L"slot") return setK(&mods::creeper_slot_key);
        if (field == L"return") return setK(&mods::creeper_return_key);
        if (field == L"pitch") return setI(&mods::creeper_pitch_down);
        if (field == L"place_delay") return setI(&mods::creeper_place_delay);
        if (field == L"attack_delay") return setI(&mods::creeper_attack_delay);
    }
    // lunge swap (spear lunge)
    if (mod == L"lungeswap") {
        if (field == L"delay") return setI(&mods::lungeswap_delay);
        if (field == L"key") return setK(&mods::lungeswap_key);
        if (field == L"spear") return setK(&mods::lungeswap_spear_key);
        if (field == L"fist") return setK(&mods::lungeswap_fist_key);
        if (field == L"return") return setK(&mods::lungeswap_return_key);
        if (field == L"dash_delay") return setI(&mods::lungeswap_dash_delay);
    }
    // fast exp
    if (mod == L"fastexp") {
        if (field == L"key") return setK(&mods::fastxp_key);
    }
    // autocrystal
    if (mod == L"autocrystal") {
        if (field == L"key") return setK(&mods::autocry_key);
        if (field == L"crystal") return setK(&mods::autocry_crystal_key);
        if (field == L"delay") return setI(&mods::autocry_delay);
    }
    // OP hitcrystal (useandpray)
    if (mod == L"useandpray") {
        if (field == L"key") return setK(&mods::opch_key);
        if (field == L"obsidian") return setK(&mods::opch_obsidian_key);
        if (field == L"crystal") return setK(&mods::opch_crystal_key);
        if (field == L"swap") return setI(&mods::opch_swap_delay);
        if (field == L"delay") return setI(&mods::opch_spam_delay);
    }
    // key pearl
    if (mod == L"keypearl") {
        if (field == L"key") return setK(&mods::keypearl_key);
        if (field == L"pearl") return setK(&mods::keypearl_pearl_key);
        if (field == L"return") return setK(&mods::keypearl_return_key);
    }
    // safe anchor (gracz celuje sam): place, charge, totem select
    if (mod == L"safe_anchor") {
        if (field == L"key") return setK(&mods::safeanchor_key);
        if (field == L"anchor") return setK(&mods::safeanchor_anchor_key);
        if (field == L"glow") return setK(&mods::safeanchor_glow_key);
        if (field == L"totem") return setK(&mods::safeanchor_totem_key);
        if (field == L"flick_dist") return setI(&mods::safeanchor_flick_dist); // legacy
        if (field == L"flick_steps") return setI(&mods::safeanchor_flick_steps); // legacy
        if (field == L"flick_step_delay") return setI(&mods::safeanchor_flick_step_delay); // legacy
        if (field == L"delay") return setI(&mods::safeanchor_delay);
        if (field == L"delay_max") return setI(&mods::safeanchor_delay_max);
        if (field == L"delaymax") return setI(&mods::safeanchor_delay_max);
    }
    // crouch safe anchor (classic): place, charge, sneak-place, totem, detonate
    if (mod == L"crouch_safe_anchor") {
        if (field == L"key") return setK(&mods::canchor_key);
        if (field == L"anchor") return setK(&mods::canchor_anchor_key);
        if (field == L"glow") return setK(&mods::canchor_glow_key);
        if (field == L"totem") return setK(&mods::canchor_totem_key);
        if (field == L"delay") return setI(&mods::canchor_delay);
    }
    // inventory totem
    if (mod == L"inventory_totem") {
        if (field == L"eq") return setK(&mods::invtotem_eq_key);
        if (field == L"totem") return setK(&mods::invtotem_totem_key);
        if (field == L"delay") return setI(&mods::invtotem_delay);
    }
    // stun web
    if (mod == L"stunweb") {
        if (field == L"key") return setK(&mods::stunweb_key);
        if (field == L"axe") return setK(&mods::stunweb_axe_key);
        if (field == L"web") return setK(&mods::stunweb_web_key);
        if (field == L"return") return setK(&mods::stunweb_return_key);
        if (field == L"delay") return setI(&mods::stunweb_delay);
    }
    // spam mace
    if (mod == L"spammace") {
        if (field == L"key") return setK(&mods::spammace_key);
        if (field == L"mace") return setK(&mods::spammace_mace_key);
        if (field == L"cps") return setI(&mods::spammace_cps);
    }
    // cart crossbow
    if (mod == L"cartcrossbow") {
        if (field == L"key") return setK(&mods::cart_key);
        if (field == L"rail") return setK(&mods::cart_rail_key);
        if (field == L"cart") return setK(&mods::cart_cart_key);
        if (field == L"flint") return setK(&mods::cart_flint_key);
        if (field == L"crossbow") return setK(&mods::cart_crossbow_key);
        if (field == L"delay") return setI(&mods::cart_delay);
        if (field == L"swap") return setI(&mods::cart_swap_delay);
        if (field == L"shoot") return setI(&mods::cart_shoot_delay);
        if (field == L"snap") { mods::cart_snap = (value == L"1"); return true; }
        if (field == L"snap_down") return setI(&mods::cart_snap_down);
        if (field == L"snap_up") return setI(&mods::cart_snap_up);
        if (field == L"snap_speed") return setI(&mods::cart_snap_speed);
        if (field == L"snap_delay") return setI(&mods::cart_snap_delay);
        if (field == L"return_delay") return setI(&mods::cart_return_delay);
    }
    // chat pause (settings page, not a module grid entry)
    if (mod == L"chat_pause") {
        if (field == L"key") return setK(&mods::chatpause_key);
        if (field == L"duration") return setI(&mods::chatpause_duration_ms);
    }
    // panic key kill-switch (settings page)
    if (mod == L"panickey") {
        if (field == L"key") return setK(&mods::panickey_key);
    }
    // humanize (settings page, not a module grid entry)
    if (mod == L"humanize") {
        if (field == L"press_min") return setI(&mods::humanize_press_min);
        if (field == L"press_max") return setI(&mods::humanize_press_max);
        if (field == L"rel_min") return setI(&mods::humanize_rel_min);
        if (field == L"rel_max") return setI(&mods::humanize_rel_max);
    }
    return false;
}

static int ParseCustomIndex(const std::wstring& mod); // defined below ApplyEnable

static bool ApplyEnable(const std::wstring& mod, bool on) {
    if (mod == L"single_anchor") {
        mods::anchor_en   = on;
        mods::glow_en     = on;   // nested sub-options follow the single anchor toggle
        mods::explode_en  = on;
        mods::trigger_en  = on;
        return true;
    }
    if (mod == L"autohitcrystal") { mods::hitc_en = on; return true; }
    if (mod == L"hovertotem") { mods::totem_en = on; return true; }
    if (mod == L"double_anchor") { mods::danchor_en = on; return true; }
    if (mod == L"anchor_dash") { mods::dash_en = on; return true; }
    if (mod == L"glowstone") { mods::glow_en = on; return true; }
    if (mod == L"explode") { mods::explode_en = on; return true; }
    if (mod == L"hotkey") { mods::trigger_en = on; return true; }
    if (mod == L"autoshieldbreak") { mods::shieldbreak_en = on; return true; }
    if (mod == L"kbdisplace") { mods::kbdisplace_en = on; return true; }
    if (mod == L"triggerbot") { mods::triggerbot_en = on; return true; }
    if (mod == L"autopearlcatch") { mods::pearlcatch_en = on; return true; }
    if (mod == L"stunslam") { mods::stunslam_en = on; return true; }
    if (mod == L"creeper") { mods::creeper_en = on; return true; }
    if (mod == L"lungeswap") { mods::lungeswap_en = on; return true; }
    if (mod == L"fastexp") { mods::fastxp_en = on; return true; }
    if (mod == L"autocrystal") { mods::autocry_en = on; return true; }
    if (mod == L"useandpray") { mods::opch_en = on; return true; }
    if (mod == L"safe_anchor") { mods::safeanchor_en = on; return true; }
    if (mod == L"crouch_safe_anchor") { mods::canchor_en = on; return true; }
    if (mod == L"inventory_totem") { mods::invtotem_en = on; return true; }
    if (mod == L"stunweb") { mods::stunweb_en = on; return true; }
    if (mod == L"spammace") { mods::spammace_en = on; return true; }
    if (mod == L"cartcrossbow") { mods::cart_en = on; return true; }
    if (mod == L"keypearl") { mods::keypearl_en = on; return true; }
    if (mod == L"breachswap") { mods::breachswap_en = on; return true; }
    if (mod == L"spearswap") { mods::spearswap_en = on; return true; }
    if (mod == L"offhandtotem") { mods::offhandtotem_en = on; return true; }
    if (mod == L"anchorpearl") { mods::anchorpearl_en = on; return true; }
    if (mod == L"cartbasic") { mods::cartbasic_en = on; return true; }
    if (mod == L"sprint") { mods::sprint_en = on; return true; }
    if (mod == L"wtap") { mods::wtap_en = on; return true; }
    if (mod == L"slowhitcrystal") { mods::slowhit_en = on; return true; }
    if (mod == L"chat_pause") { mods::chatpause_en = on; return true; }
    if (mod == L"panickey") { mods::panickey_en = on; return true; }
    if (mod == L"humanize") { mods::humanize_en = on; return true; }
    // custom block macros: "custom<N>", N = 1..20
    if (mod.rfind(L"custom", 0) == 0) {
        int idx = ParseCustomIndex(mod);
        if (idx < 0) return false;
        mods::customs[idx].en = on;
        return true;
    }
    return false;
}

// "custom<N>" (N = 1..20) -> 0-based slot, else -1.
static int ParseCustomIndex(const std::wstring& mod) {
    if (mod.rfind(L"custom", 0) != 0) return -1;
    if (mod.size() < 7 || mod.size() > 8) return -1;
    for (size_t i = 6; i < mod.size(); ++i)
        if (mod[i] < L'0' || mod[i] > L'9') return -1;
    int n = _wtoi(mod.substr(6).c_str());
    if (n < 1 || n > 20) return -1;
    return n - 1;
}

// Custom macro definitions from the creator page:
//   set:custom<N>:trigger:<KeyName>   set:custom<N>:steps:<count>
//   set:custom<N>:s<I>:key:<KeyName>  s<I>:lclick:-  s<I>:rclick:-  s<I>:delay:<ms>
static void ApplyCustomSetting(const std::vector<std::wstring>& p) {
    if (p.size() < 3) return;
    int idx = ParseCustomIndex(p[0]);
    if (idx < 0) return;
    mods::CustomMacro& m = mods::customs[idx];
    if (p[1] == L"trigger") { m.trigger = KeyNameToVk(p[2]); return; }
    if (p[1] == L"steps") {
        int n = _wtoi(p[2].c_str());
        if (n < 0) n = 0;   if (n > 24) n = 24;
        m.nsteps = n;
        for (int i = 0; i < 24; ++i) { m.steps[i].type = -1; m.steps[i].param = 0; }
        return;
    }
    if (p[1].size() >= 2 && p[1][0] == L's' && p.size() >= 4) {
        int si = _wtoi(p[1].substr(1).c_str());
        if (si < 0 || si >= 24) return;
        if (p[2] == L"key")         { m.steps[si].type = 0; m.steps[si].param = KeyNameToVk(p[3]); }
        else if (p[2] == L"lclick") { m.steps[si].type = 1; m.steps[si].param = 0; }
        else if (p[2] == L"rclick") { m.steps[si].type = 2; m.steps[si].param = 0; }
        else if (p[2] == L"delay") {
            int ms = _wtoi(p[3].c_str());
            if (ms < 0) ms = 0;   if (ms > 10000) ms = 10000;
            m.steps[si].type = 3; m.steps[si].param = ms;
        }
        else return;
        if (si >= m.nsteps) m.nsteps = si + 1; // auto-grow safety
    }
}

// ── globals (GUI) ─────────────────────────────────────────────────────────────
static bool  g_visible        = true;
static bool  g_streamproof    = false;
static HHOOK g_kbHook         = nullptr;
// Open key (GUI show/hide), changeable in Settings. Defaults to Insert.
// Updated via WebView message "openkey:<name>". Only this key toggles the GUI.
static int   g_open_key_vk    = VK_INSERT;

static wil::com_ptr<ICoreWebView2Controller>  g_wvController;
static wil::com_ptr<ICoreWebView2>            g_webview;
static wil::com_ptr<ICoreWebView2Environment> g_wvEnv;

static const int WIN_W = 1000;
static const int WIN_H = 720;

static std::wstring GetExeDir() {
    wchar_t buf[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, buf, MAX_PATH);
    std::wstring p(buf);
    auto pos = p.rfind(L'\\');
    if (pos != std::wstring::npos) p = p.substr(0, pos);
    return p;
}

static void SetStreamproof(bool on) {
    g_streamproof = on;
    SetWindowDisplayAffinity(g_hwnd, on ? 0x00000011 : WDA_NONE);
}

// ── panic attack: track bound keys, toggle panic on/off ──────────────────────
static inline WORD NormalizeVk(WORD vk); // fwd (defined below)

static bool g_panic_k1_down = false;
static bool g_panic_k2_down = false;
static bool g_panic_was_down = false;
static bool g_streamproof_before_panic = false;

// modifier release: when hook consumes a modifier key-down as trigger,
// inject a synthetic key-up so the game doesn't think it's still held.
static WORD g_consumed_modifier = 0;

static inline bool IsModifierVk(WORD vk) {
    WORD n = NormalizeVk(vk);
    return n == VK_CONTROL || n == VK_SHIFT || n == VK_MENU;
}

static void ReleaseConsumedModifier(WORD vk) {
    WORD n = NormalizeVk(vk);
    INPUT in = {};
    in.type = INPUT_KEYBOARD;
    in.ki.wVk = n;
    in.ki.dwFlags = KEYEVENTF_KEYUP;
    if (n == VK_CONTROL || n == VK_SHIFT || n == VK_MENU) {
        in.ki.wScan = (WORD)MapVirtualKeyW(n, MAPVK_VK_TO_VSC);
        in.ki.dwFlags |= KEYEVENTF_SCANCODE;
    }
    SendInput(1, &in, sizeof(INPUT));
    g_consumed_modifier = n;
}

static void SetPanicActive(bool active) {
    mods::panic_active = active;
    if (active) {
        g_streamproof_before_panic = g_streamproof;
        g_running = false;                    // abort any currently running macro
        g_macro_enabled = false;              // 1. disable all macros
        SetStreamproof(true);                 // 2. enable streamproof
        ShowWindow(g_hwnd, SW_HIDE);          // 3. hide the GUI
    } else {
        g_macro_enabled = true;               // macros work again
        SetStreamproof(g_streamproof_before_panic);
        ShowWindow(g_hwnd, SW_SHOWNOACTIVATE);
        SetWindowPos(g_hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        if (g_streamproof) SetStreamproof(true);
    }
}

// Called from the keyboard hook for panic-key presses.
static void UpdatePanicKeys(WORD vk, bool down) {
    if (!mods::panic_en) return;
    WORD n = NormalizeVk(vk);
    if (mods::panic_key1 && n == NormalizeVk((WORD)mods::panic_key1)) g_panic_k1_down = down;
    if (mods::panic_key2 && n == NormalizeVk((WORD)mods::panic_key2)) g_panic_k2_down = down;

    bool both = (mods::panic_key2 != 0);
    bool pressed = both ? (g_panic_k1_down && g_panic_k2_down) : (g_panic_k1_down);
    if (pressed && !g_panic_was_down) {
        g_panic_was_down = true;
        SetPanicActive(!mods::panic_active);
    }
    if (!pressed) g_panic_was_down = false;
}

static bool IsPanicKey(WORD vk) {
    if (!mods::panic_en) return false;
    WORD n = NormalizeVk(vk);
    if (mods::panic_key1 && n == NormalizeVk((WORD)mods::panic_key1)) return true;
    if (mods::panic_key2 && n == NormalizeVk((WORD)mods::panic_key2)) return true;
    return false;
}

// ── panic key kill-switch: edge-triggered toggle, shared by kb + mouse hooks ─
static bool g_kill_down = false;

static void KillSwitchPress(bool down) {
    if (down && !g_kill_down) {
        g_kill_down = true;
        if (g_macro_enabled.load()) {
            g_macro_enabled = false;
            g_running = false; // abort anything in-flight too
            LogMsg("[PanicKey] ALL MACROS DISABLED");
        } else {
            g_macro_enabled = true;
            LogMsg("[PanicKey] macros ENABLED");
        }
    }
    if (!down) g_kill_down = false;
}

static bool IsKillKey(WORD vk) {
    if (!mods::panickey_en || !mods::panickey_key) return false;
    return NormalizeVk(vk) == NormalizeVk((WORD)mods::panickey_key);
}

// ── global macro trigger check (shared by keyboard & mouse hooks) ─────────────
static inline WORD NormalizeVk(WORD vk) {
    switch (vk) {
        case VK_LCONTROL: case VK_RCONTROL: return VK_CONTROL;
        case VK_LSHIFT:   case VK_RSHIFT:   return VK_SHIFT;
        case VK_LMENU:    case VK_RMENU:    return VK_MENU;
        default: return vk;
    }
}

static bool TryTriggerMacros(WORD vk, bool mouse) {
    vk = NormalizeVk(vk);
    if (!g_macro_enabled.load() || ChatPaused()) return false;
    if (g_running.load()) {
        // Lunge swap: never eat a press — if a burst is running, queue one refire
        // instead of dropping it (mashing the key used to silently lose presses).
        if (mods::lungeswap_en && vk == (WORD)mods::lungeswap_key
            && GetForegroundWindow() != g_hwnd
            && (!g_minecraft_only || IsMinecraftForeground())) {
            mods::lungeswap_pending = true;
            LogMsg("[Trigger] lungeswap queued (burst busy, vk=0x%02X%s)", vk, mouse ? " mouse" : "");
            return true;
        }
        // A macro is already running: swallow repeats of ITS trigger so they
        // can't leak into the game (e.g. hotbar swaps mid-combo). Presses of any
        // other key pass through untouched, so movement keeps working.
        // Modifier triggers are left alone (their tap/up dance is handled below).
        if (!IsModifierVk(vk) && vk == (WORD)g_running_trigger_vk) return true;
        return false;
    }
    if (GetForegroundWindow() == g_hwnd) return false;
    if (g_minecraft_only && !IsMinecraftForeground()) return false;

    if (mods::trigger_en && vk == (WORD)mods::trigger_key) { LogMsg("[Trigger] single anchor fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartMacroThread(); return true; }
    if (mods::hitc_en && vk == (WORD)mods::hitc_key) { LogMsg("[Trigger] hitcrystal fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartHitCrystalMacroThread(); return true; }
    if (mods::totem_en && vk == (WORD)mods::totem_key) {
        LogMsg("[Trigger] totem fired (vk=0x%02X%s)", vk, mouse ? " mouse" : "");
        g_running = true; StartTotemMacroThread(); return true;
    }
    if (mods::danchor_en && vk == (WORD)mods::danchor_key) { LogMsg("[Trigger] double anchor fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartDoubleAnchorMacroThread(); return true; }
    if (mods::dash_en && vk == (WORD)mods::dash_key) { LogMsg("[Trigger] anchor dash fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartDashMacroThread(); return true; }
    if (mods::shieldbreak_en && vk == (WORD)mods::shieldbreak_key) { LogMsg("[Trigger] shieldbreak fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartShieldBreakMacroThread(); return true; }
    if (mods::pearlcatch_en && vk == (WORD)mods::pearlcatch_key) { LogMsg("[Trigger] pearlcatch fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartPearlCatchMacroThread(); return true; }
    if (mods::stunslam_en && vk == (WORD)mods::stunslam_key) { LogMsg("[Trigger] stunslam fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartStunSlamMacroThread(); return true; }
    if (mods::kbdisplace_en && vk == (WORD)mods::kbdisplace_key) { LogMsg("[Trigger] kbdisplace fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartKBDisplaceMacroThread(); return true; }
    if (mods::creeper_en && vk == (WORD)mods::creeper_key) { LogMsg("[Trigger] creeper fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartCreeperMacroThread(); return true; }
    if (mods::lungeswap_en && vk == (WORD)mods::lungeswap_key) { LogMsg("[Trigger] lungeswap fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartLungeSwapMacroThread(); return true; }
    if (mods::fastxp_en && vk == (WORD)mods::fastxp_key) { LogMsg("[Trigger] fastexp fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartFastExpMacroThread(); return true; }
    if (mods::autocry_en && vk == (WORD)mods::autocry_key) { LogMsg("[Trigger] autocrystal fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartAutoCrystalMacroThread(); return true; }
    if (mods::opch_en && vk == (WORD)mods::opch_key) { LogMsg("[Trigger] ophitcrystal fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartOPHitCrystalMacroThread(); return true; }
    if (mods::spammace_en && vk == (WORD)mods::spammace_key) { LogMsg("[Trigger] spammace fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartSpamMaceMacroThread(); return true; }
    if (mods::stunweb_en && vk == (WORD)mods::stunweb_key) { LogMsg("[Trigger] stunweb fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartStunWebMacroThread(); return true; }
    if (mods::safeanchor_en && vk == (WORD)mods::safeanchor_key) { LogMsg("[Trigger] safeanchor fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartSafeAnchorMacroThread(); return true; }
    if (mods::canchor_en && vk == (WORD)mods::canchor_key) { LogMsg("[Trigger] crouchsafeanchor fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartCrouchSafeAnchorMacroThread(); return true; }
    if (mods::cart_en && vk == (WORD)mods::cart_key) { LogMsg("[Trigger] cart fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartCartMacroThread(); return true; }
    if (mods::keypearl_en && vk == (WORD)mods::keypearl_key) { LogMsg("[Trigger] keypearl fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartKeyPearlMacroThread(); return true; }
    if (mods::breachswap_en && vk == (WORD)mods::breachswap_key) { LogMsg("[Trigger] breachswap fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartBreachSwapMacroThread(); return true; }
    if (mods::spearswap_en && vk == (WORD)mods::spearswap_key) { LogMsg("[Trigger] spearswap fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartSpearSwapMacroThread(); return true; }
    if (mods::offhandtotem_en && vk == (WORD)mods::offhandtotem_key) { LogMsg("[Trigger] offhandtotem fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartOffhandTotemMacroThread(); return true; }
    if (mods::anchorpearl_en && vk == (WORD)mods::anchorpearl_key) { LogMsg("[Trigger] anchorpearl fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartAnchorPearlMacroThread(); return true; }
    if (mods::cartbasic_en && vk == (WORD)mods::cartbasic_key) { LogMsg("[Trigger] cartbasic fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartCartBasicMacroThread(); return true; }
    if (mods::sprint_en && vk == (WORD)mods::sprint_key) { LogMsg("[Trigger] sprint fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartSprintMacroThread(); return true; }
    if (mods::wtap_en && vk == (WORD)mods::wtap_key) { LogMsg("[Trigger] wtap fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartWTapMacroThread(); return true; }
    if (mods::slowhit_en && vk == (WORD)mods::slowhit_key) { LogMsg("[Trigger] slowhit fired (vk=0x%02X%s)", vk, mouse ? " mouse" : ""); g_running = true; StartSlowHitMacroThread(); return true; }
    for (int i = 0; i < 20; ++i) {
        if (mods::customs[i].en && mods::customs[i].trigger && vk == (WORD)mods::customs[i].trigger) {
            LogMsg("[Trigger] custom%d fired (vk=0x%02X%s)", i + 1, vk, mouse ? " mouse" : ""); g_running = true; StartCustomMacroThread(i); return true;
        }
    }
    return false;
}

static void ToggleGuiVisibility() {
    g_visible = !g_visible;
    if (g_visible) {
        WINDOWPLACEMENT wp = { sizeof(wp) };
        GetWindowPlacement(g_hwnd, &wp);
        if (wp.showCmd == SW_SHOWMINIMIZED) {
            wp.showCmd = SW_SHOWNOACTIVATE;
            SetWindowPlacement(g_hwnd, &wp);
        }
        ShowWindow(g_hwnd, SW_SHOWNOACTIVATE);
        SetWindowPos(g_hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        if (g_streamproof) SetStreamproof(true);
    } else {
        ShowWindow(g_hwnd, SW_HIDE);
    }
}

// ── low-level keyboard hook  (open key = toggle visibility, + macro triggers) ──
static LRESULT CALLBACK LowLevelKbProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        auto* kbs = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
        bool down = (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN);
        bool up   = (wParam == WM_KEYUP   || wParam == WM_SYSKEYUP);
        if (!(kbs->flags & LLKHF_INJECTED)) {
            // suppress orphaned key-up for a modifier we already synthetically released
            if (up && g_consumed_modifier && NormalizeVk((WORD)kbs->vkCode) == g_consumed_modifier) {
                g_consumed_modifier = 0;
                return 1;
            }
            if (IsPanicKey((WORD)kbs->vkCode)) {
                if (down || up) UpdatePanicKeys((WORD)kbs->vkCode, down);
                return 1;
            }
            // Panic key kill-switch: eats the key, toggles all macros.
            if (IsKillKey((WORD)kbs->vkCode)) {
                KillSwitchPress(down);
                return 1;
            }
            // Chat pause: chat key opens chat in-game, so let it pass through —
            // just freeze macros for a moment and abort anything in-flight.
            if (down && mods::chatpause_en && mods::chatpause_key
                && NormalizeVk((WORD)kbs->vkCode) == NormalizeVk((WORD)mods::chatpause_key)) {
                g_chatpause_until = NowMs() + (double)mods::chatpause_duration_ms;
                g_running = false;
                LogMsg("[ChatPause] chat opened, macros paused for %dms", mods::chatpause_duration_ms);
            }
            // Custom open key from Settings (default Insert). Only this key toggles.
            if (down && NormalizeVk((WORD)kbs->vkCode) == NormalizeVk((WORD)g_open_key_vk)) {
                ToggleGuiVisibility();
                return 1;
            }
            // hold flags for the hold-to-spam modules
            if (down && mods::hitc_en && NormalizeVk((WORD)kbs->vkCode) == NormalizeVk((WORD)mods::hitc_key))
                mods::hitc_held = true;
            if (up && mods::hitc_key && NormalizeVk((WORD)kbs->vkCode) == NormalizeVk((WORD)mods::hitc_key))
                mods::hitc_held = false;
            if (down && mods::fastxp_en && NormalizeVk((WORD)kbs->vkCode) == NormalizeVk((WORD)mods::fastxp_key))
                mods::fastxp_held = true;
            if (up && mods::fastxp_key && NormalizeVk((WORD)kbs->vkCode) == NormalizeVk((WORD)mods::fastxp_key))
                mods::fastxp_held = false;
            if (down && mods::autocry_en && NormalizeVk((WORD)kbs->vkCode) == NormalizeVk((WORD)mods::autocry_key))
                mods::autocry_held = true;
            if (up && mods::autocry_key && NormalizeVk((WORD)kbs->vkCode) == NormalizeVk((WORD)mods::autocry_key))
                mods::autocry_held = false;
            if (down && mods::opch_en && NormalizeVk((WORD)kbs->vkCode) == NormalizeVk((WORD)mods::opch_key))
                mods::opch_held = true;
            if (up && mods::opch_key && NormalizeVk((WORD)kbs->vkCode) == NormalizeVk((WORD)mods::opch_key))
                mods::opch_held = false;
            if (down && mods::spammace_en && NormalizeVk((WORD)kbs->vkCode) == NormalizeVk((WORD)mods::spammace_key))
                mods::spammace_held = true;
            if (up && mods::spammace_key && NormalizeVk((WORD)kbs->vkCode) == NormalizeVk((WORD)mods::spammace_key))
                mods::spammace_held = false;
            if (down && mods::slowhit_en && NormalizeVk((WORD)kbs->vkCode) == NormalizeVk((WORD)mods::slowhit_key))
                mods::slowhit_held = true;
            if (up && mods::slowhit_key && NormalizeVk((WORD)kbs->vkCode) == NormalizeVk((WORD)mods::slowhit_key))
                mods::slowhit_held = false;
            if (down && mods::sprint_en && NormalizeVk((WORD)kbs->vkCode) == NormalizeVk((WORD)mods::sprint_key))
                mods::sprint_held = true;
            if (up && mods::sprint_key && NormalizeVk((WORD)kbs->vkCode) == NormalizeVk((WORD)mods::sprint_key))
                mods::sprint_held = false;
            // inventory totem: pre-swap to the totem slot right before EQ opens.
            // Passive: the EQ key passes through normally, we just tap totem first.
            {
                static bool eq_down = false;
                if (mods::invtotem_en && mods::invtotem_eq_key &&
                    NormalizeVk((WORD)kbs->vkCode) == NormalizeVk((WORD)mods::invtotem_eq_key)) {
                    if (down && !eq_down) {
                        eq_down = true;
                        if (g_macro_enabled.load() && GetForegroundWindow() != g_hwnd &&
                            (!g_minecraft_only || IsMinecraftForeground()) && mods::invtotem_totem_key) {
                            SendKeyTapFast((WORD)mods::invtotem_totem_key);
                            if (mods::invtotem_delay > 0) PreciseSleep((double)mods::invtotem_delay);
                        }
                    }
                    if (up) eq_down = false;
                }
            }
            if (down && TryTriggerMacros((WORD)kbs->vkCode, false)) {
                g_running_trigger_vk = (int)NormalizeVk((WORD)kbs->vkCode);
                if (IsModifierVk((WORD)kbs->vkCode)) {
                    ReleaseConsumedModifier((WORD)kbs->vkCode);
                    LogMsg("[Hook] consumed modifier 0x%02X -> synthetic key-up sent", NormalizeVk((WORD)kbs->vkCode));
                }
                return 1;
            }
        }
    }
    return CallNextHookEx(g_kbHook, nCode, wParam, lParam);
}

static LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode != HC_ACTION) return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
    auto* m = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);
    // Ignore our own synthetic clicks (macro SendInput): without this, a macro
    // bound to RMB/Mouse4/Mouse5 would retrigger itself in a loop off its own
    // right-clicks. Physical buttons never carry LLMHF_INJECTED.
    if (m->flags & LLMHF_INJECTED) return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
    if (wParam == WM_XBUTTONDOWN || wParam == WM_XBUTTONUP) {
        WORD btn = (WORD)((m->mouseData >> 16) & 0xFFFF);
        WORD vk = (btn == XBUTTON2) ? VK_XBUTTON2 : VK_XBUTTON1;
        // Open key bound to Mouse4/Mouse5 also toggles the GUI (takes precedence).
        if (wParam == WM_XBUTTONDOWN && vk == (WORD)g_open_key_vk) {
            ToggleGuiVisibility();
            return 1;
        }
        // Panic key on Mouse4/Mouse5: eats the button, toggles all macros.
        if (IsKillKey(vk)) {
            KillSwitchPress(wParam == WM_XBUTTONDOWN);
            return 1;
        }
        if (mods::hitc_en && NormalizeVk(vk) == NormalizeVk((WORD)mods::hitc_key))
            mods::hitc_held = (wParam == WM_XBUTTONDOWN);
        if (NormalizeVk(vk) == NormalizeVk((WORD)mods::fastxp_key))
            mods::fastxp_held = (wParam == WM_XBUTTONDOWN);
        if (NormalizeVk(vk) == NormalizeVk((WORD)mods::autocry_key))
            mods::autocry_held = (wParam == WM_XBUTTONDOWN);
        if (NormalizeVk(vk) == NormalizeVk((WORD)mods::opch_key))
            mods::opch_held = (wParam == WM_XBUTTONDOWN);
        if (NormalizeVk(vk) == NormalizeVk((WORD)mods::spammace_key))
            mods::spammace_held = (wParam == WM_XBUTTONDOWN);
        if (NormalizeVk(vk) == NormalizeVk((WORD)mods::slowhit_key))
            mods::slowhit_held = (wParam == WM_XBUTTONDOWN);
        if (NormalizeVk(vk) == NormalizeVk((WORD)mods::sprint_key))
            mods::sprint_held = (wParam == WM_XBUTTONDOWN);
        if (wParam == WM_XBUTTONDOWN && TryTriggerMacros(vk, true)) {
            g_running_trigger_vk = (int)NormalizeVk(vk);
            return 1;
        }
    }
    if (wParam == WM_RBUTTONDOWN || wParam == WM_RBUTTONUP) {
        const WORD vk = VK_RBUTTON;
        bool down = (wParam == WM_RBUTTONDOWN);
        // Open key bound to RMB also toggles the GUI (takes precedence).
        if (down && vk == (WORD)g_open_key_vk) {
            ToggleGuiVisibility();
            return 1;
        }
        // Panic key on RMB: eats the button, toggles all macros.
        if (IsKillKey(vk)) {
            KillSwitchPress(down);
            return 1;
        }
        if (mods::hitc_en && NormalizeVk(vk) == NormalizeVk((WORD)mods::hitc_key))
            mods::hitc_held = down;
        if (NormalizeVk(vk) == NormalizeVk((WORD)mods::fastxp_key))
            mods::fastxp_held = down;
        if (NormalizeVk(vk) == NormalizeVk((WORD)mods::autocry_key))
            mods::autocry_held = down;
        if (NormalizeVk(vk) == NormalizeVk((WORD)mods::opch_key))
            mods::opch_held = down;
        if (NormalizeVk(vk) == NormalizeVk((WORD)mods::spammace_key))
            mods::spammace_held = down;
        if (NormalizeVk(vk) == NormalizeVk((WORD)mods::slowhit_key))
            mods::slowhit_held = down;
        if (NormalizeVk(vk) == NormalizeVk((WORD)mods::sprint_key))
            mods::sprint_held = down;
        if (down && TryTriggerMacros(vk, true)) {
            g_running_trigger_vk = (int)NormalizeVk(vk);
            return 1;
        }
    }
    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

// ── resize webview ─────────────────────────────────────────────────────────
static void ResizeWebView() {
    if (!g_wvController) return;
    RECT rc;
    GetClientRect(g_hwnd, &rc);
    g_wvController->put_Bounds(rc);
}

// ── window proc ────────────────────────────────────────────────────────────
static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {

    case WM_SIZE:
        ResizeWebView();
        return 0;

    case WM_NCCALCSIZE:
        if (wp == TRUE) return 0;
        return DefWindowProcW(hwnd, msg, wp, lp);

    case WM_NCHITTEST: {
        LRESULT hit = DefWindowProcW(hwnd, msg, wp, lp);
        if (hit == HTCLIENT) {
            POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
            ScreenToClient(hwnd, &pt);
            if (pt.y < 42) return HTCAPTION;
        }
        return hit;
    }

    case WM_DESTROY:
        if (g_kbHook) { UnhookWindowsHookEx(g_kbHook); g_kbHook = nullptr; }
        if (g_hook) { UnhookWindowsHookEx(g_hook); g_hook = nullptr; }
        if (g_mouseHook) { UnhookWindowsHookEx(g_mouseHook); g_mouseHook = nullptr; }
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// ── WebView ready ──────────────────────────────────────────────────────────
// TRUE single-file exe: all UI + .png/.svg/fonts served from RCDATA memory via
// WebResourceRequested. No ui/ folder next to the exe, nothing to copy.
static bool GetEmbeddedResource(int resId, const void*& dataOut, DWORD& sizeOut) {
    HRSRC hr = FindResourceW(nullptr, MAKEINTRESOURCE(resId), RT_RCDATA);
    if (!hr) return false;
    HGLOBAL hg = LoadResource(nullptr, hr);
    if (!hg) return false;
    void* data = LockResource(hg);
    DWORD size = SizeofResource(nullptr, hr);
    if (!data || size == 0) return false;
    dataOut = data;
    sizeOut = size;
    return true;
}

// path (lowercase, starting with '/') -> { resource id, mime }
static bool LookupEmbeddedUiPath(const std::wstring& path, int& resId, const wchar_t*& mime) {
    if (path == L"/" || path == L"/index.html") { resId = IDR_UI_INDEX; mime = L"text/html; charset=utf-8"; return true; }
    if (path == L"/app.js") { resId = IDR_UI_APP; mime = L"application/javascript; charset=utf-8"; return true; }
    if (path == L"/style.css") { resId = IDR_UI_STYLE; mime = L"text/css; charset=utf-8"; return true; }
    if (path == L"/colorpicker.js") { resId = IDR_UI_COLORPICK; mime = L"application/javascript; charset=utf-8"; return true; }
    if (path == L"/assets/end_crystal.png") { resId = IDR_ITEM_END_CRYSTAL; mime = L"image/png"; return true; }
    if (path == L"/assets/diamond_sword.png") { resId = IDR_ITEM_DIAMOND_SWORD; mime = L"image/png"; return true; }
    if (path == L"/assets/mace.png") { resId = IDR_ITEM_MACE; mime = L"image/png"; return true; }
    if (path == L"/assets/diamond_spear.png") { resId = IDR_ITEM_DIAMOND_SPEAR; mime = L"image/png"; return true; }
    if (path == L"/assets/tnt_minecart.png") { resId = IDR_ITEM_TNT_MINECART; mime = L"image/png"; return true; }
    if (path == L"/assets/grass_block_v2.png") { resId = IDR_UI_GRASS_BLOCK; mime = L"image/png"; return true; }
    if (path == L"/assets/crafting_table.png") { resId = IDR_ITEM_CRAFTING_TABLE; mime = L"image/png"; return true; }
    if (path == L"/assets/avatar.png") { resId = IDR_UI_AVATAR; mime = L"image/png"; return true; }
    if (path == L"/assets/logo.png") { resId = IDR_UI_LOGO; mime = L"image/png"; return true; }
    if (path == L"/assets/gear.svg") { resId = IDR_UI_GEAR; mime = L"image/svg+xml"; return true; }
    if (path == L"/assets/minecraftregular.otf") { resId = IDR_FONT_MINECRAFT; mime = L"font/otf"; return true; }
    if (path == L"/assets/minecraft.ttf") { resId = IDR_FONT_MINECRAFT_TTF; mime = L"font/ttf"; return true; }
    // case-insensitive fallback for the font (style.css uses exact case, this covers direct nav)
    return false;
}

static void OnWebViewReady() {
    if (!g_webview) return;

    // Intercept every https://app.local/* request and answer from exe resources.
    g_webview->AddWebResourceRequestedFilter(
        L"https://app.local/*", COREWEBVIEW2_WEB_RESOURCE_CONTEXT_ALL);
    g_webview->add_WebResourceRequested(
        Callback<ICoreWebView2WebResourceRequestedEventHandler>(
            [](ICoreWebView2*, ICoreWebView2WebResourceRequestedEventArgs* args) -> HRESULT {
                wil::com_ptr<ICoreWebView2WebResourceRequest> req;
                if (FAILED(args->get_Request(&req)) || !req) return S_OK;
                wil::unique_cotaskmem_string uri;
                if (FAILED(req->get_Uri(&uri)) || !uri.get()) return S_OK;
                std::wstring u(uri.get());
                // strip "https://app.local" prefix -> path
                std::wstring path = L"/index.html";
                size_t hostPos = u.find(L"app.local");
                if (hostPos != std::wstring::npos) {
                    path = u.substr(hostPos + wcslen(L"app.local"));
                    size_t q = path.find_first_of(L"?#");
                    if (q != std::wstring::npos) path = path.substr(0, q);
                    if (path.empty()) path = L"/";
                }
                // lowercase for lookup
                for (auto& c : path) c = (wchar_t)towlower(c);

                int resId = 0;
                const wchar_t* mime = nullptr;
                if (!LookupEmbeddedUiPath(path, resId, mime)) {
                    // unknown path under app.local -> let WebView2 handle (will 404 / fail silently)
                    // but for extensionless "/" variants default to index.html already handled above
                    return S_OK;
                }
                const void* data = nullptr;
                DWORD size = 0;
                if (!GetEmbeddedResource(resId, data, size)) return S_OK;

                HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, size);
                if (!hMem) return S_OK;
                void* dst = GlobalLock(hMem);
                if (!dst) { GlobalFree(hMem); return S_OK; }
                memcpy(dst, data, size);
                GlobalUnlock(hMem);
                wil::com_ptr<IStream> stream;
                if (FAILED(CreateStreamOnHGlobal(hMem, TRUE, &stream))) {
                    GlobalFree(hMem);
                    return S_OK;
                }
                std::wstring headers = L"Content-Type: ";
                headers += mime;
                headers += L"\nAccess-Control-Allow-Origin: *\nCache-Control: no-cache";
                wil::com_ptr<ICoreWebView2WebResourceResponse> resp;
                if (FAILED(g_wvEnv->CreateWebResourceResponse(
                        stream.get(), 200, L"OK", headers.c_str(), &resp)) || !resp) {
                    return S_OK;
                }
                args->put_Response(resp.get());
                return S_OK;
            }).Get(), nullptr);

    g_webview->Navigate(L"https://app.local/index.html");

    g_webview->add_WebMessageReceived(
        Callback<ICoreWebView2WebMessageReceivedEventHandler>(
            [](ICoreWebView2*, ICoreWebView2WebMessageReceivedEventArgs* args) -> HRESULT {
                wil::unique_cotaskmem_string raw;
                args->TryGetWebMessageAsString(&raw);
                std::wstring s(raw.get());

                if (s == L"close")              DestroyWindow(g_hwnd);
                else if (s == L"minimize")      ShowWindow(g_hwnd, SW_HIDE);
                else if (s == L"streamproof:on")  SetStreamproof(true);
                else if (s == L"streamproof:off") SetStreamproof(false);
                else if (s == L"panic:on")       mods::panic_en = true;
                else if (s == L"panic:off")      mods::panic_en = false;
                else if (s == L"logs:on")        ToggleLogConsole(true);
                else if (s == L"logs:off")       ToggleLogConsole(false);
                else if (s == L"minecraft_only:on")  g_minecraft_only = true;
                else if (s == L"minecraft_only:off") g_minecraft_only = false;
                else if (s.rfind(L"panic:key1:", 0) == 0)
                    mods::panic_key1 = KeyNameToVk(s.substr(std::wstring(L"panic:key1:").size()));
                else if (s.rfind(L"panic:key2:", 0) == 0)
                    mods::panic_key2 = KeyNameToVk(s.substr(std::wstring(L"panic:key2:").size()));
                else if (s.rfind(L"openkey:", 0) == 0) {
                    int vk = KeyNameToVk(s.substr(std::wstring(L"openkey:").size()));
                    if (vk != 0) g_open_key_vk = vk; // ignore unmappable names, keep previous
                }
                else if (s.rfind(L"apptitle:", 0) == 0) {
                    // in-app rename: window title (taskbar / Alt+Tab)
                    std::wstring name = s.substr(std::wstring(L"apptitle:").size());
                    if (name.empty() || name.size() > 40) name = L"iWaitX Mod";
                    SetWindowTextW(g_hwnd, name.c_str());
                }
                else if (s == L"drag:start") {
                    ReleaseCapture();
                    SendMessage(g_hwnd, WM_NCLBUTTONDOWN, HTCAPTION, 0);
                }
                else if (s.rfind(L"en:", 0) == 0) {
                    auto p = SplitW(s.substr(3), L':');
                    if (p.size() >= 2) ApplyEnable(p[0], p[1] == L"1");
                }
                else if (s.rfind(L"set:custom", 0) == 0) {
                    ApplyCustomSetting(SplitW(s.substr(4), L':'));
                }
                else if (s.rfind(L"set:", 0) == 0) {
                    auto p = SplitW(s.substr(4), L':');
                    if (p.size() >= 3) ApplySetting(p[0], p[1], p[2]);
                }

                return S_OK;
            }).Get(), nullptr);
}

// ── entry point ────────────────────────────────────────────────────────────
int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, LPWSTR, int) {

    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    HANDLE hMutex = CreateMutexA(nullptr, FALSE, "Global\\GoldenMacroInstance");
    if (!hMutex || GetLastError() == ERROR_ALREADY_EXISTS) {
        if (hMutex) CloseHandle(hMutex);
        return 0;
    }

    srand((unsigned)GetTickCount());
    QueryPerformanceFrequency(&g_freq);
    g_freq_ready = true;
    timeBeginPeriod(1);

    WNDCLASSEXW wc   = {};
    wc.cbSize        = sizeof(wc);
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInst;
    wc.lpszClassName = L"GoldenMacroWnd";
    wc.hbrBackground = CreateSolidBrush(RGB(8, 8, 10));
    wc.hCursor       = LoadCursor(nullptr, IDC_ARROW);
    wc.hIcon         = LoadIcon(hInst, MAKEINTRESOURCE(101));
    RegisterClassExW(&wc);

    DWORD exStyle = WS_EX_TOOLWINDOW | WS_EX_LAYERED | WS_EX_TOPMOST;
    DWORD style   = WS_POPUP | WS_VISIBLE | WS_THICKFRAME | WS_SYSMENU;

    int sx = GetSystemMetrics(SM_CXSCREEN);
    int sy = GetSystemMetrics(SM_CYSCREEN);

    g_hwnd = CreateWindowExW(
        exStyle, L"GoldenMacroWnd", L"iWaitX Mod",
        style,
        (sx - WIN_W) / 2, (sy - WIN_H) / 2, WIN_W, WIN_H,
        nullptr, nullptr, hInst, nullptr);

    if (!g_hwnd) return 1;

    DWM_WINDOW_CORNER_PREFERENCE corner = DWMWCP_ROUND;
    DwmSetWindowAttribute(g_hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));

    MARGINS margins = { -1, -1, -1, -1 };
    DwmExtendFrameIntoClientArea(g_hwnd, &margins);

    SetLayeredWindowAttributes(g_hwnd, 0, 255, LWA_ALPHA);

    // global hooks + triggerbot
    g_kbHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKbProc, hInst, 0);
    g_hook = g_kbHook;
    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc, hInst, 0);
    std::thread tb(TriggerbotLoop);
    tb.detach();

    // create WebView2 — user-data in %TEMP% so NO folder appears next to the exe.
    // Single-file distribution: user sees and copies only iWaitXMod.exe.
    wchar_t tmp[MAX_PATH] = {};
    GetTempPathW(MAX_PATH, tmp);
    std::wstring udPath = std::wstring(tmp) + L"GoldenMacro\\wv2_data";
    CreateDirectoryW((std::wstring(tmp) + L"GoldenMacro").c_str(), nullptr);
    CreateDirectoryW(udPath.c_str(), nullptr);
    CreateCoreWebView2EnvironmentWithOptions(
        nullptr, udPath.c_str(), nullptr,
        Callback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>(
            [](HRESULT hr, ICoreWebView2Environment* env) -> HRESULT {
                if (FAILED(hr) || !env) return hr;
                g_wvEnv = env;

                env->CreateCoreWebView2Controller(g_hwnd,
                    Callback<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>(
                        [](HRESULT hr2, ICoreWebView2Controller* ctrl) -> HRESULT {
                            if (FAILED(hr2) || !ctrl) return hr2;
                            g_wvController = ctrl;
                            g_wvController->get_CoreWebView2(&g_webview);

                            wil::com_ptr<ICoreWebView2Controller2> ctrl2;
                            g_wvController->QueryInterface(IID_PPV_ARGS(&ctrl2));
                            if (ctrl2) {
                                COREWEBVIEW2_COLOR bg = { 0, 0, 0, 0 };
                                ctrl2->put_DefaultBackgroundColor(bg);
                            }

                            wil::com_ptr<ICoreWebView2Settings> settings;
                            g_webview->get_Settings(&settings);
                            if (settings) {
                                settings->put_AreDefaultContextMenusEnabled(FALSE);
                                settings->put_IsStatusBarEnabled(FALSE);
                                settings->put_IsZoomControlEnabled(FALSE);
                                settings->put_AreDefaultScriptDialogsEnabled(FALSE);
                            }

                            ResizeWebView();
                            OnWebViewReady();
                            return S_OK;
                        }).Get());
                return S_OK;
            }).Get());

    MSG msg = {};
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    CloseHandle(hMutex);
    timeEndPeriod(1);
    return static_cast<int>(msg.wParam);
}
