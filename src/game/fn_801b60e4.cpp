extern "C" {
extern const float lbl_802820E8;
extern const float lbl_802820EC;

void* __cl__Ct8safe_ptr1Z6CActor(void*);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
void SetHealth__6CActorFfii(void*, int, int, float);
void HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(void*, void*, int, void*);

void HandleAttackFromPlayer__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(void* self, void* a, int b, void* c) {
    char* s = (char*)self;
    void* actor = __cl__Ct8safe_ptr1Z6CActor(s + 0x598);
    if (*(int*)((char*)actor + 0x600) == 0) {
        goto exit;
    }

    {
        float* r11 = *(float**)(s + 0x200);
        int r0 = 0;
        if (r11 == 0) goto is_le;
        if (r11[1] <= lbl_802820E8) goto is_le;
        goto cont;
    is_le:
        r0 = 1;
    cont:
        if (r0 != 0) goto exit;
    }

    if (b == 4 || b == 1 || b == 2 || b == 3 || b == 10) {
        float f31 = lbl_802820EC;
        *(float*)(s + 0x450) = f31;
        *(float*)(s + 0x454) = f31;

        char* vtable = *(char**)(s + 0x260);
        short offset = *(short*)(vtable + 0x260);
        typedef void (*VFunc)(void*, int);
        VFunc vfunc = *(VFunc*)(vtable + 0x264);
        vfunc(s + offset, 9);

        // Keep the two reference arguments in the retail temporary layout.
        struct Frame {
            float local, difference;
            char reservation[4];
        } frame;
        float* ref31 = &frame.local;
        *ref31 = f31;
        float* p1 = *(float**)(s + 0x200);
        float f13 = (p1 != 0) ? p1[1] : lbl_802820E8;
        float* p2 = *(float**)(s + 0x200);
        float f0 = (p2 != 0) ? p2[2] : lbl_802820E8;
        float& diff = frame.difference;
        diff = f13 - f0;
        SetHealth__6CActorFfii(s, 1, 1, max__H1Zf_5x_stdRCX01T1_RCX01(*ref31, diff));
    }

exit:
    HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(s, a, b, c);
}
}
