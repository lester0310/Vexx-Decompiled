extern "C" {
extern char* _g_JinxedGame;
extern const char lbl_80273BF4[];
extern const float lbl_802819E8; // 1.0f
extern const char* SUMO_SCORE__Q26Bosses18_unnamed_Sumo_cpp_;
extern const char* lbl_802A7BDC;
extern const char* lbl_802A7BE0;

char* Player__6CLevelCFi(void* level, int idx);
int x_strcmp__FPCcT0(const char* a, const char* b);
void fn_801D3518(void* ptr, void* player);
void SetGravityEffect__6CActorf(void* self, float g);
void* FindHistoryItem__10CHistoriesCFPCcUs(void* hist, const char* name, unsigned short id);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void* game, void* item, int a, int b, int c, int d, int e);
void HandleHey__6CActorFR6CActorP6CActorPCcf(void* self, void* arg1, void* arg2, const char* msg, float farg);

void HandleHey__Q26Bosses5CSumoFR6CActorP6CActorPCcf(char* self, void* arg1, char* arg2, const char* msg, float farg) {
    if (msg != 0) {
        char* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
        if (x_strcmp__FPCcT0(msg, SUMO_SCORE__Q26Bosses18_unnamed_Sumo_cpp_) == 0) {
            if (*(int*)(self + 0x624) == 0) {
                typedef int (*VFnCheck)(void*);
                char* vt = *(char**)(self + 0x260);
                if (((VFnCheck)*(void**)(vt + 0x6AC))(self + *(short*)(vt + 0x6A8)) == 0) {
                    *(int*)(self + 0x624) = 1;
                    *(int*)(self + 0x62C) = 1;
                    *(int*)(self + 0x638) = 1;
                    fn_801D3518(self + 0x558, player);
                    SetGravityEffect__6CActorf(self, lbl_802819E8);

                    typedef void (*VFnState)(void*, int);
                    char* vt2 = *(char**)(self + 0x260);
                    ((VFnState)*(void**)(vt2 + 0x264))(self + *(short*)(vt2 + 0x260), 13);

                    *(unsigned int*)(self + 0x224) &= ~8U;
                }
            }
        } else if (arg2 == self) {
            if (x_strcmp__FPCcT0(msg, lbl_802A7BDC) == 0) {
                *(int*)(arg2 + 0x628) = 1;
            } else if (x_strcmp__FPCcT0(msg, lbl_802A7BE0) == 0) {
                *(int*)(arg2 + 0x628) = 0;
                if (*(int*)(arg2 + 0x630) != 0) {
                    int st = 0;
                    int* mode = *(int**)(arg2 + 0x144);
                    int isNull = (mode == 0);
                    if (!isNull)
                        st = *mode;
                    if (st != 8) {
                        typedef int (*VFnStateCheck)(void*, int);
                        char* vt = *(char**)(arg2 + 0x260);
                        char* desc = vt + 0x6B0;
                        int arg = 0;
                        char* obj = arg2 + *(short*)desc;
                        if (!isNull)
                            arg = *mode;
                        if (((VFnStateCheck)*(void**)(desc + 4))(obj, arg) == 0) {
                            char* m2 = *(char**)(arg2 + 0x144);
                            bool hasM = (m2 != 0);
                            if (hasM)
                                *(int*)(m2 + 0x24) = 0;
                            typedef void (*VFnState)(void*, int);
                            char* vt2 = *(char**)(arg2 + 0x260);
                            ((VFnState)*(void**)(vt2 + 0x264))(arg2 + *(short*)(vt2 + 0x260), 8);
                        }
                    }
                }
            }
        } else if (arg2 == player) {
            if (x_strcmp__FPCcT0(msg, lbl_802A7BDC) == 0) {
                if (*(int*)(self + 0x644) == 0) {
                    char* game = _g_JinxedGame;
                    void* item = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)(game + 0xB0), lbl_80273BF4, 127);
                    SetHistoryItem__5CGameFUiiiiiP6CLevel(game, item, 1, 0, 0, 1, 0);
                    *(int*)(self + 0x644) = 1;
                }
                *(int*)(self + 0x62C) = 1;
            } else if (x_strcmp__FPCcT0(msg, lbl_802A7BE0) == 0) {
                *(int*)(self + 0x62C) = 0;
            }
        }
    }

    HandleHey__6CActorFR6CActorP6CActorPCcf(self, arg1, arg2, msg, farg);
}
}
