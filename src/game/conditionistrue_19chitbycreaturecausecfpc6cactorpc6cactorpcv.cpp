class CActor;

struct CLinkCauseIterator {
    int pad;
    int pad2[2];
    void* m_node;
};

extern "C" {
void FindFirstCause__6CActorCFsR18CLinkCauseIterator(const CActor*, short, CLinkCauseIterator*);
void FindNextCause__6CActorCFR18CLinkCauseIterator(const CActor*, CLinkCauseIterator*);

int ConditionIsTrue__19CHitByCreatureCauseCFPC6CActorPC6CActorPCv(const void* thisPtr, const CActor* a1, const CActor* a2, const void* a3) {
    char* self = (char*)thisPtr;

    int r31 = 1;
    if (*(int*)(self + 0x14) != 0) {
        int r11 = 1;
        int shift = *(const int*)a3 - 1;
        unsigned int mask = (unsigned int)r31 << shift;
        if ((*(int*)(self + 0x14) & mask) == 0) {
            r11 = 0;
        }
        r31 = r11;
    }
    if (r31 != 0) {
        if (*(int*)(self + 0x1C) != 0) {
            r31 = 0;
            if ((*((const int*)a3 + 1) != 0 && (*(int*)(self + 0x1C) & 1) != 0) ||
                (*((const int*)a3 + 1) == 0 && (*(int*)(self + 0x1C) & 2) != 0)) {
                r31 = 1;
            }
        }
        if (r31 != 0 && *(int*)(self + 0x18) != 0 && *(int*)(self + 0x18) == 1 && a1 != 0) {
            CLinkCauseIterator it;
            CLinkCauseIterator* it_ptr = &it;
            it.pad = 0;
            it_ptr->m_node = 0;
            FindFirstCause__6CActorCFsR18CLinkCauseIterator(a1, *(short*)(self + 0xC), it_ptr);
            if (it_ptr->m_node != 0) {
                CLinkCauseIterator* q;
                do {
                    q = &it;
                    char* node = (char*)q->m_node;
                    char* cause = *(char**)(node + 8);
                    int r10 = 0;
                    int m_14 = *(int*)(self + 0x14);
                    int c_14 = *(int*)(cause + 0x14);
                    if ((m_14 & c_14) != 0 || m_14 == 0 || c_14 == 0) {
                        r10 = 1;
                    }
                    int r3 = 0;
                    if (r10 != 0) {
                        int m_1c = *(int*)(self + 0x1C);
                        int c_1c = *(int*)(cause + 0x1C);
                        if ((m_1c & c_1c) != 0 || m_1c == 0 || c_1c == 0) {
                            r3 = 1;
                        }
                    }
                    r31 = r3 ^ 1;
                    FindNextCause__6CActorCFR18CLinkCauseIterator(a1, &it);
                    if (r31 == 0) {
                        break;
                    }
                } while (q->m_node != 0);
            }
        }
    }
    return r31;
}
}
