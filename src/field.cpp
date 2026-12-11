#include "random.hpp"
#include "field.hpp"

#include "robot.hpp"
#include "slowing.hpp"
#include "overload.hpp"
#include "burning.hpp"
#include "shield.hpp"

#include <cstdlib>

#define MIN_WIDTH 10
#define MAX_WIDTH 100
#define MIN_HEIGHT 10
#define MAX_HEIGHT 100

Field::Field(unsigned int width, unsigned int height, unsigned int chance) {
    if (width < MIN_WIDTH) {
        width_ = MIN_WIDTH;
    } else if (width > MAX_WIDTH) {
        width_ = MAX_WIDTH;
    } else {
        width_ = width;
    }

    if (height < MIN_HEIGHT) {
        height_ = MIN_HEIGHT;
    } else if (height > MAX_HEIGHT) {
        height_ = MAX_HEIGHT;
    } else {
        height_ = height;
    }

    grid_.resize(height_, std::vector<Cell>(width_));
    generate_statuses(chance);
}

void Field::generate_statuses(unsigned int frequency) {
    for (unsigned int y = 0; y < height_; y++) {
        for (unsigned int x = 0; x < width_; x++) {
            if (!grid_[y][x].is_passable()) {
                continue;
            }
            unsigned int chance = next_random() % 100;
            unsigned int count = 0;
            if (chance < frequency / 4) {
                count = 2;
            } else if (chance < frequency) {
                count = 1;
            }

            for (unsigned int i = 0; i < count; i++) {
                switch (next_random() % 4) {
                    case 0:
                        grid_[y][x].add_status(new Slowing);
                        break;
                    case 1:
                        grid_[y][x].add_status(new Overload);
                        break;
                    case 2:
                        grid_[y][x].add_status(new Burning(3));
                        break;
                    case 3:
                        grid_[y][x].add_status(new Shield(10));
                        break;
                }
            }
        }
    }
}

unsigned int Field::get_width() const {
    return width_;
}

unsigned int Field::get_height() const {
    return height_;
}

bool Field::is_valid_coord(unsigned int x, unsigned int y) const {
    if (x >= width_ || y >= height_) {
        return false;
    }
    return true;
}

Cell* Field::get_cell(unsigned int x, unsigned int y) {
    if (!is_valid_coord(x, y)) {
        return nullptr;
    }
    return &grid_[y][x];
}

bool Field::is_passable(unsigned int x, unsigned int y) const {
    if (!is_valid_coord(x, y)) {
        return false;
    }
    return grid_[y][x].is_passable();
}

void Field::set_passable(unsigned int x, unsigned int y, bool is_passable) {
    if (!is_valid_coord(x, y)) {
        return;
    }

    Cell& cell = grid_[y][x];
    if (!is_passable && cell.has_robot()) {
        return;
    }

    if (is_passable && cell.is_factory()) {
        return;
    }

    grid_[y][x].set_passable(is_passable);
}

void Field::set_passability(unsigned int x, unsigned int y, unsigned int passability) {
    if (!is_valid_coord(x, y)) {
        return;
    }
    grid_[y][x].set_passability(passability);
}

unsigned int Field::get_passability(unsigned int x, unsigned int y) const {
    if (!is_valid_coord(x, y)) {
        return 0;
    }
    return grid_[y][x].get_passability();
}

bool Field::find_robot(const Robot& robot, unsigned int& out_x, unsigned int& out_y) const {
    for (unsigned int y = 0; y < height_; ++y) {
        for (unsigned int x = 0; x < width_; ++x) {
            if (grid_[y][x].get_robot() == &robot) {
                out_x = x;
                out_y = y;
                return true;
            }
        }
    }
    return false;
}

bool Field::place_robot(Robot& robot, unsigned int x, unsigned int y) {
    if (!is_free_coord(x, y)) {
        return false;
    }

    unsigned int current_x;
    unsigned int current_y;
    if (find_robot(robot, current_x, current_y)) {
        return false;
    }

    Cell* c = get_cell(x, y);
    c->set_robot(&robot);
    return true;
}

Robot* Field::get_robot(unsigned int x, unsigned int y) const {
    if (!is_valid_coord(x, y)) {
        return nullptr;
    }
    return grid_[y][x].get_robot();
}

