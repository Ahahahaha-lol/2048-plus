#include "board.h"
#include "ui.h"
#include "ai.h"
#include "save.h"

#include <chrono>
#include <iostream>
#include <string>
#include <thread>

namespace {

// Спросить, что делать после конца партии. false — завершить программу.
bool askAfterGame() {
    std::cout << "\n1 — сыграть ещё раз | 0 — выход\n> ";
    std::string line;
    if (!std::getline(std::cin, line)) return false;
    switch (line.empty() ? '0' : line[0]) {
        case '1': return true;
        default:  return false;
    }
}

} // namespace

int main() {
    const std::string savePath = "save.txt";
    const std::string bestPath = "best.txt";
    int best = saveio::loadBest(bestPath);

    while (true) {
        std::cout << "=== 2048+ ===\n"
                  << "1 — новая игра | 2 — продолжить | 3 — смотреть ИИ | 0 — выход\n> ";
        std::string line;
        std::getline(std::cin, line);

        board::Cells b{};
        int score = 0, moves = 0;
        saveio::UndoStack undo;
        bool watching = false;

        switch (line.empty() ? '0' : line[0]) {
            case '1':
                board::reset(b);
                break;
            case '2':
                if (!saveio::loadGame(savePath, b, score, moves)) {
                    std::cout << "Сохранение не найдено — начинаем новую игру.\n";
                    board::reset(b);
                }
                break;
            case '3':
                watching = true;
                board::reset(b);
                break;
            default:
                return 0;
        }

        bool winShown = board::maxValue(b) >= board::WIN_VALUE;
        std::string status, hint;
        hint = watching
            ? "[Enter] — следующий ход ИИ | [q] — выход"
            : "[w/a/s/d] — ход | [u] — отмена хода | [p] — сохранить | [q] — выход";

        while (true) {
            if (score > best) {
                best = score;
                saveio::storeBest(bestPath, best);
            }
            ui::render(b, score, best, moves, status, hint);
            status.clear();

            board::Dir dir;
            if (watching) {
                if (!std::getline(std::cin, line)) return 0;
                if (line[0] == 'q' || line[0] == 'Q') break;
                if (!line.empty()) continue;
                dir = ai::bestMove(b, 2);
                std::this_thread::sleep_for(std::chrono::milliseconds(250));
            } else {
                if (!std::getline(std::cin, line)) return 0;
                if (line.empty()) continue;
                char c = line[0];
                if (c == 'q' || c == 'Q') break;
                if (c == 'u' || c == 'U') {
                    status = saveio::popUndo(undo, b, score)
                           ? "Ход отменён." : "Отменять нечего.";
                    continue;
                }
                if (c == 'p' || c == 'P') {
                    status = saveio::saveGame(savePath, b, score, moves)
                           ? "Сохранено." : "Ошибка сохранения.";
                    continue;
                }
                switch (c) {
                    case 'w': dir = board::Dir::Up;    break;
                    case 'a': dir = board::Dir::Left;  break;
                    case 's': dir = board::Dir::Down;  break;
                    case 'd': dir = board::Dir::Right; break;
                    default:  status = "Неизвестная команда."; continue;
                }
            }

            board::Cells before = b;
            board::MoveResult r = board::move(b, dir);
            if (!r.moved) {
                status = watching ? "" : "В эту сторону сдвинуть нельзя.";
                continue;
            }
            saveio::pushUndo(undo, before, score);
            board::spawnTile(b);
            ++moves;
            score += r.gained;

            if (r.gained > 0)
                status = "+" + std::to_string(r.gained) + " очков, слияний: "
                       + std::to_string(r.merges);

            if (!winShown && board::maxValue(b) >= board::WIN_VALUE) {
                winShown = true;
                status = "\033[1mПобеда! Собрано 2048 — можно играть дальше.\033[0m";
            }
            if (!board::hasMoves(b)) {
                ui::render(b, score, best, moves, status, "");
                std::cout << (watching ? "ИИ закончил партию. " : "Ходов больше нет. ")
                          << "Итог: " << score
                          << (score == best ? " — новый рекорд!" : "") << "\n";
                break;
            }
        }

        if (!askAfterGame()) return 0;
    }
}
