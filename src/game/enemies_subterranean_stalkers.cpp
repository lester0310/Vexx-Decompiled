// Vexx (GJXP51): enemies_subterranean_stalkers
// 98 of 125 functions written. The others are empty stubs.
//
// INFERRED: a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset of a field, the number of a virtual
// function or the position of an argument. The types come from how the code uses the values.

struct Data_lbl_802859F4;
struct Data_lbl_80285A34;
struct Data_lbl_80285C20;
struct Data_lbl_80285C28;
struct Data_lbl_80285D6C;
struct Data_lbl_80285DD4;
struct Data_lbl_802CA6C0;
struct Argument0_fn_801DFE1C;
struct Result_nMachinePart__6CActorCFi;
struct Result_Player__6CLevelCFi;
struct Result_Player__6CLevelCFi_512;
struct Result___nw__FUi;
struct Enemy;
struct Enemy324;
struct Enemy524;
struct Enemy524_68;
struct Enemy524_68_8;

struct Enemy324 {
    int field0;
};

struct Data_lbl_802859F4 {
    int field0;
};

struct Data_lbl_80285D6C {
    int field0;
};

struct Data_lbl_802CA6C0 {
    int field0;
};

struct Data_lbl_80285C20 {
    int field0;
};

struct Data_lbl_80285C28 {
    int field0;
};

struct Data_lbl_80285DD4 {
    int field0;
};

struct Data_lbl_80285A34 {
    int field0;
};

struct Enemy524_68_8 {
    char unknown0[4];
    int field4;
};

struct Enemy524 {
    char unknown0[68];
    Enemy524_68* field68;
};

struct Enemy524_68 {
    char unknown0[8];
    Enemy524_68_8* field8;
};

struct Argument0_fn_801DFE1C {
    char unknown0[68];
    int field68;
};

struct Result_Player__6CLevelCFi_512 {
    char unknown0[24];
    float field24;
};

struct Result_nMachinePart__6CActorCFi {
    char unknown0[548];
    int field548;
};

struct Result_Player__6CLevelCFi {
    char unknown0[512];
    Result_Player__6CLevelCFi_512* field512;
    float Get512_24Of() const;
};

struct Result___nw__FUi {
    char unknown0[608];
    int field608;
    char unknown612[335];
    char field947;
    char unknown948[452];
    float field1400;
};

struct EnemyBase {
    char unknown0[88];
    int field88;
    char unknown92[16];
    unsigned char field108;
    char unknown109[215];
    Enemy324* field324;
    char unknown328[196];
    Enemy524* field524;
    char unknown528[12];
    int field540;
    char unknown544[4];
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
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
};
struct Enemy : EnemyBase {
    char unknown612[316];
    float field928;
    char unknown932[172];
    float field1104;
    float field1108;
    char unknown1112[184];
    float field1296;
    char unknown1300[4];
    int field1304;
    int HasNo324() const;
    int Get324_0() const;
    int Get324_0Of() const;
};

