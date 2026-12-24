// Vexx (GJXP51): enemies_cflymbee
// 60 of 89 functions written. The others are empty stubs.
//
// INFERRED: a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset of a field, the number of a virtual
// function or the position of an argument. The types come from how the code uses the values.

struct Data_lbl_802846BC;
struct Data_lbl_802846F8;
struct Data_lbl_802848F8;
struct Data_lbl_80284900;
struct Data_lbl_80284960;
struct Data_lbl_80284968;
struct Data_lbl_802C3C28;
struct Argument0_fn_801D3410;
struct Result___nw__FUi;
struct Result___nw__FUi_In1400;
struct Result___nw__FUi_In1412;
struct Enemy;
struct Enemy324;

struct Result___nw__FUi_In1400 {
    float field0;
    float field4;
    float field8;
    void DoResult___nw__FUi_In14000();
};

struct Result___nw__FUi_In1412 {
    float field0;
    float field4;
    float field8;
    void DoResult___nw__FUi_In14120();
};

struct Data_lbl_80284960 {
    int field0;
};

struct Data_lbl_802848F8 {
    int field0;
};

struct Data_lbl_80284900 {
    int field0;
};

struct Data_lbl_802846BC {
    int field0;
};

struct Data_lbl_802846F8 {
    int field0;
};

struct Data_lbl_802C3C28 {
    int field0;
};

struct Data_lbl_80284968 {
    int field0;
};

struct Enemy324 {
    int field0;
    int field4;
};

struct Argument0_fn_801D3410 {
    int field0;
    char field4[4];
};

struct Result___nw__FUi {
    char unknown0[608];
    int field608;
    char unknown612[788];
    Result___nw__FUi_In1400 field1400;
    Result___nw__FUi_In1412 field1412;
};

struct EnemyBase {
    char unknown0[52];
    int field52;
    char unknown56[12];
    int field68;
    char unknown72[36];
    unsigned char field108;
    char unknown109[215];
    Enemy324* field324;
    char unknown328[212];
    int field540;
    int field544;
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
    virtual void Slot117(float);
};
struct Enemy : EnemyBase {
    char unknown612[184];
    float field796;
    float field800;
    char unknown804[96];
    float field900;
    char unknown904[39];
    char field943;
    char field944;
    char unknown945[247];
    float field1192;
    char unknown1196[204];
    int field1400;
    float field1404;
    int field1408;
    int field1412;
    char unknown1416[12];
    float field1428;
    int Get324_0Of() const;
    int Get324_4Of() const;
};

extern "C" {
extern Data_lbl_802846BC lbl_802846BC;
extern Data_lbl_802846F8 lbl_802846F8;
extern Data_lbl_802848F8 lbl_802848F8;
extern Data_lbl_80284900 lbl_80284900;
extern Data_lbl_80284960 lbl_80284960;
extern Data_lbl_80284968 lbl_80284968;
extern Data_lbl_802C3C28 lbl_802C3C28;
extern int lbl_8031EBD8;
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(Enemy*, int);
void sym_CCreature_SetMode(Enemy*, int);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(Enemy*, int);
void SetRendered__6CActorFi(Enemy*, int);
void UseGroundInfo__6CActorFi(Enemy*, int);
void __t8safe_ptr1Z6CActor(void*);
int fn_800D3F30();
void fn_801C3840(Result___nw__FUi*, int, int, int);
void fn_801C3A0C(Enemy*);
int fn_801C5C48(Enemy*);
int fn_801C6828(Enemy*);
void fn_801CAAA4(Enemy*);
void fn_801CB964(Enemy*);
float fn_801CE144(Enemy*);
void fn_801CEA2C();
void fn_801CEA30();
void fn_801CEA34(Enemy*);
void fn_801CED88(Enemy*);
void fn_801CF960(Enemy*);
void fn_801D0B28(int);
void fn_801D0D08(int, float);
void fn_801D0F24(int);
void fn_801D1068(int);
void fn_801D11C0(Enemy*);
void fn_801D12C8(int, int);
void fn_801D1884(Enemy*);
void fn_801D18EC(Enemy*);
void fn_801D1934(Enemy*);
void fn_801D1948(Enemy*);
void fn_801D1988(Enemy*);
void fn_801D19D0(Enemy*);
void fn_801D1A10(Enemy*);
void fn_801D1A1C(Enemy*);
void fn_801D1A78(int);
void fn_801D1A98();
void fn_801D2A14(int, int);
void fn_801D2BA0(void*, int, int, int);
void fn_801D2EC0(void*, int, int, int);
void fn_801D319C(int);
void link__t8safe_ptr1Z6CActorP6CActor(void*, int);
}

inline void Result___nw__FUi_In1400::DoResult___nw__FUi_In14000() {
    (this)->field0 = 0.0f;
    (this)->field4 = 0.0f;
    (this)->field8 = 0.0f;
}
inline int Enemy::Get324_0Of() const { return field324 ? field324->field0 : 0; }
inline int Enemy::Get324_4Of() const { return field324 ? field324->field4 : 0; }
inline void Result___nw__FUi_In1412::DoResult___nw__FUi_In14120() {
    (this)->field0 = 0.0f;
    (this)->field4 = 0.0f;
    (this)->field8 = 0.0f;
}

