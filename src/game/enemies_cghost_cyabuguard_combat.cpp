// Vexx (GJXP51) - Span Area 2: enemies_cghost_cyabuguard_combat
// Address: 0x801E1B98 - 0x801E4414 (size 0x287C)
// Functions: 96 functions


extern "C" {
extern char lbl_802864A8[];
extern char lbl_80286494[];
extern char lbl_80286508[];
extern char lbl_80286500[];
extern char lbl_80286550[];
extern char lbl_8028653C[];
extern char lbl_802866C8[];
extern char lbl_802866AC[];
extern char lbl_802CD588[];
extern char lbl_802CCEC8[];
extern char lbl_802CC808[];
extern char lbl_802CDC48[];
extern char lbl_80286528[];
extern char lbl_80286590[];
extern void* lbl_802A7E1C;
extern void* lbl_802A7E18;
extern const float lbl_80286604;
extern const float lbl_80286608;
extern const float lbl_8028660C;
extern const float lbl_8028662C;
extern const float lbl_802867E4;
extern int lbl_8031ECC8;
extern int lbl_8031ECD8;
extern int lbl_802867F8[];
int x_rand2__Fii(int, int);

void fn_801C3900(void*);
void* __nw__FUi(unsigned int);
void __ct__6CActorFPCcPCcPCc_800BA2D4(void*, const char*, const char*, const char*);
extern int lbl_802CE2F0;
void* fn_801C3840(void*, void*, void*, void*);
void* Player__6CLevelCFi(int, int);
void fn_801CEFEC(void*);
void fn_801D3518(void*, void*);
void fn_801CF914(void*, void*);
void fn_801C3A0C(void*);
void fn_800D6AB4(void*, float);
void fn_801C7148(void*, float);
void fn_801C4A18(void*, float);
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int fn_801CDF4C(void*, void*);
extern char lbl_80286738[];
void fn_801CF960(void*);
void fn_801C9754(void*);
void fn_801CEF1C(void*);
void fn_801E30A4(char*);
void fn_801E30E4(char*);
void fn_801E312C(void*);
void fn_801E3C94(void*);
void fn_801E3D08(void*, float);
void fn_801E3DD4(void*);
void fn_801E3DD8(void*);
void fn_801E3DDC(void*);
void fn_801E3EB0(void*);
void fn_801E25F4(char*, unsigned short);
}

static inline void VCall0(char* self, int entry) {
    char* t = *(char**)(self + 608);
    void (*fn)(char*) = *(void (**)(char*))(t + entry + 4);
    fn(self + *(short*)(t + entry));
}
static inline void VCall1(char* self, int entry, int arg) {
    char* t = *(char**)(self + 608);
    void (*fn)(char*, int) = *(void (**)(char*, int))(t + entry + 4);
    fn(self + *(short*)(t + entry), arg);
}
static inline void VCallF(char* self, int entry, float arg) {
    char* t = *(char**)(self + 608);
    void (*fn)(char*, float) = *(void (**)(char*, float))(t + entry + 4);
    fn(self + *(short*)(t + entry), arg);
}
static inline void VCall3(char* self, int entry, int a, int b, void* c) {
    char* t = *(char**)(self + 608);
    void (*fn)(char*, int, int, void*) = *(void (**)(char*, int, int, void*))(t + entry + 4);
    fn(self + *(short*)(t + entry), a, b, c);
}
static inline void VCall4(char* self, int entry, int a, int b, void* c, void* d) {
    char* t = *(char**)(self + 608);
    void (*fn)(char*, int, int, void*, void*) = *(void (**)(char*, int, int, void*, void*))(t + entry + 4);
    fn(self + *(short*)(t + entry), a, b, c, d);
}
static inline int VCall1R(char* self, int entry, int arg) {
    char* t = *(char**)(self + 608);
    int (*fn)(char*, int) = *(int (**)(char*, int))(t + entry + 4);
    return fn(self + *(short*)(t + entry), arg);
}

class CGhost {
public:
    void EnterFadeAwayMode();
};

class CYabuGuard {
public:
    void ExitRecoverMode();
};

