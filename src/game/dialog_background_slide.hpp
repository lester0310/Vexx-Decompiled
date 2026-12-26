#ifndef GAME_DIALOG_BACKGROUND_SLIDE_HPP
#define GAME_DIALOG_BACKGROUND_SLIDE_HPP
// The picture that slides in behind the text of a dialog, and functions that the wall climber uses.
//
// INFERRED: the names of the fields come from what the code does with them. The class name is suggested by the PS2 version.
#include "game/enemies_wallclimber.hpp"

extern "C" {
float x_sin__Ff(float);
float x_cos__Ff(float);
int x_strlen__FPCc(const char*);
int x_stricmp__FPCcT0(const char*, const char*);
const char* x_strstr__FPCcT0(const char*, const char*);
const char* x_strchr__FPCcc(const char*, char);
int x_sprintf__FPcPCce(char* out, const char* format, ...);
void* __nw__FUi(unsigned int);
}

struct CDialogBackground {
    char pad0[640];
    float time;                     // 640
    char pad644[16];
    int isShown;                    // 660
};

#endif
