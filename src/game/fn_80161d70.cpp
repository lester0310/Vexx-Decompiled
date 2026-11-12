// NONMATCHING: 57/70 instructions (size 280/280)
// BLOCKER: frame-size (+ constant-pool)
// NOTES: fn_80161d70 | 57/70 | 280/280 | Inline dynamic_cast body matches instruction-for-instruction
//   (isType in r30, vtable+8 short offset, +0xC getTypeInfo, hierarchy walk).
//   13 residual diffs: 11 frame-size (retail stwu -0x38 vs compiled -0x30, +8 B bottom padding)
//   and 2 constant-pool (int->double magic 0x4330000080000000 emitted as local .rodata copy
//   vs shared retail lbl_80276530). x_strlen returns int (signed xoris idiom) -> 280/280 bytes.

extern "C" {
extern void* _g_Game;
extern const char lbl_802764F0[];
extern const float lbl_80276524;
extern const float lbl_80276528;
extern const void* lbl_802A633C;

void LogWarning__5CGameFPCce(void*, const char*, ...);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const void*, void*);
void* fn_800F07F0(void*);
int x_strlen__FPCc(const char*);
void fn_800D3F98(void*, float);

void fn_80161D70(void* self, void* owner, void* actor) {
    (void)self;
    void* widget;
    if (actor != 0) {
        char* p = static_cast<char*>(actor);
        char* vtable = *reinterpret_cast<char**>(p + 0x260);
        int isType = 0;
        short offset = *reinterpret_cast<short*>(vtable + 8);
        typedef void* (*GetTypeInfo)(void*);
        GetTypeInfo getTypeInfo =
            *reinterpret_cast<GetTypeInfo*>(vtable + 0xC);
        void* typeInfo = getTypeInfo(p + offset);
        const void* targetType = &lbl_802A633C;
        if (targetType == typeInfo) {
            isType = 1;
        } else if (typeInfo != 0) {
            void* base = *reinterpret_cast<void**>(typeInfo);
            if (dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(targetType, base) != 0) {
                isType = 1;
            }
        }
        if (isType == 0) {
            widget = 0;
        } else {
            widget = actor;
        }
    } else {
        widget = 0;
    }

    if (widget == 0) {
        LogWarning__5CGameFPCce(_g_Game, lbl_802764F0);
        return;
    }

    char* o = static_cast<char*>(owner);
    char* sub = *reinterpret_cast<char**>(o + 0x204);
    float delay;
    if (sub != 0) {
        delay = *reinterpret_cast<float*>(sub + 0xC);
    } else {
        delay = lbl_80276524;
    }

    char* text = static_cast<char*>(fn_800F07F0(widget));
    delay = delay + static_cast<float>(x_strlen__FPCc(text)) / lbl_80276528;
    fn_800D3F98(owner, delay);
}
}
