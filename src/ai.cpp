#include "ai.h"

namespace ai {

namespace {

// «Змейка»: веса растут по спирали к левому нижнему углу.
// Так крупные плитки держатся в одном углу и не блокируют друг друга.
const int W[board::N][board::N] = {
    {  6,  9, 13, 17},
    {  3,  7, 12, 20},
    {  1,  4, 11, 25},
    {  0,  2,  8, 30}
};

int evaluate(const board::Cells& b) {
    int score = 0, empty = 0;
    for (int y = 0; y < board::N; ++y)
        for (int x = 0; x < board::N; ++x) {
            int v = b[y * board::N + x];
            if (v == 0) { ++empty; continue; }
            score += v * W[y][x];
        }
    return score + empty * 60;   // свободные клетки — гибкость маневра
}

int lookahead(const board::Cells& b, int depth) {
    if (depth <= 0) return 0;
    int best = 0;
    for (board::Dir d : {board::Dir::Up, board::Dir::Left,
                         board::Dir::Down, board::Dir::Right}) {
        board::Cells c = b;
        if (!board::move(c, d).moved) continue;
        int s = evaluate(c) + lookahead(c, depth - 1) * 8 / 10;
        if (s > best) best = s;
    }
    return best;
}

} // namespace

board::Dir bestMove(const board::Cells& b, int depth) {
    board::Dir best = board::Dir::Up;
    long bestScore = -1;
    for (board::Dir d : {board::Dir::Up, board::Dir::Left,
                         board::Dir::Down, board::Dir::Right}) {
        board::Cells c = b;
        board::MoveResult r = board::move(c, d);
        if (!r.moved) continue;
        long s = 10L * r.gained + evaluate(c) + lookahead(c, depth - 1);
        if (s > bestScore) { bestScore = s; best = d; }
    }
    return best;
}

} // namespace ai
