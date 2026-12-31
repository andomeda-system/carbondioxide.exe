
#include <windows.h>
#include <cstdlib>
#include <ctime>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    srand((unsigned)time(NULL));

    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);

    HDC hdc = GetDC(NULL);

    SetBkMode(hdc, TRANSPARENT);

    HFONT font = CreateFontA(
        16, 0, 0, 0, FW_NORMAL,
        FALSE, FALSE, FALSE,
        ANSI_CHARSET,
        OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY,
        DEFAULT_PITCH,
        "Arial"
    );

    HFONT oldFont = (HFONT)SelectObject(hdc, font);

    while (!(GetAsyncKeyState(VK_ESCAPE) & 0x8000)) {
        int x = rand() % w;
        int y = rand() % h;

        COLORREF color = RGB(
            rand() % 256,
            rand() % 256,
            rand() % 256
        );

        SetTextColor(hdc, color);
        TextOutA(hdc, x, y, "CO2", 9);

        Sleep(0.001);
    }

    SelectObject(hdc, oldFont);
    DeleteObject(font);
    ReleaseDC(NULL, hdc);

    return 0;
}
