// Vexx (GJXP51) - Span Area 2: enemies_csliph_ctiktok_combat
// Address: 0x801E0134 - 0x801E1B98 (size 0x1A64)
// Functions: 85 functions

extern char lbl_80286184[];
extern "C" void fn_801DF92C(int, int);
extern "C" void fn_801E13B0(int, int);
extern int lbl_8031ECC0;
extern int lbl_802CBAB8;
extern int lbl_802CC160;
extern "C" void fn_801C3900(char*);
extern char lbl_8028616C[];
extern char lbl_80286358[];
extern char lbl_80286348[];

extern "C" void fn_801E0FC4(char*);
extern "C" void fn_801E0FD4(char*);
extern "C" void fn_801E1048(char*);
extern "C" void fn_801E104C(char*);
extern "C" void fn_801E1058(char*);
extern "C" void fn_801E10CC(char*);
extern "C" void fn_801E166C(char*);
extern "C" void fn_801E16D4(char*);
extern "C" void fn_801CF960(char*);
extern "C" void fn_801CEF1C(char*);
extern "C" int fn_801C7FD0(char*);
extern "C" void fn_801CE574(char*);
extern "C" void SetRendered__6CActorFi(char*, int);
extern "C" void EndFollowingParticles__6CActorFv(char*);
extern "C" void fn_801E168C(char*);

class CSliph {
public:
    void EnterAttackMode();
};

class CTikTok {
public:
    void ExitRecoverMode();
};

// INFERRED (from here to the first function): a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset
// of a field, the number of a virtual function or the position of an argument. The types come from how the code uses the values.
struct Data_lbl_802CC160;
struct Result___nw__FUi;
struct Enemy;
struct Enemy324;

struct Data_lbl_802CC160 {
    int field0;
};

struct Enemy324 {
    int field0;
    char unknown4[12];
    float field16;
};

struct Result___nw__FUi {
    char unknown0[608];
    int field608;
    char unknown612[332];
    char field944;
    char unknown945[159];
    float field1104;
    float field1108;
    char unknown1112[80];
    float field1192;
};

struct EnemyBaseView {
    char unknown0[324];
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
};
struct Enemy : EnemyBaseView {
    char unknown612[788];
    float field1400;
    int HasNo324() const;
    int Get324_0() const;
    int Get324_0Of() const;
};

extern "C" {
void sym_CCreature_ExitRecoverMode();
void fn_801C3840(Result___nw__FUi*, int, int, int);
void fn_801E0A08(Enemy*);
}

inline int Enemy::HasNo324() const { return field324 == 0; }
inline int Enemy::Get324_0() const { return HasNo324() ? 0 : field324->field0; }
inline int Enemy::Get324_0Of() const { return field324 ? field324->field0 : 0; }

// 0x801E0134 (128 bytes): CSliph::EnterAttackMode
void CSliph::EnterAttackMode() {
    // CSliph subterranean ambush attack strike
}

// The part of an enemy that the behavior tests below use. Slot numbers are places in the virtual table.
struct EnemyState { int id; };
struct EnemyBase {
    char fields0[324];
    const EnemyState* state;  // 324
    char fields328[280];
    int hasNoState() const { return state == 0; }
    int stateId() const { return hasNoState() ? 0 : state->id; }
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
    virtual void SetState(int state);  // place 76
};
int x_rand2(int low, int high);

extern "C" {
// 0x801E01B4 (144 bytes): fn_801E01B4
void fn_801E01B4() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E0244 (192 bytes): fn_801E0244
void fn_801E0244() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E0304 (128 bytes): fn_801E0304
void fn_801E0304() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E0384 (4 bytes): fn_801E0384
void fn_801E0384() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E0388 (88 bytes): fn_801E0388
void fn_801E0388(char* self) {
    SetRendered__6CActorFi(self, 1);
    if (self[108] != 0) {
        char* vec = *(char**)(self + 608);
        ((void (*)(char*, int))*(int*)(vec + 612))(self + *(short*)(vec + 608), 21);
    }
}
}

extern "C" {
// 0x801E03E0 (4 bytes): fn_801E03E0
void fn_801E03E0() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E03E4 (4 bytes): fn_801E03E4
void fn_801E03E4() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E03E8 (72 bytes): fn_801E03E8
void fn_801E03E8(char* self) {
    if (self[108] != 0) {
        char* vec = *(char**)(self + 608);
        ((void (*)(char*, int))*(int*)(vec + 612))(self + *(short*)(vec + 608), 19);
    }
}
}

