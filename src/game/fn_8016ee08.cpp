// Vexx (GJXP51) - Span Area 1: fn_8016ee08
// Address: 0x8016EE08 (size 0x120)

extern const float lbl_8027A1E0;  // 0.0f
extern const int LINK_NAME_6066;

extern "C" {
int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void*, int);
}

extern "C" void Punch3AltChargeHoldAdvance__13CPlayerObjectFR6CActorf(char* self) {
    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(self + 0x530, 1) == 0) {
        char* ptr = *(char**)(self + 0x144);
        float value = ptr ? *(float*)(ptr + 0x10) : lbl_8027A1E0;
        if (value < *(float*)(self + 0x378)) {
            char* obj = *(char**)(self + 0x260);
            short offset = *(short*)(obj + 0x260);
            void (*fn)(void*, int) = *(void (**)(void*, int))(obj + 0x264);
            fn(self + offset, 60);
        } else {
            char* obj = *(char**)(self + 0x260);
            short offset = *(short*)(obj + 0x260);
            void (*fn)(void*, int) = *(void (**)(void*, int))(obj + 0x264);
            fn(self + offset, 213);
        }
    } else {
        char* ptr = *(char**)(self + 0x144);
        float value = ptr ? *(float*)(ptr + 0x10) : lbl_8027A1E0;
        if (value > *(float*)(self + 0x37C)) {
            char* obj = *(char**)(self + 0x260);
            short offset = *(short*)(obj + 0x260);
            void (*fn)(void*, int) = *(void (**)(void*, int))(obj + 0x264);
            fn(self + offset, 213);
        } else {
            if (*(int*)(self + 0x574) != 0) {
                return;
            }
            char* otherPtr = *(char**)(self + 0x144);
            float other = otherPtr ? *(float*)(otherPtr + 0x10) : lbl_8027A1E0;
            if (other >= *(float*)(self + 0x378)) {
                char* obj = *(char**)(self + 0x260);
                short offset = *(short*)(obj + 0x68);
                void (*fn)(void*, int, void*, int) =
                    *(void (**)(void*, int, void*, int))(obj + 0x6C);
                fn(self + offset, 6, self, LINK_NAME_6066);
                *(int*)(self + 0x574) = 1;
            }
        }
    }
}
