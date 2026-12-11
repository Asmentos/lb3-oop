#include "slowing.hpp"

bool Slowing::blocks_movement() const {
    return remaining_turns_ > 0;
}

bool Slowing::blocks_ability() {
    return false;
}

unsigned int Slowing::absorb_damage(unsigned int damage) {
    return damage;
}

void Slowing::end_turn(Robot& robot) {
    if (remaining_turns_ > 0) {
        remaining_turns_--;
    }
}

void Slowing::merge(const Status& other) {
    const Slowing* slowing = dynamic_cast<const Slowing*>(&other);
    if (slowing != nullptr) {
        remaining_turns_ += slowing->remaining_turns_;
    }
}

bool Slowing::is_finished() const {
    return remaining_turns_ == 0;
}

StatusType Slowing::get_type() const {
    return StatusType::SLOWING;
}

Status* Slowing::clone() const {
    return new Slowing(*this);
}
