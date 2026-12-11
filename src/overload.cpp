#include "overload.hpp"

bool Overload::blocks_movement() const {
    return false;
}

bool Overload::blocks_ability() {
    if (active_) {
        active_ = false;
        return true;
    }
    return false;
}


unsigned int Overload::absorb_damage(unsigned int damage) {
    return damage;
}

void Overload::end_turn(Robot& robot) {
    return;
}

void Overload::merge(const Status& other) {
    return;
}

bool Overload::is_finished() const {
    return !active_;
}

StatusType Overload::get_type() const {
    return StatusType::OVERLOAD;
}

Status* Overload::clone() const {
    return new Overload(*this);
}
