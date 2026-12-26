// Vexx (GJXP51) - hot_points
// INFERRED: the file name, from the class.
// Address: 0x80127114 - 0x8012757C, 9 functions.

#include "game/x_vector.hpp"

extern "C" {
void __ct__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__FRCQ25x_std22allocator_P9CHotPoint_(void*, void*);
extern void Print__7CDebugIFiPCce(void*, int, const char*, ...);
extern int m_EmptyData__Q25x_std6string;
extern void Delete__Q25x_std6stringFv(void*);
extern void __builtin_delete(void*);
extern int x_stricmp__FPCcT0(const char*, const char*);

struct PointerEntries {
    int pad;
    char** first;
    char** last;

    int Count() const { return last - first; }
    char*& At(int i) { return first[i]; }
};
extern int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, void*);
extern void* __nw__19CGameClassAllocatorUi(unsigned int);
extern void __as__Q25x_std6stringFPCc(void*, const char*);
extern char MemberProperties__9CHotPoint[];
extern const char lbl_8026EFF8[];
extern const char lbl_8026F014[];
extern const float lbl_8026F028;
extern char lbl_80309C16[];

struct CHotPointInit {
    int pad;
    int name;
    int id;
    float position[3];
    CHotPointInit() {
        int* str = &name;
        *str = m_EmptyData__Q25x_std6string;
        float* v = position;
        float z0 = lbl_8026F028;
        v[2] = z0;
        v[1] = z0;
        v[0] = z0;
    }
    static inline void* operator new(unsigned int sz) {
        return __nw__19CGameClassAllocatorUi(sz);
    }
};

// 0x80127114 (384 bytes): CreateByParsing__9CHotPointFR15CTextFileParser
void* CreateByParsing__9CHotPointFR15CTextFileParser(void* parser) {
    char* p = (char*)parser;
    CHotPointInit* hpObj = new CHotPointInit();
    char* hp = (char*)hpObj;
    char* vt = *(char**)p;
    const char* name = ((const char* (*)(void*))(*(void**)(vt + 0x54)))(p + *(short*)(vt + 0x50));
    __as__Q25x_std6stringFPCc(&hpObj->name, name);
    Print__7CDebugIFiPCce(lbl_80309C16, 0, lbl_8026EFF8, *(void**)(hp + 4));
    vt = *(char**)p;
    int depth = ((int (*)(void*))(*(void**)(vt + 0x34)))(p + *(short*)(vt + 0x30)) + 1;
    vt = *(char**)p;
    ((void (*)(void*))(*(void**)(vt + 0x2c)))(p + *(short*)(vt + 0x28));
    while (1) {
        vt = *(char**)p;
        if (((int (*)(void*))(*(void**)(vt + 0x24)))(p + *(short*)(vt + 0x20)) != 0) {
            break;
        }
        vt = *(char**)p;
        if (((int (*)(void*))(*(void**)(vt + 0x34)))(p + *(short*)(vt + 0x30)) < depth) {
            break;
        }
        int handled = 0;
        if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, hp, MemberProperties__9CHotPoint) != 0) {
            handled = 1;
        }
        if (!handled) {
            vt = *(char**)p;
            ((void (*)(void*, const char*))(*(void**)(vt + 0x1d4)))(p + *(short*)(vt + 0x1d0), lbl_8026F014);
        }
        vt = *(char**)p;
        ((void (*)(void*))(*(void**)(vt + 0x2c)))(p + *(short*)(vt + 0x28));
    }
    return hp;
}

// 0x80127294 (52 bytes): __ct__9CHotPointFiRC7vector3 — CHotPoint ctor: init string to empty,
// store arg2 at +8, copy 3-word vector from arg3 to +12..+20; return self.
void* __ct__9CHotPointFiRC7vector3(void* self, int arg2, int* vec) {
    int* p = (int*)self;
    int* dst = p + 3;
    p[2] = arg2;
    p[1] = m_EmptyData__Q25x_std6string;

    int x = vec[0];
    int y = vec[1];
    int z = vec[2];
    p[3] = x;
    dst[1] = y;
    dst[2] = z;
    return self;
}

