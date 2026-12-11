#ifndef SHIELD_HPP
#define SHIELD_HPP

#include "status.hpp"

class Shield : public Status {
private:
    unsigned int protection_;

public:
    StatusType get_type() const override;
    Status* clone() const override;
    Shield(unsigned int protection);

    bool blocks_movement() const override;
    bool blocks_ability() override;
    unsigned int absorb_damage(unsigned int damage) override;
    void end_turn(Robot& robot) override;
    void merge(const Status& other) override;
    bool is_finished() const override;
};

#endif
