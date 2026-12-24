// Vexx (GJXP51): enemies_brutes_hobbletrod_hulk
// 23 of 45 functions written. The others are empty stubs.
//
// INFERRED: a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset of a field, the number of a virtual
// function or the position of an argument. The types come from how the code uses the values.

struct Data_lbl_80284EE0;
struct Data_lbl_80284EE8;
struct Data_lbl_80284FF4;
struct Data_lbl_80284FFC;
struct Data_lbl_8028511C;
struct Data_lbl_80285124;
struct Data_lbl_802C7168;
struct Result___nw__FUi;
struct Enemy;
struct Enemy324;

struct Enemy324 {
    int field0;
};

struct Data_lbl_8028511C {
    int field0;
};

struct Data_lbl_80284EE8 {
    int field0;
};

struct Data_lbl_80284EE0 {
    int field0;
};

struct Data_lbl_802C7168 {
    int field0;
};

struct Data_lbl_80284FFC {
    int field0;
};

struct Data_lbl_80285124 {
    int field0;
};

struct Data_lbl_80284FF4 {
    int field0;
};

struct Result___nw__FUi {
    char unknown0[608];
    int field608;
};

struct EnemyBase {
    char unknown0[88];
    int field88;
    char unknown92[16];
    unsigned char field108;
    char unknown109[215];
    Enemy324* field324;
    char unknown328[280];
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual int Slot76(int);
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual int Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
};
struct Enemy : EnemyBase {
    char unknown612[288];
    float field900;
    char unknown904[40];
    char field944;
    char unknown945[247];
    float field1192;
    char unknown1196[116];
    char field1312[4];
    char unknown1316[52];
    char field1368[4];
    char unknown1372[28];
    float field1400;
    char unknown1404[12];
    int field1416;
    int Get324_0Of() const;
};

extern "C" {
extern Data_lbl_80284EE0 lbl_80284EE0;
extern Data_lbl_80284EE8 lbl_80284EE8;
extern Data_lbl_80284FF4 lbl_80284FF4;
extern Data_lbl_80284FFC lbl_80284FFC;
extern Data_lbl_8028511C lbl_8028511C;
extern Data_lbl_80285124 lbl_80285124;
extern Data_lbl_802C7168 lbl_802C7168;
extern int lbl_8031EC28;
void sym_CActor_SetAnimationMultiplier(Enemy*, int, float);
void sym_CCreature_ExitApproachMode(Enemy*);
int sym_CGeneralAi_CTarget_operator(void*);
int Player__6CLevelCFi(int, int);
void fn_801C3840(Result___nw__FUi*, int, int, int);
void fn_801C3A0C(Enemy*);
void fn_801C693C(Enemy*);
void fn_801CAAA4(Enemy*);
void fn_801CE960();
void fn_801CF914(Enemy*, int);
void fn_801D3518(void*, int);
void fn_801D5494(int, int);
void fn_801D5D28(void*, int, int, int);
void fn_801D68E8(int, int);
}

inline int Enemy::Get324_0Of() const { return field324 ? field324->field0 : 0; }

extern "C" {
void sym_CHobbleTrod_EnterApproachMode(Enemy* self) {
    int value18 = self->field88;
    fn_801CF914(self, Player__6CLevelCFi(value18, 0));
    self->field1416 = 0;
}

void fn_801D5924() {
    // not written yet
}

void fn_801D59C0() {
    fn_801D5494(1, 65535);
}

void fn_801D59EC() {
    // not written yet
}

void fn_801D5BAC() {
    // not written yet
}

void fn_801D5CC8(int argument0, int argument1, int argument2) {
    fn_801D5D28(operator new(1408), argument0, argument1, argument2);
}

int fn_801D5D10() {
    return reinterpret_cast<int>(&lbl_80284EE8);
}

int fn_801D5D1C() {
    return reinterpret_cast<int>(&lbl_80284EE0);
}

void fn_801D5D28(void*, int, int, int) {
    // not written yet
}

void fn_801D5D70() {
    // not written yet
}

void fn_801D5DA0() {
    // not written yet
}

void fn_801D5DE0() {
    // not written yet
}

void fn_801D5E70() {
    // not written yet
}

int fn_801D5ED8() {
    return 0;
}

void fn_801D5EE0() {
    // not written yet
}

void fn_801D5F80(Enemy* self) {
    self->field1400 = 0.1f;
    fn_801CAAA4(self);
}

void sym_CHulk_ExitApproachMode(Enemy* self) {
    self->field1400 = 1.0f;
    sym_CActor_SetAnimationMultiplier(self, 1, 1.0f);
    sym_CCreature_ExitApproachMode(self);
}

void fn_801D5FF8(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot103();
    }
}

void fn_801D603C() {
    // not written yet
}

void fn_801D6128() {
    // not written yet
}

void fn_801D6340() {
    // not written yet
}

void fn_801D6568() {
    // not written yet
}

void fn_801D6710() {
    // not written yet
}

void fn_801D68E8(int argument0, int argument1) {
    if (argument1 != 65535) {
        return;
    }
    if (argument0 == 0) {
        return;
    }
    lbl_8031EC28 = 0;
}

int fn_801D6910() {
    return reinterpret_cast<int>(&lbl_80284FFC);
}

int fn_801D691C() {
    return reinterpret_cast<int>(&lbl_80284FF4);
}

void fn_801D6928() {
    // not written yet
}

int fn_801D6958(int argument0, int argument1, int argument2) {
    Result___nw__FUi* value20 = static_cast<Result___nw__FUi*>(operator new(1400));
    fn_801C3840(value20, argument0, argument1, argument2);
    value20->field608 = reinterpret_cast<int>(&lbl_802C7168);
    return reinterpret_cast<int>(value20);
}

void fn_801D69B4(Enemy* self) {
    fn_801C3A0C(self);
    self->field944 = 1;
    self->field1192 = -1.0f;
}

void fn_801D69F4() {
    // not written yet
}

void fn_801D6A5C(Enemy* self) {
    if (self->Get324_0Of() != 5) {
        fn_801C693C(self);
    }
}

void fn_801D6A98() {
    // not written yet
}

int fn_801D6B38(Enemy* self) {
    int value80r3;
    if (sym_CGeneralAi_CTarget_operator(&self->field1312) == 0) {
        value80r3 = self->Slot100();
    } else {
        if (self->Get324_0Of() != 4) {
            value80r3 = self->Slot76(4);
        } else {
            value80r3 = 0;
        }
    }
    return value80r3;
}

void fn_801D6BCC(Enemy* self) {
    self->Slot76(1);
}

void fn_801D6C04() {
    // not written yet
}

void fn_801D6C3C(Enemy* self) {
    int value18 = self->field88;
    fn_801D3518(&self->field1368, Player__6CLevelCFi(value18, 0));
    if (self->field108 != 0) {
        self->Slot76(4);
    }
}

void fn_801D6CA8(Enemy* self) {
    fn_801CE960();
    self->field900 = 1.0f;
}

void fn_801D6CE0() {
}

void fn_801D6CE4() {
    // not written yet
}

void fn_801D6DAC() {
    fn_801D68E8(1, 65535);
}

void fn_801D6DD8() {
    // not written yet
}

int fn_801D6ED8() {
    return reinterpret_cast<int>(&lbl_80285124);
}

int fn_801D6EE4() {
    return reinterpret_cast<int>(&lbl_8028511C);
}

void fn_801D6EF0() {
    // not written yet
}

void fn_801D6F20() {
    // not written yet
}
}