// INFERRED (from here to the first function): a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset
// of a field, the number of a virtual function or the position of an argument. The types come from how the code uses the values.
struct Data_lbl_802CDC48;
struct Local8_fn_801E41A0;
struct Argument1_fn_801E2778;
struct Argument1_fn_801E281C;
struct Argument3_fn_801E2938;
struct Argument1_fn_801E3B30;
struct Argument0_fn_801E409C;
struct Result_Player__6CLevelCFi;
struct Result_Player__6CLevelCFi_324;
struct Result___nw__FUi;
struct Result_fn_800D4DD4;
struct Enemy;
struct Enemy324;
struct EnemyIn1328;
struct EnemyIn1356;

struct Enemy324 {
    int field0;
};

struct Data_lbl_802CDC48 {
    int field0;
};

struct Argument3_fn_801E2938 {
    float field0;
};

struct Local8_fn_801E41A0 {
    char unknown0[64];
};

struct Result_Player__6CLevelCFi_324 {
    int field0;
};

struct Argument1_fn_801E2778 {
    char unknown0[52];
    int field52;
};

struct Argument1_fn_801E281C {
    char unknown0[2220];
    int field2220;
};

struct Argument1_fn_801E3B30 {
    char unknown0[2220];
    int field2220;
};

struct Result_fn_800D4DD4 {
    char unknown0[232];
    int field232;
    int field236;
};

struct Argument0_fn_801E409C {
    char unknown0[88];
    int field88;
    char unknown92[1276];
    char field1368[4];
};

struct EnemyIn1356 {
    int field0;
    int field4;
    int field8;
    void DoEnemyIn13560(int value0, int value1, int value2);
};

struct Result_Player__6CLevelCFi {
    char unknown0[324];
    Result_Player__6CLevelCFi_324* field324;
    int Get324_0Of() const;
};

struct EnemyIn1328 {
    int field0;
    int field4;
    int field8;
    int DoEnemyIn13280() const;
    int DoEnemyIn13281() const;
};

struct Result___nw__FUi {
    char unknown0[608];
    int field608;
    char unknown612[335];
    char field947;
    char unknown948[452];
    float field1400;
    float field1404;
    float field1408;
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
    virtual int Slot99();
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
    char unknown612[288];
    float field900;
    float field904;
    float field908;
    char unknown912[29];
    char field941;
    char unknown942[354];
    float field1296;
    char unknown1300[4];
    int field1304;
    char unknown1308[4];
    int field1312;
    char field1316[4];
    char unknown1320[8];
    EnemyIn1328 field1328;
    int field1340;
    char field1344[4];
    char unknown1348[8];
    EnemyIn1356 field1356;
    char unknown1368[32];
    union { float field1400; int field1400i; };
    float field1404;
    float field1408;
    int HasNo324() const;
    int Get324_0() const;
    int Get324_0Of() const;
};

extern "C" {
void sym_CCreature_ExitRecoverMode();
void GetHotPoint__6CActorCFiR7matrix4(int, int, Local8_fn_801E41A0*);
void __as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(void*, void*);
int __cl__Ct8safe_ptr1Z6CActor(void*);
void fn_800BB824(int, Local8_fn_801E41A0*);
void fn_800C812C(int);
void fn_800CB864(Enemy*, int, int, float);
int fn_800D25C0(int);
Result_fn_800D4DD4* fn_800D4DD4(int, int);
float fn_800D6A94(Enemy*);
float fn_801C7760(Argument0_fn_801E409C*);
void fn_801C84A0(Enemy*, Argument1_fn_801E3B30*);
void fn_801C88B8(Enemy*, Argument1_fn_801E2778*, int, int);
void fn_801CE478(Enemy*, Argument1_fn_801E281C*);
void fn_801CE574(Enemy*, int, int, Argument3_fn_801E2938*);
void fn_801CE820(Argument0_fn_801E409C*, float);
float x_frand__Fff(float, float);
}

inline void EnemyIn1356::DoEnemyIn13560(int value0, int value1, int value2) {
    (this)->field0 = value0;
    (this)->field4 = value1;
    (this)->field8 = value2;
}
inline int Result_Player__6CLevelCFi::Get324_0Of() const { return field324 ? field324->field0 : 0; }
inline int EnemyIn1328::DoEnemyIn13280() const {
    return (this)->field4;
}
inline int EnemyIn1328::DoEnemyIn13281() const {
    return (this)->field8;
}
inline int Enemy::HasNo324() const { return field324 == 0; }
inline int Enemy::Get324_0() const { return HasNo324() ? 0 : field324->field0; }
inline int Enemy::Get324_0Of() const { return field324 ? field324->field0 : 0; }

