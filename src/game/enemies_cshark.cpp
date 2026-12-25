// Vexx (GJXP51) - Span Area 2: enemies_cshark
// Address: 0x801C07A8 - 0x801C0B5C (size 0x3B4)
// Functions: 18 functions

extern "C" {
int EnterMissingAmuletMode__Q26Bosses12CNormalYabu2Fv();
int AdvanceMissingAmuletMode__Q26Bosses12CNormalYabu2Ff();
void ExitMissingAmuletMode__Q26Bosses12CNormalYabu2Fv(void*, const char*, const char*, const char*);
void EnterThrowBigFireballMode__Q26Bosses12CNormalYabu2Fv(void*, int);
void* AdvanceThrowBigFireballMode__Q26Bosses12CNormalYabu2Ff(const char*, const char*, const char*);
void ExitThrowBigFireballMode__Q26Bosses12CNormalYabu2Fv(void*, float);
void EnterSummonColumnMode__Q26Bosses12CNormalYabu2Fv(void*, void*);
void AdvanceSummonColumnMode__Q26Bosses12CNormalYabu2Ff(void*, void*);
void ExitSummonColumnMode__Q26Bosses12CNormalYabu2Fv(void*, void*, void*);
void EnterDeathReactionMode__Q26Bosses12CNormalYabu2Fv(void*);
void AdvanceDeathReactionMode__Q26Bosses12CNormalYabu2Ff(void*, float);
void ExitDeathReactionMode__Q26Bosses12CNormalYabu2Fv(void*, const void*, const void*, const void*, int, void*);

void* __nw__FUi(unsigned int size);
void fn_801BC018(void*, void*, void*, void*);
int GetProperty__15CTextFileParserFPvPC9CProperty(void* parser, void* target, const void* props);
int ParseProperty__9CCreatureFR15CTextFileParser(void*, void*);
void HandleSpawnedActor__6CActorFR6CActor(void*, void*);
extern char* lbl_802A7CE8;
int x_strcmp__FPCcT0(const char* a, const char* b);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
extern char __vt__Q26Bosses12CNormalYabu2[];
extern char __vt__Q26Bosses15CBaseNormalYabu[];
extern char __vt__Q26Bosses9CBaseYabu[];
// Retail calls this safe_ptr destructor as `_._t8safe_ptr1Z6CActor`; the
// compiler spelling is bound by the existing ldscript PROVIDE at 0x802257C0.
void __dt_t8safe_ptr1Z6CActor(void*, int);
void fn_80254BBC(void*, int);
void fn_80254E9C(void*, int);
void fn_801CF850(void*, int);

extern char MemberProperties__Q26Bosses12CNormalYabu2[];
extern char lbl_8028213C[];
extern char lbl_80281FC4[];

// Accessor wrappers: the retail slice forwards the untouched argument
// registers to the shared implementations that follow this unit.
void EnterMissingAmulet__Q26Bosses12CNormalYabu2FR6CActor() { EnterMissingAmuletMode__Q26Bosses12CNormalYabu2Fv(); }
void AdvanceMissingAmulet__Q26Bosses12CNormalYabu2FR6CActorf() { AdvanceMissingAmuletMode__Q26Bosses12CNormalYabu2Ff(); }
void ExitMissingAmulet__Q26Bosses12CNormalYabu2FR6CActor(void* self, const char* a, const char* b, const char* c) {
    ExitMissingAmuletMode__Q26Bosses12CNormalYabu2Fv(self, a, b, c);
}
void EnterThrowBigFireball__Q26Bosses12CNormalYabu2FR6CActor(void* self, int flags) { EnterThrowBigFireballMode__Q26Bosses12CNormalYabu2Fv(self, flags); }
void* AdvanceThrowBigFireball__Q26Bosses12CNormalYabu2FR6CActorf(const char* a, const char* b, const char* c) {
    return AdvanceThrowBigFireballMode__Q26Bosses12CNormalYabu2Ff(a, b, c);
}
void ExitThrowBigFireball__Q26Bosses12CNormalYabu2FR6CActor(void* self, float dt) { ExitThrowBigFireballMode__Q26Bosses12CNormalYabu2Fv(self, dt); }
void EnterSummonColumn__Q26Bosses12CNormalYabu2FR6CActor(void* self, void* parser) { EnterSummonColumnMode__Q26Bosses12CNormalYabu2Fv(self, parser); }
void AdvanceSummonColumn__Q26Bosses12CNormalYabu2FR6CActorf(void* self, void* geometry) { AdvanceSummonColumnMode__Q26Bosses12CNormalYabu2Ff(self, geometry); }
void ExitSummonColumn__Q26Bosses12CNormalYabu2FR6CActor(void* self, void* actor, void* collision) {
    ExitSummonColumnMode__Q26Bosses12CNormalYabu2Fv(self, actor, collision);
}
void EnterDeathReaction__Q26Bosses12CNormalYabu2FR6CActor(void* self) { EnterDeathReactionMode__Q26Bosses12CNormalYabu2Fv(self); }
void AdvanceDeathReaction__Q26Bosses12CNormalYabu2FR6CActorf(void* self, float t) { AdvanceDeathReactionMode__Q26Bosses12CNormalYabu2Ff(self, t); }
void ExitDeathReaction__Q26Bosses12CNormalYabu2FR6CActor(void* self, const void* m1, const void* m2, const void* v,
                 int i, void* p) {
    ExitDeathReactionMode__Q26Bosses12CNormalYabu2Fv(self, m1, m2, v, i, p);
}

// Destructor chain.
void __dt__Q26Bosses12CNormalYabu2Fv(void* self, int flags) {
    char* s = (char*)self;
    *(void**)(s + 0x260) = __vt__Q26Bosses12CNormalYabu2;
    __dt_t8safe_ptr1Z6CActor(s + 0x628, 2);
    fn_80254BBC(s + 0x610, 2);
    *(void**)(s + 0x260) = __vt__Q26Bosses15CBaseNormalYabu;
    fn_80254E9C(s + 0x5D4, 0);
    *(void**)(s + 0x260) = __vt__Q26Bosses9CBaseYabu;
    fn_801CF850(s, flags);
}

void Make__Q26Bosses12CNormalYabu2FPCcPCcPCc(void* self, void* a2, void* a3) {
    void* mem = __nw__FUi(0x650);
    fn_801BC018(mem, self, a2, a3);
}

bool ParseProperty__Q26Bosses12CNormalYabu2FR15CTextFileParser(void* self, void* parser) {
    bool result = false;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__Q26Bosses12CNormalYabu2)) {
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
