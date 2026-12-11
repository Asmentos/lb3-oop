#include "burning.hpp"
#include "robot.hpp"

Burning::Burning(unsigned int turns) : remaining_turns_(turns) {}

bool Burning::blocks_movement() const {
    return false;
}

bool Burning::blocks_ability() {
    return false;
}

unsigned int Burning::absorb_damage(unsigned int damage) {
    return damage;
}

void Burning::end_turn(Robot& robot) {
    if (remaining_turns_ > 0) {
        robot.change_health(-static_cast<int>(damage_));
        remaining_turns_--;
    }
}

void Burning::merge(const Status& other) {
    const Burning* burning = dynamic_cast<const Burning*>(&other);
    if (burning != nullptr) {
        remaining_turns_ += burning->remaining_turns_;
    }
}

bool Burning::is_finished() const {
    if (remaining_turns_ > 0) {
        return true;
    }
    return false;
}

StatusType Burning::get_type() const {
    return StatusType::BURNING;
}

Status* Burning::clone() const {
    return new Burning(*this);
}
