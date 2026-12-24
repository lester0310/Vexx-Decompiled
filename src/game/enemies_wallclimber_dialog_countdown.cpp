// Vexx (GJXP51): enemies_wallclimber_dialog_countdown
// 11 of 42 functions written. The others are empty stubs.
//
// INFERRED: a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset of a field, the number of a virtual
// function or the position of an argument. The types come from how the code uses the values.

struct Data_lbl_8031ECF4;
struct Argument0_fn_801E968C;
struct Enemy;
struct Enemy88;

struct Argument0_fn_801E968C {
    int field0;
};

struct Enemy88 {
    char unknown0[44];
    int field44;
};

struct Data_lbl_8031ECF4 {
    float field0;
    float field4;
    float field8;
};

struct Enemy {
    char unknown0[88];
    Enemy88* field88;
    char unknown92[540];
    int field632;
    char unknown636[4];
    float field640;
    char unknown644[12];
    float field656;
    int field660;
    char unknown664[72];
    int field736;
};

extern "C" {
extern Data_lbl_8031ECF4 lbl_8031ECF4;
extern int lbl_8031ED04;
void sym_CWallClimber_SetCollision(Argument0_fn_801E968C*, int);
int fn_801E87E0(Argument0_fn_801E968C*, int, int, int);
void fn_801E92B8(int, int);
int fn_801E9984(int, int);
void fn_801EB87C(int, int);
int x_strstr__FPCcT0(int, const char*);
}



extern "C" {
void SlideIn__17CDialogBackground(Enemy* self) {
    self->field660 = 1;
    self->field640 = 1e+30f;
}

void fn_801E6E48(Enemy* self) {
    self->field640 = 0.0f;
}

void fn_801E6E58() {
    // not written yet
}

void fn_801E6F30() {
    // not written yet
}

void fn_801E7350() {
    // not written yet
}

void sym_CCountdownDisplay_BuildText() {
    // not written yet
}

void fn_801E7924() {
    // not written yet
}

void fn_801E7D68() {
    // not written yet
}

void fn_801E7E7C() {
    // not written yet
}

void fn_801E7FF4() {
    // not written yet
}

void fn_801E80F0(Enemy* self) {
    Enemy88* value18 = self->field88;
    int value20 = value18->field44;
    int value24 = x_strstr__FPCcT0(value20, "inside_ghost_ship");
    self->field736 = (value24 == 0) ? 0 : 1;
}

void fn_801E8140() {
    // not written yet
}

void sym_CCountdownDisplay_Render() {
    // not written yet
}

void fn_801E8308() {
    // not written yet
}

void fn_801E83B8() {
    // not written yet
}

void fn_801E8468() {
    // not written yet
}

void fn_801E84C0() {
    // not written yet
}

void fn_801E855C() {
    // not written yet
}

void fn_801E8638() {
    // not written yet
}

void fn_801E86C4(Enemy* self, float number1) {
    self->field656 = number1;
}

void fn_801E86CC(Enemy* self, int argument1) {
    self->field632 = argument1;
}

void sym_CWallClimber_SetCollision(Argument0_fn_801E968C*, int) {
    // not written yet
}

int fn_801E87E0(Argument0_fn_801E968C*, int, int, int) {
    // not written yet
    return 0;
}

void fn_801E894C() {
    // not written yet
}

void fn_801E8C94() {
    // not written yet
}

void fn_801E92B8(int argument0, int argument1) {
    if (argument1 != 65535) {
        return;
    }
    if (argument0 == 0) {
        return;
    }
    lbl_8031ECF4.field0 = 0.0f;
    lbl_8031ECF4.field4 = 1.0f;
    lbl_8031ECF4.field8 = 0.0f;
}

void sym_CWallClimber_Normal() {
    // not written yet
}

void sym_CWallClimber_FaceNormal() {
    // not written yet
}

void sym_CWallClimber_Position() {
    // not written yet
}

void fn_801E94B4() {
    // not written yet
}

int fn_801E968C(Argument0_fn_801E968C* argument0, int argument1) {
    argument0->field0 = 0;
    if (fn_801E87E0(argument0, argument1, 0, 0) != 0) {
        argument0->field0 = 1;
        sym_CWallClimber_SetCollision(argument0, argument1);
    }
    return argument0->field0;
}

void fn_801E96EC() {
    fn_801E92B8(1, 65535);
}

void fn_801E9718() {
    // not written yet
}

int fn_801E9984(int, int) {
    // not written yet
    return 0;
}

void fn_801E9B04() {
    // not written yet
}

void fn_801E9E6C() {
    // not written yet
}

void fn_801EA1A4() {
    // not written yet
}

void fn_801EAE7C() {
    // not written yet
}

void fn_801EB168() {
    // not written yet
}

void fn_801EB87C(int argument0, int argument1) {
    if (argument1 != 65535) {
        return;
    }
    if (argument0 == 0) {
        return;
    }
    lbl_8031ED04 = 0;
}

int fn_801EB8A4(int argument0) {
    int value40r30 = 0;
    if (fn_801E9984(argument0, 0) != 0) {
        value40r30 = 0;
        if (fn_801E9984(argument0, 1) != 0) {
            value40r30 = 1;
        }
    }
    return value40r30;
}

void fn_801EB8FC() {
    fn_801EB87C(1, 65535);
}
}
