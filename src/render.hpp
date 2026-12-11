#ifndef RENDER_HPP
#define RENDER_HPP

#include "game.hpp"
#include <array>
#include <iostream>
#include <fstream>
#include <stdexcept>

struct Symbol {
    char value;
    int color;
};

template<bool FromFile>
class Render {
private:
    std::array<std::array<Symbol, 7>, 4> symbols_;
public:
    Render() {
        if constexpr (FromFile) {
            std::ifstream file("symbols.txt");
            for (auto& mode : symbols_) {
                for (Symbol& s : mode) {
                    if (!(file >> s.value >> s.color) || (s.color != 0 && (s.color < 30 || s.color > 37))) {
                        throw std::runtime_error("Некорректный файл symbols.txt.");
                    }
                }
            }
            char extra;
            if (file >> extra) throw std::runtime_error("Лишние символы в symbols.txt.");
        } else {
            const char* values = "PEF#.?.";
            for (auto& mode : symbols_) {
                for (int i = 0; i < 7; i++) mode[i] = {values[i], 0};
            }
            symbols_[1][1].color = 31;
            symbols_[2][3].color = 34;
            symbols_[3][4].color = 33;
        }
    }

    void rendering(const Session& game) const {
        const Field& field = *game.field;
        for (unsigned int y = 0; y < field.get_height(); y++) {
            for (unsigned int x = 0; x < field.get_width(); x++) {
                int entity = 6;
                Robot* robot = field.get_robot(x, y);
                if (robot == &game.player) entity = 0;
                else if (!field.is_explored(x, y)) entity = 5;
                else if (robot) entity = 1;
                else if (field.is_factory(x, y)) entity = 2;
                else if (!field.is_passable(x, y)) entity = 3;
                else if (field.has_statuses(x, y)) entity = 4;
                Symbol symbol = symbols_[game.mode][entity];
                if (symbol.color) std::cout << "\033[" << symbol.color << 'm';
                std::cout << symbol.value;
                if (symbol.color) std::cout << "\033[0m";
                std::cout << ' ';
            }
            std::cout << '\n';
        }
    }
};

#endif
