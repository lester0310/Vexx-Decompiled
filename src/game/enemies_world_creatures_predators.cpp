// Vexx (GJXP51): enemies_world_creatures_predators
// 49 of 82 functions written. The others are empty stubs.
//
// INFERRED: a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset of a field, the number of a virtual
// function or the position of an argument. The types come from how the code uses the values.

struct Data_lbl_802851F8;
struct Data_lbl_8028520C;
struct Data_lbl_80285318;
struct Data_lbl_80285330;
struct Data_lbl_8028549C;
struct Data_lbl_802854C0;
struct Data_lbl_802C7810;
struct Data_lbl_802C8560;
struct Argument0_fn_801D80A8;
struct Argument1_fn_801DA0AC;
struct Argument1_fn_801DA0AC_324;
struct Result___nw__FUi;
struct Enemy;
struct Enemy324;

struct Enemy324 {
    int field0;
};

struct Data_lbl_802851F8 {
    int field0;
};

struct Data_lbl_80285330 {
    int field0;
};

struct Data_lbl_802C7810 {
    int field0;
};

struct Data_lbl_8028520C {
    int field0;
};

struct Data_lbl_802854C0 {
    int field0;
};

struct Data_lbl_802C8560 {
    int field0;
};

struct Data_lbl_8028549C {
    int field0;
};

struct Data_lbl_80285318 {
    int field0;
};

struct Argument1_fn_801DA0AC_324 {
    int field0;
    int field4;
};

struct Result___nw__FUi {
    char unknown0[608];
    int field608;
};

struct Argument0_fn_801D80A8 {
    char unknown0[88];
    int field88;
    char unknown92[1276];
    char field1368[4];
};

struct Argument1_fn_801DA0AC {
    char unknown0[324];
    Argument1_fn_801DA0AC_324* field324;
    int HasNo324() const;
    int Get324_0() const;
    int Get324_4() const;
};

struct EnemyBase {
    char unknown0[108];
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
};
struct Enemy : EnemyBase {
    char unknown612[8];
    int field620;
    char unknown624[672];
    float field1296;
    char unknown1300[393];
    unsigned char field1693;
    int HasNo324() const;
    int Get324_0() const;
    int Get324_0Of() const;
};

extern "C" {
extern Data_lbl_802851F8 lbl_802851F8;
extern Data_lbl_8028520C lbl_8028520C;
extern Data_lbl_80285318 lbl_80285318;
extern Data_lbl_80285330 lbl_80285330;
extern Data_lbl_8028549C lbl_8028549C;
extern Data_lbl_802854C0 lbl_802854C0;
extern Data_lbl_802C7810 lbl_802C7810;
extern Data_lbl_802C8560 lbl_802C8560;
extern int lbl_802A7D04;
extern int lbl_8031EC30;
extern int lbl_8031EC58;
int Player__6CLevelCFi(int, int);
void Update__6CActorFf(Enemy*, float);
void fn_800D62B8(int, int, int, int, int);
void fn_801C3840(Result___nw__FUi*, int, int, int);
void fn_801C4A18(Enemy*, float);
int fn_801C64B8(Enemy*);
void fn_801C7148(Enemy*, float);
void fn_801C84A0(Enemy*, Argument1_fn_801DA0AC*, int);
void fn_801CD598(int, int);
int fn_801CD7E8(Enemy*);
void fn_801CF960(Argument0_fn_801D80A8*);
void fn_801D3518(void*, int);
void fn_801D7314(int, int);
void fn_801D73FC(void*, int, int, int);
void fn_801D76D4();
void fn_801D76D8(Enemy*);
void fn_801D771C();
void fn_801D796C(int);
void fn_801D7A58(Enemy*);
void fn_801D7C98(int);
void fn_801D80A8(Argument0_fn_801D80A8*);
void fn_801D80F0(void*, int, int, int);
void fn_801D883C();
}