extern "C" {
void fn_801D11C0(Enemy*) {
    // not written yet
}

void fn_801D12C8(int argument0, int argument1) {
    if (argument1 != 65535) {
        return;
    }
    if (argument0 == 0) {
        return;
    }
    lbl_8031EBD8 = 0;
}

int fn_801D12F0() {
    return reinterpret_cast<int>(&lbl_802846F8);
}

int fn_801D12FC() {
    return reinterpret_cast<int>(&lbl_802846BC);
}

void fn_801D1308(int argument0) {
    fn_801D0B28(argument0);
}

void fn_801D1328(int argument0, float number1) {
    fn_801D0D08(argument0, number1);
}

void fn_801D1348(int argument0) {
    fn_801D0F24(argument0);
}

void fn_801D1368(Enemy* self) {
    fn_801D1884(self);
}

void fn_801D1388(Enemy* self) {
    fn_801D18EC(self);
}

void fn_801D13A8(Enemy* self) {
    fn_801D1934(self);
}

void fn_801D13C8(Enemy* self) {
    fn_801D1948(self);
}

void fn_801D13E8(Enemy* self) {
    fn_801D1988(self);
}

void fn_801D1408(Enemy* self) {
    fn_801D19D0(self);
}

void fn_801D1428(Enemy* self) {
    fn_801D1A10(self);
}

void fn_801D1448(int argument0) {
    fn_801D1068(argument0);
}

void fn_801D1468(Enemy* self) {
    fn_801D1A1C(self);
}

void fn_801D1488(int argument0) {
    fn_801D1A78(argument0);
}

void fn_801D14A8(Enemy* self) {
    fn_801D11C0(self);
}

void fn_801D14C8() {
    fn_801D1A98();
}

void fn_801D14E8() {
    // not written yet
}

void fn_801D1518(Enemy* self) {
    fn_801C3A0C(self);
    self->Slot117(0.0f);
    self->Slot76(1);
    fn_801CF960(self);
    self->field1192 = -1.0f;
    self->field944 = 1;
    self->field900 = 2.0f;
    self->field68 = self->field68 | 4096;
    SetRendered__6CActorFi(self, 0);
    UseGroundInfo__6CActorFi(self, 1);
}

void fn_801D15CC() {
    // not written yet
}

void fn_801D1640() {
    // not written yet
}

int fn_801D16A8(int argument0, int argument1, int argument2) {
    Result___nw__FUi* value20 = static_cast<Result___nw__FUi*>(operator new(1424));
    fn_801C3840(value20, argument0, argument1, argument2);
    value20->field608 = reinterpret_cast<int>(&lbl_802C3C28);
    value20->field1400.DoResult___nw__FUi_In14000();
    value20->field1412.DoResult___nw__FUi_In14120();
    return reinterpret_cast<int>(value20);
}

void fn_801D172C() {
}

int fn_801D1730() {
    return 1;
}

void fn_801D1738() {
    // not written yet
}

void fn_801D178C() {
    // not written yet
}

void fn_801D17F4(Enemy* self) {
    self->field548 = self->field548 & -9;
}

void fn_801D1804(Enemy* self) {
    self->field548 = self->field548 | 8;
}

void fn_801D1814(Enemy* self) {
    self->Slot76(1);
}

void fn_801D184C(Enemy* self) {
    fn_801CEA34(self);
    self->field1192 = -1.0f;
}

void fn_801D1884(Enemy* self) {
    fn_801CF960(self);
    self->Slot116();
    SetRendered__6CActorFi(self, 1);
    self->field800 = 1.5f;
    self->field796 = 0.01f;
}

void fn_801D18EC(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot76(21);
    }
}

void fn_801D1934(Enemy* self) {
    self->field800 = 1.0f;
    self->field796 = 1.0f;
}

void fn_801D1948(Enemy* self) {
    self->field540 = self->field540 | 8;
    self->field544 = self->field544 & -9;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 512);
}

void fn_801D1988(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot76(22);
    }
}

void fn_801D19D0(Enemy* self) {
    self->field540 = self->field540 & -9;
    self->field544 = self->field544 | 8;
    RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 512);
}

void fn_801D1A10(Enemy* self) {
    self->field943 = 0;
}

void fn_801D1A1C(Enemy* self) {
    self->Slot117(0.0f);
    SetRendered__6CActorFi(self, 0);
    self->field943 = 1;
}

void fn_801D1A78(int argument0) {
    fn_801CF960(reinterpret_cast<Enemy*>(argument0));
}

void fn_801D1A98() {
}

void fn_801D1A9C(Enemy* self) {
    fn_801CB964(self);
    self->field548 = self->field548 & -9;
    self->field544 = self->field544 | 8;
    self->field52 = self->field52 | 1;
    SetRendered__6CActorFi(self, 1);
}

