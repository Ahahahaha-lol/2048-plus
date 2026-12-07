#include "board.h"

#include <algorithm>
#include <random>
#include <vector>

namespace board {

namespace {

std::mt19937& rng() {
    static std::mt19937 engine{std::random_device{}()};
    return engine;
}

// Индекс клетки по линии и позиции в ней (в порядке движения).
static int cellIndex(Dir d, int lineIdx, int k) {
    switch (d) {
        case Dir::Left:  return lineIdx * N + k;
        case Dir::Right: return lineIdx * N + (N - 1 - k);
        case Dir::Up:    return k * N + lineIdx;
        case Dir::Down:  return (N - 1 - k) * N + lineIdx;
    }
    return 0; // недостижимо: все направления перечислены
}

// Сжать и слить одну линию. Обновляет результат хода.
void compactMerge(std::array<int, N>& line, MoveResult& res) {
    std::array<int, N> out{};
    int n = 0;
    bool justMerged = false;
    for (int v : line) {
        if (v == 0) continue;
        if (n > 0 && out[n - 1] == v && !justMerged) {
            out[n - 1] *= 2;             // слияние
            res.gained += out[n - 1];
            ++res.merges;
            justMerged = true;           // одна плитка за ход не сливается дважды
        } else {
            out[n++] = v;
            justMerged = false;
        }
    }
    if (!std::equal(out.begin(), out.end(), line.begin())) res.moved = true;
    line = out;
}

} // namespace

bool canSpawn(const Cells& b) {
    return std::any_of(b.begin(), b.end(), [](int v) { return v == 0; });
}

int spawnTile(Cells& b) {
    std::vector<int> empty;
    for (int i = 0; i < N * N; ++i)
        if (b[i] == 0) empty.push_back(i);
    if (empty.empty()) return -1;

    std::uniform_int_distribution<std::size_t> pick(0, empty.size() - 1);
    int idx = empty[pick(rng())];

    std::uniform_int_distribution<int> roll(0, 9);
    b[idx] = (roll(rng()) == 0) ? 4 : 2;   // 2 с вероятностью 90%, 4 — 10%
    return idx;
}

void reset(Cells& b) {
    b.fill(0);
    spawnTile(b);
    spawnTile(b);
}

MoveResult move(Cells& b, Dir d) {
    MoveResult res;
    for (int lineIdx = 0; lineIdx < N; ++lineIdx) {
        std::array<int, N> line{};
        for (int k = 0; k < N; ++k)
            line[k] = b[cellIndex(d, lineIdx, k)];

        compactMerge(line, res);

        for (int k = 0; k < N; ++k)
            b[cellIndex(d, lineIdx, k)] = line[k];
    }
    return res;
}

bool hasMoves(const Cells& b) {
    for (int y = 0; y < N; ++y)
        for (int x = 0; x < N; ++x) {
            int v = b[y * N + x];
            if (v == 0) return true;
            if (x + 1 < N && b[y * N + x + 1] == v) return true;
            if (y + 1 < N && b[(y + 1) * N + x] == v) return true;
        }
    return false;
}

int maxValue(const Cells& b) {
    return *std::max_element(b.begin(), b.end());
}

} // namespace board
