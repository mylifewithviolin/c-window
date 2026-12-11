#include <windows.h>
#include <stdio.h>

static void show_error(const wchar_t *operation)
{
    DWORD error = GetLastError();
    wchar_t message[256];

    swprintf_s(message, _countof(message),
               L"%ls に失敗しました。エラーコード: %lu", operation, error);
    MessageBoxW(NULL, message, L"エラー", MB_OK | MB_ICONERROR);
}

static LRESULT CALLBACK window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    if (message == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(window, message, wparam, lparam);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previous_instance,
                    PWSTR command_line, int show_command)
{
    const wchar_t class_name[] = L"CWin32Window";
    WNDCLASSW window_class = {0};
    HWND window;
    MSG message;
    BOOL result;

    (void)previous_instance;
    (void)command_line;

    window_class.lpfnWndProc = window_proc;
    window_class.hInstance = instance;
    window_class.hCursor = LoadCursorW(NULL, IDC_ARROW);
    window_class.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    window_class.lpszClassName = class_name;

    if (!RegisterClassW(&window_class)) {
        show_error(L"ウィンドウクラスの登録");
        return 1;
    }

    window = CreateWindowExW(
        0, class_name, L"C言語のウィンドウ", WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 800, 600,
        NULL, NULL, instance, NULL);
    if (window == NULL) {
        show_error(L"ウィンドウの作成");
        return 1;
    }

    ShowWindow(window, show_command);
    UpdateWindow(window);

    while ((result = GetMessageW(&message, NULL, 0, 0)) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    if (result == -1) {
        show_error(L"メッセージの取得");
        return 1;
    }

    return (int)message.wParam;
}
