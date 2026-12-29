// PlayerDialog.h : include file for the player dialog

#pragma once
#include "framework.h"
#include <string>
#include <vector>

// Returns the names the user entered (empty if fewer than two).
std::vector<std::string> askPlayers(HINSTANCE hInst, HWND owner);

