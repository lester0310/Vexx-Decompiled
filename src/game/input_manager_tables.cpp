// Vexx (GJXP51) - The first constants of CInputManager: its tables and thresholds
// Owns .rodata 0x80262D7C-0x80263020, no code. In the original they are a part of InputManager.cpp. That file has a constant of 8 bytes
// (it converts a whole number), so our linker starts its constants at a multiple of 8; these start 4 bytes off. INFERRED: the file name.
#include "game/input_event.h"
#include "game/input_manager.hpp"

extern "C" {
float INPUT_GetLocatorX__Fss(short port, short gadget);
float INPUT_GetLocatorY__Fss(short port, short gadget);
}

const ButtonMapEntry CInputManager::m_buttonLookupTable1[16] = {
    {INPUT_GCN_Y, 0, 0x0400},
    {INPUT_GCN_X, 0, 0x0800},
    {INPUT_GCN_A, 0, 0x1000},
    {INPUT_GCN_B, 0, 0x2000},
    {INPUT_GCN_L, 0, 0x0020},
    {INPUT_GCN_R, 0, 0x0080},
    {0x2A, 0, 0x0010},
    {0x2B, 0, 0x0040},
    {INPUT_GCN_Z, 0, 0x0100},
    {INPUT_GCN_START, 0, 0x0200},
    {0x2B, 0, 0x8000},
    {0x2B, 0, 0x4000},
    {INPUT_GCN_UP, 0, 0x0001},
    {INPUT_GCN_RIGHT, 0, 0x0002},
    {INPUT_GCN_DOWN, 0, 0x0004},
    {INPUT_GCN_LEFT, 0, 0x0008},
};
const int CInputManager::m_buttonCount1 = 16;
const StickMapEntry CInputManager::m_axisLookupTable1[4] = {
    {INPUT_GCN_STICK, 0, INPUT_GetLocatorX__Fss},
    {INPUT_GCN_STICK, 0, INPUT_GetLocatorY__Fss},
    {INPUT_GCN_CSTICK, 0, INPUT_GetLocatorX__Fss},
    {INPUT_GCN_CSTICK, 0, INPUT_GetLocatorY__Fss},
};
const AnalogMapEntry CInputManager::m_analogButtonLookupTable1[8] = {
    {INPUT_GCN_ANALOG_A, 0, INPUT_GetLocatorX__Fss, 0x1000, 0},
    {INPUT_GCN_ANALOG_X, 0, INPUT_GetLocatorX__Fss, 0x0800, 1},
    {INPUT_GCN_ANALOG_B, 0, INPUT_GetLocatorX__Fss, 0x2000, 2},
    {INPUT_GCN_ANALOG_Y, 0, INPUT_GetLocatorX__Fss, 0x0400, 3},
    {INPUT_GCN_L, 0, INPUT_GetLocatorX__Fss, 0x0010, 6},
    {INPUT_GCN_R, 0, INPUT_GetLocatorX__Fss, 0x0040, 7},
    {INPUT_GCN_L, 0, INPUT_GetLocatorX__Fss, 0x0020, 4},
    {INPUT_GCN_R, 0, INPUT_GetLocatorX__Fss, 0x0080, 5},
};

const ButtonMapEntry CInputManager::m_buttonLookupTable2[16] = {
    {INPUT_GCN_Y, 0, 0x0400},
    {INPUT_GCN_X, 0, 0x0800},
    {INPUT_GCN_A, 0, 0x1000},
    {INPUT_GCN_B, 0, 0x2000},
    {INPUT_GCN_L, 0, 0x0020},
    {INPUT_GCN_R, 0, 0x0080},
    {INPUT_GCN_L, 0, 0x0010},
    {INPUT_GCN_R, 0, 0x0040},
    {INPUT_GCN_B, 0, 0x0100},
    {INPUT_GCN_START, 0, 0x0200},
    {0x2A, 0, 0x8000},
    {0x2B, 0, 0x4000},
    {INPUT_GCN_UP, 0, 0x0001},
    {INPUT_GCN_RIGHT, 0, 0x0002},
    {INPUT_GCN_DOWN, 0, 0x0004},
    {INPUT_GCN_LEFT, 0, 0x0008},
};
const int CInputManager::m_buttonCount2 = 16;
const StickMapEntry CInputManager::m_axisLookupTable2[4] = {
    {INPUT_GCN_STICK, 0, INPUT_GetLocatorX__Fss},
    {INPUT_GCN_STICK, 0, INPUT_GetLocatorY__Fss},
    {INPUT_GCN_CSTICK, 0, INPUT_GetLocatorX__Fss},
    {INPUT_GCN_CSTICK, 0, INPUT_GetLocatorY__Fss},
};
const AnalogMapEntry CInputManager::m_analogButtonLookupTable2[8] = {
    {INPUT_GCN_A, 0, INPUT_GetLocatorX__Fss, 0x1000, 0},
    {INPUT_GCN_X, 0, INPUT_GetLocatorX__Fss, 0x0800, 1},
    {INPUT_GCN_B, 0, INPUT_GetLocatorX__Fss, 0x2000, 2},
    {INPUT_GCN_Y, 0, INPUT_GetLocatorX__Fss, 0x0400, 3},
    {INPUT_GCN_L, 0, INPUT_GetLocatorX__Fss, 0x0010, 6},
    {INPUT_GCN_R, 0, INPUT_GetLocatorX__Fss, 0x0040, 7},
    {INPUT_GCN_L, 0, INPUT_GetLocatorX__Fss, 0x0020, 4},
    {INPUT_GCN_R, 0, INPUT_GetLocatorX__Fss, 0x0080, 5},
};

extern "C" {
// How far a stick must move to count as a button
extern const float lbl_80262FC4 = 0.6f;
extern const float lbl_80262FC8 = -0.6f;

// Strings of the inline functions in x_debug.hpp, not used in this build.
extern const char lbl_80262FCC[] = "";
extern const char lbl_80262FD0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80262FFC[] = "OS HALTED in DebugHalt()\n";

extern const float lbl_80263018 = 0.0f;  // the value of a button without a controller
}