extern "C" {
extern Data_lbl_802859F4 lbl_802859F4;
extern Data_lbl_80285A34 lbl_80285A34;
extern Data_lbl_80285C20 lbl_80285C20;
extern Data_lbl_80285C28 lbl_80285C28;
extern Data_lbl_80285D6C lbl_80285D6C;
extern Data_lbl_80285DD4 lbl_80285DD4;
extern Data_lbl_802CA6C0 lbl_802CA6C0;
extern int lbl_8031ECA8;
Result_nMachinePart__6CActorCFi* DrivenMachinePart__6CActorCFi(Enemy*, int);
Result_Player__6CLevelCFi* Player__6CLevelCFi(int, int);
int fn_800D4CFC(Enemy*);
void fn_800D62B8(Enemy*, int, int, Enemy*, int);
void fn_801C3840(Result___nw__FUi*, int, int, int);
void fn_801C3A0C(Argument0_fn_801DFE1C*);
void fn_801C5EF8(Enemy*);
int fn_801C80E4(Enemy*, Result_Player__6CLevelCFi*);
void fn_801C84A0(Enemy*, int);
void fn_801CD598(Enemy*, int);
void fn_801CE57C(Enemy*);
void fn_801CE820(Enemy*);
void fn_801CEA2C();
void fn_801CF914(Enemy*, Result_Player__6CLevelCFi*);
void fn_801CF960(Enemy*);
void fn_801DB414(int, int);
void fn_801DD070();
void fn_801DD074(Enemy*);
void fn_801DD0B8();
void fn_801DD0BC(int);
void fn_801DD0DC(Enemy*);
void fn_801DD188(Enemy*);
void fn_801DD1A8(int);
void fn_801DD1C8(Enemy*);
void fn_801DD274(Enemy*);
void fn_801DD294(int);
void fn_801DD2B4(Enemy*);
void fn_801DD374();
void fn_801DD378(int);
void fn_801DD3D8(Enemy*);
void fn_801DD4B8();
void fn_801DD4BC(Enemy*);
void fn_801DD570();
void fn_801DD6F4();
void fn_801E01B4(int);
void fn_801E0244(int, float);
void fn_801E0304(int);
void fn_801E0384();
void fn_801E0388(int);
void fn_801E03E0();
void fn_801E03E4();
void fn_801E03E8(int);
void fn_801E0430();
void fn_801E0434();
void fn_801E0438(int);
void fn_801E0490();
void fn_801E053C();
void fn_801E0540(int);
void fn_801E05A8();
void fn_801E05AC();
void fn_801E05B0(int);
void fn_801E0618();
void fn_801E061C();
void fn_801E0620(int);
void fn_801E0688();
void fn_801E068C();
void fn_801E0690(int);
void fn_801E06F8();
void fn_801E06FC();
void fn_801E0700(int);
void fn_801E0768();
void fn_801E076C();
void fn_801E0770(int);
void fn_801E07D8();
void fn_801E07DC();
void fn_801E07E0(int);
void fn_801E0848();
void fn_801E084C();
void fn_801E0850(int);
void fn_801E0914();
int x_rand2__Fii(int, int);
}

inline float Result_Player__6CLevelCFi::Get512_24Of() const { return field512 ? field512->field24 : 0.0f; }
inline int Enemy::HasNo324() const { return field324 == 0; }
inline int Enemy::Get324_0() const { return HasNo324() ? 0 : field324->field0; }
inline int Enemy::Get324_0Of() const { return field324 ? field324->field0 : 0; }

