// Vexx (GJXP51) - Dolphin SDK: the inline square roots of the C library's math.h
//
// CodeWarrior writes the constants of an inline function in every file that includes it, whether the file calls it or
// not. Retail has the four numbers 0.5, 3, 0.5, 3 at the start of the constants of each SDK file that uses this header
// (lights, fog, matrices, reverb, video). No code of the game calls the two functions: the bodies are the usual form
// of this library function (an estimate and three steps of Newton's method), not recovered from retail code.

#ifndef GAME_SDK_MATH_HPP
#define GAME_SDK_MATH_HPP

extern inline float sqrtf(float value) {
    static const double _half = 0.5;
    static const double _three = 3.0;
    volatile float result;
    if (value > 0.0f) {
        double guess = __frsqrte((double)value); // 1 / square root, to 5 bits
        guess = _half * guess * (_three - guess * guess * value);
        guess = _half * guess * (_three - guess * guess * value);
        guess = _half * guess * (_three - guess * guess * value);
        result = (float)(value * guess);
        return result;
    }
    return value;
}

extern inline double sqrt(double value) {
    static const double _half = 0.5;
    static const double _three = 3.0;
    if (value > 0.0) {
        double guess = __frsqrte(value);
        guess = _half * guess * (_three - guess * guess * value);
        guess = _half * guess * (_three - guess * guess * value);
        guess = _half * guess * (_three - guess * guess * value);
        return value * guess;
    }
    return value;
}

#endif
