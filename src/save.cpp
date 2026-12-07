#include "save.h"

#include <fstream>

namespace saveio {

int loadBest(const std::string& path) {
    std::ifstream in(path);
    int best = 0;
    if (in) in >> best;
    return best;
}

void storeBest(const std::string& path, int best) {
    std::ofstream out(path);
    if (out) out << best;
}

void pushUndo(UndoStack& s, const board::Cells& b, int score) {
    if (s.size() >= 5) s.erase(s.begin());   // храним максимум 5 ходов
    s.push_back({b, score});
}

bool popUndo(UndoStack& s, board::Cells& b, int& score) {
    if (s.empty()) return false;
    b = s.back().cells;
    score = s.back().score;
    s.pop_back();
    return true;
}

bool saveGame(const std::string& path, const board::Cells& b, int score, int moves) {
    std::ofstream out(path);
    if (!out) return false;
    out << score << ' ' << moves << '\n';
    for (int i = 0; i < board::N * board::N; ++i) out << b[i] << ' ';
    out << '\n';
    return true;
}

bool loadGame(const std::string& path, board::Cells& b, int& score, int& moves) {
    std::ifstream in(path);
    if (!in) return false;
    if (!(in >> score >> moves)) return false;
    for (int i = 0; i < board::N * board::N; ++i)
        if (!(in >> b[i])) return false;
    return true;
}

} // namespace saveio
