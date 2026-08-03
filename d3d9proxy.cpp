// Undertale drop-in mod: proxy d3d9.dll.
//   * WASD -> arrow keys (backtick toggles, for name entry)
//   * Forces exclusive fullscreen -> borderless windowed, so the game never
//     minimizes when it loses focus (and other windows composite over it).
//
// Real d3d9 lives in System32, so this file just drops into the game folder --
// nothing to rename. Forwards all 15 non-create exports to the real dll and
// wraps Direct3DCreate9 / Direct3DCreate9Ex to hook device creation.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d9.h>

#include "d3d9_forwards.h" // p_* pointers, t_* thunks, fillForwards()
#if !defined(FEATURE_WASD) && !defined(FEATURE_NOMIN)
#error "define FEATURE_WASD and/or FEATURE_NOMIN"
#endif
#ifdef FEATURE_WASD
#include "keymap.h"        // mapKey(), shared with test.cpp
#endif

static HMODULE g_real = NULL;
extern "C" void* p_Direct3DCreate9_real = 0;
extern "C" void* p_Direct3DCreate9Ex_real = 0;

#ifdef FEATURE_WASD
// ------------------------------------------------------------------ WASD hook
static const ULONG_PTR INJECT_TAG = 0x55545257; // 'UTRW'
static volatile LONG g_enabled = 1;

static bool undertaleFocused() {
    HWND fg = GetForegroundWindow();
    if (!fg) return false;
    DWORD pid = 0; GetWindowThreadProcessId(fg, &pid);
    return pid == GetCurrentProcessId();
}
static void sendArrow(WORD vk, bool up) {
    INPUT in = {0};
    in.type = INPUT_KEYBOARD;
    in.ki.wVk = vk;
    in.ki.dwFlags = KEYEVENTF_EXTENDEDKEY | (up ? KEYEVENTF_KEYUP : 0);
    in.ki.dwExtraInfo = INJECT_TAG;
    SendInput(1, &in, sizeof(in));
}
static LRESULT CALLBACK hookProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        KBDLLHOOKSTRUCT* k = (KBDLLHOOKSTRUCT*)lParam;
        if (k->dwExtraInfo != INJECT_TAG && undertaleFocused()) {
            bool down = (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN);
            bool up   = (wParam == WM_KEYUP   || wParam == WM_SYSKEYUP);
            if (k->vkCode == VK_OEM_3) { if (down) InterlockedXor(&g_enabled, 1); return 1; }
            if (g_enabled && (down || up)) {
                WORD arrow = mapKey(k->vkCode);
                if (arrow) { sendArrow(arrow, up); return 1; }
            }
        }
    }
    return CallNextHookEx(NULL, code, wParam, lParam);
}
static DWORD WINAPI hookThread(LPVOID) {
    HHOOK h = SetWindowsHookExW(WH_KEYBOARD_LL, hookProc, GetModuleHandleW(NULL), 0);
    if (!h) return 0;
    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0) {}
    UnhookWindowsHookEx(h);
    return 0;
}
#endif // FEATURE_WASD

#ifdef FEATURE_NOMIN
// ------------------------------------------------------- borderless conversion
static HWND g_gameWnd = NULL;

static void makeBorderless(HWND wnd) {
    if (!wnd) return;
    MONITORINFO mi = { sizeof(mi) };
    HMONITOR mon = MonitorFromWindow(wnd, MONITOR_DEFAULTTONEAREST);
    if (!GetMonitorInfoW(mon, &mi)) return;

    LONG s = GetWindowLongW(wnd, GWL_STYLE);
    s &= ~(WS_CAPTION | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX |
           WS_SYSMENU | WS_BORDER | WS_DLGFRAME);
    s |= WS_POPUP | WS_VISIBLE;
    SetWindowLongW(wnd, GWL_STYLE, s);

    LONG ex = GetWindowLongW(wnd, GWL_EXSTYLE);
    ex &= ~(WS_EX_DLGMODALFRAME | WS_EX_WINDOWEDGE | WS_EX_CLIENTEDGE | WS_EX_STATICEDGE);
    SetWindowLongW(wnd, GWL_EXSTYLE, ex);

    SetWindowPos(wnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top,
                 mi.rcMonitor.right - mi.rcMonitor.left,
                 mi.rcMonitor.bottom - mi.rcMonitor.top,
                 SWP_FRAMECHANGED | SWP_SHOWWINDOW);
}

// Turn a fullscreen request into borderless windowed. Leaves real windowed
// requests untouched.
static void forcePP(D3DPRESENT_PARAMETERS* pp, HWND focus) {
    if (!pp) return;
    HWND w = pp->hDeviceWindow ? pp->hDeviceWindow : focus;
    if (w) g_gameWnd = w;
    if (!pp->Windowed) {
        pp->Windowed = TRUE;
        pp->FullScreen_RefreshRateInHz = 0;
        if (g_gameWnd) makeBorderless(g_gameWnd);
    }
}

