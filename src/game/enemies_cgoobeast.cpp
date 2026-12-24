// Vexx (GJXP51): enemies_cgoobeast
// 21 of 44 functions written. The others are empty stubs.
//
// INFERRED: a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset of a field, the number of a virtual
// function or the position of an argument. The types come from how the code uses the values.

struct Data_lbl_80284B9C;
struct Data_lbl_80284BA4;
struct Data_lbl_80284BDC;
struct Data_lbl_80284BE4;
struct Data_lbl_80284C1C;
struct Data_lbl_80284C24;
struct Data_lbl_80284DB0;
struct Data_lbl_802C6418;
struct Argument0_CGeneralAiCTargetoperator;
struct Argument3_CGooBeastHandleAttackFromPlayer;
struct Argument0_fn_801D3518;
struct Argument0_fn_801D3550;
struct Argument0_fn_801D3550_In16;
struct Argument1_fn_801D3550;
struct Argument0_fn_801D5854;
struct Result_Player__6CLevelCFi;
struct Result___nw__FUi;
struct Result___rf__17safe_ptrCFv;
struct Enemy;
struct Enemy324;
struct Enemy512;

struct Argument0_fn_801D3550_In16 {
    int field0;
    int field4;
    int field8;
    void DoArgument0_fn_801D3550_In160(int value0, int value1, int value2);
};

struct Data_lbl_80284B9C {
    int field0;
};

struct Data_lbl_80284BA4 {
    int field0;
};

struct Data_lbl_80284BE4 {
    int field0;
};

struct Data_lbl_80284C1C {
    int field0;
};

struct Data_lbl_80284C24 {
    int field0;
};

struct Data_lbl_802C6418 {
    int field0;
};

struct Data_lbl_80284DB0 {
    int field0;
};

struct Data_lbl_80284BDC {
    int field0;
};

struct Enemy512 {
    char unknown0[4];
    float field4;
};

struct Enemy324 {
    char unknown0[16];
    float field16;
};

struct Argument0_fn_801D3518 {
    int field0;
    char field4[4];
};

struct Argument3_CGooBeastHandleAttackFromPlayer {
    float field0;
};

struct Argument0_fn_801D5854 {
    char unknown0[88];
    int field88;
};

struct Argument1_fn_801D3550 {
    int field0;
    int field4;
    int field8;
};

struct Argument0_CGeneralAiCTargetoperator {
    int field0;
    char field4[4];
    char unknown8[8];
    char field16[4];
};

struct Argument0_fn_801D3550 {
    int field0;
    char field4[4];
    char unknown8[8];
    Argument0_fn_801D3550_In16 field16;
};

struct Result___nw__FUi {
    char unknown0[608];
    int field608;
    char unknown612[788];
    char field1400[4];
    char unknown1404[8];
    float field1412;
    int field1416;
    int field1420;
};

struct Result___rf__17safe_ptrCFvBase {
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
};
struct Result___rf__17safe_ptrCFv : Result___rf__17safe_ptrCFvBase {

};

struct Result_Player__6CLevelCFiBase {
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
    virtual void Slot54(Argument0_fn_801D5854*, int, int, int);
};
struct Result_Player__6CLevelCFi : Result_Player__6CLevelCFiBase {
    char unknown612[492];
    float field1104;
};

struct EnemyBase {
    char unknown0[88];
    int field88;
    char unknown92[16];
    unsigned char field108;
    char unknown109[215];
    Enemy324* field324;
    char unknown328[184];
    Enemy512* field512;
    char unknown516[92];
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
    virtual void Slot13(int, Enemy*, int);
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
    virtual void Slot141();
};
struct Enemy : EnemyBase {
    char unknown612[329];
    char field941;
    char unknown942[458];
    char field1400[4];
    char unknown1404[8];
    float field1412;
    char unknown1416[88];
    int field1504;
};

