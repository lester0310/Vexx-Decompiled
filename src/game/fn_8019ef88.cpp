// Vexx (GJXP51) - 0x8019EF88 - 0x8019F194 (size 0x20C)
//
// Actor constructor. Built with -mps-float. Owns .rodata 0x8027D9D4-0x8027D9E8,
// so those constants must stay literals.

struct CHistories;
struct CHistoryItem;

struct CGame {
    char pad0[176];
    CHistories* m_histories; // 176
};

struct CActor;

struct SafeActorPtr {
    int m_data[3];
};

extern CGame* _g_JinxedGame;

extern "C" {
extern char* m_EmptyData__Q25x_std6string;
extern char __vt__Q28MiniGame17CRingsGameReferee[];
extern const char lbl_80273C84[];

void __ct__Q28MiniGame16CMiniGameRefereeFUi(void* self, int type);
void __t8safe_ptr1Z6CActor(SafeActorPtr*);
CHistoryItem* FindHistoryItem__10CHistoriesCFPCcUs(const CHistories*, const char*, unsigned short);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(CGame*, CHistoryItem*, int, int, int, int, int);
void fn_80226014(float* first, float* last, const float& value);
void fn_80253248(CActor** first, CActor** last, CActor* const& value);
}

static inline void PreloadHistory(const char* file, unsigned short id) {
    CGame* game = _g_JinxedGame;
    SetHistoryItem__5CGameFUiiiiiP6CLevel(game, FindHistoryItem__10CHistoriesCFPCcUs(game->m_histories, file, id), 0, 0, 0, 1, 0);
}

struct CDerivedActor {
    char pad0[608];
    void* m_vtable;          // 608
    char pad264[864 - 612];
    CActor* m_targetsA[6];   // 864
    CActor* m_targetsB[4];   // 888
    float m_388;             // 904
    float m_38C;             // 908
    char* m_name;            // 912
    float m_394;             // 916
    float m_398;             // 920
    int m_39C;               // 924
    int m_3A0;               // 928
    int m_3A4;               // 932
    int m_3A8;               // 936
    float m_3AC;             // 940
    float m_3B0;             // 944
    float m_3B4;             // 948
    float m_times[4];        // 952
    int m_3C8;               // 968
    int m_3CC;               // 972
    float m_3D0;             // 976
    int m_3D4;               // 980
    SafeActorPtr m_actors[4];// 984
    int m_408;               // 1032
};

extern "C" CDerivedActor* __ct__Q28MiniGame17CRingsGameRefereeFv(CDerivedActor* self) {
    __ct__Q28MiniGame16CMiniGameRefereeFUi(self, 3);
    self->m_vtable = __vt__Q28MiniGame17CRingsGameReferee;
    self->m_name = m_EmptyData__Q25x_std6string;
    SafeActorPtr* p = self->m_actors;
    int i = 3;
    do {
        __t8safe_ptr1Z6CActor(p);
        p++;
    } while (i-- != 0);

    self->m_388 = 0.0f;
    self->m_38C = 0.0f;
    self->m_394 = 0.0f;
    self->m_398 = 0.0f;
    self->m_39C = 0;
    self->m_3A0 = 0;
    self->m_3A4 = 20;
    self->m_3AC = 0.25f;
    self->m_3A8 = 20;
    self->m_3B0 = 2.5f;
    self->m_3B4 = 3.0f;
    self->m_3C8 = 0;

    PreloadHistory(lbl_80273C84, 30);
    PreloadHistory(lbl_80273C84, 31);
    PreloadHistory(lbl_80273C84, 32);
    PreloadHistory(lbl_80273C84, 33);

    self->m_3D0 = 0.0f;
    self->m_3CC = 0;
    self->m_3D4 = 0;
    self->m_408 = 0;

    fn_80226014(self->m_times, self->m_times + 4, -1.0f);
    fn_80253248(self->m_targetsA, self->m_targetsA + 6, 0);
    fn_80253248(self->m_targetsB, self->m_targetsB + 4, 0);
    return self;
}
