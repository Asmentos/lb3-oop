#ifndef SAVE_HPP
#define SAVE_HPP

#include "game.hpp"

struct Record {
    unsigned int seed;
    int strategy;
    int difficulty;
    int ability;
    std::string maps;
    std::vector<Action> actions;
};

class Save {
public:
    static void write(const Record& record);
    static Record read();
    static std::unique_ptr<Session> restore(const Record& record);
};

#endif
