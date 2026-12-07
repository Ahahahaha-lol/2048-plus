#ifndef SAVE_H
#define SAVE_H

#include <string>
#include <vector>
#include "board.h"

namespace saveio {

struct Snapshot { board::Cells cells; int score; };
using UndoStack = std::vector<Snapshot>;

int  loadBest(const std::string& path);
void storeBest(const std::string& path, int best);

void pushUndo(UndoStack& s, const board::Cells& b, int score);
bool popUndo(UndoStack& s, board::Cells& b, int& score);

bool saveGame(const std::string& path, const board::Cells& b, int score, int moves);
bool loadGame(const std::string& path, board::Cells& b, int& score, int& moves);

} // namespace saveio

#endif
