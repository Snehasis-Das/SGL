#include "sgl/core/graphics.h"
#include "internal.h"

#include <windows.h>
#include <cstring>

namespace sgl
{
    extern LRESULT CALLBACK windowProc(
        HWND hwnd,
        UINT message,
        WPARAM wParam,
        LPARAM lParam
    );

    bool createWindow(
        int width,
        int height,
        const char* title
    )
    {
        g_window.width = width;
        g_window.height = height;
        g_window.running = true;

        HINSTANCE instance = GetModuleHandle(nullptr);

        WNDCLASS wc = {};
        wc.lpfnWndProc = windowProc;
        wc.hInstance = instance;
        wc.lpszClassName = "SGL_Window_Class";

        RegisterClass(&wc);

        RECT rect = {
            0,
            0,
            width,
            height
        };

        DWORD style =
            WS_OVERLAPPEDWINDOW &
            ~WS_THICKFRAME &
            ~WS_MAXIMIZEBOX;

        AdjustWindowRect(
            &rect,
            style,
            FALSE
        );

        HWND hwnd = CreateWindowEx(
            0,
            wc.lpszClassName,
            title,
            style,
            CW_USEDEFAULT,
            CW_USEDEFAULT,
            rect.right - rect.left,
            rect.bottom - rect.top,
            nullptr,
            nullptr,
            instance,
            nullptr
        );

        if (!hwnd)
        {
            return false;
        }

        ShowWindow(hwnd, SW_SHOW);

        g_window.hwnd = hwnd;

        g_renderer.width = width;
        g_renderer.height = height;

        g_renderer.bitmapInfo.bmiHeader.biSize =
            sizeof(BITMAPINFOHEADER);

        g_renderer.bitmapInfo.bmiHeader.biWidth =
            width;

        g_renderer.bitmapInfo.bmiHeader.biHeight =
            -height;

        g_renderer.bitmapInfo.bmiHeader.biPlanes =
            1;

        g_renderer.bitmapInfo.bmiHeader.biBitCount =
            32;

        g_renderer.bitmapInfo.bmiHeader.biCompression =
            BI_RGB;

        int bytesPerPixel = 4;

        g_renderer.pitch = width * bytesPerPixel;

        g_renderer.memory = VirtualAlloc(
            0,
            width * height * bytesPerPixel,
            MEM_COMMIT | MEM_RESERVE,
            PAGE_READWRITE
        );

        return true;
    }

    void destroyWindow()
    {
        if (g_renderer.memory)
        {
            VirtualFree(
                g_renderer.memory,
                0,
                MEM_RELEASE
            );
        }

        if (g_window.hwnd)
        {
            DestroyWindow(g_window.hwnd);
        }
    }

    void processEvents()
    {
        memcpy(
            g_input.previousKeys,
            g_input.keys,
            sizeof(g_input.keys)
        );

        memcpy(
            g_input.previousMouseButtons,
            g_input.mouseButtons,
            sizeof(g_input.mouseButtons)
        );
        
        MSG message;

        while (PeekMessage(
            &message,
            nullptr,
            0,
            0,
            PM_REMOVE))
        {
            TranslateMessage(&message);
            DispatchMessage(&message);
        }
    }

    bool running()
    {
        return g_window.running;
    }

    int getWidth()
    {
        return g_renderer.width;
    }

    int getHeight()
    {
        return g_renderer.height;
    }

    bool inBounds(
        int x,
        int y
    )
    {
        return
            x >= 0 &&
            x < g_renderer.width &&
            y >= 0 &&
            y < g_renderer.height;
    }

    void clear(const Color& color)
    {
        uint32_t packed = packColor(
            color.r,
            color.g,
            color.b,
            color.a
        );

        uint32_t* pixels =
            (uint32_t*)g_renderer.memory;

        int count =
            g_renderer.width * g_renderer.height;

        for (int i = 0; i < count; i++)
        {
            pixels[i] = packed;
        }
    }

    void drawPixel(
        int x,
        int y,
        const Color& color
    )
    {
        if(!inBounds(x,y)) return;
        setPixelUnsafe(x,y,color);
    }

    void setPixelUnsafe(
        int x,
        int y,
        const Color& color
    )
    {
        uint32_t packed = packColor(
            color.r,
            color.g,
            color.b,
            color.a
        );

        uint32_t* pixels =
            (uint32_t*)g_renderer.memory;

        pixels[
            y * g_renderer.width + x
        ] = packed;
    }

    void drawHorizontalLineUnsafe(
        int x1,
        int x2,
        int y,
        const Color& color
    )
    {
        uint32_t packed = packColor(
            color.r,
            color.g,
            color.b,
            color.a
        );

        uint32_t* pixels =
            (uint32_t*)g_renderer.memory;

        uint32_t* row =
            pixels + y * g_renderer.width;

        for (int x = x1; x <= x2; x++)
        {
            row[x] = packed;
        }
    }

    void present()
    {
        HDC dc = GetDC(g_window.hwnd);

        StretchDIBits(
            dc,
            0,
            0,
            g_renderer.width,
            g_renderer.height,
            0,
            0,
            g_renderer.width,
            g_renderer.height,
            g_renderer.memory,
            &g_renderer.bitmapInfo,
            DIB_RGB_COLORS,
            SRCCOPY
        );

        ReleaseDC(g_window.hwnd, dc);
    }
}