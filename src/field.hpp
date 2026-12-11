#ifndef FIELD_HPP
#define FIELD_HPP

#include <vector>

#include "cell.hpp"

enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

class Field {
private:
    unsigned int width_;
    unsigned int height_;
    std::vector<std::vector<Cell>> grid_;
    Cell* get_cell(unsigned int x, unsigned int y);
    void generate_statuses(unsigned int chance);


public:
    Field(unsigned int width, unsigned int height, unsigned int chance = 20);

    unsigned int get_width() const;
    unsigned int get_height() const;
    bool is_valid_coord(unsigned int x, unsigned int y) const;
    bool is_free_coord(unsigned int x, unsigned int y) const;
    bool is_passable(unsigned int x, unsigned int y) const;
    void set_passable(unsigned int x, unsigned int y, bool is_passable);
    bool place_robot(Robot& robot, unsigned int x, unsigned int y);
    bool move_robot(Robot& robot, Direction dir);
    bool teleport_robot(Robot& robot, unsigned int x, unsigned int y);
    Robot* get_robot(unsigned int x, unsigned int y) const;
    bool find_robot(const Robot& robot, unsigned int& out_x, unsigned int& out_y) const;
    void set_passability(unsigned int x, unsigned int y, unsigned int passability);
    unsigned int get_passability(unsigned int x, unsigned int y) const;
    bool is_explored(unsigned int x, unsigned int y) const;
    void set_explored(unsigned int x, unsigned int y, bool explored);
    bool spawn_factory(unsigned int x, unsigned int y);
    bool is_factory(unsigned int x, unsigned int y) const;
    void remove_dead_robots();
    bool has_statuses(unsigned int x, unsigned int y) const;
};

#endif
