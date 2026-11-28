inline void* operator new(unsigned int, void* p) { return p; }
struct vector3 {
    float x, y, z;
};

struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

extern "C" {
extern void* lbl_802A7D00;
extern void* _g_Game;
extern void* _g_JinxedGame;
extern const char lbl_802767F4[]; // "Respawn"
extern const char lbl_802767FC[]; // "Respawn event target was not a creature"
extern const char lbl_80276824[]; // "Cannot determine type of actor to respawn as"
extern const char lbl_80275F58[]; // ""
extern const float lbl_80276854; // 0.0f
extern const float lbl_80276858; // 0.7f

int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(void*, void*);
void NarrateLink__5CGameFP6CActorPCce(void*, void*, const char*, ...);
void LogWarning__5CGameFPCce(void*, const char*, ...);
int x_stricmp__FPCcT0(const char*, const char*);
void* CreateActor__6CLevelCFPCcPCc(void* level, const char*, const char*);
int fn_801CF768(void* actor);
void fn_801CF6F0(void*, void*);
void SetPosition__6CActorFRC7vector3(void*, const vector3*);
void SetRotations__6CActorFRC7radian3(void*, const radian3*);
int fn_801CF880(void*);
void fn_801E4D70(void*, void*, void*);
class CCreature { public: void SetNumberOfReincarnationsLeft(int); };
void* __nw__FUi(unsigned int);
class CCreatureRespawner { public: CCreatureRespawner(void* actor, float val); };
void SpawnActor__6CLevelFP6CActorP6CActor(void* level, void* actor, void* parent);
void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion*);
void fn_800CB534(void*, void*);

static inline bool IsInstanceOf(void* actor, void* targetType) {
    if (actor == 0) return false;
    char* vtbl = *(char**)((char*)actor + 608);
    short adj = *(short*)(vtbl + 8);
    void* (*getInfo)(void*) = *(void* (**)(void*))(vtbl + 12);
    void* info = getInfo((char*)actor + adj);
    if (info == targetType) return true;
    if (info == 0) return false;
    return dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
        targetType, *(void**)info
    ) != 0;
}

void fn_801624F8(char* self, int a2, int a3, char* target) {
    void* level = *(void**)(target + 88);
    char* creature = 0;
    if (IsInstanceOf(target, &lbl_802A7D00)) {
        creature = target;
    }

    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_802767F4);

    if (creature == 0) {
        LogWarning__5CGameFPCce(_g_JinxedGame, lbl_802767FC);
        return;
    }

    const char* actorName = *(const char**)(self + 48);
    int len = *(int*)(actorName - 8);
    if (len == 0) {
        char* desc = *(char**)(creature + 508);
        actorName = 0;
        if (desc != 0) {
            actorName = *(const char**)(desc + 16);
        }
    }

    if (actorName == 0) {
        LogWarning__5CGameFPCce(_g_JinxedGame, lbl_80276824);
        return;
    }

    int flags = *(int*)(self + 44);
    if (flags & 4) {
        char* desc = *(char**)(target + 508);
        if (desc != 0) {
            const char* curName = *(const char**)(desc + 16);
            if (x_stricmp__FPCcT0(curName, *(const char**)(self + 52)) == 0) {
                return;
            }
        }
    }

    char* newActor = (char*)CreateActor__6CLevelCFPCcPCc(level, lbl_80275F58, actorName);
    if (newActor == 0) {
        return;
    }

    int flag0 = flags & 1;
    char* newCreature = 0;
    if (IsInstanceOf(newActor, &lbl_802A7D00)) {
        newCreature = newActor;
    }

    int reincarnations = -1;
    if (creature != 0) {
        reincarnations = fn_801CF768(creature);
    }

    float* healthObj = *(float**)(creature + 512);
    int isDead = 0;
    if (healthObj == 0 || healthObj[1] <= lbl_80276854) {
        isDead = 1;
    }

    if (isDead != 0 && reincarnations == 0) {
        return;
    }

    if (newCreature != 0) {
        int count = *(int*)(creature + 1144);
        int add = (isDead != 0) ? 1 : 0;
        *(int*)(newCreature + 1144) = count + add;
        fn_801CF6F0(newCreature, creature);
        SetPosition__6CActorFRC7vector3(newCreature, (const vector3*)(creature + 168));
        SetRotations__6CActorFRC7radian3(newCreature, (const radian3*)(creature + 180));
        if (fn_801CF880(creature)) {
            fn_801E4D70(creature, newCreature, 0);
        }
    } else {
        if (flag0) {
            SetPosition__6CActorFRC7vector3(newActor, (const vector3*)(creature + 168));
        } else {
            SetPosition__6CActorFRC7vector3(newActor, (const vector3*)(creature + 72));
        }
    }

    if (newCreature != 0) {
        int r3 = reincarnations;
        if (isDead != 0 && r3 > 0) {
            r3--;
        }
        ((CCreature*)newCreature)->SetNumberOfReincarnationsLeft(r3);

        if (flags & 2) {
            void* mem = __nw__FUi(624);
            float f1 = *(float*)(creature + 1120);
            new (mem) CCreatureRespawner(newCreature, f1);
            SpawnActor__6CLevelFP6CActorP6CActor(level, mem, 0);
        } else {
            SpawnActor__6CLevelFP6CActorP6CActor(level, newCreature, 0);
        }
    } else {
        SpawnActor__6CLevelFP6CActorP6CActor(level, newActor, 0);
    }

    if (!flag0) {
        vector3 pos;
        pos = *(const vector3*)(creature + 72);
        if (*(int*)(creature + 616) & 0x00040000) {
            pos.y += lbl_80276858;
        }
        SetPosition__6CActorFRC7vector3(newActor, &pos);

        radian3 rot;
        if (*(int*)(creature + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, (const quaternion*)(creature + 248));
        } else {
            rot = *(const radian3*)(creature + 264);
        }
        SetRotations__6CActorFRC7radian3(newActor, &rot);
    } else {
        *(unsigned char*)(newActor + 50) |= 2;
        if (*(int*)(newActor + 244) != 0) {
            *(int*)(newActor + 244) = 0;
            radian3 rot;
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, (const quaternion*)(newActor + 248));
            *(radian3*)(newActor + 264) = rot;
        }
        *(radian3*)(newActor + 264) = *(const radian3*)(creature + 180);
    }

    if (newCreature != 0) {
        fn_800CB534(newCreature, creature);
        char* vtbl = *(char**)(newCreature + 608);
        short adj = *(short*)(vtbl + 984);
        void (*vfn)(void*, void*) = *(void (**)(void*, void*))(vtbl + 988);
        vfn(newCreature + adj, creature);
    }

    char* vtbl = *(char**)(target + 608);
    short adj = *(short*)(vtbl + 440);
    void (*vfn)(void*) = *(void (**)(void*))(vtbl + 444);
    vfn(target + adj);
}
}
