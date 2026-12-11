#ifndef SLOWING_HPP
#define SLOWING_HPP

#include "status.hpp"

class Slowing : public Status {
private:
    unsigned int remaining_turns_ = 1;

public:
    StatusType get_type() const override;
    Status* clone() const override;
    bool blocks_movement() const override;
    bool blocks_ability() override;
    unsigned int absorb_damage(unsigned int damage) override;
    void end_turn(Robot& robot) override;
    void merge(const Status& other) override;
    bool is_finished() const override;
};

#endif
