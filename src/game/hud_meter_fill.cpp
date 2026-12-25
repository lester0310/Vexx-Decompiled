extern "C" {
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
void fn_8015C534(void*);
void fn_8015C4D8(void*);

static inline void VCall48(void* obj) {
    char* vtable = *(char**)((char*)obj + 0x4C);
    short offset = *(short*)(vtable + 0x48);
    typedef void (*Func)(void*);
    Func func = *(Func*)(vtable + 0x4C);
    func((char*)obj + offset);
}

static inline void VCall40(void* obj, int arg) {
    char* vtable = *(char**)((char*)obj + 0x4C);
    short offset = *(short*)(vtable + 0x40);
    typedef void (*Func)(void*, int);
    Func func = *(Func*)(vtable + 0x44);
    func((char*)obj + offset, arg);
}

void SetHudProxy__8CGameHUDFP6CActor(void* thisPtr, void* actor) {
    char* self = (char*)thisPtr;
    void* safePtr = self + 0x298;
    link__t8safe_ptr1Z6CActorP6CActor(safePtr, actor);

    int hasActor = 1;
    if (*(void**)((char*)safePtr + 8) == 0) {
        hasActor = 0;
    }

    if (hasActor != 0) {
        void* o284 = *(void**)(self + 0x284);
        if (o284 != 0) {
            VCall48(o284);
        }
        void* o288 = *(void**)(self + 0x288);
        if (o288 != 0) {
            VCall48(o288);
        }
        void* o28c = *(void**)(self + 0x28C);
        if (o28c != 0) {
            VCall48(o28c);
        }
        void* o290 = *(void**)(self + 0x290);
        if (o290 != 0) {
            fn_8015C534(o290);
        }
    } else {
        void* o284 = *(void**)(self + 0x284);
        if (o284 != 0) {
            VCall40(o284, 0);
        }
        void* o288 = *(void**)(self + 0x288);
        if (o288 != 0) {
            VCall40(o288, 0);
        }
        void* o28c = *(void**)(self + 0x28C);
        if (o28c != 0) {
            VCall40(o28c, 0);
        }
        void* o290 = *(void**)(self + 0x290);
        if (o290 != 0) {
            fn_8015C4D8(o290);
        }
    }
}
}
