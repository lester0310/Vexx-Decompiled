struct CLinkCauseIterator {
    int f00;
    int f04;
    int f08;
    char* m_cause;
};

extern "C" {
void fn_800D61AC(void* actor, short id, CLinkCauseIterator* it);
void FindNextCause__6CActorCFR18CLinkCauseIterator(void* actor, CLinkCauseIterator* it);

static inline int MasksOverlap(int a, int b) {
    if ((a & b) != 0 || a == 0 || b == 0)
        return 1;
    return 0;
}

int fn_8015F474(char* self, void* actor, void* unused, const int* ctx) {
    int valid = 1;
    int mask1 = *(int*)(self + 0x14);
    if (mask1 != 0) {
        int bit = 1 << (ctx[0] - 1);
        valid = ((mask1 & bit) != 0) ? 1 : 0;
    }

    if (valid != 0) {
        int mask2 = *(int*)(self + 0x1C);
        if (mask2 != 0) {
            int b1 = 2;
            if (ctx[1] != 0)
                b1 = 1;
            int b2 = b1 | 8;
            if (ctx[2] != 0)
                b2 = b1 | 4;
            int b3 = b2 | 32;
            if (ctx[3] != 0)
                b3 = b2 | 16;
            valid = ((mask2 & b3) == mask2);
        }

        if (valid != 0) {
            int mode = *(int*)(self + 0x18);
            if (mode != 0 && mode == 1 && actor != 0) {
                CLinkCauseIterator it;
                it.f00 = 0;
                it.m_cause = 0;
                fn_800D61AC(actor, *(short*)(self + 0x0C), &it);
                while (it.m_cause != 0) {
                    char* cause = *(char**)(it.m_cause + 8);
                    int compat = 0;
                    if (MasksOverlap(*(int*)(self + 0x14), *(int*)(cause + 0x14)) != 0) {
                        compat = MasksOverlap(*(int*)(self + 0x1C), *(int*)(cause + 0x1C));
                    }
                    valid = compat ^ 1;
                    FindNextCause__6CActorCFR18CLinkCauseIterator(actor, &it);
                    if (valid == 0)
                        break;
                }
            }

            if (valid != 0 && actor != 0) {
                CLinkCauseIterator it;
                it.f00 = 0;
                it.m_cause = 0;
                fn_800D61AC(actor, *(short*)(self + 0x0C), &it);
                while (it.m_cause != 0) {
                    char* cause = *(char**)(it.m_cause + 8);
                    if ((*(int*)(cause + 0x18) & 2) != 0) {
                        int compat = 0;
                        if (MasksOverlap(*(int*)(self + 0x14), *(int*)(cause + 0x14)) != 0) {
                            compat = MasksOverlap(*(int*)(self + 0x1C), *(int*)(cause + 0x1C));
                        }
                        if (compat != 0) {
                            valid = 0;
                        }
                    }
                    FindNextCause__6CActorCFR18CLinkCauseIterator(actor, &it);
                    if (valid == 0)
                        break;
                }
            }
        }
    }

    return valid;
}
}
