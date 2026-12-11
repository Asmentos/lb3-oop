#ifndef INPUT_HPP
#define INPUT_HPP

#include "game.hpp"
#include <string>

class Input {
private:
    std::string keys_ = "wsad1234mklq/";
public:
    bool configure();
    bool parse(const std::string& line, Action& action) const;
    char key(Command command) const;
};

#endif
