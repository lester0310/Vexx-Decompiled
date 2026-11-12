// NONMATCHING: 416/408 instructions (-32 bytes)
// BLOCKER: codegen
// NOTES: cspawnonlevelreloadlinkevent_apply | FAIL size 416/408 | 0 | retail emits `mr r3,task; lwzu r9,4(r3)` for the 

class CActor;

struct Vector3 {
    float x;
    float y;
    float z;
};

extern "C" {
extern void* _g_JinxedGame;
extern const char lbl_80276910[];
extern const char lbl_80276944[];

void* __nw__FUi(unsigned int);
void* __ct__15CLevelEntryTaskFv(void*);
void __as__Q25x_std6stringFRCQ25x_std6string(void*, const void*);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vector3*, const void*);
void fn_8004699C(void*, int);
void LogWarning__5CGameFPCce(void*, const char*, ...);
void fn_8015832C(void*, int);
void NarrateLink__5CGameFP6CActorPCce(void*, CActor*, const char*, ...);
void* fn_80156CCC(void*);
void Add__15CLevelEntryTasksFP15CLevelEntryTask(void*, void*);
}

class CSpawnOnLevelReloadLinkEvent {
public:
    char pad[0x2c];
    char m_String[4];
    int m_Field30;
    int m_Field34;
    void Apply(CActor* a, CActor* b, CActor* target) const;
};

void CSpawnOnLevelReloadLinkEvent::Apply(CActor* a, CActor* b, CActor* target) const {
    char* t = (char*)target;
    void* game = _g_JinxedGame;
    char* level = *(char**)(t + 0x58);

    char* task = (char*)__ct__15CLevelEntryTaskFv(__nw__FUi(0x28));

    __as__Q25x_std6stringFRCQ25x_std6string(task + 4, (char*)this + 0x2c);
    *(int*)(task + 0x8) = *(int*)((char*)this + 0x30);
    *(int*)(task + 0xc) = *(int*)((char*)this + 0x34);
    *(int*)(task + 0x0) = *(int*)(level + 0x30);

    *(Vector3*)(task + 0x10) = *(Vector3*)(t + 0x48);

    Vector3 angles;
    if (*(int*)(t + 0xf4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&angles, t + 0xf8);
    } else {
        angles = *(Vector3*)(t + 0x108);
    }
    *(Vector3*)(task + 0x1c) = angles;

    if (*(int*)(task + 0x8) == 0) {
        char* spec = *(char**)(t + 0x20c);
        int arg = 0;
        if (spec != 0) {
            arg = *(int*)(spec + 0x18);
        }
        fn_8004699C(task + 0x8, arg);
    }

    if (*(int*)(*(char**)(task + 4) - 8) == 0) {
        char* other = *(char**)(t + 0x1fc);
        if (other != 0) {
            __as__Q25x_std6stringFRCQ25x_std6string(task + 4, other + 0x10);
        }
    }

    if (*(int*)(*(char**)(task + 4) - 8) == 0) {
        LogWarning__5CGameFPCce(game, lbl_80276910);
        if (task != 0) {
            fn_8015832C(task, 3);
        }
    } else {
        NarrateLink__5CGameFP6CActorPCce(game, target, lbl_80276944);
        Add__15CLevelEntryTasksFP15CLevelEntryTask(fn_80156CCC(game), task);
    }
}
