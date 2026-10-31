#include "x_random.hpp"
#ifndef TARGET_GC
#include <stdexcept>
#endif
static inline int next_random()
{
    s_LastRand = s_LastRand * 0x7ff8a3edu + 0x2aa01d31u;
    int value = static_cast<int>(s_LastRand);
    if (value < 0) value = static_cast<int>(0u - s_LastRand);
    return value;
}
extern "C" void x_srand(unsigned int seed) { s_LastRand = seed; }
int x_rand() { return next_random(); }
int x_rand2(int lower, int upper)
{
    int value = next_random();
    unsigned int span_bits = static_cast<unsigned int>(upper) - static_cast<unsigned int>(lower) + 1u;
    int span = static_cast<int>(span_bits);
#ifndef TARGET_GC
    if (upper < lower || span <= 0) throw std::invalid_argument("invalid random integer range");
#endif
    return static_cast<int>(static_cast<unsigned int>(value % span) + static_cast<unsigned int>(lower));
}