// ---- vtable patching (COM methods are __stdcall with explicit `this`) --------
static void patchSlot(void** vtable, int idx, void* hook, void** saveOrig) {
    if (*saveOrig) return; // already patched this class
    DWORD old;
    VirtualProtect(&vtable[idx], sizeof(void*), PAGE_EXECUTE_READWRITE, &old);
    *saveOrig = vtable[idx];
    vtable[idx] = hook;
    VirtualProtect(&vtable[idx], sizeof(void*), old, &old);
}

typedef HRESULT (WINAPI *Reset_t)(IDirect3DDevice9*, D3DPRESENT_PARAMETERS*);
static Reset_t g_Reset = NULL;
static HRESULT WINAPI myReset(IDirect3DDevice9* dev, D3DPRESENT_PARAMETERS* pp) {
    forcePP(pp, g_gameWnd);
    return g_Reset(dev, pp);
}
static void hookDevice(IDirect3DDevice9* dev) {
    void** vt = *(void***)dev;
    patchSlot(vt, 16 /* Reset */, (void*)myReset, (void**)&g_Reset);
}

typedef HRESULT (WINAPI *CreateDevice_t)(IDirect3D9*, UINT, D3DDEVTYPE, HWND, DWORD,
                                         D3DPRESENT_PARAMETERS*, IDirect3DDevice9**);
static CreateDevice_t g_CreateDevice = NULL;
static HRESULT WINAPI myCreateDevice(IDirect3D9* self, UINT a, D3DDEVTYPE t, HWND focus,
                                     DWORD f, D3DPRESENT_PARAMETERS* pp,
                                     IDirect3DDevice9** out) {
    forcePP(pp, focus);
    HRESULT hr = g_CreateDevice(self, a, t, focus, f, pp, out);
    if (SUCCEEDED(hr) && out && *out) hookDevice(*out);
    return hr;
}

typedef HRESULT (WINAPI *CreateDeviceEx_t)(IDirect3D9Ex*, UINT, D3DDEVTYPE, HWND, DWORD,
                                           D3DPRESENT_PARAMETERS*, D3DDISPLAYMODEEX*,
                                           IDirect3DDevice9Ex**);
static CreateDeviceEx_t g_CreateDeviceEx = NULL;
static HRESULT WINAPI myCreateDeviceEx(IDirect3D9Ex* self, UINT a, D3DDEVTYPE t, HWND focus,
                                       DWORD f, D3DPRESENT_PARAMETERS* pp,
                                       D3DDISPLAYMODEEX* dm, IDirect3DDevice9Ex** out) {
    forcePP(pp, focus);
    dm = NULL; // must be NULL for windowed
    HRESULT hr = g_CreateDeviceEx(self, a, t, focus, f, pp, dm, out);
    if (SUCCEEDED(hr) && out && *out) hookDevice((IDirect3DDevice9*)*out);
    return hr;
}

static void hookFactory(IDirect3D9* d3d, bool isEx) {
    void** vt = *(void***)d3d;
    patchSlot(vt, 16 /* CreateDevice */, (void*)myCreateDevice, (void**)&g_CreateDevice);
    if (isEx)
        patchSlot(vt, 20 /* CreateDeviceEx */, (void*)myCreateDeviceEx, (void**)&g_CreateDeviceEx);
}
#endif // FEATURE_NOMIN

// ------------------------------------------------------- wrapped d3d exports
// Always real d3d9 proxies; only hook device creation when NOMIN is built in.
extern "C" IDirect3D9* WINAPI Direct3DCreate9(UINT sdk) {
    typedef IDirect3D9* (WINAPI *fn)(UINT);
    IDirect3D9* d3d = ((fn)p_Direct3DCreate9_real)(sdk);
#ifdef FEATURE_NOMIN
    if (d3d) hookFactory(d3d, false);
#endif
    return d3d;
}
extern "C" HRESULT WINAPI Direct3DCreate9Ex(UINT sdk, IDirect3D9Ex** ppOut) {
    typedef HRESULT (WINAPI *fn)(UINT, IDirect3D9Ex**);
    HRESULT hr = ((fn)p_Direct3DCreate9Ex_real)(sdk, ppOut);
#ifdef FEATURE_NOMIN
    if (SUCCEEDED(hr) && ppOut && *ppOut) hookFactory((IDirect3D9*)*ppOut, true);
#endif
    return hr;
}

// ---------------------------------------------------------------- DllMain
BOOL WINAPI DllMain(HINSTANCE hInst, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hInst);
        wchar_t sys[MAX_PATH];
        GetSystemDirectoryW(sys, MAX_PATH);       // 32-bit proc -> redirected to SysWOW64
        lstrcatW(sys, L"\\d3d9.dll");
        g_real = LoadLibraryW(sys);
        if (!g_real) return FALSE;
        fillForwards(g_real);
        p_Direct3DCreate9_real   = (void*)GetProcAddress(g_real, "Direct3DCreate9");
        p_Direct3DCreate9Ex_real = (void*)GetProcAddress(g_real, "Direct3DCreate9Ex");
#ifdef FEATURE_WASD
        CreateThread(NULL, 0, hookThread, NULL, 0, NULL);
#endif
    }
    return TRUE;
}
