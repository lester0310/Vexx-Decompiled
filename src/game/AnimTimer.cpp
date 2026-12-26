// Animation timer, 0x800F9D24 - 0x800FA318.
// INFERRED: the file name, from the class.
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8026AAA8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026AAD4[] = "OS HALTED in DebugHalt()\n";

struct AnimLinkToken;
// The animation timer.
struct AnimTimer {
    AnimTimer* next;
    const void* methods;
    int field8;
    int frame;
    float rate, field14;
    int frameCount;
    float time, duration;
    int looping, loopFrame, loopStart, field30;
    float field34, field38, field3C;
};
extern const char __vt__9CGeometry[], __vt__5CMesh[], __vt__10CAnimTimer[], __vt__14CAnimLinkToken[];
extern "C" {
void __dl__19CGameClassAllocatorPv(void*);
void* __nw__19CGameClassAllocatorUi(unsigned);
void __ct__14CAnimLinkTokenFv(AnimTimer*);
void __dt__14CAnimLinkTokenFv(AnimTimer*, int);
void Init__14CAnimLinkTokenFv(AnimTimer*);
void CancelLink__14CAnimLinkTokenFv(AnimTimer*);
void AddLink__9CAnimLinkFP14CAnimLinkTokenUi(AnimTimer*, AnimLinkToken*, int);
float x_sqrt__Ff(float);
}
static inline float larger(float a, float b) { return b >= a ? b : a; }
extern "C" {
AnimTimer* GetNext__9CAnimLinkFv(AnimTimer* link);
float x_sin__Ff(float);
float x_fmod__Fff(float, float);
int x_rand__Fv();
void Clear__10CAnimTimerFv(AnimTimer* self);

// 0x800F9D24 CAnimTimer::GetFrame
float GetFrame__10CAnimTimerCFf(const AnimTimer* self, float seconds) {
    int flags = self->looping ? self->loopStart : self->frame;
    float time = seconds - self->field3C;
    if (self->field14 > 0.0f && time > self->field14) {
        if (self->next) {
            AnimTimer* next = GetNext__9CAnimLinkFv(self->next);
            if (next) {
                float frame = GetFrame__10CAnimTimerCFf(next, time - self->field14);
                return frame;
            }
        }
        return 1.0f;
    }
    if (self->field30) return self->field34;
    if (flags & 8) return (float)x_rand__Fv() / 32767.0f;
    if (flags & 2) {
        if (flags & 4) time = x_fmod__Fff(time, 2.0f * self->duration);
        else time = x_fmod__Fff(time, self->duration);
    } else if (time > self->duration) {
        if (flags & 1) return 0.0f;
        return 1.0f;
    }
    float value = 0.0f;
    if (self->duration > 0.0001f) {
        if ((flags & 4) && time > self->duration) value = (2.0f * self->duration - time) / self->duration;
        else value = time / self->duration;
        if (flags & 256) {
            if ((flags & 320) == 320) value = (x_sin__Ff(value * 3.1415927f + 1.5707964f) + 1.0f) * 0.5f;
            else if ((flags & 272) == 272) value *= value;
            else if ((flags & 288) == 288) value = x_sqrt__Ff(value);
            else return 0.0f;
        }
        if (flags & 1) value = 1.0f - value;
        value = larger(0.0f, value);
    }
    return value;
}

// 0x800F9F5C CAnimTimer::CAnimTimer
AnimTimer* __ct__10CAnimTimerFv(AnimTimer* self) {
    __ct__14CAnimLinkTokenFv(self);
    self->methods = __vt__10CAnimTimer;
    self->frame = 0;
    self->rate = 24.0f;
    self->field14 = -1.0f;
    self->frameCount = 0;
    self->time = 0.0f;
    self->duration = 0.0f;
    self->looping = 0;
    self->loopFrame = 0;
    self->loopStart = 0;
    self->field30 = 0;
    self->field34 = 0.0f;
    self->field38 = 0.0f;
    self->field3C = 0.0f;
    return self;
}

// 0x800F9FE8 CAnimTimer::CAnimTimer
AnimTimer* __ct__10CAnimTimerFRC10CAnimTimer(AnimTimer* self, const AnimTimer* other) {
    self->methods = __vt__14CAnimLinkToken;
    self->next = other->next;
    self->methods = __vt__10CAnimTimer;
    self->frame = other->frame;
    self->rate = other->rate;
    self->field14 = other->field14;
    self->frameCount = other->frameCount;
    self->time = other->time;
    self->duration = other->duration;
    self->looping = other->looping;
    self->loopFrame = other->loopFrame;
    self->loopStart = other->loopStart;
    self->field30 = other->field30;
    self->field34 = other->field34;
    self->field38 = other->field38;
    self->field3C = other->field3C;
    return self;
}

// 0x800FA078 CAnimTimer::~CAnimTimer
void __dt__10CAnimTimerFv(AnimTimer* self, int flags) {
    self->methods = __vt__10CAnimTimer;
    Clear__10CAnimTimerFv(self);
    __dt__14CAnimLinkTokenFv(self, 0);
    if (flags & 1) __dl__19CGameClassAllocatorPv(self);
}

// 0x800FA0D0 CAnimTimer::Init
void Init__10CAnimTimerFv(AnimTimer* self) {
    self->frame = 0;
    self->rate = 24.0f;
    self->frameCount = 0;
    self->duration = 0.0f;
    self->field14 = -1.0f;
    self->field30 = 0;
    self->field3C = 0.0f;
    self->field38 = 0.0f;
    self->field34 = 0.0f;
    self->time = 0.0f;
    self->looping = 0;
    self->loopFrame = 0;
    self->loopStart = 0;
    Init__14CAnimLinkTokenFv(self);
}

// 0x800FA144 CAnimTimer::Clear
void Clear__10CAnimTimerFv(AnimTimer* self) {
    self->rate = 0.0f;
    self->field14 = 0.0f;
    self->frameCount = 0;
    self->duration = 0.0f;
    self->field30 = 0;
    self->field34 = 0.0f;
    self->field38 = 0.0f;
    self->field3C = 0.0f;
    CancelLink__14CAnimLinkTokenFv(self);
}

// 0x800FA194 CAnimTimer::AddLink
static inline void construct(AnimTimer* self) {
    __ct__14CAnimLinkTokenFv(self);
    self->methods = __vt__10CAnimTimer;
    self->frame = 0;
    self->rate = 24.0f;
    self->field14 = -1.0f;
    self->frameCount = 0;
    self->time = 0.0f;
    self->duration = 0.0f;
    self->looping = 0;
    self->loopFrame = 0;
    self->loopStart = 0;
    self->field30 = 0;
    self->field34 = 0.0f;
    self->field38 = 0.0f;
    self->field3C = 0.0f;
}
void AddLink__10CAnimTimerFP14CAnimLinkToken(AnimTimer* self, AnimLinkToken* link) {
    if (!self->next) {
        AnimTimer* timer = (AnimTimer*)__nw__19CGameClassAllocatorUi(sizeof(AnimTimer));
        construct(timer);
        self->next = timer;
    }
    AddLink__9CAnimLinkFP14CAnimLinkTokenUi(self->next, link, 100);
}

// 0x800FA248 CAnimTimer::LoopAtFrame
void LoopAtFrame__10CAnimTimerFi(void* part, void* value) {
    void** fields = static_cast<void**>(part);
    void* previous = fields[3];
    fields[10] = value;
    fields[11] = previous;
    static_cast<int*>(part)[9] = 1;
}

// Constants that no function here reads: they belong to functions that the original linker removed.
extern const float lbl_8026AB3C = 0.0f;
extern const double lbl_8026AB40 = 4503601774854144.0;
extern const float lbl_8026AB48[] = {0.0f, 0.0001f, 0.0f, 0.0001f, 0.0f};

// 0x800FA260 CAnimTimer::UpdateDuration
void UpdateDuration__10CAnimTimerFv(AnimTimer* self) {
    float frames = self->looping ? self->loopFrame : self->frameCount;
    if (self->rate > 0.0001f) self->duration = frames / self->rate;
    else self->duration = 0.0f;
    if (self->frameCount > 0) self->time = 1.0f / self->rate;
}

// Constants that no function here reads: they belong to functions that the original linker removed.
extern const float lbl_8026AB74[] = {0.0001f, 0.0f};

// 0x800FA2F0 GetPrevFrame__10CAnimTimerCFf
float GetPrevFrame__10CAnimTimerCFf(const AnimTimer* self, float time) { return GetFrame__10CAnimTimerCFf(self, time - self->time); }
}