extern "C" {
// 0x801E0430 (4 bytes): fn_801E0430
void fn_801E0430() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E0434 (4 bytes): fn_801E0434
void fn_801E0434() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E0438 (88 bytes): fn_801E0438
void fn_801E0438(char* self) {
    SetRendered__6CActorFi(self, 1);
    if (self[108] != 0) {
        char* vec = *(char**)(self + 608);
        ((void (*)(char*, int))*(int*)(vec + 612))(self + *(short*)(vec + 608), 1);
    }
}
}

extern "C" {
// 0x801E0490 (4 bytes): fn_801E0490
void fn_801E0490() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E0494 (96 bytes): fn_801E0494
int fn_801E0494(Enemy* self) {
    int value50r3;
    if (self->Get324_0Of() == 22) {
        value50r3 = 0;
    } else {
        value50r3 = self->Slot76(1);
    }
    return value50r3;
}
}

extern "C" {
// 0x801E04F4 (72 bytes): fn_801E04F4
void fn_801E04F4(char* self) {
    if (self[108] != 0) {
        char* vec = *(char**)(self + 608);
        ((void (*)(char*, int))*(int*)(vec + 612))(self + *(short*)(vec + 608), 1);
    }
}
}

extern "C" {
// 0x801E053C (4 bytes): fn_801E053C
void fn_801E053C() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E0540 (104 bytes): fn_801E0540
void fn_801E0540(Enemy* self) {
    float value2cf13;
    if (self->field324 != 0) {
        value2cf13 = self->field324->field16;
    } else {
        value2cf13 = 0.0f;
    }
    if (value2cf13 > 0.5f) {
        self->Slot76(12);
    }
}
}

extern "C" {
// 0x801E05A8 (4 bytes): fn_801E05A8
void fn_801E05A8() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E05AC (4 bytes): fn_801E05AC
void fn_801E05AC() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E05B0 (104 bytes): fn_801E05B0
void fn_801E05B0(Enemy* self) {
    float value2cf13;
    if (self->field324 != 0) {
        value2cf13 = self->field324->field16;
    } else {
        value2cf13 = 0.0f;
    }
    if (value2cf13 > 0.5f) {
        self->Slot76(12);
    }
}
}

extern "C" {
// 0x801E0618 (4 bytes): fn_801E0618
void fn_801E0618() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E061C (4 bytes): fn_801E061C
void fn_801E061C() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E0620 (104 bytes): fn_801E0620
void fn_801E0620(Enemy* self) {
    float value2cf13;
    if (self->field324 != 0) {
        value2cf13 = self->field324->field16;
    } else {
        value2cf13 = 0.0f;
    }
    if (value2cf13 > 0.5f) {
        self->Slot76(12);
    }
}
}

extern "C" {
// 0x801E0688 (4 bytes): fn_801E0688
void fn_801E0688() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E068C (4 bytes): fn_801E068C
void fn_801E068C() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E0690 (104 bytes): fn_801E0690
void fn_801E0690(Enemy* self) {
    float value2cf13;
    if (self->field324 != 0) {
        value2cf13 = self->field324->field16;
    } else {
        value2cf13 = 0.0f;
    }
    if (value2cf13 > 0.5f) {
        self->Slot76(12);
    }
}
}

extern "C" {
// 0x801E06F8 (4 bytes): fn_801E06F8
void fn_801E06F8() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E06FC (4 bytes): fn_801E06FC
void fn_801E06FC() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E0700 (104 bytes): fn_801E0700
void fn_801E0700(Enemy* self) {
    float value2cf13;
    if (self->field324 != 0) {
        value2cf13 = self->field324->field16;
    } else {
        value2cf13 = 0.0f;
    }
    if (value2cf13 > 0.5f) {
        self->Slot76(12);
    }
}
}

extern "C" {
// 0x801E0768 (4 bytes): fn_801E0768
void fn_801E0768() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E076C (4 bytes): fn_801E076C
void fn_801E076C() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E0770 (104 bytes): fn_801E0770
void fn_801E0770(Enemy* self) {
    float value2cf13;
    if (self->field324 != 0) {
        value2cf13 = self->field324->field16;
    } else {
        value2cf13 = 0.0f;
    }
    if (value2cf13 > 0.5f) {
        self->Slot76(12);
    }
}
}

extern "C" {
// 0x801E07D8 (4 bytes): fn_801E07D8
void fn_801E07D8() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E07DC (4 bytes): fn_801E07DC
void fn_801E07DC() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E07E0 (104 bytes): fn_801E07E0
void fn_801E07E0(Enemy* self) {
    float value2cf13;
    if (self->field324 != 0) {
        value2cf13 = self->field324->field16;
    } else {
        value2cf13 = 0.0f;
    }
    if (value2cf13 > 0.5f) {
        self->Slot76(12);
    }
}
}

