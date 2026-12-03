
#include "AnomalyViewer.h"

#include <windows.h>
#include <string>

// Store the artwork currently being displayed.
static std::string viewerArtwork;

// Store handles used by the viewer window.
static HWND artworkEdit = nullptr;
static HFONT artworkFont = nullptr;
static HBRUSH backgroundBrush = nullptr;

// Process messages sent to the artwork viewer window.
static LRESULT CALLBACK AnomalyViewerWindowProc(
    HWND window,
    UINT message,
    WPARAM wParam,
    LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
    {
        // Create the dark background brush.
        backgroundBrush = CreateSolidBrush(RGB(12, 15, 18));

        // Create the font used for ASCII artwork.
        artworkFont = CreateFontA(
            18, 0, 0, 0, FW_NORMAL,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            FIXED_PITCH | FF_MODERN,
            "Consolas");

        // Create the scrollable artwork display.
        artworkEdit = CreateWindowExA(
            WS_EX_CLIENTEDGE,
            "EDIT",
            viewerArtwork.c_str(),
            WS_CHILD | WS_VISIBLE |
            ES_MULTILINE | ES_READONLY |
            ES_AUTOVSCROLL |
            WS_VSCROLL,
            0, 0, 0, 0,
            window,
            nullptr,
            GetModuleHandleA(nullptr),
            nullptr);

        // Apply the artwork font.
        if (artworkEdit && artworkFont)
        {
            SendMessageA(
                artworkEdit,
                WM_SETFONT,
                reinterpret_cast<WPARAM>(artworkFont),
                TRUE);
        }

        return 0;
    }

    case WM_SIZE:
    {
        // Keep the artwork display fitted to the window.
        if (artworkEdit)
        {
            MoveWindow(
                artworkEdit,
                0, 0,
                LOWORD(lParam),
                HIWORD(lParam),
                TRUE);
        }

        return 0;
    }

    case WM_CTLCOLOREDIT:
    {
        // Apply the Foundation-style dark display colors.
        HDC deviceContext = reinterpret_cast<HDC>(wParam);

        SetTextColor(deviceContext, RGB(220, 220, 220));
        SetBkColor(deviceContext, RGB(12, 15, 18));

        return reinterpret_cast<LRESULT>(backgroundBrush);
    }

    case WM_DESTROY:
    {
        // Release the resources used by the viewer.
        if (artworkFont)
        {
            DeleteObject(artworkFont);
            artworkFont = nullptr;
        }

        if (backgroundBrush)
        {
            DeleteObject(backgroundBrush);
            backgroundBrush = nullptr;
        }

        artworkEdit = nullptr;

        PostQuitMessage(0);
        return 0;
    }
    }

    return DefWindowProcA(
        window, message, wParam, lParam);
}

// Open a separate window displaying the selected anomaly artwork.
void AnomalyViewer::show(const std::string& artwork)
{
    // Store the artwork for the window to display.
    viewerArtwork = artwork;

    HINSTANCE instance = GetModuleHandleA(nullptr);

    // Define the viewer window class.
    const char* className = "AnomalyArtworkViewer";

    WNDCLASSA windowClass{};
    windowClass.lpfnWndProc = AnomalyViewerWindowProc;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = className;
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.hbrBackground =
        CreateSolidBrush(RGB(12, 15, 18));

    // Register the window class.
    if (!RegisterClassA(&windowClass))
    {
        if (GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        {
            DeleteObject(windowClass.hbrBackground);
            return;
        }
    }
    else
    {
        // The registered class owns this background brush.
    }

    // Create the separate artwork viewer window.
    HWND window = CreateWindowExA(
        0,
        className,
        "FOUNDATION INTERNAL NETWORK | ANOMALY VIEWER",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        1100,
        750,
        nullptr,
        nullptr,
        instance,
        nullptr);

    if (!window)
    {
        return;
    }

    // Display the viewer window.
    ShowWindow(window, SW_SHOW);
    UpdateWindow(window);

    // Process messages until the viewer window closes.
    MSG message{};

    while (GetMessageA(&message, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }
}