// 0x801E1B98 (252 bytes): CGhost::EnterFadeAwayMode
void CGhost::EnterFadeAwayMode() {
    // CGhost intangible phase out
}

extern "C" {
// 0x801E1C94 (208 bytes): fn_801E1C94
void fn_801E1C94() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E1D64 (1076 bytes): fn_801E1D64
void fn_801E1D64() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E2198 (164 bytes): fn_801E2198
void fn_801E2198() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E223C (720 bytes): fn_801E223C
void fn_801E223C() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E250C (232 bytes): fn_801E250C
void fn_801E250C() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E25F4 (40 bytes): fn_801E25F4
extern "C" void fn_801E25F4(char* self, unsigned short arg) {
    if (arg == 0xFFFF && self != 0) {
        lbl_8031ECC8 = 0;
    }
}
}

extern "C" {
// 0x801E261C (12 bytes): fn_801E261C
extern "C" const char* fn_801E261C() {
    return lbl_802864A8;
}
}

extern "C" {
// 0x801E2628 (12 bytes): fn_801E2628
extern "C" const char* fn_801E2628() {
    return lbl_80286494;
}
}

extern "C" {
// 0x801E2634 (52 bytes): fn_801E2634
extern "C" void fn_801E2634(char* self) {
    VCall0(self, 1696);
}
}

extern "C" {
// 0x801E2668 (52 bytes): fn_801E2668
extern "C" void fn_801E2668(char* self) {
    VCall0(self, 1704);
}
}

extern "C" {
// 0x801E269C (52 bytes): fn_801E269C
extern "C" void fn_801E269C(char* self) {
    VCall0(self, 1712);
}
}

extern "C" {
// 0x801E26D0 (72 bytes): fn_801E26D0
extern "C" void fn_801E26D0(char* self) {
    fn_801C3A0C(self);
    self[944] = 1;
    self[947] = 1;
    fn_800D6AB4(self, lbl_80286604);
}
}

extern "C" {
// 0x801E2718 (96 bytes): fn_801E2718
extern "C" void fn_801E2718(char* self, float dt) {
    fn_801C7148(self, dt);
    VCallF(self, 976, dt);
    fn_801C4A18(self, dt);
}
}

extern "C" {
// 0x801E2778 (164 bytes): fn_801E2778
void fn_801E2778(Enemy* self, Argument1_fn_801E2778* argument1, int argument2, int argument3) {
    int value34r9 = 1;
    if ((argument1->field52 & 2) == 0) {
        value34r9 = 0;
    }
    if ((value34r9 != 0) && (self->Get324_0Of() != 19)) {
        self->field1400i = 1;
        self->Slot76(19);
    }
    fn_801C88B8(self, argument1, argument2, argument3);
}
}

extern "C" {
// 0x801E281C (160 bytes): fn_801E281C
void fn_801E281C(Enemy* self, Argument1_fn_801E281C* argument1) {
    if (argument1->field2220 == 2) {
        self->field941 = 1;
        fn_800CB864(self, 1, 1, 0.0f);
    } else {
        if (self->Slot99() != 0) {
            fn_801CE478(self, argument1);
            self->Slot76(19);
        }
    }
}
}

extern "C" {
// 0x801E28BC (124 bytes): fn_801E28BC
void fn_801E28BC() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E2938 (116 bytes): fn_801E2938
void fn_801E2938(Enemy* self, int argument1, int argument2, Argument3_fn_801E2938* argument3) {
    if (self->Slot99() == 0) {
        argument3->field0 = 0.0f;
    }
    fn_801CE574(self, argument1, argument2, argument3);
}
}

extern "C" {
// 0x801E29AC (4 bytes): fn_801E29AC
void fn_801E29AC() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E29B0 (4 bytes): fn_801E29B0
void fn_801E29B0() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E29B4 (4 bytes): fn_801E29B4
void fn_801E29B4() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E29B8 (28 bytes): fn_801E29B8
extern "C" void fn_801E29B8(char* self) {
    *(int*)(self + 548) &= 0xFFFFFFF7;
    *(int*)(self + 544) |= 10;
}
}

extern "C" {
// 0x801E29D4 (32 bytes): fn_801E29D4
extern "C" void fn_801E29D4(char* self) {
    *(int*)(self + 544) &= ~8;
    *(int*)(self + 544) &= ~2;
    *(int*)(self + 548) |= 8;
}
}

