// Vexx (GJXP51): enemies_ctiktok
// 1 of 23 functions written. The others are empty stubs.
//
// INFERRED: a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset of a field, the number of a virtual
// function or the position of an argument. The types come from how the code uses the values.

struct Enemy;
struct Enemy324;

struct Enemy324 {
    int field0;
};

struct EnemyBase {
    char unknown0[88];
    int field88;
    char unknown92[76];
    char field168[4];
    char unknown172[152];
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
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
};
struct Enemy : EnemyBase {
    char unknown612[8];
    int field620;
    char unknown624[716];
    char field1340[4];
    int Get324_0Of() const;
};

extern "C" {
extern int lbl_802A7D04;
int Player__6CLevelCFi(int, int);
float fn_801C7760(Enemy*);
int fn_801C80E4(Enemy*, int);
int fn_801CC82C(Enemy*, float);
void fn_801D3518(void*, int);
void fn_801D3550(void*, void*);
}

inline int Enemy::Get324_0Of() const { return field324 ? field324->field0 : 0; }

extern "C" {
void fn_801C63F4() {
    // not written yet
}

void fn_801C64B8() {
    // not written yet
}

void fn_801C6580() {
    // not written yet
}

void fn_801C6710() {
    // not written yet
}

int fn_801C6828(Enemy* self) {
    int value6cr29 = 0;
    if (lbl_802A7D04 == 0) {
        int value28 = self->field88;
        int value30 = Player__6CLevelCFi(value28, 0);
        value6cr29 = 0;
        if (value30 != 0) {
            value6cr29 = 0;
            if (fn_801C80E4(self, value30) == 0) {
                value6cr29 = fn_801C7760(self) > 0.0f;
            }
        }
    }
    int value88r9;
    if (value6cr29 == 0) {
        value88r9 = 1;
        if ((self->field620 & 8) == 0) {
            value88r9 = 0;
        }
        if ((value88r9 != 0) && (self->Get324_0Of() != 15)) {
            fn_801D3550(&self->field1340, &self->field168);
            if (fn_801CC82C(self, 0.5f) == 0) {
                self->Slot140();
            } else {
                fn_801D3518(&self->field1340, 0);
            }
        }
    }
    return value6cr29;
}

void fn_801C693C() {
    // not written yet
}

void fn_801C6A10() {
    // not written yet
}

void fn_801C6BAC() {
    // not written yet
}

void fn_801C6DAC() {
    // not written yet
}

void fn_801C7020() {
    // not written yet
}

void fn_801C7148() {
    // not written yet
}

void fn_801C75D8() {
    // not written yet
}

float fn_801C7760(Enemy*) {
    // not written yet
    return 0.0f;
}

void fn_801C78E4() {
    // not written yet
}

void fn_801C7A98() {
    // not written yet
}

void fn_801C7CC8() {
    // not written yet
}

void sym_CCreature_PickNewRetreatTarget() {
    // not written yet
}

void fn_801C7FD0() {
    // not written yet
}

int fn_801C80E4(Enemy*, int) {
    // not written yet
    return 0;
}

void fn_801C8264() {
    // not written yet
}

void sym_CCreature_PlayerBounceOffOfHeadEffect() {
    // not written yet
}

void fn_801C84A0() {
    // not written yet
}

void fn_801C88B8() {
    // not written yet
}
}
