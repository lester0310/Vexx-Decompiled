// Vexx (GJXP51) - separate copies of inline functions that were first used by the props (prop.cpp)
// Range: 0x80244798 - 0x80244840 (1 functions)

#include "game/shared_inlines.hpp"

extern "C" {
// 0x80244798 (168 bytes)
Matrix __ml__FRC7matrix4RC7matrix4(const Matrix* a, const Matrix* b);
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
Matrix* __amu__7matrix4FRC7matrix4(Matrix* self, const Matrix* other) {
    *self = __ml__FRC7matrix4RC7matrix4(self, other);
    return self;
}
}
