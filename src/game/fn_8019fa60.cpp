extern "C" {
int fn_8019E9F4(void* self);
int NotifyOfPlayerDamage__Q28MiniGame16CMiniGameRefereeFP13CPlayerObjectfiP6CActor(char* self, char* a1, float dt, int a2, char* a3);
void ScatterPlayerRings__Q28MiniGame17CRingsGameRefereeFP13CPlayerObjectf(void* self, void* a1, float val);

static inline int HasPtr(const void* p) {
    int present = 1;
    if (!p)
        present = 0;
    do {} while (0);
    return present;
}

static inline int HasFlag8(const char* p) {
    int set = 1;
    if ((*(const unsigned int*)(p + 0x34) & 8) == 0)
        set = 0;
    do {} while (0);
    return set;
}

int NotifyOfPlayerDamage__Q28MiniGame17CRingsGameRefereeFP13CPlayerObjectfiP6CActor(char* self, char* a1, float dt, int a2, char* a3) {
    int ret = 0;
    if (fn_8019E9F4(self) == 0) {
        int state = 0;
        if (a3 != 0) {
            ret = (*(int*)(a3 + 0x7C0) == *(int*)(a1 + 0x28C));
        } else {
            ret = 1;
        }

        NotifyOfPlayerDamage__Q28MiniGame16CMiniGameRefereeFP13CPlayerObjectfiP6CActor(self, a1, dt, a2, a3);

        if (a3 != 0) {
            state = *(int*)(a3 + 0x7BC);
            if (HasPtr(*(void**)(a1 + 0x288)) && a3 != *(char**)(self + 0x358)) {
                ret = 1;
            }
        }

        if (ret == 0 && a3 != 0 && HasFlag8(a3)) {
            // Keep the retail register allocation and separate call sites for states 4/7 and 3.
            do {
                switch (state) {
                case 8:
                    ScatterPlayerRings__Q28MiniGame17CRingsGameRefereeFP13CPlayerObjectf(self, a1, *(float*)(self + 0x388));
                    break;
                case 4:
                case 7:
                    ScatterPlayerRings__Q28MiniGame17CRingsGameRefereeFP13CPlayerObjectf(self, a1, *(float*)(self + 0x38C));
                    break;
                case 3:
                    ScatterPlayerRings__Q28MiniGame17CRingsGameRefereeFP13CPlayerObjectf(self, a1, *(float*)(self + 0x38C));
                    break;
                }
            } while (0);
        }
    }
    return ret;
}
}
