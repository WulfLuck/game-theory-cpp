#pragma once
#include <string>
#include <vector>

struct Node {
    int parent;              // -1 = root; parents come before children
    std::wstring action;     // label of the branch leading here
    int player;              // 0, 1, ...; -1 = terminal node
    std::vector<int> payoff; // terminal nodes only
    std::vector<int> children;
    int best = -1;           // chosen child, filled in later
};

// Root node: the player who moves first. No children, no payoffs yet.
inline std::vector<Node> newTree(int firstPlayer)
{
    Node root;
    root.parent = -1;
    root.action = L"";
    root.player = firstPlayer;
    return { root };
}

// Is this a node where somebody has to move?
inline bool isDecision(const Node& n) { return n.player >= 0; }
#pragma once
