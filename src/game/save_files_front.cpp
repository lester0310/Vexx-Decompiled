// Vexx (GJXP51): save_files_front
// Range: 0x80044A4C - 0x80045EFC (5296 bytes, 32 functions). Functions marked "not written yet" are empty stubs.
#include "game/scene_level_management_decls.hpp"

extern "C" {
void fn_80044A4C() {
    // not written yet
}

void fn_80044B24(Argument0_fn_80044B24* argument0, int argument1) {
    argument0->field108 = reinterpret_cast<int>(&lbl_802A8378);
    if ((argument1 & 1) != 0) {
        operator delete(argument0);
    }
}

void fn_80044B58() {
    // not written yet
}

int fn_80044B68(Argument0_fn_80044B68* argument0) {
    argument0->field12 = m_EmptyData__Q25x_std6string;
    fn_80044C64(reinterpret_cast<Argument0_fn_80044C64*>(argument0));
    int value44r0;
    if (argument0->field0 != 0) {
        value44r0 = 1 << (argument0->field0 - 1);
    } else {
        value44r0 = 0;
    }
    argument0->field4 = value44r0;
    fn_80044C7C(argument0);
    return reinterpret_cast<int>(argument0);
}

void fn_80044BD0() {
    // not written yet
}

void sym_CHostInfo_FileNameForInitialGameLoad() {
    // not written yet
}

void fn_80044C64(Argument0_fn_80044C64* argument0) {
    argument0->field0 = 3;
    argument0->field8 = reinterpret_cast<int>("GC");
}

void fn_80044C7C(Argument0_fn_80044B68*) {
    // not written yet
}

int fn_80044D1C() {
    return 1;
}

void sym_CTreeFileManager___ct() {
    // not written yet
}

void fn_80044EA0() {
    // not written yet
}

void UnmountTree__16CTreeFileManagerFPCc() {
    // not written yet
}

void fn_80045240() {
    // not written yet
}

void fn_80045400() {
    // not written yet
}

void sym_CTreeFileManager_Read() {
    // not written yet
}

void fn_80045844() {
    // not written yet
}

void fn_800458AC() {
    // not written yet
}

float SetFileExistsBehavior__16CTreeFileManagerFb(int argument0, int argument1, float number1) {
    m_LookOutsideTreeFiles__16CTreeFileManager = argument1;
    return number1;
}

void fn_800459E8() {
    // not written yet
}

void fn_80045A4C() {
    // not written yet
}

void sym_CTreeFileManager_Close() {
    // not written yet
}

void fn_80045B84() {
    // not written yet
}

void sym_CTreeFileManager_Flush(Argument0_CTreeFileManagerFlush* argument0) {
    reinterpret_cast<void (*)(int)>(lbl_803039FC->field16)(argument0->field24);
}

void fn_80045C68() {
    // not written yet
}

int fn_80045CD4(Argument0_fn_80045CD4* argument0) {
    return argument0->field12;
}

int fn_80045CDC(Argument0_fn_80045CDC* argument0) {
    return argument0->field16;
}

int fn_80045CE4(Argument0_fn_80045CE4* argument0) {
    return argument0->field4;
}

void fn_80045CEC() {
    // not written yet
}

void fn_80045D70(int argument0) {
    reinterpret_cast<void (*)()>(lbl_803039FC->field40)();
}

void fn_80045DA0() {
    // not written yet
}

void CleanFileName__16CTreeFileManagerFPCcPc() {
    // not written yet
}

void sym_CLookAheadBuffer_CopyImpression() {
    // not written yet
}
}
