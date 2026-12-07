#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <GL/gl.h>

static HDC g_device_context;
static HGLRC g_gl_context;

static void render_frame(void)
{
    RECT area;
    GetClientRect(WindowFromDC(g_device_context), &area);

    glViewport(0, 0, area.right, area.bottom);
    glClearColor(0.18f, 0.32f, 0.52f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    SwapBuffers(g_device_context);
}

static LRESULT CALLBACK window_proc(HWND window, UINT message,
                                    WPARAM wparam, LPARAM lparam)
{
    switch (message) {
    case WM_CLOSE:
        DestroyWindow(window);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT paint;
        BeginPaint(window, &paint);
        EndPaint(window, &paint);
        return 0;
    }
    case WM_KEYDOWN:
        if (wparam == VK_ESCAPE) {
            DestroyWindow(window);
        }
        return 0;
    default:
        return DefWindowProcW(window, message, wparam, lparam);
    }
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previous,
                    PWSTR command_line, int show_command)
{
    (void)previous;
    (void)command_line;

    const wchar_t class_name[] = L"SM64PCWindow";
    WNDCLASSW window_class = {0};
    window_class.style = CS_OWNDC;
    window_class.lpfnWndProc = window_proc;
    window_class.hInstance = instance;
    window_class.hCursor = LoadCursorW(NULL, IDC_ARROW);
    window_class.lpszClassName = class_name;

    if (!RegisterClassW(&window_class)) {
        MessageBoxW(NULL, L"Could not register the window class.",
                    L"Super Mario 64 PC", MB_ICONERROR);
        return 1;
    }

    HWND window = CreateWindowExW(
        0, class_name, L"Super Mario 64 PC - Development Build",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
        1280, 720, NULL, NULL, instance, NULL
    );

    if (!window) {
        MessageBoxW(NULL, L"Could not create the game window.",
                    L"Super Mario 64 PC", MB_ICONERROR);
        return 1;
    }

    g_device_context = GetDC(window);

    PIXELFORMATDESCRIPTOR format = {0};
    format.nSize = sizeof(format);
    format.nVersion = 1;
    format.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    format.iPixelType = PFD_TYPE_RGBA;
    format.cColorBits = 32;
    format.cDepthBits = 24;
    format.iLayerType = PFD_MAIN_PLANE;

    int pixel_format = ChoosePixelFormat(g_device_context, &format);
    if (!pixel_format || !SetPixelFormat(g_device_context, pixel_format, &format)) {
        MessageBoxW(window, L"Could not initialize the OpenGL pixel format.",
                    L"Super Mario 64 PC", MB_ICONERROR);
        ReleaseDC(window, g_device_context);
        DestroyWindow(window);
        return 1;
    }

    g_gl_context = wglCreateContext(g_device_context);
    if (!g_gl_context || !wglMakeCurrent(g_device_context, g_gl_context)) {
        MessageBoxW(window, L"Could not create the OpenGL context.",
                    L"Super Mario 64 PC", MB_ICONERROR);
        if (g_gl_context) wglDeleteContext(g_gl_context);
        ReleaseDC(window, g_device_context);
        DestroyWindow(window);
        return 1;
    }

    ShowWindow(window, show_command);
    UpdateWindow(window);

    MSG message;
    while (1) {
        while (PeekMessageW(&message, NULL, 0, 0, PM_REMOVE)) {
            if (message.message == WM_QUIT) {
                wglMakeCurrent(NULL, NULL);
                wglDeleteContext(g_gl_context);
                ReleaseDC(window, g_device_context);
                return (int)message.wParam;
            }
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
        render_frame();
        Sleep(1);
    }
}
