// Vexx (GJXP51): enemies_path_navigation
// 19 of 36 functions written. The others are empty stubs.
//
// INFERRED: a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset of a field, the number of a virtual
// function or the position of an argument. The types come from how the code uses the values.

struct Data_lbl_80284514;
struct Data_lbl_8028451C;
struct Data_lbl_80284578;
struct Data_lbl_80284580;
struct Data_lbl_802C2ED8;
struct Argument0_CTestPathFollowerStop;
struct Argument0_fn_801CFA54;
struct Argument1_fn_801D0618;
struct Result_Player__6CLevelCFi;
struct Result_Player__6CLevelCFi_512;
struct Result___nw__FUi;
struct Enemy;
struct Enemy324;

struct Data_lbl_8028451C {
    int field0;
};

struct Data_lbl_80284580 {
    int field0;
};

struct Data_lbl_80284578 {
    int field0;
};

struct Data_lbl_802C2ED8 {
    int field0;
};

struct Data_lbl_80284514 {
    int field0;
};

struct Argument0_fn_801CFA54 {
    int field0;
};

struct Argument0_CTestPathFollowerStop {
    int field0;
};

struct Argument1_fn_801D0618 {
    char unknown0[2220];
    int field2220;
};

struct Enemy324 {
    int field0;
    char unknown4[12];
    float field16;
};

struct Result_Player__6CLevelCFi_512 {
    char unknown0[24];
    float field24;
};

struct Result___nw__FUi {
    char unknown0[608];
    int field608;
    char unknown612[335];
    char field947;
    char unknown948[452];
    float field1400;
    int field1404;
};

struct Result_Player__6CLevelCFi {
    char unknown0[72];
    float field72;
    char unknown76[4];
    float field80;
    char unknown84[428];
    Result_Player__6CLevelCFi_512* field512;
    float Get512_24Of() const;
};

struct EnemyBase {
    char unknown0[88];
    int field88;
    char unknown92[16];
    unsigned char field108;
    char unknown109[75];
    float field184;
    char unknown188[136];
    Enemy324* field324;
    char unknown328[220];
    int field548;
    char unknown552[56];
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
    virtual void Slot76(int);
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
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122(float);
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual int Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual int Slot144(float);
};
struct Enemy : EnemyBase {
    char unknown612[184];
    float field796;
    float field800;
    char unknown804[137];
    char field941;
    char unknown942[370];
    char field1312[4];
    char unknown1316[24];
    char field1340[4];
    char unknown1344[24];
    char field1368[4];
    char unknown1372[28];
    float field1400;
    int field1404;
    int HasNo324() const;
    int Get324_0() const;
    float Get324_16() const;
};

extern "C" {
extern Data_lbl_80284514 lbl_80284514;
extern Data_lbl_8028451C lbl_8028451C;
extern Data_lbl_80284578 lbl_80284578;
extern Data_lbl_80284580 lbl_80284580;
extern Data_lbl_802C2ED8 lbl_802C2ED8;
Result_Player__6CLevelCFi* Player__6CLevelCFi(int, int);
void fn_800CB864(Enemy*, int, int, float);
float fn_800D56A0(Enemy*, float, float);
void fn_801C3840(Result___nw__FUi*, int, int, int);
void fn_801C3A0C(Enemy*);
void fn_801C4A18(Enemy*, float);
void fn_801CB4E0(Enemy*, float);
void fn_801CC948(int, int);
int fn_801CD7E8(Enemy*);
void fn_801CE478(Enemy*, Argument1_fn_801D0618*);
void fn_801CF280(Enemy*);
void fn_801D00A8(void*, int, int, int);
void fn_801D3518(void*, int);
void fn_8020D0B0(int, int);
float x_MinAngleDiff__Fff(float, float);
}

inline float Result_Player__6CLevelCFi::Get512_24Of() const { return field512 ? field512->field24 : 0.0f; }
inline int Enemy::HasNo324() const { return field324 == 0; }
inline int Enemy::Get324_0() const { return HasNo324() ? 0 : field324->field0; }
inline float Enemy::Get324_16() const { return HasNo324() ? 0.0f : field324->field16; }