inline int Enemy::HasNo324() const { return field324 == 0; }
inline int Enemy::Get324_0() const { return HasNo324() ? 0 : field324->field0; }
inline int Enemy::Get324_0Of() const { return field324 ? field324->field0 : 0; }
inline int Argument1_fn_801DA0AC::HasNo324() const { return field324 == 0; }
inline int Argument1_fn_801DA0AC::Get324_0() const { return HasNo324() ? 0 : field324->field0; }
inline int Argument1_fn_801DA0AC::Get324_4() const { return HasNo324() ? 0 : field324->field4; }

extern "C" {
void fn_801D6F94() {
    // not written yet
}

void fn_801D6FFC() {
}

int fn_801D7000() {
    return 0;
}

int fn_801D7008(int argument0, int argument1, int argument2) {
    Result___nw__FUi* value20 = static_cast<Result___nw__FUi*>(operator new(1400));
    fn_801C3840(value20, argument0, argument1, argument2);
    value20->field608 = reinterpret_cast<int>(&lbl_802C7810);
    return reinterpret_cast<int>(value20);
}

void fn_801D7064() {
    // not written yet
}

void fn_801D7170() {
    // not written yet
}

int fn_801D7264(Enemy* self) {
    int valuea0r3 = 0;
    if (self->Get324_0() != 19) {
        if ((self->Get324_0() == 8) || (self->Get324_0() == 9) || (self->Get324_0() == 10)) {
            valuea0r3 = self->Slot76(19);
        } else {
            valuea0r3 = fn_801C64B8(self);
        }
    }
    return valuea0r3;
}

void fn_801D7314(int argument0, int argument1) {
    if (argument1 != 65535) {
        return;
    }
    if (argument0 == 0) {
        return;
    }
    lbl_8031EC30 = 0;
}

void fn_801D733C(int argument0, int argument1, int argument2) {
    fn_801D73FC(operator new(1400), argument0, argument1, argument2);
}

int fn_801D7384() {
    return reinterpret_cast<int>(&lbl_8028520C);
}

int fn_801D7390() {
    return reinterpret_cast<int>(&lbl_802851F8);
}

void fn_801D739C() {
    fn_801D76D4();
}

void fn_801D73BC(Enemy* self) {
    fn_801D76D8(self);
}

void fn_801D73DC() {
    fn_801D771C();
}

void fn_801D73FC(void*, int, int, int) {
    // not written yet
}

void fn_801D7438() {
    // not written yet
}

void fn_801D7468() {
    // not written yet
}

void fn_801D74A8() {
    // not written yet
}

void fn_801D74E8(Enemy* self, float number1) {
    if (lbl_802A7D04 != 0) {
        self->Slot76(1);
        Update__6CActorFf(self, number1);
    } else {
        int value7cr9;
        if (fn_801CD7E8(self) != 0) {
            value7cr9 = 1;
            if ((self->field620 & 64) == 0) {
                value7cr9 = 0;
            }
            if (value7cr9 != 0) {
                fn_801C7148(self, number1);
            }
            if (self->Get324_0Of() != 5) {
                self->Slot122(number1);
            }
            fn_801C4A18(self, number1);
        }
    }
}

void fn_801D75D4() {
    // not written yet
}

void fn_801D763C() {
    // not written yet
}

int fn_801D76CC() {
    return 0;
}

void fn_801D76D4() {
}

void fn_801D76D8(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot100();
    }
}

void fn_801D771C() {
}

void fn_801D7720() {
    fn_801D7314(1, 65535);
}

void fn_801D774C() {
    // not written yet
}

void fn_801D796C(int) {
    // not written yet
}

void fn_801D7A58(Enemy*) {
    // not written yet
}

void fn_801D7C98(int) {
    // not written yet
}

int fn_801D7E5C() {
    return reinterpret_cast<int>(&lbl_80285330);
}

int fn_801D7E68() {
    return reinterpret_cast<int>(&lbl_80285318);
}

void fn_801D7E74(int argument0) {
    fn_801D80A8(reinterpret_cast<Argument0_fn_801D80A8*>(argument0));
}

