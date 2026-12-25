struct Sub {
    int pad;
    int val;
};

extern "C" {
extern const float lbl_8027A648;
extern const float lbl_8027A64C;

int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void* p, int arg);

static inline void CallUpdate(char* self, char* vt, int arg) {
    typedef void (*VFn)(void*, int);
    ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), arg);
}

static inline int ReadMode(char* self) {
    Sub* m = *(Sub**)(self + 0x144);
    int missing = m == 0;
    int value = 0;
    if (!missing) value = m->val;
    return value;
}

int fn_8017A524(char* self) {
    char* phys = *(char**)(self + 0x144);
    float speed = (phys != 0) ? *(float*)(phys + 0x10) : lbl_8027A648;
    if (!(speed < lbl_8027A64C)) goto fail;
    // Preserve the guarded read for each comparison.
    if (ReadMode(self) == 28 ||
        ReadMode(self) == 29 ||
        ReadMode(self) == 37 ||
        ReadMode(self) == 85 ||
        ReadMode(self) == 98 ||
        ReadMode(self) == 10 ||
        ReadMode(self) == 82 ||
        ReadMode(self) == 83 ||
        ReadMode(self) == 61 ||
        ReadMode(self) == 191 ||
        ReadMode(self) == 91 ||
        ReadMode(self) == 56 ||
        ReadMode(self) == 79 ||
        ReadMode(self) == 81) goto fail;
    {
        int mode;
        char* table;
        int flag;
        int pressed = 0;
        if (*(int*)(self + 0x8AC) != 2)
            pressed = IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(self + 0x530, 7);

        if (pressed != 0) {
            table = *(char**)(self + 0x260);
            mode = 37;
        // Modes 10, 31 and 29 share the dispatch. Mode 28 shares only the return.
        dispatch:
            CallUpdate(self, table, mode);
        updated:
            return 1;
        }

        flag = 1;
        if (!*(int*)(self + 0xD30)) flag = 0;
        if (flag) {
            table = *(char**)(self + 0x260);
            mode = 10;
            goto dispatch;
        }

        if (*(int*)(self + 0x3844) != 0) {
            table = *(char**)(self + 0x260);
            mode = 31;
            goto dispatch;
        }

        if (*(float*)(self + 0x844) < *(float*)(self + 0x2D4) && *(int*)(self + 0x8AC) != 2) {
            table = *(char**)(self + 0x260);
            mode = 29;
            goto dispatch;
        }

        CallUpdate(self, *(char**)(self + 0x260), 28);
        goto updated;
    }
fail:
    return 0;
}
}