extern "C" {
void fn_801CF960(Enemy* self) {
    fn_801D3518(&self->field1312, 0);
    fn_801D3518(&self->field1368, 0);
    fn_801D3518(&self->field1340, 0);
}

void fn_801CF9AC() {
    // not written yet
}

void fn_801CFA1C() {
    fn_801CC948(1, 65535);
}

int sym_CTestPathFollower_Stop(Argument0_CTestPathFollowerStop* argument0) {
    argument0->field0 = 0;
    return reinterpret_cast<int>(argument0);
}

void fn_801CFA54(Argument0_fn_801CFA54* argument0, int argument1) {
    if (argument0->field0 != 0) {
        fn_8020D0B0(argument0->field0, 3);
    }
    if ((argument1 & 1) != 0) {
        operator delete(argument0);
    }
}

void fn_801CFAA4() {
    // not written yet
}

void fn_801CFB68() {
    // not written yet
}

void fn_801CFCC0() {
    // not written yet
}

void fn_801CFDD4(Enemy* self, float number1) {
    float value74f1;
    if (fn_801CD7E8(self) != 0) {
        int value2c = self->field88;
        Result_Player__6CLevelCFi* value34 = Player__6CLevelCFi(value2c, 0);
        float value38 = value34->field72;
        int value40 = self->field88;
        Result_Player__6CLevelCFi* value44 = Player__6CLevelCFi(value40, 0);
        float value48 = value44->field80;
        float value54 = fn_800D56A0(self, value38, value48);
        float value58 = self->field184;
        float value5c = x_MinAngleDiff__Fff(value54, value58);
        value74f1 = value5c;
        if (value5c < 0.0f) {
            value74f1 = -value5c;
        }
        if (value74f1 < self->field1400) {
            self->Slot122(number1);
            self->field1404 = self->Slot144(1.0f);
        } else {
            self->field1404 = 0;
        }
        fn_801C4A18(self, number1);
    }
}

void fn_801CFEC8() {
    // not written yet
}

void fn_801D0048(int argument0, int argument1, int argument2) {
    fn_801D00A8(operator new(1400), argument0, argument1, argument2);
}

int fn_801D0090() {
    return reinterpret_cast<int>(&lbl_8028451C);
}

int fn_801D009C() {
    return reinterpret_cast<int>(&lbl_80284514);
}

void fn_801D00A8(void*, int, int, int) {
    // not written yet
}

void fn_801D00EC() {
    // not written yet
}

void fn_801D011C() {
    // not written yet
}

void fn_801D0184(int argument0, float number1) {
    if (fn_801CD7E8(reinterpret_cast<Enemy*>(argument0)) != 0) {
        fn_801C4A18(reinterpret_cast<Enemy*>(argument0), number1);
    }
}

void fn_801D01D0(Enemy* self, float number1) {
    int value1c = self->field88;
    Result_Player__6CLevelCFi* value24 = Player__6CLevelCFi(value1c, 0);
    if (value24->Get512_24Of() < 0.0001f) {
        fn_801CB4E0(self, number1);
    } else {
        self->Slot76(1);
    }
}

void fn_801D0268(Enemy* self) {
    self->field548 = self->field548 | 8;
    fn_801CF280(self);
}

int fn_801D0298() {
    return reinterpret_cast<int>(&lbl_80284580);
}

int fn_801D02A4() {
    return reinterpret_cast<int>(&lbl_80284578);
}

void fn_801D02B0() {
    // not written yet
}

int fn_801D02E0(int argument0, int argument1, int argument2) {
    Result___nw__FUi* value20 = static_cast<Result___nw__FUi*>(operator new(1408));
    fn_801C3840(value20, argument0, argument1, argument2);
    value20->field608 = reinterpret_cast<int>(&lbl_802C2ED8);
    value20->field1404 = 0;
    value20->field1400 = 0.0f;
    value20->field947 = 1;
    return reinterpret_cast<int>(value20);
}

void fn_801D0358(Enemy* self) {
    fn_801C3A0C(self);
    self->field1400 = self->field1400 * 0.5f;
}

void fn_801D0398() {
    // not written yet
}

void fn_801D0400() {
    // not written yet
}

void fn_801D0488(Enemy* self, float number1) {
    int value1c = self->field88;
    Result_Player__6CLevelCFi* value24 = Player__6CLevelCFi(value1c, 0);
    if (value24->Get512_24Of() > 0.0001f) {
        self->Slot76(1);
        return;
    }
    if ((self->field1404 == 0) && (self->field108 != 0)) {
        self->Slot76(1);
    } else {
        fn_801CB4E0(self, number1);
    }
}

void fn_801D0538() {
    // not written yet
}

int fn_801D059C(Enemy* self) {
    int value3cr3;
    if (self->field1404 == 0) {
        value3cr3 = 0;
    } else {
        value3cr3 = self->Slot132();
    }
    return value3cr3;
}

void fn_801D05E8(Enemy* self) {
    self->field548 = self->field548 | 8;
    fn_801CF280(self);
}

void fn_801D0618(Enemy* self, Argument1_fn_801D0618* argument1) {
    if (argument1->field2220 == 2) {
        self->field941 = 1;
        fn_800CB864(self, 1, 1, 0.0f);
    } else {
        if (self->Get324_0() == 19) {
            self->field800 = 0.0f;
            self->field796 = 0.0f;
            fn_801CE478(self, argument1);
            self->field800 = 1.0f;
            self->field796 = 1.0f;
        } else {
            if ((self->Get324_0() == 20) && self->Get324_16() > 0.15f) {
                fn_801CE478(self, argument1);
            }
        }
    }
}

void fn_801D0700() {
    // not written yet
}

void fn_801D0B28() {
    // not written yet
}

void fn_801D0D08() {
    // not written yet
}

void fn_801D0F24() {
    // not written yet
}

void fn_801D1068() {
    // not written yet
}
}
