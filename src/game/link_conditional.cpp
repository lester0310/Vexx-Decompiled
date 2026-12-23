// Vexx (GJXP51) - link_conditional
// Range: 0x800578E8 - 0x80058134
#include "game/particles_front_types.hpp"

extern "C" {
// 0x800578E8 (272 bytes): fn_800578E8
void fn_800578E8() {
}
}

extern "C" {
// 0x800579F8 (520 bytes): fn_800579F8
void fn_800579F8() {
}
}

extern "C" {
// 0x80057C00 (568 bytes): fn_80057C00
int fn_80057C00(void*, void*, int, int, int, int) {
    return 0;
}
}

extern "C" {
// 0x80057E38 (48 bytes): fn_80057E38
extern int lbl_803078E4[2];

void fn_80057E38(int initialize, int priority) {
    if (priority != 0xFFFF) {
        return;
    }
    if (initialize != 0) {
        lbl_803078E4[0] = 0;
        lbl_803078E4[1] = 0;
    }
}
}

extern "C" {
// 0x80057E68 (84 bytes): fn_80057E68
void fn_80057E68(char* object) {
    char* emptyName = m_EmptyData__Q25x_std6string;
    const void* vtable = lbl_802A84A0;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<char**>(object + 4) = emptyName;
    *reinterpret_cast<const void**>(object + 0x18) = vtable;
    *reinterpret_cast<int*>(object + 8) = 0;
    *reinterpret_cast<int*>(object + 0xC) = 0;
    *reinterpret_cast<int*>(object + 0x10) = 0;
    int activeCount = lbl_803078E4[0] + 1;
    lbl_803078E4[0] = activeCount;
    if (activeCount > lbl_803078E4[1]) {
        lbl_803078E4[1] = activeCount;
    }
}
}

extern "C" {
// 0x80057EBC (116 bytes): fn_80057EBC
void fn_80057EBC() {
}
}

extern "C" {
// 0x80057F30 (80 bytes): fn_80057F30
int fn_80057F30(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025B7B0) != 0) {
        result = 1;
    }
    return result;
}
}

// 0x80057F80 (8 bytes): CLinkConditional::IsTrue
int CLinkConditional::IsTrue() {
    return 1;
}

extern "C" {
// 0x80057F88 (56 bytes): fn_80057F88
void* fn_80057F88(char* self) {
    struct Allocator {};
    Allocator allocator;
    fn_8022B364(self + 4, &allocator);
    return self;
}
}

extern "C" {
// 0x80057FC0 (164 bytes): __dt__17CLinkConditionalsFv
void __dt__17CLinkConditionalsFv() {
}
}

extern "C" {
// 0x80058064 (44 bytes): fn_80058064
void fn_8022B39C(void*, void* const*);

void fn_80058064(char* self, void* value) {
    fn_8022B39C(self + 4, &value);
}
}

extern "C" {
// 0x80058090 (120 bytes): fn_80058090
int fn_80058090(void* self, void* parser, int mode, int value, int extra) {
    int result = 1;
    switch (mode) {
    case 0:
        result = fn_80057C00(self, parser, 0, 0, value, extra);
        break;
    case 1:
        result = fn_80057C00(self, parser, 1, 0, value, extra);
        break;
    case 2:
        result = fn_80057C00(self, parser, 2, 0, value, extra);
        break;
    }
    return result;
}
}

extern "C" {
// 0x80058108 (44 bytes): fn_80058108
void fn_80058108() {
    fn_80057E38(1, 0xFFFF);
}
}
