#ifndef FACTORY_HPP
#define FACTORY_HPP

#include "field.hpp"

class Factory {
private:
    unsigned int x_;
    unsigned int y_;
    unsigned int spawn_delay_;
    unsigned int timer_ = 0;

public:
    Factory(unsigned int x, unsigned int y, unsigned int spawn_delay);

    unsigned int get_x() const;
    unsigned int get_y() const;
    unsigned int get_spawn_delay() const;
    unsigned int get_timer() const;

    Robot* tick(Field& field);
    Robot* spawn_robot(Field& field);
};

#endif