// Vexx (GJXP51) - separate copies of inline functions that were first used by the props (prop.cpp)
// Range: 0x80244798 - 0x80244840 (1 functions)

#include "game/shared_inlines.hpp"

extern "C" {
// 0x80244798 (168 bytes)
Matrix fn_802213BC(const Matrix* a, const Matrix* b);
Matrix* __ml__FRC7matrix4RC7matrix4(Matrix* self, const Matrix* other) {
    *self = fn_802213BC(self, other);
    return self;
}
}
