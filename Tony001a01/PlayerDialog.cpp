#include "framework.h"
#include <commdlg.h>
#include <fstream>
#include "Resource.h"
#include "Players.h"
#include "PlayerDialog.h"

static std::string toUtf8(const std::wstring& w)
{
    int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), &s[0], n, nullptr, nullptr);
    return s;
}

static INT_PTR CALLBACK PlayerProc(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_INITDIALOG) {
        SetWindowLongPtrW(dlg, DWLP_USER, lParam);
        return TRUE;
    }
    if (msg != WM_COMMAND) return FALSE;

    auto* names = reinterpret_cast<std::vector<std::string>*>(GetWindowLongPtrW(dlg, DWLP_USER));
    if (LOWORD(wParam) == IDOK) {
        wchar_t buf[100] = L"";
        GetDlgItemTextW(dlg, IDC_NAME, buf, 100);
        if (buf[0] != L'\0') {
            names->push_back(toUtf8(buf));
            SetDlgItemTextW(dlg, IDC_NAME, L"");
            std::wstring title = L"Players added: " + std::to_wstring(names->size());
            SetWindowTextW(dlg, title.c_str());
        }
        SetFocus(GetDlgItem(dlg, IDC_NAME));
        return TRUE;
    }
    if (LOWORD(wParam) == IDCANCEL) {
        EndDialog(dlg, 0);
        return TRUE;
    }
    return FALSE;
}


// 202306291536


std::vector<std::string> askPlayers(HINSTANCE hInst, HWND owner)
{
    std::vector<std::string> names;
    DialogBoxParamW(hInst, MAKEINTRESOURCEW(IDD_PLAYER), owner, PlayerProc,
        reinterpret_cast<LPARAM>(&names));
    if (names.size() < 2) {
        MessageBoxW(owner, L"A game needs at least two players. Nothing saved.", L"Players", MB_OK);
        return {};
    }

    wchar_t file[MAX_PATH] = L"players.csv";
    OPENFILENAMEW ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = owner;
    ofn.lpstrFilter = L"CSV files\0*.csv\0All files\0*.*\0";
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrDefExt = L"csv";
    ofn.Flags = OFN_OVERWRITEPROMPT;
    if (!GetSaveFileNameW(&ofn)) return names;   // cancelled: names still returned

    std::ofstream out(file);
    writePlayersCsv(out, names);
    out.close();
    MessageBoxW(owner, out ? L"Players saved." : L"Could not write the file.", L"Players", MB_OK);

    return names;
}


void addPlayers(HINSTANCE hInst, HWND owner)
{
    std::vector<std::string> names;
    DialogBoxParamW(hInst, MAKEINTRESOURCEW(IDD_PLAYER), owner, PlayerProc,
        reinterpret_cast<LPARAM>(&names));
    if (names.size() < 2) {
        MessageBoxW(owner, L"A game needs at least two players. Nothing saved.", L"Players", MB_OK);
        return;
    }

    wchar_t file[MAX_PATH] = L"players.csv";
    OPENFILENAMEW ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = owner;
    ofn.lpstrFilter = L"CSV files\0*.csv\0All files\0*.*\0";
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrDefExt = L"csv";
    ofn.Flags = OFN_OVERWRITEPROMPT;
    if (!GetSaveFileNameW(&ofn)) return;   // user cancelled

    std::ofstream out(file);
    writePlayersCsv(out, names);
    out.close();
    MessageBoxW(owner, out ? L"Players saved." : L"Could not write the file.", L"Players", MB_OK);
}