extern "C" {
// 0x801E29F4 (68 bytes): fn_801E29F4
extern "C" void fn_801E29F4(char* self) {
    VCall3(self, 104, 6, (int)self, lbl_802A7E1C);
}
}

extern "C" {
// 0x801E2A38 (176 bytes): fn_801E2A38
void fn_801E2A38() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E2AE8 (4 bytes): fn_801E2AE8
void fn_801E2AE8() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E2AEC (144 bytes): fn_801E2AEC
void fn_801E2AEC(Enemy* self) {
    if (fn_800D6A94(self) < 0.4f) {
        self->Slot117(0.0f);
        if (fn_800D6A94(self) < 0.001f) {
            self->Slot76(2);
        }
    }
}
}

extern "C" {
// 0x801E2B7C (148 bytes): fn_801E2B7C
void fn_801E2B7C() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E2C10 (120 bytes): fn_801E2C10
extern "C" void fn_801E2C10(char* self) {
    VCall3(self, 104, 6, (int)self, lbl_802A7E18);
    VCallF(self, 936, lbl_8028662C);
    fn_801CF960(self);
}
}

extern "C" {
// 0x801E2C88 (68 bytes): fn_801E2C88
extern "C" void fn_801E2C88(char* self) {
    if (self[108]) {
        VCall0(self, 440);
    }
}
}

extern "C" {
// 0x801E2CCC (12 bytes): fn_801E2CCC
extern "C" const char* fn_801E2CCC() {
    return lbl_80286508;
}
}

extern "C" {
// 0x801E2CD8 (12 bytes): fn_801E2CD8
extern "C" const char* fn_801E2CD8() {
    return lbl_80286500;
}
}

extern "C" {
// 0x801E2CE4 (48 bytes): fn_801E2CE4
extern "C" void fn_801E2CE4(char* self) {
    *(void**)(self + 608) = lbl_802CD588;
    fn_801C3900(self);
}
}

extern "C" {
// 0x801E2D14 (100 bytes): fn_801E2D14
extern "C" char* fn_801E2D14(char* a, char* b, char* c) {
    char* mem = (char*)__nw__FUi(1408);
    fn_801C3840(mem, a, b, c);
    *(int*)(mem + 1400) = 0;
    *(void**)(mem + 608) = lbl_802CCEC8;
    return mem;
}
}