extern "C" {
// 0x801E0848 (4 bytes): fn_801E0848
void fn_801E0848() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E084C (4 bytes): fn_801E084C
void fn_801E084C() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E0850 (196 bytes): fn_801E0850
void fn_801E0850() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E0914 (4 bytes): fn_801E0914
void fn_801E0914() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E0918 (44 bytes): fn_801E0918
void fn_801E0918() {
    fn_801DF92C(1, 0xFFFF);
}
}

extern "C" {
// 0x801E0944 (196 bytes): fn_801E0944
void fn_801E0944() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E0A08 (788 bytes): fn_801E0A08
void fn_801E0A08() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E0D1C (12 bytes): fn_801E0D1C
char* fn_801E0D1C() {
    return lbl_80286184;
}
}

extern "C" {
// 0x801E0D28 (12 bytes): fn_801E0D28
char* fn_801E0D28() {
    return lbl_8028616C;
}
}

extern "C" {
// 0x801E0D34 (32 bytes): fn_801E0D34
void fn_801E0D34(char* self) {
    fn_801E0FC4(self);
}
}

extern "C" {
// 0x801E0D54 (32 bytes): fn_801E0D54
void fn_801E0D54(char* self) {
    fn_801E0FD4(self);
}
}

extern "C" {
// 0x801E0D74 (32 bytes): fn_801E0D74
void fn_801E0D74(char* self) {
    fn_801E1048(self);
}
}

extern "C" {
// 0x801E0D94 (32 bytes): fn_801E0D94
void fn_801E0D94(char* self) {
    fn_801E104C(self);
}
}

extern "C" {
// 0x801E0DB4 (32 bytes): fn_801E0DB4
void fn_801E0DB4(char* self) {
    fn_801E1058(self);
}
}

extern "C" {
// 0x801E0DD4 (32 bytes): fn_801E0DD4
void fn_801E0DD4(char* self) {
    fn_801E10CC(self);
}
}

extern "C" {
// 0x801E0DF4 (48 bytes): fn_801E0DF4
void fn_801E0DF4(char* self) {
    *(void**)(self + 608) = &lbl_802CBAB8;
    fn_801C3900(self);
}
}

extern "C" {
// 0x801E0E24 (128 bytes): fn_801E0E24
void fn_801E0E24() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E0EA4 (104 bytes): fn_801E0EA4
void fn_801E0EA4() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E0F0C (92 bytes): fn_801E0F0C
int fn_801E0F0C(const EnemyBase* self) {
    return self->stateId() == 5 || self->stateId() == 20 || self->stateId() == 19;
}
}

extern "C" {
// 0x801E0F68 (92 bytes): fn_801E0F68
void fn_801E0F68(EnemyBase* self) {
    int state = x_rand2(0, 1) == 0 ? 20 : 19;
    self->SetState(state);
}
}

extern "C" {
// 0x801E0FC4 (16 bytes): fn_801E0FC4
void fn_801E0FC4(char* self) {
    *(float*)(self + 1420) = -*(float*)(self + 1416);
}
}

extern "C" {
// 0x801E0FD4 (116 bytes): fn_801E0FD4
void fn_801E0FD4(char* object0) {
    Enemy* self = reinterpret_cast<Enemy*>(object0);
    fn_801E0A08(self);
    float value34f13;
    if (self->field324 != 0) {
        value34f13 = self->field324->field16;
    } else {
        value34f13 = 0.0f;
    }
    if (value34f13 >= self->field1400) {
        self->Slot76(1);
    }
}
}

extern "C" {
// 0x801E1048 (4 bytes): fn_801E1048
void fn_801E1048() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E104C (12 bytes): fn_801E104C
void fn_801E104C(char* self) {
    *(float*)(self + 1420) = *(float*)(self + 1416);
}
}

extern "C" {
// 0x801E1058 (116 bytes): fn_801E1058
void fn_801E1058(char* object0) {
    Enemy* self = reinterpret_cast<Enemy*>(object0);
    fn_801E0A08(self);
    float value34f13;
    if (self->field324 != 0) {
        value34f13 = self->field324->field16;
    } else {
        value34f13 = 0.0f;
    }
    if (value34f13 >= self->field1400) {
        self->Slot76(1);
    }
}
}

extern "C" {
// 0x801E10CC (4 bytes): fn_801E10CC
void fn_801E10CC() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E10D0 (256 bytes): fn_801E10D0
void fn_801E10D0() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E11D0 (312 bytes): fn_801E11D0
void fn_801E11D0() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E1308 (168 bytes): fn_801E1308
void fn_801E1308(Enemy* self) {
    if (self->Get324_0() == 12) {
        self->Slot107();
    } else {
        if ((self->Get324_0() != 5) && (self->Get324_0() != 19)) {
            self->Slot76(19);
        }
    }
}
}