void fn_801D1AF8(Enemy* self) {
    fn_801CED88(self);
    self->Slot117(0.0f);
    self->field544 = self->field544 & -9;
    SetRendered__6CActorFi(self, 0);
}

void fn_801D1B5C() {
    fn_801D12C8(1, 65535);
}

void fn_801D1B88() {
    // not written yet
}

void fn_801D1E0C() {
    // not written yet
}

void fn_801D1F68() {
    // not written yet
}

void fn_801D2198() {
    // not written yet
}

void fn_801D2384() {
    // not written yet
}

void fn_801D2428() {
    // not written yet
}

void fn_801D259C() {
    // not written yet
}

void fn_801D2A14(int, int) {
    // not written yet
}

void fn_801D2A70(int argument0, int argument1, int argument2) {
    fn_801D2BA0(operator new(1416), argument0, argument1, argument2);
}

int fn_801D2AB8() {
    return 0;
}

void fn_801D2AC0(int argument0, int argument1, int argument2) {
    fn_801D2EC0(operator new(1432), argument0, argument1, argument2);
}

void fn_801D2B08() {
    // not written yet
}

void fn_801D2B48() {
    // not written yet
}

int fn_801D2B88() {
    return reinterpret_cast<int>(&lbl_80284900);
}

int fn_801D2B94() {
    return reinterpret_cast<int>(&lbl_802848F8);
}

void fn_801D2BA0(void*, int, int, int) {
    // not written yet
}

void fn_801D2BF8() {
    // not written yet
}

void fn_801D2C28(Enemy* self) {
    fn_801C3A0C(self);
    self->field943 = 0;
}

void fn_801D2C5C() {
    // not written yet
}

void fn_801D2CD0() {
    // not written yet
}

int fn_801D2D38() {
    return 0;
}

int fn_801D2D40(Enemy* self) {
    int value24r0 = 0;
    if (self->field324 != 0) {
        value24r0 = self->field324->field0;
    }
    int value38r3 = 0;
    if (value24r0 != 7) {
        value38r3 = fn_801C5C48(self);
    }
    return value38r3;
}

void fn_801D2D88() {
}

void fn_801D2D8C(Enemy* self, int argument1) {
    if (argument1 != 0) {
        if (argument1 == 7) {
            int value1c = self->field1400;
            self->field1400 = value1c + 1;
        } else {
            self->field1400 = 0;
        }
    }
    sym_CCreature_SetMode(self, argument1);
}

void fn_801D2DD4(Enemy* self) {
    if (self->Get324_4Of() == 7) {
        self->field1404 = 0.0f;
    }
    fn_801CAAA4(self);
}

void sym_CFlymbee_ExitApproachMode() {
    // not written yet
}

void fn_801D2E4C(Enemy* self) {
    fn_801CEA30();
    self->field1412 = 0;
}

void fn_801D2E80(Enemy* self) {
    self->field1408 = 0;
    fn_801CEA2C();
}

int fn_801D2EA8() {
    return reinterpret_cast<int>(&lbl_80284968);
}

int fn_801D2EB4() {
    return reinterpret_cast<int>(&lbl_80284960);
}

void fn_801D2EC0(void*, int, int, int) {
    // not written yet
}

void fn_801D2F34() {
    // not written yet
}

void fn_801D2F64(Enemy* self) {
    fn_801C3A0C(self);
    self->field943 = 0;
}

void fn_801D2F98() {
    // not written yet
}

void fn_801D3034() {
    // not written yet
}

void fn_801D309C() {
    // not written yet
}

int fn_801D30DC(int argument0, int argument1, int argument2) {
    int value24r3;
    if (argument2 != 8) {
        value24r3 = fn_800D3F30();
    } else {
        fn_801D319C(argument0);
        value24r3 = 0;
    }
    return value24r3;
}

int fn_801D3110(Enemy* self) {
    int value24r0 = 0;
    if (self->field324 != 0) {
        value24r0 = self->field324->field0;
    }
    int value38r3 = 1;
    if (value24r0 != 5) {
        value38r3 = fn_801C6828(self);
    }
    return value38r3;
}

float fn_801D3158(Enemy* self) {
    float value34f1;
    if (self->Get324_0Of() != 5) {
        value34f1 = fn_801CE144(self);
    } else {
        value34f1 = self->field1428;
    }
    return value34f1;
}

void fn_801D319C(int) {
    // not written yet
}

void fn_801D325C() {
    fn_801D2A14(1, 65535);
}

void fn_801D3288() {
    // not written yet
}

int fn_801D3410(Argument0_fn_801D3410* argument0) {
    __t8safe_ptr1Z6CActor(&argument0->field4);
    argument0->field0 = 0;
    link__t8safe_ptr1Z6CActorP6CActor(&argument0->field4, 0);
    return reinterpret_cast<int>(argument0);
}

void fn_801D345C() {
    // not written yet
}
}
