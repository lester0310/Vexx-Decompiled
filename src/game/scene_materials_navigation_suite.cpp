// Vexx (GJXP51): scene_materials_navigation_suite
// Range: 0x800708D8 - 0x800711DC (2308 bytes, 19 functions). Functions marked "not written yet" are empty stubs.

struct Data_lbl_802609BC;
struct Data_lbl_802A9C08;
struct Data__g_Game;
struct Local8_fn_80071118;
struct Argument0_CAmbientVolumeManagerDefaultVolume;
struct Argument0_CAmbientVolumeManagerDefaultVolume_In8;
struct Argument0_fn_80070AF8;
struct Argument0_fn_80070BF8;
struct Argument0_fn_80074C94;
struct Enemy;

struct Argument0_CAmbientVolumeManagerDefaultVolume_In8 {
    float field0;
    float field4;
    float field8;
    void DoArgument0_CAmbientVolumeManagerDefaultVolume_In80();
};

struct Enemy {
    int field0;
};

struct Data_lbl_802609BC {
    int field0;
};

struct Data_lbl_802A9C08 {
    int field0;
};

struct Local8_fn_80071118 {
    char unknown0[8];
};

struct Argument0_fn_80074C94 {
    char unknown0[4];
    int field4;
};

struct Argument0_fn_80070BF8 {
    char unknown0[92];
    int field92;
    int field96;
};

struct Argument0_fn_80070AF8 {
    char unknown0[52];
    int field52;
    char unknown56[104];
    int field160;
    char unknown164[4];
    int field168;
};

struct Argument0_CAmbientVolumeManagerDefaultVolumeBase {
    char unknown0[8];
    Argument0_CAmbientVolumeManagerDefaultVolume_In8 field8;
    char unknown20[12];
    int field32;
    char unknown36[12];
    int field48;
    char unknown52[116];
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
};
struct Argument0_CAmbientVolumeManagerDefaultVolume : Argument0_CAmbientVolumeManagerDefaultVolumeBase {

};

struct Data__g_GameBase {
    char unknown0[260];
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
    virtual void Slot26(int);
};
struct Data__g_Game : Data__g_GameBase {

};

extern "C" {
extern Data_lbl_802609BC lbl_802609BC;
extern Data_lbl_802A9C08 lbl_802A9C08;
extern Data__g_Game* _g_Game;
int sym_CMaterialManager_LoadImageFile(Enemy*, int, int, int, int);
void sym_CMaterialManager_SetupDefaultMaterial(Enemy*);
int GetProperty__15CTextFileParserFPvPC9CProperty(int, int, Data_lbl_802609BC*);
void fn_80070C20(int, int);
void fn_80072A70(Enemy*, int);
void fn_8022DC90(int, Local8_fn_80071118*);
}

inline void Argument0_CAmbientVolumeManagerDefaultVolume_In8::DoArgument0_CAmbientVolumeManagerDefaultVolume_In80() {
    (this)->field0 = 0.1f;
    (this)->field4 = 0.1f;
    (this)->field8 = 0.1f;
}

extern "C" {
void fn_800708D8() {
    // not written yet
}

void fn_800709E0() {
    // not written yet
}

void fn_80070AF8(Argument0_fn_80070AF8* argument0, int argument1) {
    argument0->field168 = reinterpret_cast<int>(&lbl_802A9C08);
    if (argument0->field52 != 0) {
        operator delete[](reinterpret_cast<void*>(argument0->field52));
        argument0->field52 = 0;
    }
    if (argument0->field160 != 0) {
        fn_80070C20(argument0->field160, 3);
        argument0->field160 = 0;
    }
    if ((argument1 & 1) != 0) {
        operator delete(argument0);
    }
}

void fn_80070B74() {
}

void fn_80070B78() {
}

void fn_80070B7C() {
}

void fn_80070B80() {
}

int fn_80070B84() {
    return 0;
}

void sym_CAmbientVolumeManager_DefaultVolume(Argument0_CAmbientVolumeManagerDefaultVolume* argument0, int argument1) {
    if (argument1 == argument0->field48) {
        argument0->Slot7();
    }
    argument0->field8.DoArgument0_CAmbientVolumeManagerDefaultVolume_In80();
    argument0->field32 = 0;
}

int fn_80070BF8(Argument0_fn_80070BF8* argument0, int argument1, int argument2, int argument3, int argument4) {
    return reinterpret_cast<int*>(argument1)[argument4 * (argument0->field92 * argument0->field96) + argument3 * argument0->field92 + argument2];
}

void fn_80070C20(int, int) {
    // not written yet
}

void fn_80070C98() {
    // not written yet
}

void fn_80070EEC() {
    // not written yet
}

void fn_80070F60() {
    // not written yet
}

int fn_80070FE4(int argument0, int argument1) {
    int value38r31 = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(argument1, argument0, &lbl_802609BC) != 0) {
        value38r31 = 1;
    }
    return value38r31;
}

void fn_80071034() {
}

void fn_80071038() {
    // not written yet
}

int fn_80071118(int argument0) {
    Local8_fn_80071118 local8;
    fn_8022DC90(argument0, &local8);
    return argument0;
}

void fn_8007114C() {
    // not written yet
}
}
