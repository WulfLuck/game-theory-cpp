//Players.h : include file for the player dialog

#pragma once
#include <ostream>
#include <string>
#include <vector>

// Names are UTF-8. Semicolon separator for German Excel.
inline void writePlayersCsv(std::ostream& out, const std::vector<std::string>& names)
{
    out << "\xEF\xBB\xBF" << "Number;Name\n";   // BOM: Excel then reads umlauts
    for (std::size_t i = 0; i < names.size(); ++i) {
        out << i + 1 << ";\"";
        for (char c : names[i]) {
            if (c == '"') out << '"';           // double any quotes
            out << c;
        }
        out << "\"\n";
    }
}