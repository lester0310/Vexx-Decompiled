struct CLinkCauseIterator {
    int f00;
    int f04;
    int f08;
    char* m_cause;
};

extern "C" {
void FindFirstCause__6CActorCFsR18CLinkCauseIterator(void* actor, short id, CLinkCauseIterator* it);
void FindNextCause__6CActorCFR18CLinkCauseIterator(void* actor, CLinkCauseIterator* it);

int ConditionIsTrue__15CHitByVexxCauseCFPC6CActorPC6CActorPCv(char* self, void* actor, void* unused, const int* ctx) {
    // Separate setup pointers keep the two iterator lifetimes independent.
    CLinkCauseIterator* p;
    CLinkCauseIterator* p2;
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
            if (mode != 0) {
                if (mode == 1 && actor != 0) {
                    CLinkCauseIterator it;
                    p = &it;
                    CLinkCauseIterator* scan = p;
                    it.f00 = 0;
                    p->m_cause = 0;
                    FindFirstCause__6CActorCFsR18CLinkCauseIterator(actor, *(short*)(self + 0x0C), p);
                    do {} while (0); // Keep the initial cause test separate from the scan.
                    if (p->m_cause != 0) {
                        do {
                            p = 0;
                            char* cause = *(char**)(scan->m_cause + 8);
                            int a = *(int*)(self + 0x14);
                            int b = *(int*)(cause + 0x14);
                            int ok = 0;
                            if ((a & b) || !a || !b) ok = 1;
                            int compat = 0;
                            if (ok) {
                                int c = *(int*)(self + 0x1C);
                                int d = *(int*)(cause + 0x1C);
                                if ((c & d) || !c || !d) compat = 1;
                            }
                            valid = compat ^ 1;
                            FindNextCause__6CActorCFR18CLinkCauseIterator(actor, &it);
                            if (!valid) break;
                        } while (scan->m_cause != 0);
                    }
                }
            }
            if (valid != 0 && actor != 0) {
                CLinkCauseIterator it;
                p2 = &it;
                CLinkCauseIterator* scan = p2;
                it.f00 = 0;
                p2->m_cause = 0;
                FindFirstCause__6CActorCFsR18CLinkCauseIterator(actor, *(short*)(self + 0x0C), p2);
                do {} while (0); // Keep the initial cause test separate from the scan.
                if (p2->m_cause != 0) {
                    do {
                        p2 = 0;
                        char* cause = *(char**)(scan->m_cause + 8);
                        if ((*(int*)(cause + 0x18) & 2) != 0) {
                            int a = *(int*)(self + 0x14);
                            int b = *(int*)(cause + 0x14);
                            int ok = 0;
                            if ((a & b) || !a || !b) ok = 1;
                            int compat = 0;
                            if (ok) {
                                int c = *(int*)(self + 0x1C);
                                int d = *(int*)(cause + 0x1C);
                                if ((c & d) || !c || !d) compat = 1;
                            }
                            if (compat != 0) {
                                valid = 0;
                            }
                        }
                        FindNextCause__6CActorCFR18CLinkCauseIterator(actor, &it);
                        if (!valid) break;
                    } while (scan->m_cause != 0);
                    p2 = 0;
                }
            }
        }
    }
    p = 0;
    return valid;
}
}
