// Vexx (GJXP51): enemies_mascot_player_climb
// 23 of 50 functions written. The others are empty stubs.
//
// INFERRED: a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset of a field, the number of a virtual
// function or the position of an argument. The types come from how the code uses the values.

struct Data_lbl_802D0B28;
struct Data_lbl_802D0B50;
struct Data_lbl_802D0B98;
struct Data_lbl_802D0F08;
struct Argument0___ct__16CMascotInventoryFv;
struct Argument0_fn_801EB970;
struct Argument0_fn_801EB9A0;
struct Argument0_fn_801F048C;
struct Argument0_fn_801F04F8;
struct Result_niGameAIGetMiniGameRef;
struct Result___nw__FUi;
struct Enemy;
struct Enemy632;
struct Enemy9712;
struct Enemy9712_324;

struct Enemy632 {
    int field0;
};

struct Enemy9712_324 {
    int field0;
};

struct Data_lbl_802D0B98 {
    int field0;
};

struct Data_lbl_802D0B28 {
    int field0;
};

struct Data_lbl_802D0F08 {
    int field0;
};

struct Data_lbl_802D0B50 {
    int field0;
};

struct Argument0_fn_801F048C {
    int field0;
};

struct Argument0_fn_801EB970 {
    char unknown0[16];
    int field16;
};

struct Result___nw__FUi {
    int field0;
    float field4;
    float field8;
};

struct Argument0_fn_801EB9A0 {
    char unknown0[4];
    int field4;
    int field8;
};

struct Argument0___ct__16CMascotInventoryFv {
    char unknown0[16];
    int field16;
};

struct Argument0_fn_801F04F8 {
    char unknown0[4];
    float field4;
    float field8;
};

struct Enemy9712 {
    char unknown0[324];
    Enemy9712_324* field324;
    int HasNo324() const;
    int Get324_0() const;
};

struct Enemy {
    char unknown0[80];
    float field80;
    int field84;
    char unknown88[520];
    int field608;
    char unknown612[4];
    int field616;
    char unknown620[12];
    Enemy632* field632;
    char unknown636[108];
    char field744[4];
    char unknown748[12];
    char field760[4];
    char unknown764[8944];
    int field9708;
    Enemy9712* field9712;
    char unknown9716[84];
    float field9800;
    char unknown9804[544];
    float field10348;
};

struct Result_niGameAIGetMiniGameRefBase {
    char unknown0[608];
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
    virtual void Slot76();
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
    virtual int Slot99(int);
};
struct Result_niGameAIGetMiniGameRef : Result_niGameAIGetMiniGameRefBase {
    char unknown612[96];
    int field708;
};

extern "C" {
extern Data_lbl_802D0B28 lbl_802D0B28;
extern Data_lbl_802D0B50 lbl_802D0B50;
extern Data_lbl_802D0B98 lbl_802D0B98;
extern Data_lbl_802D0F08 lbl_802D0F08;
extern float lbl_802A7AC0;
extern int lbl_8031ED0C;
extern int lbl_8031ED20;
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(int, int);
void sym_CPlayerClimb_SetupClimbers(Enemy*);
Result_niGameAIGetMiniGameRef* sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(Enemy*);
void Setup__6CActorFv(int);
void fn_0x802235C0(void*, int);
void fn_80102474(Argument0___ct__16CMascotInventoryFv*, int);
void fn_801024FC(Argument0_fn_801EB970*, int);
void fn_8010254C(Argument0_fn_801EB9A0*, int, int);
void fn_8019B83C(int, int, Result___nw__FUi*);
void fn_8019B8A0(Enemy*, int);
void fn_8019B958(Enemy*, int);
int fn_8019E9F4(Result_niGameAIGetMiniGameRef*);
void fn_801EB9A0(Argument0_fn_801EB9A0*);
void fn_801EBC9C(Enemy*, int);
void fn_801EBF80(Enemy*, int);
void fn_801ED980(Enemy*, int);
void fn_801EDF88(Enemy*);
void fn_801EE1A0(Enemy*);
int fn_801EE2D0(Enemy*);
void fn_801EEC30(Enemy*);
void fn_801EF3EC(int, int);
void fn_801F01FC(int, int);
void fn_801F04F8(Argument0_fn_801F04F8*);
void fn_801F065C(Enemy*, int);
void fn_801F0870(Argument0_fn_801F048C*, int);
void link__t8safe_ptr1Z6CActorP6CActor(int, int);
}

inline int Enemy9712::HasNo324() const { return field324 == 0; }
inline int Enemy9712::Get324_0() const { return HasNo324() ? 0 : field324->field0; }