extern "C" {
// 0x801E2D78 (104 bytes): fn_801E2D78
extern "C" int fn_801E2D78(char* self, char* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80286528) != 0) {
        result = 1;
    } else if (fn_801CDF4C(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x801E2DE0 (116 bytes): fn_801E2DE0
void fn_801E2DE0() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E2E54 (56 bytes): fn_801E2E54
extern "C" void fn_801E2E54(char* self) {
    VCall1(self, 608, 5);
}
}

extern "C" {
// 0x801E2E8C (104 bytes): fn_801E2E8C
extern "C" void fn_801E2E8C(char* self) {
    if (!self[108]) {
        void* player = Player__6CLevelCFi(*(int*)(self + 88), 0);
        if (*(int*)((char*)player + 64) & 0x40000) {
            return;
        }
    }
    VCall1(self, 608, 19);
}
}

extern "C" {
// 0x801E2EF4 (12 bytes): fn_801E2EF4
extern "C" const char* fn_801E2EF4() {
    return lbl_80286550;
}
}

extern "C" {
// 0x801E2F00 (12 bytes): fn_801E2F00
extern "C" const char* fn_801E2F00() {
    return lbl_8028653C;
}
}

extern "C" {
// 0x801E2F0C (32 bytes): fn_801E2F0C
extern "C" void fn_801E2F0C(char* self) {
    fn_801E30A4(self);
}
}

extern "C" {
// 0x801E2F2C (32 bytes): fn_801E2F2C
extern "C" void fn_801E2F2C(char* self) {
    fn_801E30E4(self);
}
}

extern "C" {
// 0x801E2F4C (32 bytes): fn_801E2F4C
extern "C" void fn_801E2F4C(char* self) {
    fn_801E312C(self);
}
}

extern "C" {
// 0x801E2F6C (48 bytes): fn_801E2F6C
extern "C" void fn_801E2F6C(char* self) {
    *(void**)(self + 608) = lbl_802CD588;
    fn_801C3900(self);
}
}

extern "C" {
// 0x801E2F9C (104 bytes): fn_801E2F9C
extern "C" char* fn_801E2F9C(char* a, char* b, char* c) {
    char* mem = (char*)__nw__FUi(1416);
    fn_801C3840(mem, a, b, c);
    *(int*)(mem + 1400) = 0;
    *(int*)(mem + 1408) = 0;
    *(void**)(mem + 608) = lbl_802CC808;
    return mem;
}
}

extern "C" {
// 0x801E3004 (104 bytes): fn_801E3004
extern "C" int fn_801E3004(char* self, char* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80286590) != 0) {
        result = 1;
    } else if (fn_801CDF4C(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x801E306C (56 bytes): fn_801E306C
extern "C" void fn_801E306C(char* self) {
    VCall1(self, 608, 20);
}
}

extern "C" {
// 0x801E30A4 (64 bytes): fn_801E30A4
extern "C" void fn_801E30A4(char* self) {
    void* player = Player__6CLevelCFi(*(int*)(self + 88), 0);
    fn_801CF914(self, player);
}
}

extern "C" {
// 0x801E30E4 (72 bytes): fn_801E30E4
extern "C" void fn_801E30E4(char* self) {
    if (self[108]) {
        VCall1(self, 608, 5);
    }
}
}

extern "C" {
// 0x801E312C (4 bytes): fn_801E312C
void fn_801E312C() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E3130 (188 bytes): fn_801E3130
void fn_801E3130() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E31EC (44 bytes): fn_801E31EC
extern "C" void fn_801E31EC(char* self) {
    fn_801E25F4((char*)1, 0xFFFF);
}
}

extern "C" {
// 0x801E3218 (312 bytes): fn_801E3218
void fn_801E3218() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E3350 (396 bytes): fn_801E3350
void fn_801E3350() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E34DC (448 bytes): fn_801E34DC
void fn_801E34DC() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E369C (248 bytes): fn_801E369C
void fn_801E369C() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E3794 (40 bytes): fn_801E3794
void fn_801E3794(int a, int b) {
    if (b != 0xFFFF) return;
    if (a == 0) return;
    lbl_8031ECD8 = 0;
}
}

extern "C" {
// 0x801E37BC (12 bytes): fn_801E37BC
extern "C" const char* fn_801E37BC() {
    return lbl_802866C8;
}
}

extern "C" {
// 0x801E37C8 (12 bytes): fn_801E37C8
extern "C" const char* fn_801E37C8() {
    return lbl_802866AC;
}
}

extern "C" {
// 0x801E37D4 (32 bytes): fn_801E37D4
extern "C" void fn_801E37D4(char* self) {
    fn_801E3C94(self);
}
}

extern "C" {
// 0x801E37F4 (32 bytes): fn_801E37F4
extern "C" void fn_801E37F4(char* self, float number1) {
    fn_801E3D08(self, number1);
}
}

extern "C" {
// 0x801E3814 (32 bytes): fn_801E3814
extern "C" void fn_801E3814(char* self) {
    fn_801E3DD4(self);
}
}

extern "C" {
// 0x801E3834 (32 bytes): fn_801E3834
extern "C" void fn_801E3834(char* self) {
    fn_801E3DD8(self);
}
}

extern "C" {
// 0x801E3854 (32 bytes): fn_801E3854
extern "C" void fn_801E3854(char* self) {
    fn_801E3DDC(self);
}
}

extern "C" {
// 0x801E3874 (32 bytes): fn_801E3874
extern "C" void fn_801E3874(char* self) {
    fn_801E3EB0(self);
}
}

extern "C" {
// 0x801E3894 (48 bytes): fn_801E3894
extern "C" void fn_801E3894(char* self) {
    *(void**)(self + 608) = lbl_802CDC48;
    fn_801C3900(self);
}
}

extern "C" {
// 0x801E38C4 (120 bytes): fn_801E38C4
int fn_801E38C4(int argument0, int argument1, int argument2) {
    Result___nw__FUi* value20 = static_cast<Result___nw__FUi*>(operator new(1416));
    fn_801C3840(reinterpret_cast<void*>(value20), reinterpret_cast<void*>(argument0), reinterpret_cast<void*>(argument1), reinterpret_cast<void*>(argument2));
    value20->field608 = reinterpret_cast<int>(&lbl_802CDC48);
    value20->field1404 = 0.0f;
    value20->field1400 = 0.0f;
    value20->field1408 = 0.0f;
    value20->field947 = 1;
    return reinterpret_cast<int>(value20);
}
}

extern "C" {
// 0x801E393C (52 bytes): fn_801E393C
void fn_801E393C(char* self) {
    fn_801C3A0C(self);
    self[109] = 0;
}
}

extern "C" {
// 0x801E3970 (104 bytes): fn_801E3970
int fn_801E3970(char* self, char* arg) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(arg, self, lbl_80286738) != 0) result = 1;
    else if (fn_801CDF4C(self, arg) != 0) result = 1;
    return result;
}
}

