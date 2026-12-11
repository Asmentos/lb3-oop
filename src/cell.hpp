#ifndef CELL_HPP
#define CELL_HPP

#include "robot.hpp"
#include <vector>


class Cell {
private:
    bool is_passable_ = true;
    Robot* robot_ = nullptr;
    unsigned int passability_;
    bool is_explored_ = false;
    bool is_factory_ = false;
    std::vector<Status*> statuses_;

public:
    Cell(bool is_passable = true, unsigned int passability_ = 0);
    ~Cell();

    bool is_passable() const;
    void set_passable(bool is_passable);

    Robot* get_robot() const;
    void set_robot(Robot* robot);
    bool has_robot() const;
    unsigned int get_passability() const;
    void set_passability(unsigned int passability);
    bool is_explored() const;
    void set_explored(bool explored);
    bool is_factory() const;
    void set_factory(bool factory);
    void add_status(Status* status);
    void apply_statuses(Robot& robot);
    bool has_statuses() const;
};

#endif
