#ifndef BURNING_HPP
#define BURNING_HPP

#include "status.hpp"

class Burning : public Status {
private:
    unsigned int remaining_turns_;
    unsigned int damage_ = 3;

public:
    StatusType get_type() const override;
    Status* clone() const override;
    Burning(unsigned int turns);

    bool blocks_movement() const override;
    bool blocks_ability() override;
    unsigned int absorb_damage(unsigned int damage) override;
    void end_turn(Robot& robot) override;
    void merge(const Status& other) override;
    bool is_finished() const override;
};

#endif