// 0x801272C8 (52 bytes): __ct__10CHotPointsFv — call __ct__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__FRCQ25x_std22allocator_P9CHotPoint_(self, &stack slot)
// with an uninitialized local; ProDG keeps self in r30 and returns it.
void* __ct__10CHotPointsFv(void* self) {
    char slot[8];
    __ct__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__FRCQ25x_std22allocator_P9CHotPoint_(self, slot);
    return self;
}
extern void __dt__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__Fv(void*, int);
extern void Clear__10CHotPointsFv(void*);

// 0x801272FC (76 bytes): __dt__10CHotPointsFv — init via Clear__10CHotPointsFv(self), attach via
// __dt__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__Fv(self, 2), then delete self if the low bit of flags is set.
void __dt__10CHotPointsFv(void* self, int flags) {
    Clear__10CHotPointsFv(self);
    __dt__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__Fv(self, 2);
    if (flags & 1) {
        __builtin_delete(self);
    }
}
extern void __dl__19CGameClassAllocatorPv(void*);
extern void fn_80248E74(void*);

// 0x80127348 (132 bytes): Clear__10CHotPointsFv — clear vector of CHotPoint*: delete
// each item's string at +4 if != m_EmptyData, free item via CGameClassAllocator,
// and pop via fn_80248E74.
void Clear__10CHotPointsFv(void* self) {
    x_std::vector<void*>* points = (x_std::vector<void*>*)self;
    while (points->end() > points->begin()) {
        void* item = points->back();
        if (item != 0) {
            int* str = (int*)((char*)item + 4);
            if (*str != m_EmptyData__Q25x_std6string) {
                Delete__Q25x_std6stringFv(str);
            }
            __dl__19CGameClassAllocatorPv(item);
        }
        fn_80248E74(self);
    }
}
// 0x801273CC (32 bytes): Reserve__10CHotPointsFUi
extern "C" int reserve__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__FUi();

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
int Reserve__10CHotPointsFUi() {
    return reserve__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__FUi();
}
extern void push_back__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__FRCP9CHotPoint(void*, void*);

// 0x801273EC (40 bytes): Add__10CHotPointsFP9CHotPoint — CHotPoints::Add: store the point in a
// stack slot and pass its address (retail: stw r4,8(r1); addi r4,r1,8; bl).
void Add__10CHotPointsFP9CHotPoint(void* self, void* point) {
    void* tmp = point;
    push_back__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__FRCP9CHotPoint(self, &tmp);
}

// 0x80127414 (168 bytes): FindIndex__10CHotPointsCFPCc — linear scan of
// hot-point vector using x_stricmp; returns index or -1.
int FindIndex__10CHotPointsCFPCc(void* self, const char* name) {
    // The early return leaves the loop guard clear. ProDG keeps its test in cr4.
    int found = 0;
    int i;
    for (i = 0; !found && i < ((PointerEntries*)self)->Count(); i++) {
        char* item = ((PointerEntries*)self)->At(i);
        if (x_stricmp__FPCcT0(*(const char**)(item + 4), name) == 0) {
            return i;
        }
    }
    return -1;
}
extern void* CreateByParsing__9CHotPointFR15CTextFileParser(void*);
extern const char lbl_8026F02C[];

// 0x801274BC (192 bytes): AddByParsing__10CHotPointsFR15CTextFileParser —
// loop reading hot points at the same parser depth via virtual parser calls.
int AddByParsing__10CHotPointsFR15CTextFileParser(void* self, void* parser) {
    int count = 0;
    char* vt = *(char**)parser;
    int (*getDepth)(void*) = *(int (**)(void*))(vt + 52);
    int depth = getDepth((char*)parser + *(short*)(vt + 48));
    for (;;) {
        char* vt1 = *(char**)parser;
        int (*next)(void*, const char*) = *(int (**)(void*, const char*))(vt1 + 92);
        if (next((char*)parser + *(short*)(vt1 + 88), lbl_8026F02C) == 0) {
            break;
        }
        char* vt2 = *(char**)parser;
        int (*getDepth2)(void*) = *(int (**)(void*))(vt2 + 52);
        if (getDepth2((char*)parser + *(short*)(vt2 + 48)) != depth) {
            break;
        }
        void* hp = CreateByParsing__9CHotPointFR15CTextFileParser(parser);
        if (hp != 0) {
            void* slot = hp;
            push_back__Q25x_std52vector_P9CHotPoint_Q25x_std22allocator_P9CHotPoint__FRCP9CHotPoint(self, &slot);
            count++;
        }
    }
    return count;
}
}
