
// Wulf Luck   use.ai         2027 0100    2026 12 30
// Tony001a01.cpp

// B-Hermsdorf BlckGpuBxWin 

/*
 
20270102 1621 menu tab game 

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
#include "Resource.h"
#include "resource.h"


#include <commctrl.h>
#pragma comment(lib, "comctl32.lib")
#pragma comment(linker, "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

#include <commdlg.h>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>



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

// Reads the "Number;Name" CSV written by writePlayersCsv
static std::vector<std::string> readPlayersCsv(const std::wstring& file)
{
    std::vector<std::string> names;
    std::ifstream in(file);
    if (!in) return names;
    std::string line;
    std::getline(in, line);                      // header, may carry the BOM
    while (std::getline(in, line)) {
        auto semi = line.find(';');
        if (semi == std::string::npos) continue;
        std::string name = line.substr(semi + 1);
        while (!name.empty() && (name.back() == '\r' || name.back() == '\n')) name.pop_back();
        if (name.size() >= 2 && name.front() == '"' && name.back() == '"')
            name = name.substr(1, name.size() - 2);
        if (!name.empty()) names.push_back(name);
    }
    return names;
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

// 20270101 16:20 pathes, labels, terminal nodes

// ---- one-line text input, reusing the player dialog ----
struct Input { std::wstring title, text; };

static INT_PTR CALLBACK InputProc(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_INITDIALOG) {
        SetWindowLongPtrW(dlg, DWLP_USER, lParam);
        SetWindowTextW(dlg, reinterpret_cast<Input*>(lParam)->title.c_str());
        SetDlgItemTextW(dlg, IDOK, L"OK");
        ShowWindow(GetDlgItem(dlg, -1), SW_HIDE);   // hides "Player name:"
        return TRUE;
    }
    if (msg == WM_COMMAND && (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)) {
        if (LOWORD(wParam) == IDOK) {
            wchar_t buf[100] = L"";
            GetDlgItemTextW(dlg, IDC_NAME, buf, 100);
            reinterpret_cast<Input*>(GetWindowLongPtrW(dlg, DWLP_USER))->text = buf;
        }
        EndDialog(dlg, LOWORD(wParam));     // IDOK or IDCANCEL, so the caller can tell
        //EndDialog(dlg, 0);
        return TRUE;
    }
    return FALSE;
}

// Returns false if the user pressed Cancel.
static bool askText(HWND owner, const std::wstring& title, std::wstring& out)
{
    Input in{ title, L"" };
    INT_PTR r = DialogBoxParamW(hInst, MAKEINTRESOURCEW(IDD_PLAYER), owner, InputProc,
        reinterpret_cast<LPARAM>(&in));
    out = in.text;
    return r != 0;
    //    return r == IDOK;
}


// Returns a player index, or -1 for "game ends here"
static int askNext(HWND owner, const std::wstring& action)
{
    std::vector<std::wstring> names;
    for (const auto& p : gPlayers) names.push_back(widen(p));
    names.push_back(L"Game ends (enter payoffs)");

    std::vector<TASKDIALOG_BUTTON> buttons;
    for (int i = 0; i < (int)names.size(); ++i)
        buttons.push_back({ 100 + i, names[i].c_str() });

    std::wstring question = L"Who moves after \"" + action + L"\"?";
    TASKDIALOGCONFIG cfg = {};
    cfg.cbSize = sizeof(cfg);
    cfg.hwndParent = owner;
    cfg.pszMainInstruction = question.c_str();
    cfg.cButtons = (UINT)buttons.size();
    cfg.pButtons = buttons.data();

    int chosen = 100;
    TaskDialogIndirect(&cfg, &chosen, nullptr, nullptr);
    int i = chosen - 100;
    return (i >= 0 && i < (int)gPlayers.size()) ? i : -1;
}

static void redraw(HWND hWnd)
{
    InvalidateRect(hWnd, nullptr, TRUE);
    UpdateWindow(hWnd);          // forces WM_PAINT now, before the next question
}




// Open a players CSV and replace gPlayers with its names
static void loadPlayersFromFile(HWND owner)
{
    wchar_t file[MAX_PATH] = L"";
    OPENFILENAMEW ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = owner;
    ofn.lpstrFilter = L"CSV files\0players*.csv\0All CSV\0*.csv\0";
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrDefExt = L"csv";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
    if (!GetOpenFileNameW(&ofn)) return;

    std::vector<std::string> names = readPlayersCsv(file);   // the 2-column reader from before
    if (names.size() < 2) {
        MessageBoxW(owner, L"Not a players file (need at least two names).", L"Players", MB_OK);
        return;
    }
    gPlayers = names;
    gTree.clear();
    redraw(owner);
}


// Asks for all actions at node n, then builds each branch in turn
static void buildNode(HWND owner, int n)
{
    std::wstring who = widen(gPlayers[gTree[n].player]);
    std::wstring after = n == 0 ? L"" : L" after " + gTree[n].action;

    std::vector<std::wstring> actions;
    for (;;) {
        std::wstring a;
        if (!askText(owner, who + after + L": action "
            + std::to_wstring(actions.size() + 1), a))
            break;
        if (!a.empty()) actions.push_back(a);
        else break;
    }
    if (actions.empty()) return;

    // create all children up front, so every action is in the tree before any payoff is asked
    std::vector<int> kids;
    for (const auto& a : actions) {
        Node child;
        child.parent = n;
        child.action = a;
        int c = (int)gTree.size();
        gTree.push_back(child);
        gTree[n].children.push_back(c);
        kids.push_back(c);
    }
    redraw(owner);

    // one round: who moves after each action
    for (std::size_t i = 0; i < actions.size(); ++i)
        gTree[kids[i]].player = askNext(owner, actions[i]);
    redraw(owner);

    // second round: payoffs for those that end the game
    for (std::size_t i = 0; i < actions.size(); ++i) {
        int c = kids[i];
        if (gTree[c].player >= 0) continue;
        for (const auto& p : gPlayers) {
            std::wstring s;
            wchar_t* end = nullptr;
            long value = 0;
            for (;;) {
                if (!askText(owner, L"Payoff for " + widen(p) + L" after " + actions[i], s))
                    goto descend;            // Cancel: leave the rest of this round
                value = wcstol(s.c_str(), &end, 10);
                if (!s.empty() && *end == L'\0') break;
            }
            gTree[c].payoff.push_back((int)value);
        }
    }
descend:
    redraw(owner);

    // finally go down every branch that has a mover
    for (int c : kids)
        if (gTree[c].player >= 0) buildNode(owner, c);
}


// 20270101 16:26
// Draws node n and everything below it; returns its x position
static int drawNode(HDC dc, int n, int y, int& nextX)
{
    const Node& node = gTree[n];
    std::vector<int> xs;
    for (int c : node.children) xs.push_back(drawNode(dc, c, y + 100, nextX));

    int x;
    if (xs.empty()) { x = nextX; nextX += 260; }
    else x = (xs.front() + xs.back()) / 2;

    for (int i = 0; i < (int)xs.size(); ++i) {       // branches and labels
        const std::wstring& a = gTree[node.children[i]].action;
        MoveToEx(dc, x, y, nullptr);
        LineTo(dc, xs[i], y + 100);

        SIZE sz;
        GetTextExtentPoint32W(dc, a.c_str(), (int)a.size(), &sz);
        int midY = (y + y + 100) / 2;                // same height as before
        if (i == 0)                                  // leftmost: label left of the line
            TextOutW(dc, (x + xs[i]) / 2 - 6 - sz.cx, midY - 8, a.c_str(), (int)a.size());
        else
            TextOutW(dc, (x + xs[i]) / 2 + 6, midY - 8, a.c_str(), (int)a.size());
    }


    HGDIOBJ oldBrush = SelectObject(dc,
        GetStockObject (n == 0 || node.player < 0 ? BLACK_BRUSH : WHITE_BRUSH));
    
    Ellipse(dc, x - 8, y - 8, x + 8, y + 8);
    SelectObject(dc, oldBrush);

    std::wstring s;
    if (node.player >= 0) {
        s = widen(gPlayers[node.player]);
        TextOutW(dc, x + 14, y - 16, s.c_str(), (int)s.size());
    }
    
    else if (!node.payoff.empty()) {
        for (int v : node.payoff)
            s += (s.empty() ? L"(" : L", ") + std::to_wstring(v);
        s += L")";
        TextOutW(dc, x - 20, y + 12, s.c_str(), (int)s.size());
    }
    return x;
}


// A single line naming the players in payoff order: (Alice, Bob) = (1, 2)
static std::wstring payoffLegend()
{
    std::wstring s = L"Payoffs are ordered: (";
    for (std::size_t i = 0; i < gPlayers.size(); ++i) {
        if (i) s += L", ";
        s += widen(gPlayers[i]);
    }
    s += L")";
    return s;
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


// Offers saved player sets; returns the chosen file, or empty for "new players"
static std::wstring choosePlayersFile(HWND owner)
{
    std::vector<std::wstring> files;
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW(L"players*.csv", &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do files.push_back(fd.cFileName); while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    if (files.empty()) return L"";                // nothing to load: skip the question

    std::vector<TASKDIALOG_BUTTON> buttons;
    for (int i = 0; i < (int)files.size() && i < 9; ++i)
        buttons.push_back({ 100 + i, files[i].c_str() });
    buttons.push_back({ 199, L"New players" });

    TASKDIALOGCONFIG cfg = {};
    cfg.cbSize = sizeof(cfg);
    cfg.hwndParent = owner;
    cfg.pszWindowTitle = L"Players";
    cfg.pszMainInstruction = L"Load a saved player set or enter new players?";
    cfg.cButtons = (UINT)buttons.size();
    cfg.pButtons = buttons.data();

    int chosen = 199;
    TaskDialogIndirect(&cfg, &chosen, nullptr, nullptr);
    return (chosen >= 100 && chosen < 100 + (int)files.size()) ? files[chosen - 100] : L"";
}


// Reads the file, if any, of the last saved game
static std::vector<Node> loadGame(const std::wstring& path);   // forward

static void saveGame(HWND owner)
{
    if (gTree.empty()) {
        MessageBoxW(owner, L"No game to save.", L"Save", MB_OK);
        return;
    }

    wchar_t file[MAX_PATH] = L"game.csv";
    OPENFILENAMEW ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = owner;
    ofn.lpstrFilter = L"CSV files\0*.csv\0All files\0*.*\0";
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrDefExt = L"csv";
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;
    if (!GetSaveFileNameW(&ofn)) return;

    std::wofstream out(file);
    out.imbue(std::locale("C"));
    out << L"id;parent;player;action;payoff0;payoff1;payoff2;payoff3\n";
    for (int i = 0; i < (int)gTree.size(); ++i) {
        const Node& n = gTree[i];
        out << i << L';' << n.parent << L';' << (n.player < 0 ? -1 : n.player + 1)
            << L';' << n.action << L';';
        for (std::size_t k = 0; k < 4; ++k)
            out << (k < n.payoff.size() ? n.payoff[k] : 0) << (k < 3 ? L';' : L'\n');
    }
    out.close();
    MessageBoxW(owner, out ? L"Game saved." : L"Could not write the file.", L"Save", MB_OK);
}


// Starts a fresh game: players, first mover, tree
static void startGame(HWND hWnd)
{
    gTree.clear();
    gPlayers.clear();
    redraw(hWnd);                       // remove the old tree from the window

    std::wstring file = choosePlayersFile(hWnd);
    if (!file.empty()) gPlayers = readPlayersCsv(file);
    if (gPlayers.size() < 2) gPlayers = askPlayers(hInst, hWnd);
    if (gPlayers.empty()) return;

    gTree = newTree(askFirstPlayer(hWnd));
    buildNode(hWnd, 0);
    redraw(hWnd);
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
    /*
    std::wstring file = choosePlayersFile(hWnd);
    if (!file.empty()) gPlayers = readPlayersCsv(file);
    if (gPlayers.empty()) gPlayers = askPlayers(hInstance, hWnd);   // new players

    //gPlayers = askPlayers(hInstance, hWnd);     // 3. names and CSV
    
    if (!gPlayers.empty())
    {
        gTree = newTree(askFirstPlayer(hWnd));   // 4. who moves first
        buildNode(hWnd, 0);                      // 2027010 1633
        redraw(hWnd);

        InvalidateRect(hWnd, nullptr, TRUE);     // 5. repaint to show the root     asks Windows to repaint: WM_PAINT runs again
    }
    */
    startGame(hWnd);
    return TRUE;
}

