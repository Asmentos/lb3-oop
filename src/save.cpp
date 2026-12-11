#include "save.hpp"

#include <cstdio>
#include <fstream>
#include <iomanip>
#include <stdexcept>

void Save::write(const Record& record) {
    std::ofstream file("save.tmp");
    file << record.seed << ' ' << record.strategy << ' ' << record.difficulty << ' '
         << record.ability << ' ' << std::quoted(record.maps) << '\n';
    for (const Action& action : record.actions) {
        file << action.command << ' ' << action.x << ' ' << action.y << '\n';
    }
    file.close();
    if (!file || std::rename("save.tmp", "save.txt") != 0) {
        throw std::runtime_error("Не удалось записать сохранение.");
    }
}

Record Save::read() {
    std::ifstream file("save.txt");
    if (!file) throw std::runtime_error("Не удалось открыть save.txt.");
    std::runtime_error invalid("Некорректное сохранение.");
    Record record{};
    if (!(file >> record.seed >> record.strategy >> record.difficulty >> record.ability >> std::quoted(record.maps))
        || record.strategy < 1 || record.strategy > 3 || record.difficulty < 0
        || record.difficulty > 2 || record.ability < 0 || record.ability > 3
        || (record.strategy != 1 && !record.maps.empty())) throw invalid;
    int command;
    Action action{};
    while (!(file >> std::ws).eof()) {
        if (!(file >> command >> action.x >> action.y) || command < MOVE_UP || command > CHEAT
            || (command >= SAVE && command <= MENU)) throw invalid;
        action.command = static_cast<Command>(command);
        if (command == CHEAT) {
            if (action.x < 1 || action.x > 7 || action.y != -1) throw invalid;
        } else if ((command == RANGED || command == TELEPORT) && action.x >= 0) {
            if (action.x >= 10 || action.y < 0 || action.y >= 10) throw invalid;
        } else if (action.x != -1 || action.y != -1) throw invalid;
        record.actions.push_back(action);
    }
    return record;
}

std::unique_ptr<Session> Save::restore(const Record& record) {
    unsigned int previous_seed = random_seed;
    unsigned long long previous_calls = random_calls;
    try {
        seed_random(record.seed);
        auto ability = static_cast<AbilityType>(record.ability);
        std::unique_ptr<Session> game;
        switch (record.strategy) {
            case 1: game = std::make_unique<Game<FixedLevels>>(record.difficulty, ability, FixedLevels(record.maps)); break;
            case 2: game = std::make_unique<Game<RandomLevels<3>>>(record.difficulty, ability, RandomLevels<3>()); break;
            default: game = std::make_unique<Game<EndlessLevels>>(record.difficulty, ability, EndlessLevels()); break;
        }
        for (Action action : record.actions) {
            game->apply(action);
            if (game->finished) throw std::runtime_error("Партия уже завершена.");
        }
        return game;
    } catch (...) {
        seed_random(previous_seed);
        for (unsigned long long i = 0; i < previous_calls; i++) {
            next_random();
        }
        throw;
    }
}
