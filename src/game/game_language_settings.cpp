// Vexx (GJXP51) - game_language_settings
// Address: 0x80123B10 - 0x80124038, 6 functions.
//
// The global option objects at 0x8030A828-0x8030AABC, their constructors, and the
// static initializer that the compiler generates for them.

// No code of the game reads these
extern "C" {
extern const char lbl_8026E624[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026E650[] = "OS HALTED in DebugHalt()\n";
extern const unsigned int lbl_8026E66C[] = {
    32, 100, 32, 100
};
}

extern "C" {
extern void ClampToUnit__7vector3Fv(void*);
// The names of the languages
extern const char lbl_8026E69C[], lbl_8026E6A4[], lbl_8026E6B0[], lbl_8026E6B8[], lbl_8026E6C0[], lbl_8026E6C8[], lbl_8026E6D4[], lbl_8026E6DC[];
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
const char* s_LanguageNames[] __attribute__((aligned(8))) = {lbl_8026E69C, lbl_8026E6A4, lbl_8026E6B0, lbl_8026E6B8, lbl_8026E6C0, lbl_8026E6C8, lbl_8026E6D4, lbl_8026E6DC};
}

struct Color {
    unsigned char r, g, b, a;
    Color(int red, int green, int blue, int alpha) {
        a = alpha;
        r = red;
        g = green;
        b = blue;
    }
};

struct Options828 {
    int field0, field4, field8, fieldC, field10, field14, field18;
    int field1C, field20;
    float field24;
    Options828()
        : field0(0), field4(0), field8(1), fieldC(1), field10(1), field14(0), field18(0),
          field1C(0), field20(0), field24(40.0f) {}
};

struct Options850 {
    int field0, field4, field8, fieldC, field10, field14, field18;
    int field1C, field20, field24, field28;
    float field2C, field30;
    Options850() {
        field0 = 0;
        field4 = 0;
        field8 = 1;
        fieldC = 1;
        field18 = 0;
        field1C = 0;
        field20 = 0;
        field10 = 1;
        field24 = 0;
        field28 = 0;
        field14 = 0;
        field2C = 0.0f;
        field30 = 40.0f;
    }
};

struct Options884 {
    int field0, field4, field8, fieldC, field10, field14;
    float field18;
    Options884()
        : field0(0), field4(0), field8(0), fieldC(0), field10(0), field14(10),
          field18(5.0f) {}
};

struct Options8A0 {
    float field0, field4, field8;
    int fieldC;
    Options8A0()
        : field0(1.0f), field4(1.0f), field8(1.0f) {}
};

struct TimeOptions {
    int field0;
    float timeScale;
    int field8;
    TimeOptions()
        : field0(0), timeScale(1.0f), field8(0) {}
};

struct Options8BC {
    int field0, field4, field8, fieldC, field10, field14, field18;
    int field1C, field20, field24, field28, field2C;
    float field30, field34;
    int field38;
    float field3C;
    int field40, field44, field48;
    Options8BC()
        : field0(1), field4(1), field8(1), fieldC(1), field10(1), field14(1), field18(0),
          field1C(0), field20(1), field24(1), field28(1), field2C(0), field30(1.0f),
          field34(10000.0f), field38(0), field3C(60.0f), field40(1), field44(0),
          field48(0) {}
};

struct Options908 {
    int field0, field4, field8, fieldC, field10, field14, field18;
    float field1C;
    int field20, field24;
    Options908() {
        field0 = 0;
        field14 = 0;
        field18 = 0;
        field4 = 0;
        field8 = 0;
        fieldC = 0;
        field1C = 0.0f;
        field10 = 1;
        field20 = 0;
        field24 = 0;
    }
};

struct Options930 {
    int field0, field4;
    Options930()
        : field0(0), field4(0) {}
};

struct Options938 {
    int field0, field4, field8, fieldC, field10, field14, field18;
    int field1C, field20;
    float field24, field28;
    int field2C, field30;
    Options938()
        : field0(0), field4(0), field8(0), fieldC(0), field10(0), field14(0), field18(0),
          field1C(0), field20(0), field24(0.5f), field28(0.5f), field2C(0), field30(0) {}
};

struct Options96C {
    int field0, field4;
    Options96C()
        : field0(0), field4(0) {}
};

struct Options974 {
    int field0, field4;
    float field8;
    Options974()
        : field0(0), field4(1), field8(30.0f) {}
};

struct Options980 {
    int field0;
    Options980()
        : field0(0) {}
};

struct Options984 {
    int field0, field4, field8, fieldC, field10;
    Options984()
        : field0(0), field4(4), field8(32), fieldC(1), field10(0) {}
};

struct Options998 {
    int field0, field4;
    float field8;
    int fieldC, field10, field14, field18;
    Options998() {
        field0 = 0;
        field4 = 0;
        fieldC = 0;
        field10 = 0;
        field14 = 0;
        field18 = 0;
        field8 = 5.0f;
    }
};

struct Options9B4 {
    int field0, field4, field8;
    Color fieldC;
    int field10, field14, field18, field1C;
    Options9B4()
        : field0(0), field4(0), field8(0), fieldC(0x96, 0xDC, 0xAA, 0xFF), field10(0),
          field14(0), field18(0), field1C(0) {}
};

struct Options9D4 {
    int fields[5];
    Options9D4() { Clear(); }
    void Clear();
};

struct Options9E8 {
    int fields[6];
    Options9E8() { Clear(); }
    void Clear();
};

struct OptionsA00 {
    int field0;
    OptionsA00()
        : field0(0) {}
};

struct OptionsA04 {
    int field0, field4, field8, fieldC, field10, field14, field18;
    float field1C, field20, field24;
    int field28, field2C, field30;
    OptionsA04() {
        field0 = 0;
        field4 = 0;
        field18 = 0;
        field8 = 0;
        fieldC = 0;
        field10 = -1;
        field14 = -1;
        field1C = 1.0f;
        field20 = 0.0f;
        field24 = 0.0f;
        field28 = -1;
        field2C = -1;
        field30 = 1;
    }
};

struct Direction {
    float x, y, z;
    Direction(float x_, float y_, float z_) : x(x_), y(y_), z(z_) { ClampToUnit__7vector3Fv(this); }
};

struct CameraOptions {
    int flag0, flag1, flag2, flag3, flag4, flag5, flag6, flag7, flag8;
    int field24, field28, field2C, field30, field34;
    float field38, field3C, field40;
    Direction field44;
    int field50;
    float field54, field58, field5C, field60, field64, field68, field6C, field70, field74;
    CameraOptions();
};

struct LanguageOption {
    const char* name;
    unsigned int language;
    unsigned int current;
    LanguageOption() : name(0), language(1), current(0) { Update(); }
    int Update();
};

// 0x80123B10 (256 bytes): CameraOptions::CameraOptions()
// Name INFERRED (not recovered): describes what the code does.
CameraOptions::CameraOptions()
    : flag0(1),
      flag1(1),
      flag2(1),
      flag3(1),
      flag4(1),
      flag5(1),
      flag6(1),
      flag7(1),
      flag8(1),
      field24(0),
      field28(0),
      field2C(0),
      field30(0),
      field34(0),
      field38(1.0f),
      field3C(1000.0f),
      field40(1.0f),
      field44(1.0f, 1.0f, 1.0f),
      field50(0),
      field54(1.7f),
      field58(0.28f),
      field5C(0.75f),
      field60(0.38f),
      field64(0.5f),
      field68(0.38f),
      field6C(0.5f),
      field70(1.5f),
      field74(1.0f) {}

// 0x80123C10 (884 bytes) is __static_initialization_and_destruction_0 for these
// objects, and 0x8012400C (44 bytes) is its _GLOBAL_.I stub.
Options828 ActorSummary__13DebugSettings;
Options850 CollisionRendering__13DebugSettings;
Options884 Grids__13DebugSettings;
Options8A0 Camera__13DebugSettings;
TimeOptions Time__13DebugSettings;  // Time settings; game_main_loop reads timeScale.
Options8BC Rendering__13DebugSettings;
Options908 Show__13DebugSettings;
Options930 Fps__13DebugSettings;
Options938 Performance__13DebugSettings;
Options96C SubsystemControl__13DebugSettings;
Options974 SingleStep__13DebugSettings;
Options980 Players__13DebugSettings;
Options984 ScreenCapture__13DebugSettings;
Options998 Narrative__13DebugSettings;
Options9B4 Miscellaneous__13DebugSettings;
Options9D4 ActorCostProfile__13DebugSettings;
Options9E8 MaterialCostProfile__13DebugSettings;
OptionsA00 SoundProfileSettings__13DebugSettings;
OptionsA04 ParticleProfileSettings__13DebugSettings;
CameraOptions lbl_8030AA38;
LanguageOption lbl_8030AAB0;  // The language option.

// The names that s_LanguageNames points to.
extern "C" {
extern const char lbl_8026E69C[] = "None";
extern const char lbl_8026E6A4[] = "American";
extern const char lbl_8026E6B0[] = "British";
extern const char lbl_8026E6B8[] = "French";
extern const char lbl_8026E6C0[] = "German";
extern const char lbl_8026E6C8[] = "Japanese";
extern const char lbl_8026E6D4[] = "Spanish";
extern const char lbl_8026E6DC[] = "Italian";
}

// Retail emits these inline functions between the static initializer and its stub.
// The pragmas make this file their home. The constructors above call them before
// they are defined, so the calls stay out of line.
#pragma implementation
#pragma interface

// 0x80123F84 (28 bytes)
inline void Options9D4::Clear() {
    fields[0] = 0;
    fields[1] = 0;
    fields[2] = 0;
    fields[3] = 0;
    fields[4] = 0;
}

// 0x80123FA0 (32 bytes)
inline void Options9E8::Clear() {
    fields[0] = 0;
    fields[1] = 0;
    fields[2] = 0;
    fields[3] = 0;
    fields[4] = 0;
    fields[5] = 0;
}

// 0x80123FC0 (76 bytes): for a language in [0, 7] that differs from the current one,
// store it and look up its name. Returns 1 on change.
// Name INFERRED (not recovered): describes what the code does.
inline int LanguageOption::Update() {
    unsigned int index = language;
    int changed = 0;
    if (index <= 7u) {
        changed = 1;
        if (index == current) {
            changed = 0;
        }
        if (changed != 0) {
            current = index;
            name = s_LanguageNames[index];
        }
    }
    return changed;
}