/*
// Open a players CSV and replace gPlayers with its names
static void loadPlayersFromFile(HWND owner)
{
    wchar_t file[MAX_PATH] = L"";
    OPENFILENAMEW ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = owner;
    ofn.lpstrFilter = L"CSV files\0players*.csv\0All CSV\0*.csv\0";
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrDefExt = L"csv";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
    if (!GetOpenFileNameW(&ofn)) return;

    std::vector<std::string> names = readPlayersCsv(file);   // the 2-column reader from before
    if (names.size() < 2) {
        MessageBoxW(owner, L"Not a players file (need at least two names).", L"Players", MB_OK);
        return;
    }
    gPlayers = names;
    gTree.clear();
    redraw(owner);
}
*/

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
            case ID_FILE_LOADPLAYERS:            // VS's name for the item
                loadPlayersFromFile(hWnd);
                if (!gPlayers.empty()) {
                    gTree = newTree(askFirstPlayer(hWnd));
                    buildNode(hWnd, 0);
                    redraw(hWnd);
                }
                break;

            case ID_GAME_NEW:
                startGame(hWnd);
                break;

            case ID_GAME_SAVE:
                saveGame(hWnd);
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
            
            // 20270101 16:31
            if (!gTree.empty()) { int nextX = 260; drawNode(hdc, 0, 320, nextX);}
            //drawRoot(hdc, gTree, 100, 260);

            RECT rc;
            GetClientRect(hWnd, &rc);
            InflateRect(&rc, -20, -20);   // margin
            DrawTextW(hdc, kHelp, -1, &rc, DT_LEFT | DT_WORDBREAK);

            if (!gPlayers.empty()) {
                std::wstring legend = payoffLegend();
                RECT lr = rc;
                lr.top = rc.bottom - 20;
                DrawTextW(hdc, legend.c_str(), -1, &lr, DT_LEFT | DT_BOTTOM | DT_SINGLELINE);
            }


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
