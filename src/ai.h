#ifndef AI_H
#define AI_H

#include "board.h"

namespace ai {

// Лучший ход ИИ для текущего поля (depth — глубина перебора ходов).
board::Dir bestMove(const board::Cells& b, int depth = 2);

} // namespace ai

#endif
