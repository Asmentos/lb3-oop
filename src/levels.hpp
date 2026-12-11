#ifndef LEVELS_HPP
#define LEVELS_HPP

#include <string>
#include <vector>

using Map = std::vector<std::string>;

class FixedLevels {
private:
    std::vector<Map> maps_;
public:
    explicit FixedLevels(const std::string& data);
    bool has_level(unsigned int level) const;
    Map get(unsigned int level) const;
    unsigned int frequency(unsigned int level) const;
};

class EndlessLevels {
public:
    bool has_level(unsigned int level) const;
    Map get(unsigned int level) const;
    unsigned int frequency(unsigned int level) const;
};

template<unsigned int Count>
class RandomLevels : public EndlessLevels {
public:
    bool has_level(unsigned int level) const {
        return level <= Count;
    }
};

#endif
