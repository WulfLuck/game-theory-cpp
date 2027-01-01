// Tony001a01.cpp

// Wulf Luck   use.ai          2026 12 30

// B-Hermsdorf BlckGpuBxWin 

/*

202612291433    game tree 


PS D:\wulf\economics\games\extensive\completeInformation\game-theory-cpp\Tony001a01> dir


    Directory: D:\wulf\economics\games\extensive\completeInformation\game-theory-cpp\Tony001a01


Mode                 LastWriteTime         Length Name
----                 -------------         ------ ----
d-----        29/12/2026     18:17                Tony001a01
d-----        29/12/2026     14:05                x64
-a----        28/12/2026     21:27            395 framework.h
-a----        28/12/2026     21:44            505 GameText.h
-a----        29/12/2026     16:37           3329 PlayerDialog.cpp
-a----        29/12/2026     16:40            278 PlayerDialog.h
-a----        28/12/2026     22:14            578 Players.h
-a----        28/12/2026     22:05           1080 resource.h
-a----        28/12/2026     14:13          46227 small.ico
-a----        28/12/2026     21:27            313 targetver.h
-a----        28/12/2026     22:05          98744 Tony001a01.aps
-a----        29/12/2026     17:52          10547 Tony001a01.cpp
-a----        28/12/2026     21:27             39 Tony001a01.h
-a----        28/12/2026     14:13          46227 Tony001a01.ico
-a----        28/12/2026     22:05           9854 Tony001a01.rc
-a----        28/12/2026     21:27           1447 Tony001a01.sln
-a----        29/12/2026     15:08           6999 Tony001a01.vcxproj
-a----        29/12/2026     15:08           2209 Tony001a01.vcxproj.filters
-a----        28/12/2026     21:27            168 Tony001a01.vcxproj.user
-a----        29/12/2026     16:54            740 Tree.h


Device Name	BlckGpuBxWin
Processor	Intel(R) Core(TM) Ultra 9 285K   3.70 GHz
Installed RAM	64.0 GB(63.4 GB usable)
Storage	5.46 TB HDD TOSHIBA HDWE160, 5.46 TB HDD TOSHIBA HDWE160, 1.82 TB SSD CT2000T700SSD3
Graphics Card	NVIDIA GeForce RTX 2070 (8 GB), Intel(R) Graphics(128 MB)
Device ID	51434162 - 11A1 - 4D9C - BD8D - E38D4EC80494
Product ID	00331 - 20092 - 95922 - AA896
System Type	64 - bit operating system, x64 - based processor
Pen and touch	No pen or touch input is available for this display


Edition	Windows 10 Pro
Version	22H2
Installed on  xxxxxx	17 / xxxxxx 02 /  xxxxxx 2025
OS Build	19045.6466
*/

// 202612291353    a game with two or more players
// 202612290013     git 

// Tony001a01.cpp : Defines the entry point for the application.
//


// Program flow
//   wWinMain        : registers the class, calls InitInstance, then pumps messages
//   InitInstance    : once -- window, greeting, players, tree
//   WndProc         : many times -- WM_COMMAND for the menu, WM_PAINT to redraw




#include "Tony001a01.h"

#include "GameText.h"
#include "PlayerDialog.h"
#include "Tree.h"

#include <commctrl.h>
#pragma comment(lib, "comctl32.lib")
#pragma comment(linker, "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")


#define MAX_LOADSTRING 100

// Global Variables:
HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name

// State built once, at startup, and read on every repaint.
// gPlayers[i] is the name of player i; gTree[0] is the root node.
std::vector<std::string> gPlayers;
std::vector<Node>        gTree;

// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

// UTF-8 to wide text, so that umlauts display correctly
static std::wstring widen(const std::string& s)
{
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), &w[0], n);
    return w;
}

// One button per player; returns the index of the chosen one
static int askFirstPlayer(HWND owner)
{
    std::vector<std::wstring> names;
    for (const auto& p : gPlayers) names.push_back(widen(p));

    std::vector<TASKDIALOG_BUTTON> buttons;
    for (int i = 0; i < (int)names.size(); ++i)
        buttons.push_back({ 100 + i, names[i].c_str() });

    TASKDIALOGCONFIG cfg = {};
    cfg.cbSize = sizeof(cfg);
    cfg.hwndParent = owner;
    cfg.pszWindowTitle = L"New game";
    cfg.pszMainInstruction = L"Which player moves first?";
    cfg.cButtons = (UINT)buttons.size();
    cfg.pButtons = buttons.data();

    int chosen = 100;
    TaskDialogIndirect(&cfg, &chosen, nullptr, nullptr);
    return chosen - 100;
}

// Pure drawing: no state changes, safe to call on any repaint.
// Returns immediately if the tree is not built yet.
static void drawRoot(HDC dc, const std::vector<Node>& t, int x, int y)
{
    if (t.empty()) return;              // no tree yet: draw nothing
    int p = t[0].player;
    
    std::wstring s = (p >= 0 && p < (int)gPlayers.size())
        ? widen(gPlayers[p])
        : L"Player " + std::to_wstring(p + 1);

    HGDIOBJ oldPen = SelectObject(dc, GetStockObject(BLACK_PEN));
    HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(BLACK_BRUSH));
    Ellipse(dc, x - 8, y - 8, x + 8, y + 8);
    TextOutW(dc, x + 14, y - 8, s.c_str(), (int)s.size());
    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
}

// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! main window !!!!!!!!!!!!!!!!!!!!!!!!!!!!!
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
    LoadStringW(hInstance, IDC_TONY001A01, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_TONY001A01));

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

    return (int) msg.wParam;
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

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TONY001A01));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_TONY001A01);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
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
// Runs exactly once, before the message loop.
// Order matters: the window must exist before the first dialog is shown,
// and gTree must be filled before the window repaints, or WM_PAINT
// will draw an empty tree.
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance;

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
    {
        return FALSE;
    }

    ShowWindow(hWnd, nCmdShow);                 // 1. main window
    UpdateWindow(hWnd);

    MessageBoxW(hWnd, kGreeting, szTitle, MB_OK | MB_ICONINFORMATION);  // 2. greeting  blocks until dismissed

    gPlayers = askPlayers(hInstance, hWnd);     // 3. names and CSV
    if (!gPlayers.empty())
    {
        gTree = newTree(askFirstPlayer(hWnd));   // 4. who moves first
        InvalidateRect(hWnd, nullptr, TRUE);     // 5. repaint to show the root     asks Windows to repaint: WM_PAINT runs again
    }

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

        // Called by the message loop, many times, in no fixed order.
        // No startup work belongs here: this runs again on every resize,
        // uncover and InvalidateRect.
        case WM_PAINT:
            // Runs whenever Windows wants the window redrawn.
            // Reads gTree; never builds it.
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            // TODO: Add any drawing code that uses hdc here... done

            //std::vector<Node> tree = newTree(askFirstPlayer(hWnd));
            // Pure drawing: no state changes, safe to call on any repaint.
            // Returns immediately if the tree is not built yet.
            drawRoot(hdc, gTree, 100, 260);

            RECT rc;
            GetClientRect(hWnd, &rc);
            InflateRect(&rc, -20, -20);   // margin
            DrawTextW(hdc, kHelp, -1, &rc, DT_LEFT | DT_WORDBREAK);


            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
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
