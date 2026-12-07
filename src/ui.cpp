#include "ui.h"

#include <cstdio>

namespace ui {

namespace {

// Палитра плиток (ANSI-коды терминала), как в оригинальной игре
const char* tileColor(int v) {
    switch (v) {
        case 2:    return "\033[30;107m";
        case 4:    return "\033[30;103m";
        case 8:    return "\033[97;43m";
        case 16:   return "\033[97;41m";
        case 32:   return "\033[97;101m";
        case 64:   return "\033[97;91m";
        case 128:  return "\033[30;102m";
        case 256:  return "\033[30;106m";
        case 512:  return "\033[30;104m";
        case 1024: return "\033[97;44m";
        case 2048: return "\033[97;45m";
        default:   return v ? "\033[97;105m" : "\033[100m";
    }
}

} // namespace

void render(const board::Cells& b, int score, int best, int moves,
            const std::string& status, const std::string& hint) {
    std::printf("\033[2J\033[H");
    std::printf("\033[1m=== 2048+ ===\033[0m\n");
    std::printf("Счёт: \033[1m%d\033[0m   Рекорд: %d   Ход: %d\n\n",
                score, best, moves);

    const char* edge = "+-----+-----+-----+-----+";
    for (int y = 0; y < board::N; ++y) {
        std::printf("%s\n", edge);
        for (int x = 0; x < board::N; ++x) {
            int v = b[y * board::N + x];
            char cell[8];
            if (v == 0) cell[0] = '\0';
            else std::snprintf(cell, sizeof cell, "%4d", v);
            std::printf("|%s%5s\033[0m", tileColor(v), cell);
        }
        std::printf("|\n");
    }
    std::printf("%s\n", edge);

    if (!status.empty()) std::printf("%s\n", status.c_str());
    std::printf("%s\n", hint.c_str());
    std::fflush(stdout);
}

} // namespace ui
