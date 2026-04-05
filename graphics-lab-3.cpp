// graphics-lab-3.cpp : Defines the entry point for the application.
//

#include "framework.h"
#include "graphics-lab-3.h"

#define MAX_LOADSTRING 100

// Global Variables:
HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name

// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: Place code here.

    // Initialize global strings
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_GRAPHICSLAB3, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance(hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_GRAPHICSLAB3));

    MSG msg;

    // Main message loop:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int)msg.wParam;
}



//
//  FUNCTION: MyRegisterClass()
//
//  PURPOSE: Registers the window class.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_GRAPHICSLAB3));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_GRAPHICSLAB3);
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

/*
* Load bitmap from file, show error on failure
*/
HBITMAP load_bmp(const wchar_t* name) {
    HBITMAP hBitmap = (HBITMAP)LoadImage(NULL, name, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
    if (!hBitmap) {
        wchar_t errorMsg[256];
        wsprintfW(errorMsg, L"Ошибка: не удалось загрузить файл\n%s\n", name);
        MessageBoxW(NULL, errorMsg, L"Ошибка загрузки изображения", MB_OK | MB_ICONERROR);
    }
    return hBitmap;
}
/*
* Create HBITMAP from RGB byte array
*/
HBITMAP create_from(int w, int h, std::vector<BYTE>& bits) {
    HDC hdc = GetDC(NULL);

    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;        // Negative = top-down bitmap
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 24;      // 24-bit RGB
    bmi.bmiHeader.biCompression = BI_RGB;

    HBITMAP res = CreateDIBitmap(hdc, &bmi.bmiHeader, CBM_INIT, bits.data(), &bmi, DIB_RGB_COLORS);
    ReleaseDC(NULL, hdc);
    return res;
}

/*
* Create empty bitmap with given dimensions
*/
HBITMAP create_empty_bm(int w, int h) {
    HDC hdc = GetDC(NULL);
    HBITMAP hBitmap = CreateCompatibleBitmap(hdc, w, h);
    ReleaseDC(NULL, hdc);
    return hBitmap;
}
/*
* Convert bitmap to grayscale by averaging RGB channels
* Iterates through all pixels, computes (R+G+B)/3 for each,
* creates new bitmap with same dimensions filled with grayscale values
*/
HBITMAP avg(HBITMAP src) {
    BITMAP bm;
    GetObject(src, sizeof(bm), &bm);
    int w = bm.bmWidth;
    int h = bm.bmHeight;
    HBITMAP res = create_empty_bm(w, h);
    HDC hdcSrc = CreateCompatibleDC(NULL);
    HDC hdcDst = CreateCompatibleDC(NULL);
    HBITMAP oldSrc = (HBITMAP)SelectObject(hdcSrc, src);
    HBITMAP oldDst = (HBITMAP)SelectObject(hdcDst, res);

    // Process each pixel
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            COLORREF color = GetPixel(hdcSrc, x, y);
            BYTE r = GetRValue(color);
            BYTE g = GetGValue(color);
            BYTE b = GetBValue(color);
            BYTE gray = (r + g + b) / 3;
            COLORREF newColor = RGB(gray, gray, gray);
            SetPixel(hdcDst, x, y, newColor);
        }
    }

    // Cleanup
    SelectObject(hdcSrc, oldSrc);
    SelectObject(hdcDst, oldDst);
    DeleteDC(hdcSrc);
    DeleteDC(hdcDst);

    return res;
}

/*
* Extract single color channel (R/G/B) and display as grayscale
* channel: 0 = Red, 1 = Green, 2 = Blue
* Creates new bitmap where intensity represents selected channel value
*/
HBITMAP channel(HBITMAP src, int channel) {
    BITMAP bm;
    GetObject(src, sizeof(bm), &bm);
    int w = bm.bmWidth;
    int h = bm.bmHeight;
    HBITMAP res = create_empty_bm(w, h);
    HDC hdcSrc = CreateCompatibleDC(NULL);
    HDC hdcDst = CreateCompatibleDC(NULL);
    HBITMAP oldSrc = (HBITMAP)SelectObject(hdcSrc, src);
    HBITMAP oldDst = (HBITMAP)SelectObject(hdcDst, res);

    // Process each pixel
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            COLORREF color = GetPixel(hdcSrc, x, y);
            BYTE value;
            switch (channel) {
            case 0: value = GetRValue(color); break;  
            case 1: value = GetGValue(color); break;  
            case 2: value = GetBValue(color); break;  
            default: exit(1); break;                  
            }
            // Create grayscale pixel from channel value
            COLORREF newColor = RGB(value, value, value);
            SetPixel(hdcDst, x, y, newColor);
        }
    }

    // Cleanup
    SelectObject(hdcSrc, oldSrc);
    SelectObject(hdcDst, oldDst);
    DeleteDC(hdcSrc);
    DeleteDC(hdcDst);

    return res;
}

