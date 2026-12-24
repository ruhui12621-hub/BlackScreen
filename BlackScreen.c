#define WIN32_LEAN_AND_MEAN
#include <windows.h>

static void fit(HWND w) {
    MONITORINFO mi = {sizeof(mi)};
    if (GetMonitorInfoW(MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST), &mi)) {
        RECT r = mi.rcMonitor;
        SetWindowPos(w, NULL, r.left, r.top, r.right-r.left, r.bottom-r.top,
                     SWP_NOACTIVATE | SWP_NOZORDER);
    }
}

static LRESULT CALLBACK windowProc(HWND w, UINT msg, WPARAM key, LPARAM data) {
    static BOOL altPressedHere;
    switch (msg) {
    case WM_ACTIVATE:
        altPressedHere = FALSE;
        if (LOWORD(key) == WA_INACTIVE) {
            PostMessageW(w, WM_APP, 0, 0);
        } else { SetCursor(NULL); if (!IsIconic(w)) fit(w); }
        return 0;
    case WM_APP:
        if (GetForegroundWindow()!=w && !IsIconic(w)) ShowWindow(w, SW_SHOWMINNOACTIVE);
        return 0;
    case WM_DISPLAYCHANGE:
    case WM_DPICHANGED:
        if (!IsIconic(w)) fit(w);
        return 0;
    case WM_SETCURSOR:
        SetCursor(NULL);
        return TRUE;
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
        // Let Windows handle Alt+Tab and Alt+F4 before minimizing.
        if (key == VK_MENU) {
            if (!(data & (1L << 30))) altPressedHere = TRUE;
            return 0;
        }
        if (msg == WM_SYSKEYDOWN &&
            (key == VK_F4 || key == VK_TAB)) break;
        if (!(data & (1L << 30))) ShowWindow(w, SW_MINIMIZE);
        return 0;
    case WM_KEYUP:
    case WM_SYSKEYUP:
        if (key != VK_MENU) break;
        if (altPressedHere) ShowWindow(w, SW_MINIMIZE);
        altPressedHere = FALSE;
        return 0;
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_MBUTTONDOWN:
    case WM_XBUTTONDOWN:
        ShowWindow(w, SW_MINIMIZE);
        return msg == WM_XBUTTONDOWN;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(w, msg, key, data);
}

static const WCHAR windowClass[] = L"BlackScreen.Native.Window";

static void ensureSingleInstance(void) {
    // Keep ownership until the UI thread exits, including on abnormal exit.
    HANDLE lock = CreateMutexW(NULL, FALSE, L"Local\\BlackScreen.Native.7F3294DA");
    if (!lock) ExitProcess(4);
    for (int i = 0; i < 40; ++i) {
        DWORD result = WaitForSingleObject(lock, i ? 25 : 0);
        if (result == WAIT_OBJECT_0 || result == WAIT_ABANDONED) return;
        if (result != WAIT_TIMEOUT) ExitProcess(5);
        // The first process may still be creating its window.
        HWND existing = FindWindowW(windowClass, NULL);
        if (existing && IsWindowVisible(existing)) {
            if (IsIconic(existing)) ShowWindowAsync(existing, SW_RESTORE);
            SetForegroundWindow(existing);
            ExitProcess(0);
        }
    }
    ExitProcess(0);
}

void start(void) {
    static WNDCLASSW wc;
    MSG msg;
    POINT pt = {0,0};
    MONITORINFO mi = {sizeof(mi)};
    HWND w;
    ensureSingleInstance();
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    wc.hInstance = GetModuleHandleW(NULL);
    wc.hIcon = LoadIconW(wc.hInstance, MAKEINTRESOURCEW(101));
    wc.lpfnWndProc = windowProc;
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszClassName = windowClass;
    if (!RegisterClassW(&wc)) ExitProcess(1);
    GetCursorPos(&pt);
    if (!GetMonitorInfoW(MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY), &mi)) ExitProcess(2);
    w = CreateWindowExW(WS_EX_APPWINDOW, wc.lpszClassName, L"BlackScreen",
        WS_POPUP | WS_MINIMIZEBOX | WS_SYSMENU,
        mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right-mi.rcMonitor.left,
        mi.rcMonitor.bottom-mi.rcMonitor.top, NULL, NULL, wc.hInstance, NULL);
    if (!w) ExitProcess(3);
    ShowWindow(w, SW_SHOW);
    UpdateWindow(w);
    while (GetMessageW(&msg, NULL, 0, 0)>0) DispatchMessageW(&msg);
    ExitProcess(0);
}
