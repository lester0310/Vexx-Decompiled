// Vexx (GJXP51): enemies_cghost
// 1 of 28 functions written. The others are empty stubs.
//
// INFERRED: a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset of a field, the number of a virtual
// function or the position of an argument. The types come from how the code uses the values.

struct Enemy;
struct Enemy324;

struct Enemy324 {
    int field0;
};

struct Enemy {
    char unknown0[324];
    Enemy324* field324;
    char unknown328[615];
    unsigned char field943;
    int HasNo324() const;
    int Get324_0() const;
};

extern "C" {

}

inline int Enemy::HasNo324() const { return field324 == 0; }
inline int Enemy::Get324_0() const { return HasNo324() ? 0 : field324->field0; }

extern "C" {
void fn_801C9414() {
    // not written yet
}

void fn_801C9754() {
    // not written yet
}

void fn_801C9A50() {
    // not written yet
}

int fn_801C9B84(Enemy* self) {
    int value78r10 = 0;
    if (self->field943 != 0) {
        value78r10 = (self->Get324_0() != 8) && (self->Get324_0() != 9) && (self->Get324_0() != 10) && (self->Get324_0() != 11);
    }
    return value78r10;
}

void fn_801C9C04() {
    // not written yet
}

void fn_801C9D88() {
    // not written yet
}

void fn_801C9EF0() {
    // not written yet
}

void fn_801CA1F4() {
    // not written yet
}

void fn_801CA6A8() {
    // not written yet
}

void fn_801CA790() {
    // not written yet
}

void fn_801CA868() {
    // not written yet
}

void fn_801CA94C() {
    // not written yet
}

void fn_801CAAA4() {
    // not written yet
}

void fn_801CAC00() {
    // not written yet
}

void fn_801CAE9C() {
    // not written yet
}

void fn_801CB194() {
    // not written yet
}

void fn_801CB290() {
    // not written yet
}

void fn_801CB394() {
    // not written yet
}

void fn_801CB4E0() {
    // not written yet
}

void fn_801CB6F0() {
    // not written yet
}

void fn_801CB824() {
    // not written yet
}

void fn_801CB964() {
    // not written yet
}

void fn_801CBA50() {
    // not written yet
}

void fn_801CBBD4() {
    // not written yet
}

void fn_801CBDF8() {
    // not written yet
}

void fn_801CBF4C() {
    // not written yet
}

void fn_801CC0F8() {
    // not written yet
}

void fn_801CC2F4() {
    // not written yet
}
}