/*
* Apply box blur filter to bitmap
* size: kernel size (3,5,7...). Uses (size x size - 1) neighboring pixels, excludes center
* passes: number of blur iterations (more passes = stronger blur)
* Returns new blurred bitmap
*/
HBITMAP smooth(HBITMAP src, int size, int passes) {
    BITMAP bm;
    GetObject(src, sizeof(bm), &bm);
    int w = bm.bmWidth;
    int h = bm.bmHeight;

    // Working copy of source image
    HBITMAP current = create_empty_bm(w, h);
    HDC hdcCurrent = CreateCompatibleDC(NULL);
    SelectObject(hdcCurrent, current);

    HDC hdcSrc = CreateCompatibleDC(NULL);
    SelectObject(hdcSrc, src);
    BitBlt(hdcCurrent, 0, 0, w, h, hdcSrc, 0, 0, SRCCOPY);

    int offset = size / 2; 

    for (int pass = 0; pass < passes; pass++) {
        HBITMAP nextBm = create_empty_bm(w, h);
        HDC nextHdc = CreateCompatibleDC(NULL);
        SelectObject(nextHdc, nextBm);

        // Process each pixel
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                int sumR = 0, sumG = 0, sumB = 0;
                int count = 0;

                for (int dy = -offset; dy <= offset; dy++) {
                    for (int dx = -offset; dx <= offset; dx++) {
                        if (dx == 0 && dy == 0) continue;

                        int nx = x + dx;
                        int ny = y + dy;

                        // Bounds
                        if (nx >= 0 && nx < w && ny >= 0 && ny < h) {
                            COLORREF color = GetPixel(hdcCurrent, nx, ny);
                            sumR += GetRValue(color);
                            sumG += GetGValue(color);
                            sumB += GetBValue(color);
                            count++;
                        }
                    }
                }

                if (count > 0) {
                    SetPixel(nextHdc, x, y, RGB(sumR / count, sumG / count, sumB / count));
                }
                else {
                    COLORREF color = GetPixel(hdcCurrent, x, y);
                    SetPixel(nextHdc, x, y, color);
                }
            }
        }

        // Swap buffers for next pass
        DeleteDC(hdcCurrent);
        DeleteObject(current);
        current = nextBm;
        hdcCurrent = nextHdc;
    }

    DeleteDC(hdcSrc);
    DeleteDC(hdcCurrent);
    return current;
}

/*
* Draw bitmap image with its brightness histogram below it
* Scales image to IMG_SIZE x IMG_SIZE
* Histogram shows distribution of grayscale values (0-255)
* Label displayed under histogram
*/
void draw_img_and_hist(HDC hdc, HBITMAP img, int x, int y, const wchar_t* label)
{
    if (img == NULL) return;

    HDC tempDC = CreateCompatibleDC(hdc);
    HBITMAP oldBitmap = (HBITMAP)SelectObject(tempDC, img);

    BITMAP bm;
    GetObject(img, sizeof(bm), &bm);

    // Draw scaled image
    StretchBlt(hdc, x, y, IMG_SIZE, IMG_SIZE, tempDC, 0, 0, bm.bmWidth, bm.bmHeight, SRCCOPY);

    std::vector<int> hist(256, 0);
    for (int py = 0; py < bm.bmHeight; py++) {
        for (int px = 0; px < bm.bmWidth; px++) {
            COLORREF color = GetPixel(tempDC, px, py);
            // Here we have two variants:
            BYTE brightness = (GetRValue(color) + GetGValue(color) + GetBValue(color)) / 3;
            //BYTE brightness = sqrt(0.299*pow(GetRValue(color), 2) + 0.587*pow(GetGValue(color), 2) + 0.144*pow(GetBValue(color), 2));
            hist[brightness]++;
        }
    }

    int maxVal = *std::max_element(hist.begin(), hist.end());


    int histX = x, histY = y + IMG_SIZE + 10;
    int histW = 256, histH = 80;


    RECT rect = { histX, histY, histX + histW, histY + histH };
    FillRect(hdc, &rect, (HBRUSH)GetStockObject(WHITE_BRUSH));
    Rectangle(hdc, histX, histY, histX + histW, histY + histH);

    // Another two variants, but for height calculation
    if (maxVal > 0) {
        double scale = 80.0 / log10(maxVal + 1);
        HBRUSH brush = CreateSolidBrush(RGB(0, 0, 255));
        for (int i = 0; i < 256; i++) {
            //int height = (hist[i] > 80) ? 80 : hist[i];
            int height = (int)(log10(hist[i] + 1) * scale);
            if (height > 0) {
                RECT bar = { histX + i, histY + histH - height, histX + i + 1, histY + histH - 1 };
                FillRect(hdc, &bar, brush);
            }
        }
        DeleteObject(brush);
    }

    // Label
    SetBkMode(hdc, TRANSPARENT);
    TextOutW(hdc, x + IMG_SIZE / 2 - (int)wcslen(label) * 3, y + IMG_SIZE + 95, label, (int)wcslen(label));

    SelectObject(tempDC, oldBitmap);
    DeleteDC(tempDC);
}

