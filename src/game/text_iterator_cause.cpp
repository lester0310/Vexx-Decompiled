// Vexx (GJXP51) - text_iterator_cause (CTextIterator::HandleCause)
//
// Matching notes:
// - CastPlayer: inline dynamic-cast helper with `ok = (tt == ti) || (...)`
//   and `if (ok == 0) target = 0; else target = a;` gives retail's
//   `mr r3,a; bne; li r3,0` join and the isType/value register picks.
// - InRange(c, lo, hi) is inlined at RTL level, so fold never sees the
//   constant bounds: retail's `cmpwi 48; blt` + cror/mfcr materialised bool.
// - `int* p` declared after `found = 0` keeps the span pointer copy
//   (addi r27 / mr r31) in retail's register order.
// - The "DD3C" arm also logs lbl_8027DCF8 when the cast fails (cross-jumped
//   into the DD40 arm's warning in retail).

extern "C" {
extern void* _g_Game;
extern const char lbl_8027DCE8[];
extern const char lbl_8027DCF0[];
extern const char lbl_8027DCF8[];
extern const char lbl_8027DD34[];
extern const char lbl_8027DD3C[];
extern const char lbl_8027DD40[];
extern const char lbl_8027DD48[];
extern const char lbl_8027DD50[];
extern const char lbl_8027DD58[];
extern const char lbl_8027DD60[];
extern const void* m_dynamic_cast_info__7CWidget;

int x_stricmp__FPCcT0(const char*, const char*);
int x_strnicmp__FPCcT0i(const char*, const char*, int);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const void*, void*);
void pop_back__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__Fv(void*);
int Text__10CTextGroupCFUs(void*, int);
void SetTextId__7CTextIdFUi(void*, int);
void* Find__11CTextGroupsCFPCc(void*, const char*);
void SetGroupId__7CTextIdFs(void*, short);
void LogWarning__5CGameFPCce(void*, const char*, ...);
void BuildTextIdList__13CTextIteratorFv(void*);
void HandleCause__6CActorFsP6CActorPCv(void*, int, void*, const char*);
}

static inline char* CastPlayer(char* a) {
    char* target;
    if (a != 0) {
        char* vtable = *(char**)(a + 0x260);
        short offset = *(short*)(vtable + 8);
        typedef void* (*GetTI)(void*);
        GetTI getTI = *(GetTI*)(vtable + 0xC);
        void* ti = getTI(a + offset);
        const void* targetType = &m_dynamic_cast_info__7CWidget;
        int isType = (targetType == ti) || (ti != 0 && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(targetType, *(void**)ti) != 0);
        if (isType == 0) target = 0; else target = a;
    } else {
        target = 0;
    }
    return target;
}

static inline bool InRange(int c, int lo, int hi) { return c >= lo && c <= hi; }

class CTextIterator {
public:
    char pad_000[0x268];
    int m_268;
    char pad_26c[0x10];
    int m_27c;   /* span object at 0x27c */
    void* m_280;
    void* m_284;
    char pad_288[0x4];
    int m_28c;

    void HandleCause(int cause, void* actor, const char* name);
};

void CTextIterator::HandleCause(int cause, void* actor, const char* name) {
    char* self = (char*)this;
    char* a = (char*)actor;
    if (cause == 6) {
        if (x_stricmp__FPCcT0(name, lbl_8027DD34) == 0) {
            int found = 0;
            int* p = (int*)(self + 0x27C);
            do {
                void* end = (void*)p[2];
                void* begin = (void*)p[1];
                if ((unsigned int)end <= (unsigned int)begin) {
                    char* vtable = *(char**)(a + 0x260);
                    short offset = *(short*)(vtable + 0x68);
                    typedef void (*VFunc)(void*, int, void*, const char*);
                    VFunc vf = *(VFunc*)(vtable + 0x6C);
                    vf(a + offset, 6, this, lbl_8027DCE8);
                    found = 1;
                } else {
                    *(int*)(self + 0x28C) = *(int*)((char*)end - 4);
                    pop_back__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__Fv(self + 0x27C);
                    if (Text__10CTextGroupCFUs(*(void**)((char*)_g_Game + 0xC4), *(int*)(self + 0x28C)) != 0) {
                        char* vtable = *(char**)(a + 0x260);
                        short offset = *(short*)(vtable + 0x68);
                        typedef void (*VFunc)(void*, int, void*, const char*);
                        VFunc vf = *(VFunc*)(vtable + 0x6C);
                        vf(a + offset, 6, this, lbl_8027DCF0);
                        found = 1;
                    }
                }
            } while (found == 0);
        } else if (x_stricmp__FPCcT0(name, lbl_8027DD3C) == 0) {
            void* target = CastPlayer(a);
            if (target != 0) {
                SetTextId__7CTextIdFUi((char*)target + 0x2AC, *(int*)(self + 0x28C));
            } else {
                LogWarning__5CGameFPCce(_g_Game, lbl_8027DCF8);
            }
        } else if (x_strnicmp__FPCcT0i(name, lbl_8027DD40, 4) == 0) {
            const char* p = name + 4;
            int value = 0;
            while (InRange(*p, '0', '9')) { value = value * 10 + (*p - '0'); p++; }
            void* target = CastPlayer(a);
            if (target != 0) {
                SetTextId__7CTextIdFUi((char*)target + 0x2AC, *(int*)(self + 0x28C) + value);
            } else {
                LogWarning__5CGameFPCce(_g_Game, lbl_8027DCF8);
            }
        } else if (x_stricmp__FPCcT0(name, lbl_8027DD48) == 0) {
            *(int*)(self + 0x268) = 2;
        } else if (x_stricmp__FPCcT0(name, lbl_8027DD50) == 0) {
            *(int*)(self + 0x268) = 0;
        } else if (x_strnicmp__FPCcT0i(name, lbl_8027DD58, 4) == 0) {
            const char* p = name + 6;
            if (*p == ' ') {
                do {
                    p++;
                } while (*p == ' ');
            }
            void* item = Find__11CTextGroupsCFPCc(*(void**)((char*)_g_Game + 0xC4), p);
            if (item == 0) {
                LogWarning__5CGameFPCce(_g_Game, lbl_8027DD60, p);
            } else {
                SetGroupId__7CTextIdFs(self + 0x26C, *(short*)item);
                *(int*)(self + 0x28C) = 0;
                BuildTextIdList__13CTextIteratorFv(this);
            }
        }
    }
    HandleCause__6CActorFsP6CActorPCv(this, cause, actor, name);
}
