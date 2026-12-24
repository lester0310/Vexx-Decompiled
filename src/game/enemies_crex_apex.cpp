// Vexx (GJXP51): enemies_crex_apex
// 50 of 80 functions written. The others are empty stubs.
//
// INFERRED: a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset of a field, the number of a virtual
// function or the position of an argument. The types come from how the code uses the values.

struct Data_lbl_80285728;
struct Data_lbl_80285730;
struct Data_lbl_80285794;
struct Data_lbl_8028579C;
struct Data_lbl_802857C0;
struct Data_lbl_802857F4;
struct Argument0_fn_801DBF2C;
struct Result_Player__6CLevelCFi;
struct Enemy;
struct Enemy324;

struct Enemy324 {
    int field0;
};

struct Data_lbl_802857F4 {
    int field0;
};

struct Data_lbl_80285728 {
    int field0;
};

struct Data_lbl_80285794 {
    int field0;
};

struct Data_lbl_8028579C {
    int field0;
};

struct Data_lbl_802857C0 {
    int field0;
};

struct Data_lbl_80285730 {
    int field0;
};

struct Argument0_fn_801DBF2C {
    char unknown0[88];
    int field88;
    char unknown92[1276];
    char field1368[4];
};

struct Result_Player__6CLevelCFi {
    char unknown0[72];
    float field72;
    char unknown76[4];
    float field80;
    char unknown84[2136];
    int field2220;
};

struct EnemyBase {
    char unknown0[52];
    int field52;
    char unknown56[16];
    float field72;
    char unknown76[4];
    float field80;
    char unknown84[4];
    int field88;
    char unknown92[16];
    unsigned char field108;
    char unknown109[215];
    Enemy324* field324;
    char unknown328[212];
    int field540;
    char unknown544[64];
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
    virtual void Slot118();
    virtual void Slot119();
    virtual int Slot120();
    virtual void Slot121();
    virtual void Slot122(float);
};
struct Enemy : EnemyBase {
    char unknown612[8];
    int field620;
    char unknown624[317];
    char field941;
    char unknown942[1];
    char field943;
    char unknown944[8];
    unsigned char field952;
    char unknown953[343];
    float field1296;
    char unknown1300[40];
    char field1340[4];
    char unknown1344[24];
    char field1368[4];
    int HasNo324() const;
    int Get324_0() const;
    int Get324_0Of() const;
};

extern "C" {
extern Data_lbl_80285728 lbl_80285728;
extern Data_lbl_80285730 lbl_80285730;
extern Data_lbl_80285794 lbl_80285794;
extern Data_lbl_8028579C lbl_8028579C;
extern Data_lbl_802857C0 lbl_802857C0;
extern Data_lbl_802857F4 lbl_802857F4;
extern float lbl_8031EC90;
void sym_CCreature_EnterReturnMode(Enemy*);
Result_Player__6CLevelCFi* Player__6CLevelCFi(int, int);
void SetRendered__6CActorFi(Enemy*, int);
void fn_800CB864(Enemy*, int, int, float);
void fn_801C4A18(Enemy*, float);
void fn_801C7148(Enemy*, float);
int fn_801C80E4(Enemy*, Result_Player__6CLevelCFi*);
int fn_801C9B84(Enemy*);
int fn_801CD7E8(Enemy*);
void fn_801CE038(int, int);
void fn_801CE478(Enemy*, int);
void fn_801CEAF0(Enemy*);
void fn_801CF960(Argument0_fn_801DBF2C*);
void fn_801D3518(void*, Result_Player__6CLevelCFi*);
void fn_801D9D84(int, int);
void fn_801DA548(Enemy*, Result_Player__6CLevelCFi*);
void fn_801DAFBC(Enemy*);
int fn_801DB2D4(Enemy*);
void fn_801DBF2C(Argument0_fn_801DBF2C*);
void fn_801DBF74(Enemy*);
void fn_801DBFBC();
void fn_801DBFC0();
void fn_801DBFC4(Enemy*);
void fn_801DC070();
void fn_801DC074(Enemy*);
void fn_801DC0B0(Enemy*);
int fn_801DC2A0(Enemy*);
void fn_801DC320();
void fn_801DC324(Enemy*);
void fn_801DC404();
void fn_801DC408();
void fn_801DC40C(Enemy*);
void fn_801DC454();
}

