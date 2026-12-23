// Vexx (GJXP51) - link_event
// Range: 0x80058134 - 0x8005A3BC
#include "game/particles_front_types.hpp"

struct SceneParseEntry {
    short adjustment;
    short unused;
    int (*read)(char*, const char*, void*);
};

extern "C" {
// 0x80058134 (284 bytes): fn_80058134
void fn_80058134() {
}
}

extern "C" {
// 0x80058250 (544 bytes): fn_80058250
void fn_80058250() {
}
}

extern "C" {
// 0x80058470 (1092 bytes): fn_80058470
void fn_80058470() {
}
}

extern "C" {
// 0x800588B4 (736 bytes): fn_800588B4
int fn_800588B4(void* object, void* parserObject) {
    char* self = static_cast<char*>(object);
    char* parser = static_cast<char*>(parserObject);
    int result = 0;
    int value = result;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025BA5C) != 0) {
        result = 1;
        const SceneNameCheckEntry& delay = (*reinterpret_cast<const SceneNameCheckEntry**>(parser))[11];
        if (delay.hasProperty(parser + delay.adjustment, lbl_8025BA2C) != 0) {
            float& time = *reinterpret_cast<float*>(self + 4);
            if (time < lbl_8025BB80) {
                time *= lbl_8025BB84;
            }
        } else {
            const SceneNameCheckEntry& duration = (*reinterpret_cast<const SceneNameCheckEntry**>(parser))[11];
            if (duration.hasProperty(parser + duration.adjustment, lbl_8025BA30) != 0) {
                float& time = *reinterpret_cast<float*>(self + 8);
                if (time < lbl_8025BB80) {
                    time *= lbl_8025BB84;
                }
            }
        }
    } else {
        const SceneParseEntry& repeat = (*reinterpret_cast<const SceneParseEntry**>(parser))[0x170 / 8];
        if (repeat.read(parser + repeat.adjustment, lbl_8025BAEC, &value)) {
            result = 1;
            if (value > 127) {
                LogWarning__5CGameFPCce(_g_Game, lbl_8025BAF0, value);
            }
            self[0x23] = static_cast<char>(value >= 0 ? (value > 1 ? static_cast<unsigned char>(value) - 1 : 0) : -1);
        } else {
            const SceneParseEntry& loop = (*reinterpret_cast<const SceneParseEntry**>(parser))[0x170 / 8];
            if (loop.read(parser + loop.adjustment, lbl_8025BB28, &value)) {
                result = 1;
                bool inRange = false;
                if (value >= -128) {
                    inRange = value <= 127;
                }
                if (!inRange) {
                    LogWarning__5CGameFPCce(_g_Game, lbl_8025BB2C, value);
                }
                self[0x24] = static_cast<char>(value);
            } else {
                const SceneParseEntry& settingS = (*reinterpret_cast<const SceneParseEntry**>(parser))[0x170 / 8];
                if (settingS.read(parser + settingS.adjustment, lbl_8025BB68, &value)) {
                    result = 1;
                    self[0x25] = static_cast<char>(value);
                } else {
                    const SceneParseEntry& settingE = (*reinterpret_cast<const SceneParseEntry**>(parser))[0x170 / 8];
                    if (settingE.read(parser + settingE.adjustment, lbl_8025BB6C, &value)) {
                        result = 1;
                        self[0x27] = static_cast<char>(value);
                    } else {
                        const SceneParseEntry& settingF = (*reinterpret_cast<const SceneParseEntry**>(parser))[0x170 / 8];
                        if (settingF.read(parser + settingF.adjustment, lbl_8025BB70, &value)) {
                            result = 1;
                            self[0x26] = static_cast<char>(value);
                        } else {
                            const SceneNameCheckEntry& target = (*reinterpret_cast<const SceneNameCheckEntry**>(parser))[11];
                            if (target.hasProperty(parser + target.adjustment, lbl_8025BB74) != 0) {
                                result = 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}
}

extern "C" {
// 0x80058B94 (1180 bytes): fn_80058B94
void fn_80058B94() {
}
}

extern "C" {
// 0x80059030 (320 bytes): fn_80059030
void fn_80059030() {
}
}

extern "C" {
// 0x80059170 (1100 bytes): fn_80059170
void fn_80059170() {
}
}

extern "C" {
// 0x800595BC (1556 bytes): fn_800595BC
void fn_800595BC() {
}
}

extern "C" {
// 0x80059BD0 (204 bytes): RemoveUnsedEvents__11CLinkEventsFv
void RemoveUnsedEvents__11CLinkEventsFv() {
}
}

extern "C" {
// 0x80059C9C (48 bytes): fn_80059C9C
extern int lbl_803078EC[2];

void fn_80059C9C(int initialize, int priority) {
    if (priority != 0xFFFF) {
        return;
    }
    if (initialize != 0) {
        lbl_803078EC[0] = 0;
        lbl_803078EC[1] = 0;
    }
}
}

extern "C" {
// 0x80059CCC (136 bytes): fn_80059CCC
void fn_80059CCC(char* object) {
    char* emptyName = m_EmptyData__Q25x_std6string;
    float defaultTime = lbl_8025BCB8;
    const void* vtable = lbl_802A84C8;
    *reinterpret_cast<const void**>(object + 0x28) = vtable;
    *reinterpret_cast<char**>(object + 0x1C) = emptyName;
    object[0x24] = 0;
    *reinterpret_cast<short*>(object + 0x20) = -1;
    *reinterpret_cast<float*>(object + 0x18) = defaultTime;
    object[0x27] = 0;
    *reinterpret_cast<char**>(object + 0x10) = emptyName;
    *reinterpret_cast<char**>(object + 0x14) = emptyName;
    object[0x25] = 0;
    *reinterpret_cast<float*>(object + 4) = defaultTime;
    *reinterpret_cast<float*>(object + 8) = defaultTime;
    object[0x23] = 0;
    *reinterpret_cast<int*>(object + 0xC) = 0;
    object[0x22] = 0;
    object[0x26] = 0;

    int activeCount = lbl_803078EC[0] + 1;
    lbl_803078EC[0] = activeCount;
    if (activeCount > lbl_803078EC[1]) {
        lbl_803078EC[1] = activeCount;
    }
}
}

extern "C" {
// 0x80059D54 (164 bytes): fn_80059D54
void fn_80059D54() {
}
}

extern "C" {
// 0x80059DF8 (4 bytes): fn_80059DF8
void fn_80059DF8() {
}
}

extern "C" {
// 0x80059DFC (4 bytes): fn_80059DFC
void fn_80059DFC() {
}
}

extern "C" {
// 0x80059E00 (52 bytes): fn_80059E00
void* fn_80059E00(void* self) {
    struct Allocator {};
    Allocator allocator;
    fn_8022B794(self, &allocator);
    return self;
}
}

extern "C" {
// 0x80059E34 (144 bytes): __dt__11CLinkEventsFv
void __dt__11CLinkEventsFv() {
}
}

extern "C" {
// 0x80059EC4 (140 bytes): Trigger__5CLinkFR6CLevelP9CParticle
void Trigger__5CLinkFR6CLevelP9CParticle() {
}
}

extern "C" {
// 0x80059F50 (184 bytes): fn_80059F50
void fn_80059F50() {
}
}

extern "C" {
// 0x8005A008 (76 bytes): __dt__18CPendingLinkEventsFv
void __dt__18CPendingLinkEventsFv(void* self, unsigned int flags) {
    clear__18CPendingLinkEventsFv(self);
    fn_0x8022B4A8(self, 0);
    if (flags & 1) {
        __dl__19CGameClassAllocatorPv(self);
    }
}
}

extern "C" {
// 0x8005A054 (104 bytes): clear__18CPendingLinkEventsFv
void clear__18CPendingLinkEventsFv(void*) {
}
}

extern "C" {
// 0x8005A0BC (40 bytes): fn_8005A0BC
void fn_8022B870(void*, void* const*);

void fn_8005A0BC(void* self, void* event) {
    fn_8022B870(self, &event);
}
}

extern "C" {
// 0x8005A0E4 (68 bytes): fn_8005A0E4
char* fn_8005A0E4() {
    SceneWordPair descriptor = lbl_8025B9D8;
    return fn_8006B9F0(static_cast<char*>(__nw__19CGameClassAllocatorUi(0x40)), &descriptor);
}
}

extern "C" {
// 0x8005A128 (44 bytes): fn_8005A128
void* fn_8005A128() {
    return fn_8006BF3C(__nw__19CGameClassAllocatorUi(0x38), 0);
}
}

extern "C" {
// 0x8005A154 (68 bytes): fn_8005A154
char* fn_8005A154() {
    SceneWordPair descriptor = lbl_8025B9E0;
    return fn_8006BA44(static_cast<char*>(__nw__19CGameClassAllocatorUi(0x40)), &descriptor);
}
}

extern "C" {
// 0x8005A198 (68 bytes): fn_8005A198
char* fn_8005A198() {
    SceneWordPair descriptor = lbl_8025B9E8;
    return fn_8006B9F0(static_cast<char*>(__nw__19CGameClassAllocatorUi(0x40)), &descriptor);
}
}

extern "C" {
// 0x8005A1DC (44 bytes): fn_8005A1DC
void* fn_8005A1DC() {
    return fn_8006BD2C(__nw__19CGameClassAllocatorUi(0x34), 1);
}
}

extern "C" {
// 0x8005A208 (44 bytes): fn_8005A208
void* fn_8005A208() {
    return fn_8006BD2C(__nw__19CGameClassAllocatorUi(0x34), 0);
}
}

extern "C" {
// 0x8005A234 (44 bytes): fn_8005A234
void* fn_8005A234() {
    return fn_8006C0F4(__nw__19CGameClassAllocatorUi(0x30), 0);
}
}

extern "C" {
// 0x8005A260 (44 bytes): fn_8005A260
void* fn_8005A260() {
    return fn_8006C1A4(__nw__19CGameClassAllocatorUi(0x30), 0);
}
}

extern "C" {
// 0x8005A28C (44 bytes): fn_8005A28C
void* fn_8005A28C() {
    return fn_8006C254(__nw__19CGameClassAllocatorUi(0x30), 0);
}
}

extern "C" {
// 0x8005A2B8 (44 bytes): fn_8005A2B8
void* fn_8005A2B8() {
    return fn_8006C1A4(__nw__19CGameClassAllocatorUi(0x30), 1);
}
}

extern "C" {
// 0x8005A2E4 (44 bytes): fn_8005A2E4
void* fn_8005A2E4() {
    return fn_8006C254(__nw__19CGameClassAllocatorUi(0x30), 1);
}
}

extern "C" {
// 0x8005A310 (44 bytes): fn_8005A310
void* fn_8005A310() {
    return fn_8006C0F4(__nw__19CGameClassAllocatorUi(0x30), 1);
}
}

extern "C" {
// 0x8005A33C (44 bytes): fn_8005A33C
void* fn_8005A33C() {
    return fn_8006BF3C(__nw__19CGameClassAllocatorUi(0x38), 1);
}
}

extern "C" {
// 0x8005A368 (40 bytes): fn_8005A368
void* fn_8005A368() {
    return fn_8006E108(__nw__19CGameClassAllocatorUi(0x40));
}
}

extern "C" {
// 0x8005A390 (44 bytes): fn_8005A390
void fn_8005A390() {
    fn_80059C9C(1, 0xFFFF);
}
}
