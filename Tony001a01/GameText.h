// GameText.h : include file for game text strings
#pragma once

const wchar_t* const kGreeting =
L"Welcome to the game theory lab!\n\n"
L"Current topic: extensive-form games with complete information.";

const wchar_t* const kHelp =
L"HELP\n\n"
L"Game tree: each decision node belongs to one player.\n"
L"Terminal nodes show the payoffs.\n"
L"Complete information: all players know the game and the payoffs.\n\n"
L"Backward induction: start at the last decisions, pick the mover's "
L"best action, then work back to the root.";

