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
    switch (msg) {
    case WM_ACTIVATE:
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
        if (key == VK_ESCAPE) DestroyWindow(w);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(w, msg, key, data);
}

void start(void) {
    static WNDCLASSW wc;
    MSG msg;
    POINT pt = {0,0};
    MONITORINFO mi = {sizeof(mi)};
    HWND w;
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    wc.hInstance = GetModuleHandleW(NULL);
    wc.lpfnWndProc = windowProc;
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszClassName = L"BlackScreen.Native.Window";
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
