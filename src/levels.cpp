#include "levels.hpp"
#include "random.hpp"

#include <algorithm>
#include <sstream>
#include <stdexcept>

FixedLevels::FixedLevels(const std::string& data) {
    std::istringstream file(data);
    std::string row;
    Map map;
    unsigned int players = 0;
    unsigned int enemies = 0;
    while (file >> row) {
        if (row.size() != 10 || row.find_first_not_of(".#PEF") != std::string::npos) {
            throw std::runtime_error("Некорректная строка в levels.txt.");
        }
        for (unsigned int x = 0; x < row.size(); x++) {
            if (row[x] == 'P') {
                players++;
            } else if (row[x] == 'E') {
                enemies++;
            }
        }
        map.push_back(row);
        if (map.size() == 10) {
            if (players != 1 || enemies == 0) {
                throw std::runtime_error("Проверьте роботов в levels.txt.");
            }
            maps_.push_back(map);
            map.clear();
            players = enemies = 0;
        }
    }
    if (maps_.empty() || !map.empty()) {
        throw std::runtime_error("Не удалось прочитать уровни.");
    }
}

Map FixedLevels::get(unsigned int level) const {
    return maps_.at(level - 1);
}

bool FixedLevels::has_level(unsigned int level) const {
    return level <= maps_.size();
}

unsigned int FixedLevels::frequency(unsigned int) const {
    return 0;
}

bool EndlessLevels::has_level(unsigned int) const {
    return true;
}

unsigned int EndlessLevels::frequency(unsigned int level) const {
    return 20 + std::min(level - 1, 75u);
}

Map EndlessLevels::get(unsigned int level) const {
    Map map(10, std::string(10, '.'));
    map[0][0] = 'P';
    for (unsigned int i = 0; i < 10; i++) {
        unsigned int x = 1 + next_random() % 8;
        map[i][x] = '#';
    }
    map[9][9] = 'E';
    for (unsigned int i = 0; i < std::min(level, 8u); i++) {
        map[1 + next_random() % 8][9] = 'E';
    }
    return map;
}