extern "C" {
// 0x801E39D8 (64 bytes): fn_801E39D8
int fn_801E39D8() {
    const int* values = lbl_802867F8;
    return values[x_rand2__Fii(0, 1)];
}
}

extern "C" {
// 0x801E3A18 (68 bytes): fn_801E3A18
int fn_801E3A18(Enemy* self) {
    return (self->Get324_0() == 19) || (self->Get324_0() == 20);
}
}

extern "C" {
// 0x801E3A5C (44 bytes): fn_801E3A5C
extern "C" int fn_801E3A5C(char* self, int mode) {
    int result = 0;
    if (mode == 6 || (mode == 16 && self[941] != 0)) result = 1;
    return result;
}
}

extern "C" {
// 0x801E3A88 (60 bytes): fn_801E3A88
extern "C" void fn_801E3A88(char* self) {
    int* pMode = *(int**)(self + 324);
    int mode = 0;
    if (pMode != 0) {
        mode = *pMode;
    }
    if (mode != 6) {
        fn_801C9754(self);
    }
}
}

extern "C" {
// 0x801E3AC4 (108 bytes): fn_801E3AC4
void fn_801E3AC4(Enemy* self) {
    float value24 = x_frand__Fff(0.0f, 1.0f);
    int choice54r4 = value24 <= self->field1408 ? 19 : 5;
    self->Slot76(choice54r4);
}
}

extern "C" {
// 0x801E3B30 (116 bytes): fn_801E3B30
void fn_801E3B30(Enemy* self, Argument1_fn_801E3B30* argument1) {
    if (self->Get324_0Of() != 6) {
        fn_801C84A0(self, argument1);
    } else {
        if (argument1->field2220 == 2) {
            self->field941 = 1;
            fn_800CB864(self, 1, 1, 0.0f);
        }
    }
}
}

extern "C" {
// 0x801E3BA4 (8 bytes): fn_801E3BA4
extern "C" int fn_801E3BA4() {
    return 0;
}
}

extern "C" {
// 0x801E3BAC (8 bytes): fn_801E3BAC
extern "C" int fn_801E3BAC() {
    return 0;
}
}

extern "C" {
// 0x801E3BB4 (168 bytes): fn_801E3BB4
void fn_801E3BB4() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E3C5C (56 bytes): fn_801E3C5C
extern "C" void fn_801E3C5C(char* self) {
    VCall1(self, 608, 1);
}
}

extern "C" {
// 0x801E3C94 (116 bytes): fn_801E3C94
void fn_801E3C94(void* object0) {
    Enemy* self = reinterpret_cast<Enemy*>(object0);
    self->field1404 = 0.0f;
    self->field1340 = self->field1312;
    self->field1296 = 1.0f;
    __as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(&self->field1344, &self->field1316);
    self->field1356.DoEnemyIn13560(self->field1328.field0, self->field1328.DoEnemyIn13280(), self->field1328.DoEnemyIn13281());
}
}

extern "C" {
// 0x801E3D08 (204 bytes): fn_801E3D08
void fn_801E3D08(void* object0, float number1) {
    Enemy* self = reinterpret_cast<Enemy*>(object0);
    int value38r3;
    if (self->field1312 == 1) {
        value38r3 = __cl__Ct8safe_ptr1Z6CActor(&self->field1316);
    } else {
        value38r3 = 0;
    }
    self->field1296 = 1.0f;
    if (value38r3 == 0) {
        self->field908 = 1.0f;
        self->field904 = 1.0f;
        self->Slot100();
    } else {
        if (self->field108 != 0) {
            float value7c = self->field1404;
            self->field1404 = value7c + number1;
            if (value7c + number1 >= self->field1400) {
                self->Slot76(20);
            }
        }
    }
}
}

