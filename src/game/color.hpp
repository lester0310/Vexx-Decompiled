#ifndef GAME_COLOR_HPP
#define GAME_COLOR_HPP
// A color of 4 bytes. In a header of its own, because GCC would write out its inline functions with a class that has #pragma implementation.
#pragma interface

struct color {
    unsigned char r, g, b, a;

    color() {}
    color(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
        a = alpha;
        r = red;
        g = green;
        b = blue;
    }
    // From a number of a level file: red is the lowest byte
    static color FromNumber(unsigned int number) {
        int alpha = number >> 24;
        int blue = (number >> 16) & 255;
        int green = (number >> 8) & 255;
        int red = number & 255;
        color result;
        result.a = alpha;
        result.b = blue;
        result.g = green;
        result.r = red;
        return result;
    }
};

#endif