extern "C" {
extern Data_lbl_80284B9C lbl_80284B9C;
extern Data_lbl_80284BA4 lbl_80284BA4;
extern Data_lbl_80284BDC lbl_80284BDC;
extern Data_lbl_80284BE4 lbl_80284BE4;
extern Data_lbl_80284C1C lbl_80284C1C;
extern Data_lbl_80284C24 lbl_80284C24;
extern Data_lbl_80284DB0 lbl_80284DB0;
extern Data_lbl_802C6418 lbl_802C6418;
extern int lbl_802A7DC8;
extern int lbl_802A7DD0;
void sym_CJinxedLevel_DecreaseSpawnedGooBeastCount(int);
void sym_CJinxedLevel_IncreaseSpawnedGooBeastCount(int);
int sym_CJinxedLevel_NumberOfSpawnedGooBeasts(int);
Result_Player__6CLevelCFi* Player__6CLevelCFi(int, int);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(Enemy*, int);
void SetTrackingId__6CActorFPCv(Enemy*, int);
int __cl__Ct8safe_ptr1Z6CActor(void*);
Result___rf__17safe_ptrCFv* __rf__17safe_ptrCFv(void*);
void fn_800CB864(Enemy*, int, int, float);
int fn_800D3F30();
void fn_800D62B8(Enemy*, int, int, Enemy*, int);
void fn_801C3840(Result___nw__FUi*, int, int, int);
void fn_801C9414(Enemy*, Result_Player__6CLevelCFi*);
void fn_801C9A50(Argument0_fn_801D5854*);
void fn_801CD598(Enemy*, int);
void fn_801CE574(Enemy*, int, int);
void fn_801CF280(Enemy*);
void fn_801CF960(int);
void fn_801D35AC();
void fn_8023F044(void*, int);
void link__t8safe_ptr1Z6CActorP6CActor(void*, int);
}

inline void Argument0_fn_801D3550_In16::DoArgument0_fn_801D3550_In160(int value0, int value1, int value2) {
    (this)->field0 = value0;
    (this)->field4 = value1;
    (this)->field8 = value2;
}

