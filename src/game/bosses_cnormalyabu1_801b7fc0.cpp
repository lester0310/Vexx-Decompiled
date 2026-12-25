// Vexx (GJXP51) - Span Area 1: bosses_cnormalyabu1_801b7fc0
// Address: 0x801B7FC0 - 0x801B81B0 (size 0x1F0)
// Symbol: Bosses::CNormalYabu1::HandleHey (Bosses::CNormalYabu1::HandleHey)

class CActor;

struct YIter {
    void* node;
    bool operator!=(const YIter& o) const { return node != o.node; }
};

extern "C" {
extern const char* lbl_802A7C7C;
extern const char* lbl_802A7C80;
extern const char* lbl_802A7C84;
extern const char lbl_80273BF4[];
extern const float lbl_8027D4E0; // 0.0f
extern const float lbl_802825A0; // 0.1f
extern void* _g_JinxedGame;

int x_strcmp__FPCcT0(const char*, const char*);
void begin_yabu_list(void* out, ...);
void end_yabu_list(void* out, ...);
void* __rf__17safe_ptrCFv(void*);
void* Player__6CLevelCFi(void*, int);
void MoveTo__11CBaseVexxAIFRC7vector3(void*, void*);
void TransformIntoMonsterYabu__Q26Bosses12CNormalYabu1Fv(void* self);
void* FindHistoryItem__10CHistoriesCFPCcUs(void*, const char*, unsigned short);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void*, void*, int, int, int, int, int);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void*);
void fn_8019BE10(void*, void*);
void HandleHey__Q26Bosses15CBaseNormalYabuFR6CActorP6CActorPCcf(void* self, CActor& a, CActor* b, const char* str, float f);

void HandleHey__Q26Bosses12CNormalYabu1FR6CActorP6CActorPCcf(
    char* self, CActor& actor, CActor* other, const char* name, float val)
{
    if (name != 0) {
        if (x_strcmp__FPCcT0(name, lbl_802A7C7C) == 0) {
            long long spacer;
            int acc = 0, acc2 = 0;
            YIter it;
            YIter end;
            begin_yabu_list(&it, self + 1492);
            end_yabu_list(&end, self + 1492);
            while (it != end) {
                void* a = __rf__17safe_ptrCFv((char*)it.node + 8);
                typedef void (*VirtFn)(void*);
                char* vtbl = *(char**)((char*)a + 0x260);
                short adj = *(short*)(vtbl + 440);
                VirtFn fn = *(VirtFn*)(vtbl + 444);
                fn((char*)a + adj);
                it.node = *(void**)it.node;
            }
            acc = acc2 + ((char*)&spacer)[4];
            acc2 = acc;
            void* level = *(void**)(self + 88);
            void* player = Player__6CLevelCFi(level, 0);
            void* sub = *(void**)((char*)player + 648);
            if (sub != 0) {
                *(float*)((char*)sub + 672) = lbl_8027D4E0;
                MoveTo__11CBaseVexxAIFRC7vector3(sub, self + 1444);
                *(float*)((char*)sub + 748) = lbl_802825A0;
            }
            TransformIntoMonsterYabu__Q26Bosses12CNormalYabu1Fv(self);
        } else if (x_strcmp__FPCcT0(name, lbl_802A7C80) == 0) {
            if (self[1638] == 0) {
                void* game = _g_JinxedGame;
                void* hist = *(void**)((char*)game + 176);
                void* item = FindHistoryItem__10CHistoriesCFPCcUs(hist, lbl_80273BF4, 127);
                SetHistoryItem__5CGameFUiiiiiP6CLevel(game, item, 1, 0, 0, 1, 0);
                self[1638] = 1;
            }
        } else if (x_strcmp__FPCcT0(name, lbl_802A7C84) == 0) {
            void* level = *(void**)(self + 88);
            void* player = Player__6CLevelCFi(level, 0);
            void* target = __opP6CActor__Ct8safe_ptr1Z6CActor(self + 1552);
            fn_8019BE10(player, target);
            typedef void (*VirtFn)(void*);
            char* vtbl = *(char**)((char*)&actor + 0x260);
            short adj = *(short*)(vtbl + 440);
            VirtFn fn = *(VirtFn*)(vtbl + 444);
            fn((char*)&actor + adj);
        }
    }

    HandleHey__Q26Bosses15CBaseNormalYabuFR6CActorP6CActorPCcf(self, actor, other, name, val);
}
}
