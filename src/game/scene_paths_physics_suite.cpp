// Vexx (GJXP51): scene_paths_physics_suite
// 11 of 53 functions written. The others are empty stubs.
//
// INFERRED: a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset of a field, the number of a virtual
// function or the position of an argument. The types come from how the code uses the values.

struct Data_lbl_802A9E90;
struct Argument0_GetType__9CBasePathCFv;
struct Argument0_SetTime__9CPathNodeFf;
struct Argument0_fn_80079110;
struct Argument0_fn_80079B30;
struct Argument0_fn_80079B6C;
struct Argument0_fn_80079BD8;
struct Argument0_fn_80079BFC;
struct Argument0_fn_80079C04;
struct Argument0_fn_80079C20;

struct Data_lbl_802A9E90 {
    int field0;
};

struct Argument0_fn_80079BD8 {
    char unknown0[76];
    int field76;
};

struct Argument0_fn_80079BFC {
    char unknown0[80];
    int field80;
};

struct Argument0_fn_80079C20 {
    char unknown0[72];
    float field72;
};

struct Argument0_fn_80079C04 {
    char unknown0[56];
    float field56;
};

struct Argument0_fn_80079B30 {
    char unknown0[168];
    int field168;
};

struct Argument0_fn_80079B6C {
    char unknown0[168];
    int field168;
};

struct Argument0_GetType__9CBasePathCFv {
    char unknown0[4];
    int field4;
};

struct Argument0_SetTime__9CPathNodeFf {
    char unknown0[84];
    float field84;
};

struct Argument0_fn_80079110 {
    char unknown0[4];
    int field4;
    char unknown8[16];
    float field24;
};

extern "C" {
extern Data_lbl_802A9E90 lbl_802A9E90;
void sym_dl__19CGameClassAllocatorPv(Argument0_fn_80079B6C*);
void sym_dt__Q25x_std7stringsFv(int, int);
void fn_0x802235C0(int, int);
void fn_800796C4(Argument0_fn_80079B30*);
void fn_8007A4B0(int);
void fn_80230170(int, int);
}



extern "C" {
void CalculateSplineCoefficients__9CBasePathCFv() {
    // not written yet
}

void CalculateTimes__9CBasePathFv() {
    // not written yet
}

void GetPosition__5CPathCFfP7vector3P10quaternionP7vector3() {
    // not written yet
}

void UnitTangent__9CBasePathCFf() {
    // not written yet
}

void fn_800785A0() {
    // not written yet
}

void Unitize__9CBasePathFv() {
    // not written yet
}

void fn_800789B4() {
    // not written yet
}

void fn_80078B3C() {
    // not written yet
}

void fn_80078CB0() {
    // not written yet
}

void CreateByParsing__5CPathFR15CTextFileParser() {
    // not written yet
}

void fn_80079078() {
    // not written yet
}

void fn_80079110(Argument0_fn_80079110* argument0) {
    argument0->field4 = 2;
    argument0->field24 = 0.0f;
}

void fn_80079128() {
    // not written yet
}

void fn_800791A8() {
    // not written yet
}

void sym_CBasePath_GetPoint() {
    // not written yet
}

int GetType__9CBasePathCFv(Argument0_GetType__9CBasePathCFv* argument0) {
    return argument0->field4;
}

void fn_800791D8() {
    // not written yet
}

void IsReturning__9CBasePathCFf() {
    // not written yet
}

void fn_8007934C() {
    // not written yet
}

void fn_800793BC() {
    // not written yet
}

void GetNextPosition__13CPathFollowerCFfP7vector3P10quaternionP7vector3() {
    // not written yet
}

void fn_80079484() {
    // not written yet
}

void sym_ct__6CPathsFv() {
    // not written yet
}

void sym_dt__6CPathsFv() {
    // not written yet
}

void PathWithId__6CPathsCFi() {
    // not written yet
}

void fn_800796C4(Argument0_fn_80079B30*) {
    // not written yet
}

void fn_800797D4() {
    // not written yet
}

void fn_800799C4() {
    // not written yet
}

int fn_80079B30(Argument0_fn_80079B30* argument0) {
    argument0->field168 = reinterpret_cast<int>(&lbl_802A9E90);
    fn_800796C4(argument0);
    return reinterpret_cast<int>(argument0);
}

void fn_80079B6C(Argument0_fn_80079B6C* argument0, int argument1) {
    argument0->field168 = reinterpret_cast<int>(&lbl_802A9E90);
    if ((argument1 & 1) != 0) {
        sym_dl__19CGameClassAllocatorPv(argument0);
    }
}

void fn_80079BA0() {
    // not written yet
}

void fn_80079BB0() {
    // not written yet
}

int Position__9CPathNodeCFv(int argument0) {
    return argument0 + 4;
}

void fn_80079BD8(Argument0_fn_80079BD8* argument0, int argument1) {
    argument0->field76 = argument1;
}

void fn_80079BE0() {
    // not written yet
}

void sym_CSimpleParticle_GetPhyVelocity() {
    // not written yet
}

void fn_80079BFC(Argument0_fn_80079BFC* argument0, int argument1) {
    argument0->field80 = argument1;
}

void fn_80079C04(Argument0_fn_80079C04* argument0, float number1) {
    argument0->field56 = number1;
    if (!(number1 < 0.25f)) {
        return;
    }
    argument0->field56 = 0.25f;
}

void fn_80079C20(Argument0_fn_80079C20* argument0, float number1) {
    argument0->field72 = number1;
}

void SetTime__9CPathNodeFf(Argument0_SetTime__9CPathNodeFf* argument0, float number1) {
    argument0->field84 = number1;
}

void fn_80079C30() {
    // not written yet
}

void sym_CPerformanceGroup_Load() {
    // not written yet
}

void fn_80079E48() {
    // not written yet
}

void fn_80079F64() {
    // not written yet
}

void fn_8007A0B4() {
    // not written yet
}

void fn_8007A248() {
    // not written yet
}

void fn_8007A38C() {
    // not written yet
}

void sym_CPerformanceGroups___ct() {
    // not written yet
}

void fn_8007A440(int argument0, int argument1) {
    fn_8007A4B0(argument0);
    fn_0x802235C0(argument0 + 48, 2);
    sym_dt__Q25x_std7stringsFv(argument0 + 32, 2);
    sym_dt__Q25x_std7stringsFv(argument0 + 16, 2);
    fn_80230170(argument0, 2);
    if ((argument1 & 1) != 0) {
        operator delete(reinterpret_cast<void*>(argument0));
    }
}

void fn_8007A4B0(int) {
    // not written yet
}

void fn_8007A564() {
    // not written yet
}

void fn_8007A600() {
    // not written yet
}

void fn_8007A690() {
    // not written yet
}
}
