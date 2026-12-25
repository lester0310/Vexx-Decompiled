// Vexx (GJXP51) - Span Area 2: enemies_cshark
// Address: 0x801C07A8 - 0x801C0B5C (size 0x3B4)
// Functions: 18 functions

extern "C" {
int fn_801C0BCC();
int fn_801C0BD0();
void fn_801C0C18(void*, const char*, const char*, const char*);
void fn_801C1024(void*, int);
void* fn_801C1074(const char*, const char*, const char*);
void fn_801C10BC(void*, float);
void fn_801C10C0(void*, void*);
void fn_801C10E8(void*, void*);
void fn_801C1148(void*, void*, void*);
void fn_801C114C(void*);
void fn_801C1150(void*, float);
void fn_801C1154(void*, const void*, const void*, const void*, int, void*);

void* __nw__FUi(unsigned int size);
void fn_801BC018(void*, void*, void*, void*);
int GetProperty__15CTextFileParserFPvPC9CProperty(void* parser, void* target, const void* props);
int ParseProperty__9CCreatureFR15CTextFileParser(void*, void*);
void HandleSpawnedActor__6CActorFR6CActor(void*, void*);
extern char* lbl_802A7CE8;
int x_strcmp__FPCcT0(const char* a, const char* b);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
extern char lbl_802BCBD8[];
extern char lbl_802BF200[];
extern char lbl_802C06E8[];
// Retail calls this safe_ptr destructor as `_._t8safe_ptr1Z6CActor`; the
// compiler spelling is bound by the existing ldscript PROVIDE at 0x802257C0.
void __dt_t8safe_ptr1Z6CActor(void*, int);
void fn_80254BBC(void*, int);
void fn_80254E9C(void*, int);
void fn_801CF850(void*, int);

extern char lbl_80282B74[];
extern char lbl_8028213C[];
extern char lbl_80281FC4[];

// Accessor wrappers: the retail slice forwards the untouched argument
// registers to the shared implementations that follow this unit.
void fn_801C07A8() { fn_801C0BCC(); }
void fn_801C07C8() { fn_801C0BD0(); }
void fn_801C07E8(void* self, const char* a, const char* b, const char* c) {
    fn_801C0C18(self, a, b, c);
}
void fn_801C0808(void* self, int flags) { fn_801C1024(self, flags); }
void* fn_801C0828(const char* a, const char* b, const char* c) {
    return fn_801C1074(a, b, c);
}
void fn_801C0848(void* self, float dt) { fn_801C10BC(self, dt); }
void fn_801C0868(void* self, void* parser) { fn_801C10C0(self, parser); }
void fn_801C0888(void* self, void* geometry) { fn_801C10E8(self, geometry); }
void fn_801C08A8(void* self, void* actor, void* collision) {
    fn_801C1148(self, actor, collision);
}
void fn_801C08C8(void* self) { fn_801C114C(self); }
void fn_801C08E8(void* self, float t) { fn_801C1150(self, t); }
void fn_801C0908(void* self, const void* m1, const void* m2, const void* v,
                 int i, void* p) {
    fn_801C1154(self, m1, m2, v, i, p);
}

// Destructor chain.
void __dt__Q26Bosses12CNormalYabu2Fv(void* self, int flags) {
    char* s = (char*)self;
    *(void**)(s + 0x260) = lbl_802BCBD8;
    __dt_t8safe_ptr1Z6CActor(s + 0x628, 2);
    fn_80254BBC(s + 0x610, 2);
    *(void**)(s + 0x260) = lbl_802BF200;
    fn_80254E9C(s + 0x5D4, 0);
    *(void**)(s + 0x260) = lbl_802C06E8;
    fn_801CF850(s, flags);
}

void Make__Q26Bosses12CNormalYabu2FPCcPCcPCc(void* self, void* a2, void* a3) {
    void* mem = __nw__FUi(0x650);
    fn_801BC018(mem, self, a2, a3);
}

bool ParseProperty__Q26Bosses12CNormalYabu2FR15CTextFileParser(void* self, void* parser) {
    bool result = false;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80282B74)) {
        result = true;
    } else {
        bool b = false;
        if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8028213C)) {
            b = true;
        } else {
            bool c = false;
            if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80281FC4)) {
                c = true;
            } else {
                if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser)) {
                    c = true;
                }
            }
            if (c) {
                b = true;
            }
        }
        if (b) {
            result = true;
        }
    }
    return result;
}

void HandleSpawnedActor__Q26Bosses12CNormalYabu2FR6CActor(void* self, void* actor) {
    HandleSpawnedActor__6CActorFR6CActor(self, actor);
    if (x_strcmp__FPCcT0(lbl_802A7CE8, *(char**)((char*)actor + 0x74)) == 0) {
        link__t8safe_ptr1Z6CActorP6CActor((char*)self + 0x628, actor);
    }
}

int fn_801C0B04(void* self, float dt) {
    char* s = (char*)self;
    int result = 0;
    char* vec = s + 0x610;
    if (*(unsigned int*)(vec + 8) <= *(unsigned int*)(vec + 4)) {
        int state = 0;
        void* p = *(void**)(s + 0x144);
        if (p != 0) {
            state = *(int*)p;
        }
        if (state != 0x1C) {
            result = 1;
        }
    }
    return result;
}

void fn_801C0B44(void* self, float dt) {
    char* s = (char*)self;
    *(int*)(s + 0x638) = 0;
    *(int*)(s + 0x63C) = 1;
    *(int*)(s + 0x640) = 0;
}
}
