extern "C" {
extern void* _g_JinxedGame;
extern void* lbl_802B68B8;
extern const char lbl_80273BF4[];

void* FindHistoryItem__10CHistoriesCFPCcUs(void* histories, const char* name, unsigned short id);
void fn_80043B9C(void* game, void* item, int, int, int, int, int);
void fn_8019EE80(void* self);
void fn_8019B670(void* self, int flags);
}

class CActorBase {
public:
    virtual ~CActorBase();
};

class CActorSub : public CActorBase {
public:
    virtual ~CActorSub();
    char pad[0x68]; // up to 0x2c8 (0x260 + 0x68 = 0x2c8)
    void* field_2c8;
};

CActorSub::~CActorSub() {
    void* game = _g_JinxedGame;
    void* item = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)((char*)game + 0xb0), lbl_80273BF4, 0x80);
    fn_80043B9C(game, item, 0, 0, 0, 1, 0);
    if (field_2c8) {
        field_2c8 = 0;
        fn_8019EE80(this);
    }
}
