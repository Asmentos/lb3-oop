#include "shield.hpp"

Shield::Shield(unsigned int protection) : protection_(protection) {}

bool Shield::blocks_movement() const {
    return false;
}

bool Shield::blocks_ability() {
    return false;
}

unsigned int Shield::absorb_damage(unsigned int damage) {
    if (damage <= protection_) {
        protection_ -= damage;
        return 0;
    }

    unsigned int remaining_damage = damage - protection_;
    protection_ = 0;
    return remaining_damage;
}

void Shield::end_turn(Robot& robot) {
    return;
}

void Shield::merge(const Status& other) {
    const Shield* slowing = dynamic_cast<const Shield*>(&other);
    if (slowing != nullptr) {
        protection_ += slowing->protection_;
    }
}

bool Shield::is_finished() const {
    return protection_ == 0;
}

StatusType Shield::get_type() const {
    return StatusType::SHIELD;
}

Status* Shield::clone() const {
    return new Shield(*this);
}
