#ifndef RANDOM_HPP
#define RANDOM_HPP

#include <cstdlib>

inline unsigned int random_seed = 0;
inline unsigned long long random_calls = 0;

inline void seed_random(unsigned int seed) {
    std::srand(seed);
    random_seed = seed;
    random_calls = 0;
}

inline int next_random() {
    random_calls++;
    return std::rand();
}

#endif