inline int Enemy::HasNo324() const { return field324 == 0; }
inline int Enemy::Get324_0() const { return HasNo324() ? 0 : field324->field0; }
inline int Enemy::Get324_0Of() const { return field324 ? field324->field0 : 0; }

extern "C" {
void sym_CRex_EnterReturnMode(Enemy* self) {
    if (self->field952 != 0) {
        self->field952 = 0;
    }
    sym_CCreature_EnterReturnMode(self);
}

void fn_801DA270() {
    // not written yet
}

void fn_801DA364(Enemy* self) {
    fn_801CEAF0(self);
    if (self->field108 != 0) {
        self->Slot76(19);
    }
}

void fn_801DA3B8() {
    fn_801D9D84(1, 65535);
}

void fn_801DA3E4() {
    // not written yet
}

void fn_801DA548(Enemy*, Result_Player__6CLevelCFi*) {
    // not written yet
}

void fn_801DA76C() {
    // not written yet
}

void fn_801DA93C() {
    // not written yet
}

void fn_801DAAB0(Enemy* self, float number1) {
    int value90r9;
    if (fn_801CD7E8(self) != 0) {
        if ((self->Get324_0() == 5) || (self->Get324_0() == 12)) {
            fn_801D3518(&self->field1368, 0);
            fn_801D3518(&self->field1340, 0);
        }
        value90r9 = 1;
        if ((self->field620 & 64) == 0) {
            value90r9 = 0;
        }
        if (value90r9 != 0) {
            fn_801C7148(self, number1);
        }
        self->Slot122(number1);
        fn_801C4A18(self, number1);
    }
}

void fn_801DAB94() {
    // not written yet
}

void fn_801DACB4() {
    // not written yet
}

void fn_801DADD0() {
    // not written yet
}

void fn_801DAEE8() {
    // not written yet
}

void fn_801DAFBC(Enemy* self) {
    if (self->field108 != 0) {
        if (fn_801C9B84(self) != 0) {
            self->field943 = 0;
            SetRendered__6CActorFi(self, 0);
        }
        int value40 = self->field88;
        Result_Player__6CLevelCFi* value48 = Player__6CLevelCFi(value40, 0);
        if ((self->field72 - value48->field72) * (self->field72 - value48->field72) + (self->field80 - value48->field80) * (self->field80 - value48->field80) > lbl_8031EC90) {
            if (self->Slot120() == 0) {
                self->Slot76(23);
            } else {
                if (fn_801DC2A0(self) != 0) {
                    self->Slot76(23);
                }
            }
        }
    }
}

void fn_801DB0B8() {
    // not written yet
}

int fn_801DB2D4(Enemy*) {
    // not written yet
    return 0;
}

void fn_801DB414() {
    // not written yet
}

int fn_801DB464() {
    return reinterpret_cast<int>(&lbl_80285730);
}

int fn_801DB470() {
    return reinterpret_cast<int>(&lbl_80285728);
}

void fn_801DB47C() {
    // not written yet
}

void fn_801DB500() {
    // not written yet
}

void fn_801DB530(Enemy* self, float number1) {
    int value30r9 = 1;
    if ((self->field620 & 64) == 0) {
        value30r9 = 0;
    }
    if (value30r9 != 0) {
        fn_801C7148(self, number1);
    }
    self->Slot122(number1);
    fn_801C4A18(self, number1);
}

void fn_801DB5B4() {
    // not written yet
}

void fn_801DB61C(Enemy* self, int argument1) {
    int value18 = self->field88;
    if (Player__6CLevelCFi(value18, 0)->field2220 == 2) {
        self->field941 = 1;
        fn_800CB864(self, 1, 1, 0.0f);
    } else {
        if (self->Get324_0Of() == 5) {
            fn_801CE478(self, argument1);
        }
    }
}

void fn_801DB6AC() {
}

int fn_801DB6B0() {
    return 0;
}

void fn_801DB6B8() {
    // not written yet
}

int fn_801DB794() {
    return reinterpret_cast<int>(&lbl_8028579C);
}

int fn_801DB7A0() {
    return reinterpret_cast<int>(&lbl_80285794);
}

void fn_801DB7AC() {
    // not written yet
}

void fn_801DB7DC() {
    // not written yet
}

void fn_801DB88C() {
    // not written yet
}

void fn_801DB938() {
    // not written yet
}

void fn_801DB9CC() {
}

void fn_801DB9D0(int argument0, int argument1) {
    fn_801CE038(argument0, argument1);
}

void fn_801DB9F0(Enemy* self) {
    int value18 = self->field88;
    fn_801DA548(self, Player__6CLevelCFi(value18, 0));
}

int fn_801DBA30() {
    return reinterpret_cast<int>(&lbl_802857F4);
}

int fn_801DBA3C() {
    return reinterpret_cast<int>(&lbl_802857C0);
}

void fn_801DBA48(int argument0) {
    fn_801DBF2C(reinterpret_cast<Argument0_fn_801DBF2C*>(argument0));
}

void fn_801DBA68(Enemy* self) {
    fn_801DBF74(self);
}

void fn_801DBA88() {
    fn_801DBFBC();
}

void fn_801DBAA8() {
    fn_801DBFC0();
}

void fn_801DBAC8(Enemy* self) {
    fn_801DBFC4(self);
}

void fn_801DBAE8() {
    fn_801DC070();
}

void fn_801DBB08(Enemy* self) {
    fn_801DC074(self);
}

void fn_801DBB28(Enemy* self) {
    fn_801DAFBC(self);
}

void fn_801DBB48(Enemy* self) {
    fn_801DC0B0(self);
}

void fn_801DBB68() {
    fn_801DC320();
}

void fn_801DBB88(Enemy* self) {
    fn_801DC324(self);
}

void fn_801DBBA8() {
    fn_801DC404();
}

void fn_801DBBC8() {
    fn_801DC408();
}

void fn_801DBBE8(Enemy* self) {
    fn_801DC40C(self);
}

void fn_801DBC08() {
    fn_801DC454();
}

void fn_801DBC28() {
    // not written yet
}

void fn_801DBC58() {
    // not written yet
}

void fn_801DBD0C() {
    // not written yet
}

void fn_801DBDA0(Enemy* self, float number1) {
    int value3cr9;
    if (fn_801CD7E8(self) != 0) {
        value3cr9 = 1;
        if ((self->field620 & 64) == 0) {
            value3cr9 = 0;
        }
        if (value3cr9 != 0) {
            fn_801C7148(self, number1);
        }
        self->Slot122(number1);
        fn_801C4A18(self, number1);
    }
}

void fn_801DBE30() {
    // not written yet
}

void fn_801DBE68() {
    // not written yet
}

void fn_801DBEB0(Enemy* self) {
    self->field52 = self->field52 | 1;
    self->field540 = self->field540 | 8;
}

void fn_801DBECC(Enemy* self) {
    self->field52 = self->field52 & -2;
    self->field540 = self->field540 & -9;
}

int fn_801DBEE8(Enemy* self) {
    return (self->Get324_0() != 15) && (self->Get324_0() != 4);
}

void fn_801DBF2C(Argument0_fn_801DBF2C* argument0) {
    fn_801CF960(argument0);
    int value1c = argument0->field88;
    fn_801D3518(&argument0->field1368, Player__6CLevelCFi(value1c, 0));
}

void fn_801DBF74(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot76(20);
    }
}

void fn_801DBFBC() {
}

void fn_801DBFC0() {
}

void fn_801DBFC4(Enemy*) {
    // not written yet
}

void fn_801DC070() {
}

void fn_801DC074(Enemy* self) {
    self->Slot117(0.0f);
}

void fn_801DC0B0(Enemy*) {
    // not written yet
}

void fn_801DC104(Enemy* self) {
    self->field1296 = 1.0f;
    if (self->field108 != 0) {
        self->Slot76(1);
    }
}

void fn_801DC158() {
    // not written yet
}

void fn_801DC20C() {
    // not written yet
}

int fn_801DC2A0(Enemy* self) {
    int value18 = self->field88;
    Result_Player__6CLevelCFi* value1c = Player__6CLevelCFi(value18, 0);
    if (fn_801C80E4(self, value1c) == 0) {
        if (fn_801DB2D4(self) != 0) {
            int value58 = self->Slot120();
            if (value58 != 0) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}

void fn_801DC320() {
}

void fn_801DC324(Enemy*) {
    // not written yet
}

void fn_801DC404() {
}

void fn_801DC408() {
}

void fn_801DC40C(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot76(20);
    }
}

void fn_801DC454() {
}
}
