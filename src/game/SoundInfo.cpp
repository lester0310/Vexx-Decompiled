// Vexx (GJXP51) - CSoundInfo: which sound to play, and its volume and pitch
// INFERRED: the file name, from the class.
// Range: 0x8007E83C - 0x8007EABC.
#include "game/post_effect_and_sound_types.hpp"

#pragma interface

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80261D30[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80261D5C[] = "OS HALTED in DebugHalt()\n";

extern "C" {
// 0x8007E83C: reads "S=sound V=variance,value V=..."
int sym_CSoundInfo_Parse(CSoundInfo* self, const char* text) {
    int read = 0;
    if (!text || !*text) {
        self->id = -1;
        read = 1;
    } else {
        int id, variance, value;
        char junk;      // the third argument of the sscanf calls; the formats do not use it
        if (x_sscanf__FPCcPCce(text, "S=%d", &id, &junk) > 0) {
            self->id = id;
            read = 1;
            int from = 0;
            String rest;
            rest = text;
            int at;
            do {
                at = rest.find("V=", from);
                if (at != -1) {
                    rest = rest.substr(at);
                    if (x_sscanf__FPCcPCce(rest.c_str(), "V=%d,%d", &variance, &value, &junk) > 0) {
                        ++from;
                        self->variances[self->varianceCount].id = variance;
                        self->variances[self->varianceCount].value = value;
                        ++self->varianceCount;
                    }
                }
            } while (at != -1);
        }
    }
    return read;
}

// 0x8007E9D4: constructor
CSoundInfo* __ct__10CSoundInfoFv(CSoundInfo* self) {
    self->id = -1;
    for (int i = 0; i < 4; ++i) {
        self->variances[i].id = -1;
        self->variances[i].value = -1;
    }
    self->varianceCount = 0;
    self->position.Zero();
    return self;
}

// 0x8007EA24: SetPosition
void SetPosition__10CSoundInfoFRC7vector3(CSoundInfo* self, const Vec3& position) { self->position = position; }

// 0x8007EA44: Copy
void Copy__10CSoundInfoFRC10CSoundInfo(CSoundInfo* self, const CSoundInfo& other) {
    self->id = other.id;
    self->position = other.position;
    self->varianceCount = other.varianceCount;
    for (int i = 0; i < self->varianceCount; ++i) {
        self->variances[i].id = other.variances[i].id;
        self->variances[i].value = other.variances[i].value;
    }
}
}