//
//   FUNCTION: InitInstance(HINSTANCE, int)
//
//   PURPOSE: Saves instance handle and creates main window
//
//   COMMENTS:
//
//        In this function, we save the instance handle in a global variable and
//        create and display the main program window.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance; // Store instance handle in our global variable

    //HMENU hMenu = CreateMenu();



    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
    {
        return FALSE;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

//
//  FUNCTION: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  PURPOSE: Processes messages for the main window.
//
//  WM_COMMAND  - process the application menu
//  WM_PAINT    - Paint the main window
//  WM_DESTROY  - post a quit message and return
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {

    case WM_CREATE: {
        original = load_bmp(IMG_FILE);
        if (original == NULL) {
            PostQuitMessage(1);
            return 0;
        }

        grayScale = avg(original);
        redChan = channel(original, 0);
        greenChan = channel(original, 1);
        blueChan = channel(original, 2);

        smooth3x3_pass1 = smooth(original, 3, 1);
        smooth3x3_pass2 = smooth(original, 3, 2);
        smooth3x3_pass3 = smooth(original, 3, 3);

        smooth5x5_pass1 = smooth(original, 5, 1);
        smooth5x5_pass2 = smooth(original, 5, 2);
        smooth5x5_pass3 = smooth(original, 5, 3);


        break;
    }

    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        // Parse the menu selections:
        switch (wmId)
        {
        case IDM_ABOUT:
            DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
    break;
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);

        FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_WINDOW + 1));

        int x = 20, y = 20;
        int spacing = IMG_SIZE + 150;

        draw_img_and_hist(hdc, original, x, y, L"Оригинал");
        draw_img_and_hist(hdc, grayScale, x + spacing, y, L"Серый");

        y += IMG_SIZE + 120;
        draw_img_and_hist(hdc, redChan, x, y, L"Red");
        draw_img_and_hist(hdc, greenChan, x + spacing, y, L"Green");
        draw_img_and_hist(hdc, blueChan, x + spacing * 2, y, L"Blue");

        y += IMG_SIZE + 120;
        draw_img_and_hist(hdc, smooth3x3_pass1, x, y, L"3x3 (1)");
        draw_img_and_hist(hdc, smooth3x3_pass2, x + spacing, y, L"3x3 (2)");
        draw_img_and_hist(hdc, smooth3x3_pass3, x + spacing * 2, y, L"3x3 (3)");

        draw_img_and_hist(hdc, smooth5x5_pass1, x + spacing * 3, y, L"5x5 (1)");
        draw_img_and_hist(hdc, smooth5x5_pass2, x + spacing * 4, y, L"5x5 (2)");
        draw_img_and_hist(hdc, smooth5x5_pass3, x + spacing * 5, y, L"5x5 (3)");

        EndPaint(hWnd, &ps);
        break;
    }

    case WM_DESTROY:
        if (original) DeleteObject(original);
        if (grayScale) DeleteObject(grayScale);
        if (redChan) DeleteObject(redChan);
        if (greenChan) DeleteObject(greenChan);
        if (blueChan) DeleteObject(blueChan);
        if (smooth3x3_pass1) DeleteObject(smooth3x3_pass1);
        if (smooth3x3_pass2) DeleteObject(smooth3x3_pass2);
        if (smooth3x3_pass3) DeleteObject(smooth3x3_pass3);
        if (smooth5x5_pass1) DeleteObject(smooth5x5_pass1);
        if (smooth5x5_pass2) DeleteObject(smooth5x5_pass2);
        if (smooth5x5_pass3) DeleteObject(smooth5x5_pass3);
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Message handler for about box.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}