extern "C" {
// 0x801E3DD4 (4 bytes): fn_801E3DD4
void fn_801E3DD4() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E3DD8 (4 bytes): fn_801E3DD8
void fn_801E3DD8() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E3DDC (212 bytes): fn_801E3DDC
void fn_801E3DDC() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E3EB0 (4 bytes): fn_801E3EB0
void fn_801E3EB0() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E3EB4 (128 bytes): fn_801E3EB4
void fn_801E3EB4(Enemy* self) {
    self->field1296 = 1.0f;
    if (self->field1304 != 0) {
        int value2c = self->field88;
        Result_Player__6CLevelCFi* value34 = reinterpret_cast<Result_Player__6CLevelCFi*>(Player__6CLevelCFi(value2c, 0));
        if (value34->Get324_0Of() != 214) {
            self->Slot103();
        }
    }
}
}

extern "C" {
// 0x801E3F34 (164 bytes): fn_801E3F34
void fn_801E3F34() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

extern "C" {
// 0x801E3FD8 (56 bytes): fn_801E3FD8
extern "C" void fn_801E3FD8(char* self) {
    fn_801CEF1C(self);
    *(float*)(self + 900) = lbl_802867E4;
}
}

extern "C" {
// 0x801E4010 (72 bytes): fn_801E4010
void fn_801E4010(char* self) {
    char* sub = self + 1368;
    fn_801CEFEC(self);
    void* player = Player__6CLevelCFi(*(int*)(self + 88), 0);
    fn_801D3518(sub, player);
}
}

// 0x801E4058 (68 bytes): CYabuGuard::ExitRecoverMode
extern "C" {
void sym_CYabuGuard_ExitRecoverMode(Enemy* self) {
    self->field1296 = 1.0f;
    sym_CCreature_ExitRecoverMode();
    self->field900 = 1.0f;
}
}

extern "C" {
// 0x801E409C (112 bytes): fn_801E409C
void fn_801E409C(Argument0_fn_801E409C* argument0, float number1) {
    if (fn_801C7760(argument0) > 0.0f) {
        int value30 = argument0->field88;
        fn_801D3518(&argument0->field1368, reinterpret_cast<void*>(reinterpret_cast<Result_Player__6CLevelCFi*>(Player__6CLevelCFi(value30, 0))));
    }
    fn_801CE820(argument0, number1);
}
}

extern "C" {
// 0x801E410C (104 bytes): fn_801E410C
void fn_801E410C(char* self) {
    float v = *(int*)(self + 324) != 0 ? *(float*)(*(int*)(self + 324) + 16) : 0.0f;
    if (v > 0.5f) {
        char* vec = *(char**)(self + 608);
        ((void (*)(char*, int))*(int*)(vec + 612))(self + *(short*)(vec + 608), 6);
    }
}
}

extern "C" {
// 0x801E4174 (44 bytes): fn_801E4174
void fn_801E4174() {
    fn_801E3794(1, 0xFFFF);
}
}

extern "C" {
// 0x801E41A0 (128 bytes): fn_801E41A0
void fn_801E41A0(int argument0) {
    Local8_fn_801E41A0 local8;
    int value14 = fn_800D25C0(argument0);
    if (value14 != 0) {
        Result_fn_800D4DD4* value28 = fn_800D4DD4(value14, argument0);
        if ((value28 != 0) && value28->field236 >= 0 && value28->field232 >= 0) {
            GetHotPoint__6CActorCFiR7matrix4(value14, value28->field232, &local8);
            fn_800BB824(argument0, &local8);
        }
    }
    fn_800C812C(argument0);
}
}

extern "C" {
// 0x801E4220 (92 bytes): fn_801E4220
char* fn_801E4220(char* a, char* b, char* c) {
    char* mem = (char*)__nw__FUi(616);
    __ct__6CActorFPCcPCcPCc_800BA2D4(mem, a, b, c);
    *(void**)(mem + 608) = &lbl_802CE2F0;
    return mem;
}
}

extern "C" {
// 0x801E427C (408 bytes): fn_801E427C
void fn_801E427C() {
    // Ghostly phase shift, weapon collision, and guard response routine
}
}

