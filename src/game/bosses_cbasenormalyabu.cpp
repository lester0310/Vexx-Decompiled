// Vexx (GJXP51) - Span Area 1: bosses_cbasenormalyabu
// Address: 0x801B6978 - 0x801B6D6C (size 0x3F4)
// Symbol: Bosses::CBaseNormalYabu::Update
// NONMATCHING: 190/253 (exact 1012/1012 bytes; register-matrix r28/r29 swap between this and m_Minions list + stack slot order)

struct ActorIterator {
    void* node;
};

class CActor {
public:
    void SetAnimationMultiplier(float mult, int flag);
};

namespace Bosses {
class CBaseNormalYabu {
public:
    void Update(float dt);
};
}

extern "C" {
extern float lbl_8031EB54;

char* Player__6CLevelCFi(const void* level, int index);
ActorIterator begin_list_safe(void* list);
ActorIterator end_list_safe(void* list);
CActor* Actor_safe(void* iterator);
ActorIterator fn_80254D28(void* list, ActorIterator it);
float* Info_safe(void* iterator);
float x_frand__Fff(float min, float max);
int safe_list_empty(const void* list);
unsigned int size_list_safe(const void* list);
void fn_801C4A18(void* self, float dt);
}

static inline int ReadMode(const int* m, int isNull) {
    int v = 0;
    if (!isNull)
        v = *m;
    return v;
}

static inline void CallSetMode(char* self, int mode) {
    typedef void (*VFn)(void*, int);
    char* vtbl = *(char**)(self + 0x260);
    ((VFn)*(void**)(vtbl + 0x264))(self + *(short*)(vtbl + 0x260), mode);
}

void Bosses::CBaseNormalYabu::Update(float dt) {
    char* self = (char*)this;
    int* m2 = 0;

    char* player0 = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    float* health = *(float**)(player0 + 0x200);
    bool dead = false;
    if (health == 0 || health[1] <= 0.0f) {
        dead = true;
    }
    if (dead) {
        int* pMode = *(int**)(self + 0x144);
        int mode = pMode != 0 ? *pMode : 0;
        if (mode != 26) {
            CallSetMode(self, 26);
        }
    }

    void* list = self + 0x5D4;
    ActorIterator it = begin_list_safe(list);
    ActorIterator end = end_list_safe(list);
    volatile int stack_pad[2];
    (void)stack_pad;
    for (;;) {
        bool more = (it.node != end.node);
        if (!more)
            break;

        CActor* actor = Actor_safe(&it);
        if (actor == 0) {
            it = fn_80254D28(list, it);
        } else {
            if (*Info_safe(&it) >= 0.0f) {
                *Info_safe(&it) += dt;
                if (*Info_safe(&it) > 1.0f) {
                    actor->SetAnimationMultiplier(x_frand__Fff(0.5f, 1.0f), 1);
                    typedef void (*VFn0)(void*);
                    char* vtbl = *(char**)((char*)actor + 0x260);
                    ((VFn0)*(void**)(vtbl + 0x32C))((char*)actor + *(short*)(vtbl + 0x328));
                    *Info_safe(&it) = -1.0f;
                }
            }
            it.node = *(void**)it.node;
        }
    }

    int* pMode = *(int**)(self + 0x144);
    int isNull = (pMode == 0);
    m2 = pMode;
    if (ReadMode(m2, isNull) != 19 &&
        ReadMode(m2, isNull) != 24 &&
        ReadMode(m2, isNull) != 25 &&
        ReadMode(m2, isNull) != 22 &&
        ReadMode(m2, isNull) != 26 &&
        ReadMode(m2, isNull) != 20) {
        typedef int (*VFnCheck)(void*);
        char* vtbl = *(char**)(self + 0x260);
        if (((VFnCheck)*(void**)(vtbl + 0x76C))(self + *(short*)(vtbl + 0x768)) != 0) {
            char* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
            char* playerPos = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
            float dz = *(float*)(self + 0x50) - *(float*)(playerPos + 0x50);
            float dx = *(float*)(self + 0x48) - *(float*)(playerPos + 0x48);
            if (dx * dx + dz * dz < lbl_8031EB54) {
                int nextMode = safe_list_empty(player + 0xAC4) == 1 ? 19 : 24;
                CallSetMode(self, nextMode);
            }
        }
    }

    m2 = 0;
    int* pMode2 = *(int**)(self + 0x144);
    int isNull2 = (pMode2 == 0);
    m2 = pMode2;
    int r2a = ReadMode(m2, isNull2);
    int r2b = ReadMode(m2, isNull2);
    m2 = (int*)r2a;
    if ((r2a == 23 || r2b == 13) &&
        *(int*)(self + 0x5E8) > 0 &&
        *(int*)(self + 0x5EC) > 0) {
        if ((float)size_list_safe(list) / (float)*(int*)(self + 0x5EC) < 0.4f) {
            CallSetMode(self, 20);
        }
    }

    {
        typedef void (*VFnUpdate)(void*, float);
        char* vtbl = *(char**)(self + 0x260);
        ((VFnUpdate)*(void**)(vtbl + 0x3D4))(self + *(short*)(vtbl + 0x3D0), dt);
    }
    fn_801C4A18(self, dt);
}
