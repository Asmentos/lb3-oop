#ifndef STATUS_HPP
#define STATUS_HPP

enum class StatusType {
    SLOWING,
    OVERLOAD,
    BURNING,
    SHIELD
};

class Robot;

class Status {
public:
    virtual ~Status() = 0;
    virtual StatusType get_type() const = 0;
    virtual Status* clone() const = 0;

    virtual bool blocks_movement() const = 0;
    virtual bool blocks_ability() = 0;
    virtual unsigned int absorb_damage(unsigned int damage) = 0;
    virtual void end_turn(Robot& robot) = 0;

    virtual void merge(const Status& other) = 0;
    virtual bool is_finished() const = 0;
};

#endif
