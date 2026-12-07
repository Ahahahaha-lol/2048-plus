#ifndef UI_H
#define UI_H

#include <string>
#include "board.h"

namespace ui {

void render(const board::Cells& b, int score, int best, int moves,
            const std::string& status, const std::string& hint);

} // namespace ui

#endif
