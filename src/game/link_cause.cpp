// Vexx (GJXP51) - link_cause
// Range: 0x80057438 - 0x800578E8
#include "game/particles_front_types.hpp"

extern "C" {
// 0x80057438 (300 bytes): fn_80057438
void fn_80057438() {
}
}

extern "C" {
// 0x80057564 (48 bytes): fn_80057564
extern int lbl_803078DC[2];

void fn_80057564(int initialize, int priority) {
    if (priority != 0xFFFF) {
        return;
    }
    if (initialize != 0) {
        lbl_803078DC[0] = 0;
        lbl_803078DC[1] = 0;
    }
}
}

extern "C" {
// 0x80057594 (96 bytes): fn_80057594
void fn_80057594(char* object) {
    char* emptyName = m_EmptyData__Q25x_std6string;
    float defaultTime = lbl_8025B340;
    const void* vtable = lbl_802A8470;
    *reinterpret_cast<char**>(object + 4) = emptyName;
    *reinterpret_cast<const void**>(object + 0x10) = vtable;
    object[0xE] = 0;
    *reinterpret_cast<float*>(object + 8) = defaultTime;
    object[0xF] = 0;
    *reinterpret_cast<short*>(object + 0xC) = 0;
    int activeCount = lbl_803078DC[0] + 1;
    lbl_803078DC[0] = activeCount;
    if (activeCount > lbl_803078DC[1]) {
        lbl_803078DC[1] = activeCount;
    }
}
}

extern "C" {
// 0x800575F4 (116 bytes): fn_800575F4
void fn_800575F4() {
}
}

extern "C" {
// 0x80057668 (48 bytes): fn_80057668
struct SceneGameFlags {
    char unknown[4];
    unsigned char flags;
};

struct SceneGameView {
    char unknown[0x98];
    SceneGameFlags* flags;
};

int fn_80057668(const char* self) {
    int mask = static_cast<unsigned char>(self[0xE]);
    return mask == 0 || (mask & reinterpret_cast<SceneGameView*>(_g_Game)->flags->flags) != 0;
}
}

extern "C" {
// 0x80057698 (272 bytes): fn_80057698
struct SceneParseEntry {
    short adjustment;
    short unused;
    int (*read)(char*, const char*, void*);
};

extern const char lbl_8025B304[];
extern const char lbl_8025B308[];
extern const char lbl_8025B30C[];
extern const char lbl_8025B310[];

int fn_80057698(void* object, void* parserObject) {
    char* self = static_cast<char*>(object);
    char* parser = static_cast<char*>(parserObject);
    int result = 0;
    int value = result;
    SceneParseEntry* table = *reinterpret_cast<SceneParseEntry**>(parser);
    if (table[0x198 / 8].read(parser + table[0x198 / 8].adjustment, lbl_8025B304, self + 4) ||
        ((table = *reinterpret_cast<SceneParseEntry**>(parser)),
         table[0x168 / 8].read(parser + table[0x168 / 8].adjustment, lbl_8025B308, self + 8))) {
        result = 1;
    } else {
        table = *reinterpret_cast<SceneParseEntry**>(parser);
        if (table[0x170 / 8].read(parser + table[0x170 / 8].adjustment, lbl_8025B30C, &value)) {
            result = 1;
            self[0xE] = static_cast<char>(value);
        } else {
            table = *reinterpret_cast<SceneParseEntry**>(parser);
            if (table[0x170 / 8].read(parser + table[0x170 / 8].adjustment, lbl_8025B310, &value)) {
                result = 1;
                self[0xF] = static_cast<char>(value);
            }
        }
    }
    return result;
}
}

extern "C" {
// 0x800577A8 (64 bytes): fn_800577A8
int fn_800577A8(const char* self, void* actor) {
    const char* name = fn_800D4518(actor);
    return x_stricmp__FPCcT0(name, *reinterpret_cast<const char* const*>(self + 4)) == 0;
}
}

extern "C" {
// 0x800577E8 (8 bytes): fn_800577E8
int fn_800577E8() {
    return 1;
}
}

extern "C" {
// 0x800577F0 (148 bytes): fn_800577F0
void fn_800577F0() {
}
}

extern "C" {
// 0x80057884 (56 bytes): fn_80057884
struct ScenePairEntry {
    int key;
    int value;
};

struct ScenePairList {
    char unknown[4];
    ScenePairEntry* begin;
    ScenePairEntry* end;
};

int fn_80057884(const ScenePairList* self, int value) {
    const ScenePairEntry* entry = self->begin;
    int found = 0;
    goto checkEnd;
    for (;;) {
        found = entry->value == value;
        ++entry;
        if (found) {
            break;
        }
checkEnd:
        if (entry == self->end) {
            break;
        }
    }
    return found;
}
}

extern "C" {
// 0x800578BC (44 bytes): fn_800578BC
void fn_800578BC() {
    fn_80057564(1, 0xFFFF);
}
}