extern "C" {
void fn_801DC458() {
    fn_801DB414(1, 65535);
}

void fn_801DC484() {
    // not written yet
}

void fn_801DC514() {
    // not written yet
}

void fn_801DC5F0() {
    // not written yet
}

int fn_801DC864(Enemy* self) {
    Enemy524_68* value24r10 = 0;
    if (self->field524 != 0) {
        value24r10 = self->field524->field68;
    }
    int value9cr3 = 0;
    switch (value24r10->field8->field4) {
        case 1:
        case 2: {
            value9cr3 = self->Slot76(19);
            break;
        }
        case 3:
        case 4: {
            value9cr3 = self->Slot76(20);
            break;
        }
        case 5: {
            value9cr3 = self->Slot76(21);
            break;
        }
    }
    return value9cr3;
}

void fn_801DC910() {
    // not written yet
}

int fn_801DCA18() {
    return reinterpret_cast<int>(&lbl_80285A34);
}

int fn_801DCA24() {
    return reinterpret_cast<int>(&lbl_802859F4);
}

void fn_801DCA30() {
    fn_801DD070();
}

void fn_801DCA50(Enemy* self) {
    fn_801DD074(self);
}

void fn_801DCA70() {
    fn_801DD0B8();
}

void fn_801DCA90(int argument0) {
    fn_801DD0BC(argument0);
}

void fn_801DCAB0(Enemy* self) {
    fn_801DD0DC(self);
}

void fn_801DCAD0(Enemy* self) {
    fn_801DD188(self);
}

void fn_801DCAF0(int argument0) {
    fn_801DD1A8(argument0);
}

void fn_801DCB10(Enemy* self) {
    fn_801DD1C8(self);
}

void fn_801DCB30(Enemy* self) {
    fn_801DD274(self);
}

void fn_801DCB50(int argument0) {
    fn_801DD294(argument0);
}

void fn_801DCB70(Enemy* self) {
    fn_801DD2B4(self);
}

void fn_801DCB90() {
    fn_801DD374();
}

void fn_801DCBB0() {
    fn_801DD4B8();
}

void fn_801DCBD0(Enemy* self) {
    fn_801DD4BC(self);
}

void fn_801DCBF0() {
    fn_801DD570();
}

void fn_801DCC10() {
    // not written yet
}

int fn_801DCC40(int argument0, int argument1, int argument2) {
    Result___nw__FUi* value20 = static_cast<Result___nw__FUi*>(operator new(1408));
    fn_801C3840(value20, argument0, argument1, argument2);
    value20->field608 = reinterpret_cast<int>(&lbl_802CA6C0);
    value20->field1400 = 0.0f;
    value20->field947 = 1;
    return reinterpret_cast<int>(value20);
}

void fn_801DCCB0() {
    // not written yet
}

void fn_801DCD48() {
    // not written yet
}

void fn_801DCDB0() {
    // not written yet
}

void fn_801DCDF8(Enemy* self) {
    if (self->Get324_0Of() != 6) {
        fn_801CE57C(self);
    }
}

int fn_801DCE34() {
    return 0;
}

int fn_801DCE3C(Enemy* self) {
    return (self->Get324_0() == 19) || (self->Get324_0() == 20) || (self->Get324_0() == 21);
}

void fn_801DCE98(Enemy* self) {
    self->Slot76(6);
}

void fn_801DCED0(Enemy* self) {
    int value1c = x_rand2__Fii(0, 4);
    int choice44r4 = (value1c == 0) ? 1 : 22;
    self->Slot76(choice44r4);
}

void fn_801DCF2C(Enemy* self) {
    if (self->field1304 != 0) {
        self->Slot76(0);
        self->Slot126();
    } else {
        fn_801CE820(self);
    }
}

void fn_801DCFA0() {
    // not written yet
}

void fn_801DD070() {
}

void fn_801DD074(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot101();
    }
}

void fn_801DD0B8() {
}

void fn_801DD0BC(int argument0) {
    fn_801DD378(argument0);
}

void fn_801DD0DC(Enemy* self) {
    fn_801CF960(self);
    if (self->field108 != 0) {
        int value24 = self->field88;
        Result_Player__6CLevelCFi* value2c = Player__6CLevelCFi(value24, 0);
        if (value2c->Get512_24Of() > 0.0f) {
            self->Slot76(13);
        } else {
            self->Slot76(6);
        }
    }
}

void fn_801DD188(Enemy* self) {
    fn_801DD3D8(self);
}

void fn_801DD1A8(int argument0) {
    fn_801DD378(argument0);
}

void fn_801DD1C8(Enemy* self) {
    fn_801CF960(self);
    if (self->field108 != 0) {
        int value24 = self->field88;
        Result_Player__6CLevelCFi* value2c = Player__6CLevelCFi(value24, 0);
        if (value2c->Get512_24Of() > 0.0f) {
            self->Slot76(13);
        } else {
            self->Slot76(6);
        }
    }
}

void fn_801DD274(Enemy* self) {
    fn_801DD3D8(self);
}

void fn_801DD294(int argument0) {
    fn_801DD378(argument0);
}

void fn_801DD2B4(Enemy* self) {
    int value18 = self->field88;
    fn_801CF914(self, Player__6CLevelCFi(value18, 0));
    if (self->field108 != 0) {
        int value38 = self->field88;
        Result_Player__6CLevelCFi* value40 = Player__6CLevelCFi(value38, 0);
        if (value40->Get512_24Of() > 0.0f) {
            self->Slot76(13);
        } else {
            self->Slot76(6);
        }
    }
}

