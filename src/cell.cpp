#include "random.hpp"
#include <cstdlib>

#include "cell.hpp"
#include "status.hpp"

Cell::Cell(bool is_passable, unsigned int passability_)
    : is_passable_(is_passable), passability_(passability_) {}

Cell::~Cell() {
    for (Status* status : statuses_) {
        delete status;
    }
}


bool Cell::is_passable() const {
    return is_passable_;
}

void Cell::set_passable(bool is_passable) {
    is_passable_ = is_passable;
}

Robot* Cell::get_robot() const {
    return robot_;
}

void Cell::set_robot(Robot* robot) {
    robot_ = robot;
}

bool Cell::has_robot() const {
    return robot_ != nullptr;
}

unsigned int Cell::get_passability() const {
    return passability_;
}

void Cell::set_passability(unsigned int passability) {
    passability_ = passability;
}

bool Cell::is_explored() const {
    return is_explored_;
}

void Cell::set_explored(bool explored) {
    is_explored_ = explored;
}

bool Cell::is_factory() const {
    return is_factory_;
}

void Cell::set_factory(bool factory) {
    is_factory_ = factory;
}

bool Cell::has_statuses() const {
    return !statuses_.empty();
}

void Cell::add_status(Status* status) {
    if (status == nullptr) {
        return;
    }

    if (statuses_.size() < 2) {
        statuses_.push_back(status);
    } else {
        delete status;
    }
}

void Cell::apply_statuses(Robot& robot) {
    for (auto status: statuses_) {
        robot.add_status(status->clone());
    }
    if (!statuses_.empty()) {
        unsigned int index = next_random() % statuses_.size();
        delete statuses_[index];
        statuses_.erase(statuses_.begin() + index);
    }
}
