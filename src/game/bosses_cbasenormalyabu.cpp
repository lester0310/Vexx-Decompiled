// Vexx (GJXP51) - Span Area 1: bosses_cbasenormalyabu
// Address: 0x801B6978 - 0x801B6D6C (size 0x3F4)
// Symbol: Bosses::CBaseNormalYabu::Update
// NONMATCHING: 249/253 (exact 1012/1012 bytes; all 253 insns match — only .rodata split 0x802822E0..0x802822F0 needed for lbl_802822E0/lbl_802822E8)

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
extern const float lbl_802822CC;
extern const float lbl_802822D0;
extern const float lbl_802822D4;
extern const float lbl_802822D8;
extern const float lbl_802822F0;

char* Player__6CLevelCFi(const void* level, int index);
ActorIterator begin_list_safe(void* list);
ActorIterator end_list_safe(void* list);
CActor* Actor_safe(void* iterator);
ActorIterator erase__Q25x_std102list_Q25x_std27pair_17safe_ptr_6CActor__f__Q25x_std48allocator_Q25x_std27pair_17safe_ptr_6CActor__f___FQ35x_std102list_Q25x_std27pair_17safe_ptr_6CActor__f__Q25x_std48allocator_Q25x_std27pair_17safe_ptr_6CActor__f___8iterator(void* list, ActorIterator it);
float* Info_safe(void* iterator);
float x_frand__Fff(float min, float max);
int safe_list_empty(const void* list);
unsigned int size_list_safe(const void* list);
void Update__9CCreatureFf(void* self, float dt);
}

static inline int ReadModeS(char* self) {
    int* m = *(int**)(self + 0x144);
    int missing = m == 0;
    int value = 0;
    if (!missing) value = *m;
    return value;
}

static inline void CallSetMode(char* self, int mode) {
    typedef void (*VFn)(void*, int);
    char* vtbl = *(char**)(self + 0x260);
    ((VFn)*(void**)(vtbl + 0x264))(self + *(short*)(vtbl + 0x260), mode);
}

void Bosses::CBaseNormalYabu::Update(float dt) {
    long long spacer; int _a = 0, _b = 0;
    char* self = (char*)this;
    char* tmp = self;

    char* player0 = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    float* health = *(float**)(player0 + 0x200);
    bool dead = false;
    if (health == 0 || health[1] <= lbl_802822CC) {
        dead = true;
    }
    if (dead) {
        int* pMode = *(int**)(self + 0x144);
        int mode = pMode != 0 ? *pMode : 0;
        if (mode != 26) {
            CallSetMode(self, 26);
        }
    }

    ActorIterator it = begin_list_safe(self + 0x5D4);
    ActorIterator end = end_list_safe(self + 0x5D4);
    for (;;) {
        bool more = (it.node != end.node);
        if (!more)
            break;

        CActor* actor = Actor_safe(&it);
        if (actor == 0) {
            it = erase__Q25x_std102list_Q25x_std27pair_17safe_ptr_6CActor__f__Q25x_std48allocator_Q25x_std27pair_17safe_ptr_6CActor__f___FQ35x_std102list_Q25x_std27pair_17safe_ptr_6CActor__f__Q25x_std48allocator_Q25x_std27pair_17safe_ptr_6CActor__f___8iterator(self + 0x5D4, it);
        } else {
            if (*Info_safe(&it) >= lbl_802822CC) {
                *Info_safe(&it) += dt;
                if (*Info_safe(&it) > lbl_802822D0) {
                    actor->SetAnimationMultiplier(x_frand__Fff(lbl_802822D4, lbl_802822D0), 1);
                    typedef void (*VFn0)(void*);
                    char* vtbl = *(char**)((char*)actor + 0x260);
                    ((VFn0)*(void**)(vtbl + 0x32C))((char*)actor + *(short*)(vtbl + 0x328));
                    *Info_safe(&it) = lbl_802822D8;
                }
            }
            it.node = *(void**)it.node;
        }
    }

    char* obj1 = *(char**)(self + 0x144);
    int missing1 = obj1 == 0;
    tmp = obj1;
    int first1 = 0;
    if (!missing1) first1 = *(int*)tmp;
    if (first1 != 19 &&
        ReadModeS(self) != 24 &&
        ReadModeS(self) != 25 &&
        ReadModeS(self) != 22 &&
        ReadModeS(self) != 26 &&
        ReadModeS(self) != 20) {
        typedef int (*VFnCheck)(void*);
        char* vtbl = *(char**)(self + 0x260);
        if (((VFnCheck)*(void**)(vtbl + 0x76C))(self + *(short*)(vtbl + 0x768)) != 0) {
            char* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
            char* playerPos = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
            float dx = *(float*)(self + 0x48) - *(float*)(playerPos + 0x48);
            float dz = *(float*)(self + 0x50) - *(float*)(playerPos + 0x50);
            if (dx * dx + dz * dz < lbl_8031EB54) {
                int nextMode = safe_list_empty(player + 0xAC4) == 1 ? 19 : 24;
                CallSetMode(self, nextMode);
            }
        }
    }

    char* obj2 = *(char**)(self + 0x144);
    int missing2 = obj2 == 0;
    tmp = obj2;
    int first2 = 0;
    if (!missing2) first2 = *(int*)tmp;
    if ((first2 == 23 || ReadModeS(self) == 13) &&
        *(int*)(self + 0x5E8) > 0 &&
        *(int*)(self + 0x5EC) > 0) {
        tmp = self + 0x5D4;
        if ((float)size_list_safe(tmp) / (float)*(int*)(self + 0x5EC) < lbl_802822F0) {
            CallSetMode(self, 20);
        }
    }

    {
        typedef void (*VFnUpdate)(void*, float);
        char* vtbl = *(char**)(self + 0x260);
        ((VFnUpdate)*(void**)(vtbl + 0x3D4))(self + *(short*)(vtbl + 0x3D0), dt);
    }
    _a = _b + ((char*)&spacer)[4]; _b = _a;
    Update__9CCreatureFf(self, dt);
}