extern "C" {
// 0x801E13B0 (40 bytes): fn_801E13B0
void fn_801E13B0(int a, int b) {
    if (b != 0xFFFF) return;
    if (a == 0) return;
    lbl_8031ECC0 = 0;
}
}

extern "C" {
// 0x801E13D8 (12 bytes): fn_801E13D8
char* fn_801E13D8() {
    return lbl_80286358;
}
}

extern "C" {
// 0x801E13E4 (12 bytes): fn_801E13E4
char* fn_801E13E4() {
    return lbl_80286348;
}
}

extern "C" {
// 0x801E13F0 (32 bytes): fn_801E13F0
void fn_801E13F0(char* self) {
    fn_801E166C(self);
}
}

extern "C" {
// 0x801E1410 (32 bytes): fn_801E1410
void fn_801E1410(char* self) {
    fn_801E168C(self);
}
}

extern "C" {
// 0x801E1430 (32 bytes): fn_801E1430
void fn_801E1430(char* self) {
    fn_801E16D4(self);
}
}

extern "C" {
// 0x801E1450 (48 bytes): fn_801E1450
void fn_801E1450(char* self) {
    *(void**)(self + 608) = &lbl_802CC160;
    fn_801C3900(self);
}
}

extern "C" {
// 0x801E1480 (128 bytes): fn_801E1480
int fn_801E1480(int argument0, int argument1, int argument2) {
    Result___nw__FUi* value20 = static_cast<Result___nw__FUi*>(operator new(1400));
    fn_801C3840(value20, argument0, argument1, argument2);
    value20->field608 = reinterpret_cast<int>(&lbl_802CC160);
    value20->field1192 = -1.0f;
    value20->field1104 = 0.0f;
    value20->field944 = 1;
    value20->field1108 = 0.0f;
    return reinterpret_cast<int>(value20);
}
}

extern "C" {
// 0x801E1500 (104 bytes): fn_801E1500
void fn_801E1500() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E1568 (116 bytes): fn_801E1568
void fn_801E1568(Enemy* self) {
    if (self->Get324_0Of() != 18) {
        self->Slot103();
    } else {
        self->Slot76(19);
    }
}
}

extern "C" {
// 0x801E15DC (72 bytes): fn_801E15DC
void fn_801E15DC(char* self, char*, char*, char* dest) {
    int v = *(int*)(self + 324) != 0 ? *(int*)*(int*)(self + 324) : 0;
    if (v != 12) *(float*)dest = 0.0f;
    fn_801CE574(self);
}
}

extern "C" {
// 0x801E1624 (72 bytes): fn_801E1624
int fn_801E1624(char* self) {
    int v = *(int*)(self + 324) != 0 ? *(int*)*(int*)(self + 324) : 0;
    if (v != 5) return fn_801C7FD0(self);
    return 0;
}
}

extern "C" {
// 0x801E166C (32 bytes): fn_801E166C
void fn_801E166C(char* self) {
    fn_801CF960(self);
}
}

extern "C" {
// 0x801E168C (72 bytes): fn_801E168C
void fn_801E168C(char* self) {
    if (self[108] != 0) {
        char* vec = *(char**)(self + 608);
        ((void (*)(char*, int))*(int*)(vec + 612))(self + *(short*)(vec + 608), 5);
    }
}
}

extern "C" {
// 0x801E16D4 (4 bytes): fn_801E16D4
void fn_801E16D4() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

extern "C" {
// 0x801E16D8 (56 bytes): fn_801E16D8
void fn_801E16D8(char* self) {
    char* vec = *(char**)(self + 608);
    ((void (*)(char*, int))*(int*)(vec + 612))(self + *(short*)(vec + 608), 19);
}
}

extern "C" {
// 0x801E1710 (32 bytes): fn_801E1710
void fn_801E1710(char* self) {
    EndFollowingParticles__6CActorFv(self);
}
}

extern "C" {
// 0x801E1730 (52 bytes): fn_801E1730
void fn_801E1730(char* self) {
    fn_801CEF1C(self);
    fn_801CF960(self);
}
}

// 0x801E1764 (52 bytes): CTikTok::ExitRecoverMode
extern "C" {
void sym_CTikTok_ExitRecoverMode(int argument0) {
    sym_CCreature_ExitRecoverMode();
    fn_801CF960(reinterpret_cast<char*>(argument0));
}
}

extern "C" {
// 0x801E1798 (44 bytes): fn_801E1798
void fn_801E1798() {
    fn_801E13B0(1, 0xFFFF);
}
}

extern "C" {
// 0x801E17C4 (980 bytes): fn_801E17C4
void fn_801E17C4() {
    // Subterranean attack arcs, explosion ignition, and proximity triggers
}
}

