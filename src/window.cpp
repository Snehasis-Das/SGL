#include "internal.h"
#include <windowsx.h>

namespace sgl
{
    WindowState g_window = {};

    LRESULT CALLBACK windowProc(
        HWND hwnd,
        UINT message,
        WPARAM wParam,
        LPARAM lParam
    )
    {
        switch (message)
        {
            case WM_CLOSE:
            case WM_DESTROY:
            {
                g_window.running = false;

                PostQuitMessage(0);

                return 0;
            }

            case WM_KEYDOWN:
            {
                g_input.keys[wParam] = true;
                return 0;
            }

            case WM_KEYUP:
            {
                g_input.keys[wParam] = false;
                return 0;
            }

            case WM_MOUSEMOVE:
            {
                g_input.mouseX = GET_X_LPARAM(lParam);
                g_input.mouseY = GET_Y_LPARAM(lParam);

                return 0;
            }

            case WM_LBUTTONDOWN:
            {
                g_input.mouseButtons[0] = true;
                return 0;
            }

            case WM_LBUTTONUP:
            {
                g_input.mouseButtons[0] = false;
                return 0;
            }

            case WM_RBUTTONDOWN:
            {
                g_input.mouseButtons[1] = true;
                return 0;
            }

            case WM_RBUTTONUP:
            {
                g_input.mouseButtons[1] = false;
                return 0;
            }

            case WM_MBUTTONDOWN:
            {
                g_input.mouseButtons[2] = true;
                return 0;
            }

            case WM_MBUTTONUP:
            {
                g_input.mouseButtons[2] = false;
                return 0;
            }
        }

        return DefWindowProc(
            hwnd,
            message,
            wParam,
            lParam
        );
    }
}