
struct color {
    unsigned char r, g, b, a;
};

struct CGame {
    char pad[0xC4];
    void* table;
};

extern "C" {
extern CGame* _g_Game;
extern void* _g_JinxedGame;
extern const char lbl_80275F94[];

void NarrateLink__5CGameFP6CActorPCce(void* game, void* actor, const char* fmt, ...);
void* Player__11CJinxedGameCFv(void* game);
const char* fn_80082BD8(void* table, int id);
void* get__17safe_ptrCFv(void* sp);
void Spawn__19CTextMessageHandlerFPCc5colorP6CActoriiifPC5color(
    void* handler, const char* msg, color col, void* actor,
    int a, int b, int c, int d, float dur, const color* bg);

void Apply__30CLinkEventToDisplayJinxMessageCFP6CActorP6CActorP6CActor(
    const char* self, void* a1, void* a2, void* target)
{
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_80275F94, *(const char* const*)(self + 0x2C));
    char* player = (char*)Player__11CJinxedGameCFv(_g_JinxedGame);
    if (player == 0)
        return;

    const char* msg = *(const char* const*)(self + 0x2C);
    if (*(const int*)(msg - 8) == 0) {
        int id = *(const int*)(self + 0x38);
        if (id != 0) {
            msg = fn_80082BD8(_g_Game->table, id);
        } else {
            msg = 0;
        }
    }

    Spawn__19CTextMessageHandlerFPCc5colorP6CActoriiifPC5color(
        get__17safe_ptrCFv(player + 0xB44),
        msg,
        *(const color*)(self + 0x30),
        target,
        *(const int*)(self + 0x44),
        *(const int*)(self + 0x48),
        *(const int*)(self + 0x4C),
        *(const int*)(self + 0x50),
        *(const float*)(self + 0x54),
        (*(const int*)(self + 0x40) != 0) ? (const color*)(self + 0x34) : 0);
}
}
