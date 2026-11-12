// NONMATCHING: 892/896 instructions (+16 bytes)
// BLOCKER: register-matrix
// NOTES: text_iterator_cause | FAIL size 892/896 | 0 | global register rotation self/actor (retail r29/r30 vs ours r30/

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
extern const void* lbl_802A633C;

int x_stricmp__FPCcT0(const char*, const char*);
int x_strnicmp__FPCcT0i(const char*, const char*, int);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const void*, void*);
void fn_0x8022A12C(void*);
int fn_80082BD8(void*, int);
void fn_80082E3C(void*, int);
void* fn_800830D0(void*, const char*);
void fn_80082E50(void*, short);
void LogWarning__5CGameFPCce(void*, const char*, ...);
void fn_801A0998(void*);
void fn_800CB61C(void*, int, void*, const char*);
}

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
            char* span = self + 0x27C;
            int* p = (int*)span;
            int found = 0;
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
                    fn_0x8022A12C(self + 0x27C);
                    if (fn_80082BD8(*(void**)((char*)_g_Game + 0xC4), *(int*)(self + 0x28C)) != 0) {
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
            void* target;
            if (a != 0) {
                char* vtable = *(char**)(a + 0x260);
                short offset = *(short*)(vtable + 8);
                typedef void* (*GetTI)(void*);
                GetTI getTI = *(GetTI*)(vtable + 0xC);
                void* ti = getTI(a + offset);
                const void* targetType = &lbl_802A633C;
                int isType = 0;
                if (targetType == ti) {
                    isType = 1;
                } else if (ti != 0) {
                    if (dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(targetType, *(void**)ti) != 0) {
                        isType = 1;
                    }
                }
                target = (isType != 0) ? a : 0;
            } else {
                target = 0;
            }
            if (target != 0) {
                fn_80082E3C((char*)target + 0x2AC, *(int*)(self + 0x28C));
            }
        } else if (x_strnicmp__FPCcT0i(name, lbl_8027DD40, 4) == 0) {
            const char* p = name + 4;
            int value = 0;
            while (1) {
                int c = *p;
                if (c < '0' || c > '9') {
                    break;
                }
                value = value * 10 + (c - '0');
                p++;
            }
            void* target;
            if (a != 0) {
                char* vtable = *(char**)(a + 0x260);
                short offset = *(short*)(vtable + 8);
                typedef void* (*GetTI)(void*);
                GetTI getTI = *(GetTI*)(vtable + 0xC);
                void* ti = getTI(a + offset);
                const void* targetType = &lbl_802A633C;
                int isType = 0;
                if (targetType == ti) {
                    isType = 1;
                } else if (ti != 0) {
                    if (dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(targetType, *(void**)ti) != 0) {
                        isType = 1;
                    }
                }
                target = (isType != 0) ? a : 0;
            } else {
                target = 0;
            }
            if (target != 0) {
                fn_80082E3C((char*)target + 0x2AC, *(int*)(self + 0x28C) + value);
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
            void* item = fn_800830D0(*(void**)((char*)_g_Game + 0xC4), p);
            if (item == 0) {
                LogWarning__5CGameFPCce(_g_Game, lbl_8027DD60, p);
            } else {
                fn_80082E50(self + 0x26C, *(short*)item);
                *(int*)(self + 0x28C) = 0;
                fn_801A0998(this);
            }
        }
    }
    fn_800CB61C(this, cause, actor, name);
}
