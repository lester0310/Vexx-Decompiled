// Vexx (GJXP51) - actor_instance_values
// Address: 0x8012658C - 0x80126960, 8 functions.

extern "C" {
void reserve__Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__FUi(void*, void*, void*);
void fn_80247F00(void*, void*);
extern void* _g_Game;
extern void __builtin_delete(void*);
extern const char lbl_8026EC34[];
extern const char lbl_8026EC9C[];
extern void LogWarning__5CGameFPCce(void*, const char*, ...);
extern void* fn_8003C3E8(void*, int, int, ...);
extern void push_back__Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__FRCQ220CActorInstanceValues12CLevelLookup(void*, void*);
extern int LastActorId__6CLevelCFv(void*);
extern void fn_80248324(void*, unsigned int, int);

// 0x8012658C (292 bytes): AddLevel__20CActorInstanceValuesFRC6CLevel — append actor definition entry to
// CActorInstanceValues and resize byte value buffer.
void* AddLevel__20CActorInstanceValuesFRC6CLevel(void* self, void* def) {
    char* s = (char*)self;
    struct ValueEntry { int id, begin, end; };
    int size = (*(ValueEntry**)(s + 8) - *(ValueEntry**)(s + 4));
    int cap = (*(ValueEntry**)(s + 12) - *(ValueEntry**)(s + 4));
    if (size == cap) {
        LogWarning__5CGameFPCce(_g_Game, lbl_8026EC34, size + 1);
    }
    ValueEntry entry;
    ValueEntry* p = &entry;
    fn_8003C3E8(p, 0, sizeof(entry));
    char* bufVec = s + 16;
    push_back__Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__FRCQ220CActorInstanceValues12CLevelLookup(self, p);
    ValueEntry* item = *(ValueEntry**)(s + 8) - 1;
    item->begin = *(char**)(bufVec + 8) - *(char**)(bufVec + 4);
    int n = LastActorId__6CLevelCFv(def);
    item->end = item->begin + n + 1;
    item->id = *(int*)((char*)def + 48);
    unsigned int needed = item->end;
    if ((unsigned int)(*(char**)(bufVec + 12) - *(char**)(bufVec + 4)) < needed) {
        LogWarning__5CGameFPCce(_g_Game, lbl_8026EC9C, needed);
    }
    fn_80248324(bufVec, needed, 0);
    return item;
}
extern void fn_80248448(void*, void*);
extern void fn_802484DC(void*, void*);

// 0x801266B0 (64 bytes): CActorInstanceValues::__ct — constructs the two
// member vectors (fn_80248448 at +0, fn_802484DC at +0x10) with stack
// allocator refs (adjacent byte slots r1+8/r1+9); returns this (the caller
// chains on r3 after __nw).
void* safe_actor_instance_values_ctor(void* self) {
    char a;
    char b;
    fn_80248448(self, &a);
    fn_802484DC((char*)self + 0x10, &b);
    return self;
}
 extern void fn_80247D2C(void*, int);
 extern void fn_80248470(void*, int);

// 0x801266F0 (84 bytes): __dt__20CActorInstanceValuesFv — tear down sub-objects, delete if flag&1.
void __dt__20CActorInstanceValuesFv(void* self, int flag) {
    fn_80247D2C((char*)self + 16, 2);
    fn_80248470(self, 2);
    if (flag & 1) {
        __builtin_delete(self);
    }
}

// 0x80126744 (60 bytes): Reserve__20CActorInstanceValuesFii — two-call wrapper: reserve__Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__FUi(this,
// arg2, arg3) then fn_80247F00(this+0x10, arg3). ProDG saves arg3 in r29 and
// self in r30 across the calls (stmw r29-r31 frame).
void Reserve__20CActorInstanceValuesFii(void* self, void* arg2, void* arg3) {
    reserve__Q25x_std106vector_Q220CActorInstanceValues12CLevelLookup_Q25x_std49allocator_Q220CActorInstanceValues12CLevelLookup__FUi(self, arg2, arg3);
    fn_80247F00((char*)self + 0x10, arg3);
}
extern void* fn_80248534(void*, void*, int*);

// 0x80126780 (144 bytes): FindValue__20CActorInstanceValuesCFRC6CActor — lookup actor instance byte value.
unsigned char FindValue__20CActorInstanceValuesCFRC6CActor(void* self, void* actor) {
    unsigned char result = 0;
    void* def = *(void**)((char*)actor + 88);
    if (def != 0 && *(int*)((char*)actor + 468) != 0) {
        void* end = *(void**)((char*)self + 8);
        int key = *(int*)((char*)def + 48);
        void* it = fn_80248534(*(void**)((char*)self + 4), end, &key);
        if (it != end) {
            int idx = *(int*)((char*)it + 4) + *(int*)((char*)actor + 468);
            if (idx < *(int*)((char*)it + 8)) {
                result = (*(unsigned char**)((char*)self + 20))[idx];
            }
        }
    }
    return result;
}
extern void* fn_80248568(void*, void*, int*);

// 0x80126810 (152 bytes): CActorInstanceValues::SetValue — lookup/create
// entry for actor->def and write byte value at base + actor->offset. Retail ::
// name via safe-name wrapper + sym_fixups rename.
void safe_actor_instance_values_set_value(void* self, void* actor, unsigned char val) {
    void* def = *(void**)((char*)actor + 88);
    if (def != 0 && *(int*)((char*)actor + 468) != 0) {
        void* end = *(void**)((char*)self + 8);
        int key = *(int*)((char*)def + 48);
        void* it = fn_80248568(*(void**)((char*)self + 4), end, &key);
        if (it == end) {
            it = AddLevel__20CActorInstanceValuesFRC6CLevel(self, def);
        }
        int idx = *(int*)((char*)it + 4) + *(int*)((char*)actor + 468);
        if (idx < *(int*)((char*)it + 8)) {
            (*(unsigned char**)((char*)self + 20))[idx] = val;
        }
    }
}

// 0x801268A8 (132 bytes): SetValue__20CActorInstanceValuesFUiRC6CLevelUc — set actor instance byte value.
void SetValue__20CActorInstanceValuesFUiRC6CLevelUc(void* self, int offset, void* def, unsigned char val) {
    if (offset != 0) {
        void* end = *(void**)((char*)self + 8);
        int key = *(int*)((char*)def + 48);
        void* it = fn_80248568(*(void**)((char*)self + 4), end, &key);
        if (it == end) {
            it = AddLevel__20CActorInstanceValuesFRC6CLevel(self, def);
        }
        int idx = *(int*)((char*)it + 4) + offset;
        if (idx < *(int*)((char*)it + 8)) {
            (*(unsigned char**)((char*)self + 20))[idx] = val;
        }
    }
}
extern void fn_80247CE8(void*);
extern void fn_80248504(void*);

// 0x8012692C (52 bytes): CActorInstanceValues::ResetValues — clears both
// member vectors: fn_80247CE8(self) then fn_80248504(self+0x10); self is
// preserved in callee-saved r30 across the calls (stmw frame).
void safe_actor_instance_values_reset(void* self) {
    fn_80247CE8(self);
    fn_80248504((char*)self + 0x10);
}
}
