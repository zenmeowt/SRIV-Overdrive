#include <windows.h>
#include <commctrl.h>
#include <array>
#include <string_view>
#include <string>

namespace {
constexpr wchar_t kClassName[] = L"SRIVOverdriveWindow";
constexpr int kMargin = 20;
struct Feature { std::wstring_view name; std::wstring_view description; };
constexpr std::array<Feature, 9> features{{
    {L"Godmode", L"Planned: player invincibility"},
    {L"Vehicles", L"Planned: speed, durability, performance"},
    {L"Refill ammo", L"Planned: ammunition management"},
    {L"Weapon upgrades", L"Planned: weapon enhancements"},
    {L"Unlock weapons", L"Planned: inventory unlocks"},
    {L"Aim assistance", L"Planned: targeting options"},
    {L"Cash and currencies", L"Planned: economy options"},
    {L"Maximum level", L"Planned: level progression"},
    {L"Compatibility", L"Epic Games build detection not implemented"}
}};
LRESULT CALLBACK windowProc(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_CREATE: {
        auto addLabel = [hwnd](const wchar_t* text, int x, int y, int width, int height) {
            HWND child = CreateWindowExW(0, L"STATIC", text, WS_CHILD | WS_VISIBLE,
                x, y, width, height, hwnd, nullptr, GetModuleHandleW(nullptr), nullptr);
            if(child) SendMessageW(child, WM_SETFONT, reinterpret_cast<WPARAM>(GetStockObject(DEFAULT_GUI_FONT)), TRUE);
        };
        addLabel(L"SRIV OVERDRIVE | DEVELOPMENT PREVIEW", kMargin, 14, 570, 28);
        addLabel(L"No game connection. All features are unimplemented.", kMargin, 43, 570, 24);
        int y = 82;
        for (const auto& feature : features) {
            std::wstring label = std::wstring(feature.name) + L"  -  " + std::wstring(feature.description);
            addLabel(label.c_str(), kMargin, y, 595, 25);
            y += 35;
        }
        addLabel(L"Single-player only | No injection, memory editing, or game changes", kMargin, 418, 590, 25);
        return 0;
    }
    case WM_CLOSE: DestroyWindow(hwnd); return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    default: return DefWindowProcW(hwnd, message, wparam, lparam);
    }
}
} // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    INITCOMMONCONTROLSEX controls{sizeof(INITCOMMONCONTROLSEX), ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&controls);
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = windowProc;
    wc.hInstance = instance;
    wc.lpszClassName = kClassName;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    if (!RegisterClassExW(&wc)) return 1;
    HWND hwnd = CreateWindowExW(0, kClassName, L"SRIV Overdrive (Development Preview)",
        WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX, CW_USEDEFAULT, CW_USEDEFAULT, 660, 515,
        nullptr, nullptr, instance, nullptr);
    if (!hwnd) return 2;
    ShowWindow(hwnd, show);
    UpdateWindow(hwnd);
    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return static_cast<int>(msg.wParam);
}
