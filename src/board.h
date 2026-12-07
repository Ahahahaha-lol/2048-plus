#ifndef BOARD_H
#define BOARD_H

#include <array>

namespace board {

const int N = 4;
const int WIN_VALUE = 2048;

using Cells = std::array<int, N * N>;

enum class Dir { Up, Left, Down, Right };

struct MoveResult {
    bool moved = false;   // произошло ли перемещение
    int  gained = 0;      // очки за слияния
    int  merges = 0;      // число слияний
};

bool canSpawn(const Cells& b);
int  spawnTile(Cells& b);            // ставит 2 или 4, возвращает индекс
MoveResult move(Cells& b, Dir d);
bool hasMoves(const Cells& b);       // есть ли вообще ходы (иначе проигрыш)
int  maxValue(const Cells& b);
void reset(Cells& b);                // очистить поле и поставить две плитки

} // namespace board

#endif