extern "C" {
int sym_CGeneralAi_CTarget_operator(Argument0_CGeneralAiCTargetoperator* argument0) {
    int value48r3;
    if (argument0->field0 != 0) {
        if (argument0->field0 == 1) {
            value48r3 = __cl__Ct8safe_ptr1Z6CActor(&argument0->field4);
        } else {
            value48r3 = 0;
            if (argument0->field0 == 2) {
                value48r3 = reinterpret_cast<int>(&argument0->field16);
            }
        }
    } else {
        value48r3 = 0;
    }
    return value48r3;
}

void fn_801D3518(Argument0_fn_801D3518* argument0, int argument1) {
    int value1cr0 = 1;
    if (argument1 == 0) {
        value1cr0 = 0;
    }
    argument0->field0 = value1cr0;
    link__t8safe_ptr1Z6CActorP6CActor(&argument0->field4, argument1);
}

void fn_801D3550(Argument0_fn_801D3550* argument0, Argument1_fn_801D3550* argument1) {
    argument0->field0 = 2;
    link__t8safe_ptr1Z6CActorP6CActor(&argument0->field4, 0);
    argument0->field16.DoArgument0_fn_801D3550_In160(argument1->field0, argument1->field4, argument1->field8);
}

void fn_801D35AC() {
    // not written yet
}

void sym_CGooBeast_HandleAttackFromPlayer(Enemy* self, int argument1, int argument2, Argument3_CGooBeastHandleAttackFromPlayer* argument3) {
    fn_801CE574(self, argument1, argument2);
    float value38f12;
    if (self->field512 != 0) {
        value38f12 = self->field512->field4;
    } else {
        value38f12 = 0.0f;
    }
    if (value38f12 - argument3->field0 <= 0.0f) {
        int value54 = self->field88;
        if (sym_CJinxedLevel_NumberOfSpawnedGooBeasts(value54) <= 4) {
            if (self->field1504 == -1) {
                SetTrackingId__6CActorFPCv(self, -1);
                self->Slot13(6, self, lbl_802A7DC8);
                self->Slot13(6, self, lbl_802A7DC8);
            } else {
                SetTrackingId__6CActorFPCv(self, -2);
                self->Slot13(6, self, lbl_802A7DC8);
                SetTrackingId__6CActorFPCv(self, -1);
                self->Slot13(6, self, lbl_802A7DC8);
            }
            SetTrackingId__6CActorFPCv(self, self->field1504);
            sym_CJinxedLevel_IncreaseSpawnedGooBeastCount(value54);
        } else {
            self->Slot13(6, self, lbl_802A7DC8);
        }
    }
}

void fn_801D40BC() {
    // not written yet
}

int fn_801D41F8() {
    return reinterpret_cast<int>(&lbl_80284BA4);
}

int fn_801D4204() {
    return reinterpret_cast<int>(&lbl_80284B9C);
}

void fn_801D4210() {
    // not written yet
}

void fn_801D4240() {
    // not written yet
}

void fn_801D42D4() {
    // not written yet
}

void fn_801D437C(Enemy* self, int argument1) {
    fn_801CD598(self, argument1);
    fn_800D62B8(self, 9, reinterpret_cast<int>(fn_801D35AC), self, 0);
    self->Slot127();
}

void fn_801D43DC(Enemy* self) {
    if (self->field108 != 0) {
        self->Slot55();
    }
}

int fn_801D4420() {
    return reinterpret_cast<int>(&lbl_80284BE4);
}

int fn_801D442C() {
    return reinterpret_cast<int>(&lbl_80284BDC);
}

void fn_801D4438() {
    // not written yet
}

void fn_801D4468() {
    // not written yet
}

void fn_801D454C() {
    // not written yet
}

void sym_CGooBeast_CopyStateFrom() {
    // not written yet
}

int fn_801D4654() {
    return reinterpret_cast<int>(&lbl_80284C24);
}

int fn_801D4660() {
    return reinterpret_cast<int>(&lbl_80284C1C);
}

void fn_801D466C() {
    // not written yet
}

void fn_801D469C() {
    // not written yet
}

void fn_801D4784() {
    // not written yet
}

void fn_801D4824() {
    // not written yet
}

void fn_801D488C(Enemy* self) {
    float value30f13;
    if (self->field324 != 0) {
        value30f13 = self->field324->field16;
    } else {
        value30f13 = 0.0f;
    }
    if (value30f13 > 0.1f) {
        self->field941 = 1;
        fn_800CB864(self, 1, 1, 0.0f);
        self->Slot141();
    }
}

void sym_CMiniGooBeast_HandleSpawnedActor() {
    // not written yet
}

void sym_CMiniGooBeast_EnterDieMode(Enemy* self) {
    if (self->field1504 == -1) {
        sym_CJinxedLevel_DecreaseSpawnedGooBeastCount(self->field88);
    }
    fn_801CF280(self);
}

void fn_801D4A14() {
    // not written yet
}

void fn_801D4E28() {
    // not written yet
}

void fn_801D4ED8() {
    // not written yet
}

void fn_801D503C() {
    // not written yet
}

void fn_801D5348() {
    // not written yet
}

void fn_801D5494() {
    // not written yet
}

int fn_801D5514() {
    return reinterpret_cast<int>(&lbl_80284DB0);
}

void fn_801D5520() {
    // not written yet
}

void fn_801D5570() {
    // not written yet
}

int fn_801D55D8(int argument0, int argument1, int argument2) {
    Result___nw__FUi* value20 = static_cast<Result___nw__FUi*>(operator new(1424));
    fn_801C3840(value20, argument0, argument1, argument2);
    value20->field608 = reinterpret_cast<int>(&lbl_802C6418);
    fn_8023F044(&value20->field1400, 0);
    value20->field1416 = 0;
    value20->field1420 = 0;
    value20->field1412 = -1.0f;
    return reinterpret_cast<int>(value20);
}

void fn_801D5658() {
}

int fn_801D565C(Enemy* self, int argument1, int argument2) {
    int valuef8r3;
    if (argument2 != 6) {
        valuef8r3 = fn_800D3F30();
    } else {
        __rf__17safe_ptrCFv(&self->field1400)->Slot55();
        link__t8safe_ptr1Z6CActorP6CActor(&self->field1400, 0);
        self->Slot76(9);
        int value74 = self->field88;
        Result_Player__6CLevelCFi* value7c = Player__6CLevelCFi(value74, 0);
        float value90 = value7c->field1104;
        value7c->field1104 = value90 * 0.25f;
        int value9c = self->field88;
        fn_801C9414(self, Player__6CLevelCFi(value9c, 0));
        value7c->field1104 = value90;
        self->field1412 = -1.0f;
        RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 524288);
        self->Slot13(6, self, lbl_802A7DD0);
        valuef8r3 = 0;
    }
    return valuef8r3;
}

void fn_801D576C() {
    // not written yet
}

void fn_801D5854(Argument0_fn_801D5854* argument0) {
    int value18 = argument0->field88;
    Player__6CLevelCFi(value18, 0)->Slot54(argument0, 7, 0, 0);
    fn_801C9A50(argument0);
}

void fn_801D58B8(int argument0) {
    fn_801CF960(argument0);
}

void fn_801D58D8() {
}
}