void fn_801DD374() {
}

void fn_801DD378(int argument0) {
    int value18 = fn_800D4CFC(reinterpret_cast<Enemy*>(argument0));
    int item28r31 = 0;
    while (item28r31 < value18) {
        Result_nMachinePart__6CActorCFi* value30 = DrivenMachinePart__6CActorCFi(reinterpret_cast<Enemy*>(argument0), item28r31);
        value30->field548 = value30->field548 & -9;
        item28r31 = item28r31 + 1;
    }
}

void fn_801DD3D8(Enemy* self) {
    int value18 = fn_800D4CFC(self);
    int item28r31 = 0;
    while (item28r31 < value18) {
        Result_nMachinePart__6CActorCFi* value30 = DrivenMachinePart__6CActorCFi(self, item28r31);
        value30->field548 = value30->field548 | 8;
        item28r31 = item28r31 + 1;
    }
}

void fn_801DD438(Enemy* self) {
    if (self->field1304 != 0) {
        self->Slot106();
    }
}

void fn_801DD47C(Enemy* self) {
    fn_801CEA2C();
    self->field1104 = 1.0f;
    self->field1108 = 1.0f;
}

void fn_801DD4B8() {
}

void fn_801DD4BC(Enemy* self) {
    int value18 = self->field88;
    Result_Player__6CLevelCFi* value1c = Player__6CLevelCFi(value18, 0);
    if (value1c->Get512_24Of() == 0.0f) {
        if (self->Slot120() != 0) {
            self->Slot103();
        } else {
            self->Slot101();
        }
    }
}

void fn_801DD570() {
}

void fn_801DD574(Enemy* self) {
    int value18 = self->field88;
    Result_Player__6CLevelCFi* value1c = Player__6CLevelCFi(value18, 0);
    if (!(value1c->Get512_24Of() > 0.0f)) {
        fn_801C5EF8(self);
    } else {
        self->Slot76(23);
    }
}

void fn_801DD5FC() {
    // not written yet
}

void fn_801DD6F4() {
    // not written yet
}

void fn_801DE078() {
    // not written yet
}

void fn_801DE1EC() {
    // not written yet
}

int fn_801DE38C() {
    return reinterpret_cast<int>(&lbl_80285C28);
}

int fn_801DE398() {
    return reinterpret_cast<int>(&lbl_80285C20);
}

void fn_801DE3A4() {
    // not written yet
}

void fn_801DE3D4() {
    // not written yet
}

void fn_801DE468() {
    // not written yet
}

void fn_801DE4D0(Enemy* self, int argument1) {
    fn_801CD598(self, argument1);
    fn_800D62B8(self, 13, reinterpret_cast<int>(fn_801DD6F4), self, 0);
    self->Slot76(2);
}

void fn_801DE534(Enemy* self, int argument1) {
    fn_801C84A0(self, argument1);
    self->Slot117(1.0f);
}

void fn_801DE580(Enemy* self) {
    self->field540 = self->field540 | 8;
    self->field548 = self->field548 & -9;
    self->field928 = 0.0f;
}

void fn_801DE5A8(Enemy* self, float number1) {
    self->field928 = number1;
    self->field540 = self->field540 & -9;
    self->field548 = self->field548 | 8;
}

void fn_801DE5C8() {
    // not written yet
}

int fn_801DE690() {
    return 0;
}

void fn_801DE698(Enemy* self) {
    self->field1296 = 1.0f;
    if (self->field1304 != 0) {
        self->Slot76(2);
    }
}

void fn_801DE6EC(Enemy* self) {
    self->Slot55();
}

void fn_801DE720() {
    // not written yet
}

void fn_801DE9A4() {
    // not written yet
}

void fn_801DEBBC() {
    // not written yet
}

void fn_801DF53C() {
    // not written yet
}

void fn_801DF65C() {
    // not written yet
}

