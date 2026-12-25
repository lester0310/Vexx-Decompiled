// MATCHING: 70/70 instructions with owned .rodata; frame via -mps-float.
extern "C" {
extern void* _g_Game;
extern const char lbl_802764F0[];
extern const float lbl_80276524;
extern const float lbl_80276528;
extern const void* m_dynamic_cast_info__7CWidget;

void LogWarning__5CGameFPCce(void*, const char*, ...);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const void*, void*);
void* FinalText__7CWidgetCFv(void*);
int x_strlen__FPCc(const char*);
void SetTimer__6CActorFf(void*, float);

void AdjustCreditTextTimer__21CSpecialCaseLinkEventCFR6CActorR6CActor(void* self, void* owner, void* actor) {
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
        const void* targetType = &m_dynamic_cast_info__7CWidget;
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

    char* text = static_cast<char*>(FinalText__7CWidgetCFv(widget));
    delay = delay + static_cast<float>(x_strlen__FPCc(text)) / lbl_80276528;
    SetTimer__6CActorFf(owner, delay);
}
}
