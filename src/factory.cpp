#include "factory.hpp"

#include "field.hpp"
#include "robot.hpp"

Factory::Factory(unsigned int x, unsigned int y, unsigned int spawn_delay)
    : x_(x), y_(y), spawn_delay_(spawn_delay) {}

unsigned int Factory::get_spawn_delay() const {
    return spawn_delay_;
}

unsigned int Factory::get_x() const {
    return x_;
}

unsigned int Factory::get_y() const {
    return y_;
}

unsigned int Factory::get_timer() const {
    return timer_;
}

Robot* Factory::spawn_robot(Field& field) {
    unsigned int sx = 0;
    unsigned int sy = 0;
    bool found = false;

    if (y_ > 0 && field.is_free_coord(x_, y_ - 1)) {
        sx = x_;
        sy = y_ - 1;
        found = true;
    } else if (y_ > 0 && field.is_free_coord(x_ + 1, y_ - 1)) {
        sx = x_ + 1;
        sy = y_ - 1;
        found = true;
    } else if (field.is_free_coord(x_ + 2, y_)) {
        sx = x_ + 2;
        sy = y_;
        found = true;
    } else if (field.is_free_coord(x_ + 2, y_ + 1)) {
        sx = x_ + 2;
        sy = y_ + 1;
        found = true;
    } else if (field.is_free_coord(x_, y_ + 2)) {
        sx = x_;
        sy = y_ + 2;
        found = true;
    } else if (field.is_free_coord(x_ + 1, y_ + 2)) {
        sx = x_ + 1;
        sy = y_ + 2;
        found = true;
    } else if (x_ > 0 && field.is_free_coord(x_ - 1, y_)) {
        sx = x_ - 1;
        sy = y_;
        found = true;
    } else if (x_ > 0 && field.is_free_coord(x_ - 1, y_ + 1)) {
        sx = x_ - 1;
        sy = y_ + 1;
        found = true;
    }

    if (!found) {
        return nullptr;
    }

    Robot* enemy = new Robot(2);
    if (field.place_robot(*enemy, sx, sy)) {
        return enemy;
    }

    delete enemy;
    return nullptr;
}

Robot* Factory::tick(Field& field) {
    timer_ += 1;
    if (timer_ >= spawn_delay_) {
        timer_ = 0;
        return spawn_robot(field);
    }
    return nullptr;
}