void fn_801D7E94(int argument0) {
    fn_801D7C98(argument0);
}

void fn_801D7EB4() {
}

void fn_801D7EB8(int argument0) {
    fn_801D796C(argument0);
}

void fn_801D7ED8(Enemy* self) {
    fn_801D7A58(self);
}

void fn_801D7EF8() {
}

void fn_801D7EFC() {
    // not written yet
}

void fn_801D7F2C() {
    // not written yet
}

void fn_801D7FA0() {
    // not written yet
}

int fn_801D8008(Enemy* self) {
    return (self->Get324_0() == 19) || (self->Get324_0() == 5);
}

int fn_801D804C(int argument0, int argument1, int argument2) {
    Result___nw__FUi* value20 = static_cast<Result___nw__FUi*>(operator new(1400));
    fn_801C3840(value20, argument0, argument1, argument2);
    value20->field608 = reinterpret_cast<int>(&lbl_802C8560);
    return reinterpret_cast<int>(value20);
}

void fn_801D80A8(Argument0_fn_801D80A8* argument0) {
    fn_801CF960(argument0);
    int value1c = argument0->field88;
    fn_801D3518(&argument0->field1368, Player__6CLevelCFi(value1c, 0));
}

void fn_801D80F0(void*, int, int, int) {
    // not written yet
}

void fn_801D82E0() {
    // not written yet
}

void fn_801D8648() {
    // not written yet
}

void fn_801D883C() {
    // not written yet
}

void fn_801D9224() {
    // not written yet
}

void fn_801D9364() {
    // not written yet
}

void fn_801D957C() {
    // not written yet
}

void fn_801D96C4() {
    // not written yet
}

void fn_801D97F8() {
    // not written yet
}

void fn_801D99F0() {
    // not written yet
}

void fn_801D9B54() {
    // not written yet
}

void fn_801D9C6C() {
    // not written yet
}

void fn_801D9D84(int argument0, int argument1) {
    if (argument1 != 65535) {
        return;
    }
    if (argument0 == 0) {
        return;
    }
    lbl_8031EC58 = 0;
}

void fn_801D9DAC(int argument0, int argument1, int argument2) {
    fn_801D80F0(operator new(1704), argument0, argument1, argument2);
}

void fn_801D9DF4() {
}

void fn_801D9DF8(Enemy* self) {
    self->field1296 = 1.0f;
}

void fn_801D9E08() {
}

void fn_801D9E0C() {
}

void fn_801D9E10(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot76(1);
    }
}

void fn_801D9E58() {
}

void fn_801D9E5C() {
}

void fn_801D9E60(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot76(1);
    }
}

void fn_801D9EA8() {
}

void fn_801D9EAC() {
}

void fn_801D9EB0(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot76(19);
    }
}

void fn_801D9EF8() {
}

int fn_801D9EFC() {
    return reinterpret_cast<int>(&lbl_802854C0);
}

int fn_801D9F08() {
    return reinterpret_cast<int>(&lbl_8028549C);
}

void fn_801D9F14() {
    // not written yet
}

void fn_801D9F64() {
    // not written yet
}

void fn_801D9FFC() {
    // not written yet
}

void fn_801DA064(int argument0, int argument1) {
    fn_801CD598(argument0, argument1);
    fn_800D62B8(argument0, 3, reinterpret_cast<int>(fn_801D883C), argument0, 0);
}

void fn_801DA0AC(Enemy* self, Argument1_fn_801DA0AC* argument1, int argument2) {
    if (((argument1->Get324_0() == 30) || (argument1->Get324_4() == 30)) && (self->field1693 != 0)) {
        self->Slot76(8);
        self->field1693 = 0;
    }
    fn_801C84A0(self, argument1, argument2);
}

void fn_801DA154() {
    // not written yet
}

void fn_801DA1FC() {
}

void fn_801DA200() {
    // not written yet
}

void fn_801DA230() {
}

int fn_801DA234() {
    return 0;
}
}
