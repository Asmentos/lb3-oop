#include "input.hpp"

#include <fstream>
#include <sstream>

bool Input::configure() {
    const std::string names[] = {"up", "down", "left", "right", "area", "ranged", "heal",
                                 "teleport", "mode", "save", "load", "menu", "cheat"};
    std::ifstream file("controls.txt");
    std::string keys(keys_.size(), ' ');
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream row(line);
        std::string name;
        char key;
        char extra;
        if (!(row >> name >> key) || row >> extra) {
            return false;
        }
        bool found = false;
        for (unsigned int i = 0; i < keys.size(); i++) {
            if (names[i] == name) {
                if (keys[i] != ' ') {
                    return false;
                }
                keys[i] = key;
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }

    for (unsigned int i = 0; i < keys.size(); i++) {
        if (keys[i] == ' ') {
            return false;
        }
        for (unsigned int j = i + 1; j < keys.size(); j++) {
            if (keys[i] == keys[j]) {
                return false;
            }
        }
    }
    keys_ = keys;
    return true;
}

char Input::key(Command command) const {
    return keys_[command];
}

bool Input::parse(const std::string& line, Action& action) const {
    std::istringstream row(line);
    std::string key;
    if (!(row >> key) || key.size() != 1) return false;
    auto index = keys_.find(key[0]);
    if (index == std::string::npos) return false;
    action = {static_cast<Command>(index), -1, -1};
    row >> std::ws;
    if (row.eof()) return true;
    if (action.command == CHEAT) {
        if (!(row >> action.x) || action.x < 1 || action.x > 7) return false;
    } else if (action.command == RANGED || action.command == TELEPORT) {
        if (!(row >> action.x >> action.y) || action.x < 0 || action.x >= 10
            || action.y < 0 || action.y >= 10) return false;
    } else {
        return false;
    }
    char extra;
    return !(row >> extra);
}
