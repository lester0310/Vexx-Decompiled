#include "x_random.hpp"
#ifndef TARGET_GC
#include <cmath>
#endif
float x_frand(float lower, float upper)
{
    s_LastRand = s_LastRand * 0x7ff8a3edu + 0x2aa01d31u;
    int value = static_cast<int>(s_LastRand);
    if (value < 0) value = static_cast<int>(0u - s_LastRand);
    float fraction = static_cast<float>(value) * (1.0f / 2147483648.0f);
    float difference = upper - lower;
#ifdef TARGET_GC
    return fraction * difference + lower;
#else
    return std::fma(fraction, difference, lower);
#endif
}