extern "C" {
int sym_ct__16CMascotInventoryFv(Argument0___ct__16CMascotInventoryFv* argument0) {
    fn_80102474(argument0, 1);
    argument0->field16 = reinterpret_cast<int>(&lbl_802D0B28);
    fn_801EB9A0(reinterpret_cast<Argument0_fn_801EB9A0*>(argument0));
    return reinterpret_cast<int>(argument0);
}

void fn_801EB970(Argument0_fn_801EB970* argument0, int argument1) {
    argument0->field16 = reinterpret_cast<int>(&lbl_802D0B28);
    fn_801024FC(argument0, argument1);
}

void fn_801EB9A0(Argument0_fn_801EB9A0* argument0) {
    fn_8010254C(argument0, 1, argument0->field8 - argument0->field4 >> 3);
}

int fn_801EB9D8(Enemy* self) {
    return (self->field9712->Get324_0() == 39) || (self->field9712->Get324_0() == 40) || (self->field9712->Get324_0() == 38);
}

void fn_801EBA34() {
    // not written yet
}

void fn_801EBBF4() {
    // not written yet
}

void fn_801EBC9C(Enemy*, int) {
    // not written yet
}

void fn_801EBF80(Enemy*, int) {
    // not written yet
}

void fn_801EC214() {
    // not written yet
}

void fn_801ED980(Enemy*, int) {
    // not written yet
}

void fn_801EDC84() {
    // not written yet
}

void fn_801EDF88(Enemy*) {
    // not written yet
}

void fn_801EE0C8() {
    // not written yet
}

void fn_801EE1A0(Enemy*) {
    // not written yet
}

int fn_801EE2D0(Enemy*) {
    // not written yet
    return 0;
}

void fn_801EE5A4() {
    // not written yet
}

void fn_801EE77C() {
    // not written yet
}

void fn_801EE91C() {
    // not written yet
}

void fn_801EEC30(Enemy*) {
    // not written yet
}

void fn_801EEE18() {
    // not written yet
}

void fn_801EF3EC(int argument0, int argument1) {
    if (argument1 != 65535) {
        return;
    }
    if (argument0 == 0) {
        return;
    }
    lbl_8031ED0C = 0;
}

void sym_CPlayerClimb_Setup(Enemy* self, int argument1) {
    self->field9712 = reinterpret_cast<Enemy9712*>(argument1);
    sym_CPlayerClimb_SetupClimbers(self);
    self->field9800 = 0.0f;
    self->field10348 = 0.0f;
}

void fn_801EF454(Enemy* self, float number1) {
    fn_801EDF88(self);
    float value24 = self->field9800;
    self->field80 = number1;
    if (value24 > 0.0f) {
        self->field9800 = value24 - number1;
    }
}

void fn_801EF4AC(Enemy* self, int argument1) {
    switch (self->field9708) {
        case 0: {
            fn_801EBF80(self, argument1);
            break;
        }
        case 2: {
            fn_801EBC9C(self, argument1);
            break;
        }
        case 1: {
            fn_801EBC9C(self, argument1);
            break;
        }
    }
}

void fn_801EF504() {
    // not written yet
}

void fn_801EF570(Enemy* self) {
    fn_801ED980(self, 42);
    fn_801ED980(self, 44);
    fn_801ED980(self, 45);
    fn_801ED980(self, 51);
}

void fn_801EF5C4() {
    // not written yet
}

void sym_CPlayerClimb_SetupClimbers(Enemy*) {
    // not written yet
}

void fn_801EF6DC(Enemy* self) {
    self->field10348 = 0.0f;
    fn_801EEC30(self);
    fn_801EE1A0(self);
    if (fn_801EE2D0(self) != 0) {
        self->field84 = 0;
        self->field9800 = lbl_802A7AC0;
    }
}

void fn_801EF740() {
    // not written yet
}

void fn_801EF80C() {
    fn_801EF3EC(1, 65535);
}

void fn_801EF838() {
    // not written yet
}

void fn_801EFB08() {
    // not written yet
}

void fn_801F00BC() {
    // not written yet
}

void fn_801F01FC(int, int) {
    // not written yet
}

void fn_801F0238(Enemy* self) {
    fn_8019B8A0(self, self->field632->field0);
}

void fn_801F0260() {
    // not written yet
}

void fn_801F02E0(Enemy* self, int argument1) {
    self->field608 = reinterpret_cast<int>(&lbl_802D0B98);
    fn_0x802235C0(&self->field760, 2);
    fn_0x802235C0(&self->field744, 2);
    fn_801F065C(self, argument1);
}

void fn_801F033C(int argument0) {
    Result___nw__FUi* value18 = static_cast<Result___nw__FUi*>(operator new(12));
    value18->field4 = -1.0f;
    value18->field0 = reinterpret_cast<int>(&lbl_802D0B50);
    value18->field8 = -1.0f;
    fn_8019B83C(argument0, 0, value18);
}

void fn_801F039C() {
    // not written yet
}

int fn_801F040C(Enemy* self) {
    int value68r30 = 0;
    if (sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(self)->field708 != 0) {
        Result_niGameAIGetMiniGameRef* value2c = sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(self);
        value68r30 = 0;
        if (fn_8019E9F4(value2c) == 0) {
            value68r30 = sym_MiniGame_CJinxedMiniGameAI_GetMiniGameRef(self)->Slot99(self->field616) == 0;
        }
    }
    return value68r30;
}

void fn_801F048C(Argument0_fn_801F048C* argument0, int argument1) {
    argument0->field0 = reinterpret_cast<int>(&lbl_802D0B50);
    fn_801F0870(argument0, argument1);
}

void fn_801F04BC(int argument0, int argument1) {
    fn_801F04F8(reinterpret_cast<Argument0_fn_801F04F8*>(argument0));
    link__t8safe_ptr1Z6CActorP6CActor(argument1 + 676, 0);
}

void fn_801F04F4() {
}

void fn_801F04F8(Argument0_fn_801F04F8* argument0) {
    argument0->field4 = -1.0f;
    argument0->field8 = -1.0f;
}

void fn_801F050C() {
    fn_801F01FC(1, 65535);
}

void fn_801F0538() {
    // not written yet
}

void fn_801F0634(int argument0, int argument1) {
    if (argument1 != 65535) {
        return;
    }
    if (argument0 == 0) {
        return;
    }
    lbl_8031ED20 = 0;
}

void fn_801F065C(Enemy* self, int argument1) {
    self->field608 = reinterpret_cast<int>(&lbl_802D0F08);
    fn_8019B958(self, argument1);
}

void fn_801F068C(int argument0) {
    Setup__6CActorFv(argument0);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(argument0, 524288);
}
}