bool Field::teleport_robot(Robot& robot, unsigned int x, unsigned int y) {
    if (!robot.is_alive() || !is_free_coord(x, y)) {
        return false;
    }

    unsigned int old_x;
    unsigned int old_y;
    if (!find_robot(robot, old_x, old_y)) {
        return false;
    }

    grid_[old_y][old_x].set_robot(nullptr);
    grid_[y][x].set_robot(&robot);
    grid_[y][x].apply_statuses(robot);
    return true;
}

bool Field::move_robot(Robot& robot, Direction dir) {
    if (!robot.is_alive()) {
        return false;
    }

    if (!robot.can_move()) {
        return false;
    }

    unsigned int remaining_speed = robot.get_speed();
    bool result = false;

    do {
        unsigned int x = 0;
        unsigned int y = 0;
        if (!find_robot(robot, x, y)) {
            break;
        }

        int to_x = static_cast<int>(x);
        int to_y = static_cast<int>(y);

        switch (dir) {
            case UP:
                to_y -= 1;
                break;
            case DOWN:
                to_y += 1;
                break;
            case LEFT:
                to_x -= 1;
                break;
            case RIGHT:
                to_x += 1;
                break;
        }

        if (to_x < 0 || to_y < 0) {
            break;
        }

        unsigned int target_x = static_cast<unsigned int>(to_x);
        unsigned int target_y = static_cast<unsigned int>(to_y);

        if (!is_valid_coord(target_x, target_y)) {
            break;
        }

        Cell* from_cell = get_cell(x, y);
        Cell* to_cell = get_cell(target_x, target_y);

        if (!to_cell->is_passable()) {
            break;
        }

        Robot* target = to_cell->get_robot();
        if (target != nullptr) {
            robot.interact(*target);
            return true;
        }

        to_cell->set_robot(&robot);
        from_cell->set_robot(nullptr);
        result = true;

        to_cell->apply_statuses(robot);

        if (!robot.can_move()) {
            break;
        }


        unsigned int step_cost = 1 + to_cell->get_passability();
        if (remaining_speed > step_cost) {
            remaining_speed -= step_cost;
        } else {
            remaining_speed = 0;
        }

    } while (remaining_speed > 0);

    return result;
}

bool Field::is_explored(unsigned int x, unsigned int y) const {
    if (!is_valid_coord(x, y)) {
        return false;
    }
    return grid_[y][x].is_explored();
}

void Field::set_explored(unsigned int x, unsigned int y, bool explored) {
    if (!is_valid_coord(x, y)) {
        return;
    }
    grid_[y][x].set_explored(explored);
}

bool Field::is_free_coord(unsigned int x, unsigned int y) const {
    if (!is_valid_coord(x, y)) {
        return false;
    }
    if (grid_[y][x].has_robot() || !grid_[y][x].is_passable() || grid_[y][x].is_factory()) {
        return false;
    }
    return true;
}

bool Field::spawn_factory(unsigned int x, unsigned int y) {
    if (is_free_coord(x, y) && is_free_coord(x + 1, y) && is_free_coord(x, y + 1) && is_free_coord(x + 1, y + 1)) {
        set_passable(x, y, false);
        set_passable(x + 1, y, false);
        set_passable(x, y + 1, false);
        set_passable(x + 1, y + 1, false);
        grid_[y][x].set_factory(true);
        grid_[y + 1][x].set_factory(true);
        grid_[y][x + 1].set_factory(true);
        grid_[y + 1][x + 1].set_factory(true);
        return true;
    }
    return false;
}

bool Field::is_factory(unsigned int x, unsigned int y) const {
    if (!is_valid_coord(x, y)) {
        return false;
    }
    return grid_[y][x].is_factory();
}

bool Field::has_statuses(unsigned int x, unsigned int y) const {
    if (!is_valid_coord(x, y)) {
        return false;
    }
    return grid_[y][x].has_statuses();
}

void Field::remove_dead_robots() {
    for (unsigned int x = 0; x < width_; x++) {
        for (unsigned int y = 0; y < height_; y++) {
            Robot* robot = get_robot(x, y);
            if (robot != nullptr && !robot->is_alive()) {
                grid_[y][x].set_robot(nullptr);
            }
        }
    }
}
