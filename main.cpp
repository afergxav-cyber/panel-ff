// Language: C++17 | File: main.cpp | Runtime: Windows desktop | Target: MSVC
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <shellapi.h>
#include <string>
#include <sstream>

static HWND g_attempts, g_hits, g_stats, g_sensitivity;
static int attempts = 0, hits = 0;

static void update_stats() {
    const double rate = attempts ? (100.0 * hits / attempts) : 0.0;
    std::wostringstream out;
    out.setf(std::ios::fixed);
    out.precision(1);
    out << L"Practice sessions: " << attempts
        << L"    Accurate hits: " << hits
        << L"    Accuracy: " << rate << L"%";
    SetWindowTextW(g_stats, out.str().c_str());
}

static HWND make_control(HWND parent, const wchar_t* klass, const wchar_t* text,
                         DWORD style, int x, int y, int w, int h, int id = 0) {
    return CreateWindowExW(0, klass, text, WS_CHILD | WS_VISIBLE | style,
        x, y, w, h, parent, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
        GetModuleHandleW(nullptr), nullptr);
}

static void add_label(HWND p, const wchar_t* t, int x, int y, int w = 300) {
    make_control(p, L"STATIC", t, 0, x, y, w, 24);
}

static LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        HFONT font = static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
        add_label(hwnd, L"APEX XAVIER  |  FREE FIRE PRACTICE PANEL", 28, 22, 520);
        add_label(hwnd, L"Training tracker — does not modify or interact with Free Fire.", 28, 54, 540);

        add_label(hwnd, L"Headshot practice", 28, 100);
        make_control(hwnd, L"BUTTON", L"Record attempt", BS_PUSHBUTTON, 28, 130, 150, 34, 101);
        make_control(hwnd, L"BUTTON", L"Record accurate hit", BS_PUSHBUTTON, 190, 130, 170, 34, 102);
        g_stats = make_control(hwnd, L"STATIC", L"", 0, 28, 180, 520, 28);

        add_label(hwnd, L"Sensitivity notes", 28, 230);
        g_sensitivity = make_control(hwnd, L"EDIT", L"Enter your in-game sensitivity notes here...",
            WS_BORDER | ES_AUTOHSCROLL, 28, 258, 500, 30, 103);

        add_label(hwnd, L"Performance", 28, 315);
        make_control(hwnd, L"BUTTON", L"Open Windows Game Mode settings", BS_PUSHBUTTON,
            28, 345, 260, 36, 104);
        add_label(hwnd, L"Use this to review Windows settings. No game files, memory, or anti-cheat are changed.",
            28, 397, 550);

        for (HWND child = GetWindow(hwnd, GW_CHILD); child; child = GetWindow(child, GW_HWNDNEXT))
            SendMessageW(child, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
        update_stats();
        return 0;
    }
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case 101: ++attempts; update_stats(); return 0;
        case 102: ++hits; ++attempts; update_stats(); return 0;
        case 104:
            ShellExecuteW(hwnd, L"open", L"ms-settings:gaming-gamemode", nullptr, nullptr, SW_SHOWNORMAL);
            return 0;
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    const wchar_t CLASS_NAME[] = L"ApexXavierPracticePanel";
    WNDCLASSW wc{};
    wc.lpfnWndProc = window_proc;
    wc.hInstance = instance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    if (!RegisterClassW(&wc)) return 1;

    HWND hwnd = CreateWindowExW(0, CLASS_NAME, L"APEX XAVIER FF BOOST PANEL",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 610, 510, nullptr, nullptr, instance, nullptr);
    if (!hwnd) return 1;
    ShowWindow(hwnd, show);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return static_cast<int>(msg.wParam);
}