void fn_801DF7DC() {
    // not written yet
}

void fn_801DF92C(int argument0, int argument1) {
    if (argument1 != 65535) {
        return;
    }
    if (argument0 == 0) {
        return;
    }
    lbl_8031ECA8 = 0;
}

int fn_801DF954() {
    return reinterpret_cast<int>(&lbl_80285DD4);
}

int fn_801DF960() {
    return reinterpret_cast<int>(&lbl_80285D6C);
}

void fn_801DF96C(int argument0) {
    fn_801E01B4(argument0);
}

void fn_801DF98C(int argument0, float number1) {
    fn_801E0244(argument0, number1);
}

void fn_801DF9AC(int argument0) {
    fn_801E0304(argument0);
}

void fn_801DF9CC() {
    fn_801E0384();
}

void fn_801DF9EC(int argument0) {
    fn_801E0388(argument0);
}

void fn_801DFA0C() {
    fn_801E03E0();
}

void fn_801DFA2C() {
    fn_801E03E4();
}

void fn_801DFA4C(int argument0) {
    fn_801E03E8(argument0);
}

void fn_801DFA6C() {
    fn_801E0430();
}

void fn_801DFA8C() {
    fn_801E0434();
}

void fn_801DFAAC(int argument0) {
    fn_801E0438(argument0);
}

void fn_801DFACC() {
    fn_801E0490();
}

void fn_801DFAEC() {
    fn_801E084C();
}

void fn_801DFB0C(int argument0) {
    fn_801E0850(argument0);
}

void fn_801DFB2C() {
    fn_801E0914();
}

void fn_801DFB4C() {
    fn_801E053C();
}

void fn_801DFB6C(int argument0) {
    fn_801E0540(argument0);
}

void fn_801DFB8C() {
    fn_801E05A8();
}

void fn_801DFBAC() {
    fn_801E05AC();
}

void fn_801DFBCC(int argument0) {
    fn_801E05B0(argument0);
}

void fn_801DFBEC() {
    fn_801E0618();
}

void fn_801DFC0C() {
    fn_801E061C();
}

void fn_801DFC2C(int argument0) {
    fn_801E0620(argument0);
}

void fn_801DFC4C() {
    fn_801E0688();
}

void fn_801DFC6C() {
    fn_801E068C();
}

void fn_801DFC8C(int argument0) {
    fn_801E0690(argument0);
}

void fn_801DFCAC() {
    fn_801E06F8();
}

void fn_801DFCCC() {
    fn_801E06FC();
}

void fn_801DFCEC(int argument0) {
    fn_801E0700(argument0);
}

void fn_801DFD0C() {
    fn_801E0768();
}

void fn_801DFD2C() {
    fn_801E076C();
}

void fn_801DFD4C(int argument0) {
    fn_801E0770(argument0);
}

void fn_801DFD6C() {
    fn_801E07D8();
}

void fn_801DFD8C() {
    fn_801E07DC();
}

void fn_801DFDAC(int argument0) {
    fn_801E07E0(argument0);
}

void fn_801DFDCC() {
    fn_801E0848();
}

void fn_801DFDEC() {
    // not written yet
}

void fn_801DFE1C(Argument0_fn_801DFE1C* argument0) {
    fn_801C3A0C(argument0);
    argument0->field68 = argument0->field68 | 4096;
}

void fn_801DFE54() {
    // not written yet
}

void fn_801DFF20() {
    // not written yet
}

void fn_801DFFD8() {
    // not written yet
}

int fn_801E0040() {
    return 0;
}

void fn_801E0048(Enemy* self) {
    self->Slot76(0);
    self->Slot76(21);
}

void fn_801E00A8(Enemy* self) {
    int value18 = self->field88;
    Result_Player__6CLevelCFi* value1c = Player__6CLevelCFi(value18, 0);
    if (fn_801C80E4(self, value1c) == 0) {
        self->Slot132();
    } else {
        if (self->field1304 != 0) {
            self->Slot76(21);
        }
    }
}
}
