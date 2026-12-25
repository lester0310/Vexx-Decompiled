// UpdateWalkAnimPair__13CPlayerObjectFv (0x8018173C): chooses the pair of walk animations for the current speed and blends between them.
// PS2 name suggestion (high): CPlayerObject::UpdateWalkAnimPair. The unit name is historical.

#include "game/player_types.hpp"

struct CModeInformation {
    int field0;
    int field4;
    int field8;
};

struct CPlayRequest {
    int field0;
    int field4;
    int field8;
    float rate;       // 12
    int flags;        // 16
    float blendTime;  // 20
    int loop;         // 24

    CPlayRequest(int a, int b, int flags_, float time) : field0(a), field4(b), field8(0), rate(1.0f), flags(flags_), blendTime(time), loop(2) {}
};

struct CAnimator {
    char field0[88];

#define SLOTS5(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4();
    SLOTS5(a) SLOTS5(b) SLOTS5(c)
    virtual void Play(const CPlayRequest&);                            // 128
    virtual void d0();
    virtual void PlayPair(const CPlayRequest&, const CPlayRequest&);   // 144
    virtual void SetBlend(float);                                      // 152
#undef SLOTS5
};

extern "C" {
CAnimator* Mesh__6CActorFv(CActor*);
int ModeInfo__6CActorCFi(CActor*, int);
const CModeInformation& GetModeAnimation__6CActorCFPC14CActorModeInfo(CActor*, int);
int DesiredWalkAnimPair__13CPlayerObjectCFfRf(CPlayerObject*, float speed, float& blend);
}

static inline float Min(float a, float b) { return a <= b ? a : b; }
// Where value stands between low (0) and high (1).
static inline float Fraction(float low, float high, float value) { return (value - low) / (high - low); }
static inline int AnimationId(const CPlayerObject* self) {
    bool none = self->animation == 0;
    return none ? 0 : self->animation->id;
}
static inline int PreviousId(const CPlayerObject* self) { return self->animation ? self->animation->previousId : 0; }
static inline float AnimationPhase(const CPlayerObject* self) { return self->animation ? self->animation->phase : 0.0f; }
static inline bool HasFlag(const CActor* self, int flag) { return (self->flags & flag) != 0; }
static inline const CModeInformation& Sequence(CActor* self, int id) { return GetModeAnimation__6CActorCFPC14CActorModeInfo(self, ModeInfo__6CActorCFi(self, id)); }

static inline void PlayOne(CPlayerObject* self, int id, bool blend, float time) {
    int flags = 0;
    if (blend) flags = 4;
    else time = 0.0f;
    const CModeInformation& inforequest = Sequence(self, id);
    CPlayRequest request(inforequest.field4, inforequest.field8, flags, time);
    Mesh__6CActorFv(self)->Play(request);
}

static inline void PlayTwo(CPlayerObject* self, int first, int second, bool blend) {
    float time = 0.0f;
    int flags = 0;
    if (blend) {
        flags = 4;
        time = 0.25f;
    }
    const CModeInformation& infoa = Sequence(self, first);
    CPlayRequest a(infoa.field4, infoa.field8, flags, time);
    const CModeInformation& infob = Sequence(self, second);
    CPlayRequest b(infob.field4, infob.field8, flags, time);
    Mesh__6CActorFv(self)->PlayPair(a, b);
}

static inline float WalkRate(const CPlayerObject* self) { return Min(Fraction(0.0f, self->field660, self->speed) + 0.1f, 1.0f); }

extern "C" void UpdateWalkAnimPair__13CPlayerObjectFv(CPlayerObject* self) {
    if ((AnimationId(self) == 2 || AnimationId(self) == 3 || AnimationId(self) == 4 || AnimationId(self) == 5) && !HasFlag(self, 0x40000)) {
        unsigned slot = self->level->m_frame % 25;
        self->speedHistory[slot] = self->speed;
        float blend = 1.0f;
        float average = 0.0f;
        for (int i = 0; i < 25; i++) average += self->speedHistory[i];
        average /= 25.0f;
        CAnimator* animator = Mesh__6CActorFv(self);
        int pair = DesiredWalkAnimPair__13CPlayerObjectCFfRf(self, average, blend);
        if (self->walkPair != pair) {
            float time = PreviousId(self) == 30 ? 0.2f : 0.5f;
            bool start = self->walkPair == 0;
            switch (pair) {
                case 0:
                    break;
                case 1:
                    PlayOne(self, 2, start, 0.5f);
                    self->SetAnimationMultiplier(WalkRate(self), 1);
                    break;
                case 2:
                    PlayTwo(self, 2, 3, start);
                    animator->SetBlend(blend);
                    self->SetAnimationMultiplier(1.0f, 1);
                    break;
                case 3:
                    PlayTwo(self, 3, 4, start);
                    animator->SetBlend(blend);
                    self->SetAnimationMultiplier(1.0f, 1);
                    break;
                case 4:
                    PlayTwo(self, 4, 5, start);
                    animator->SetBlend(blend);
                    self->SetAnimationMultiplier(1.0f, 1);
                    break;
                case 5:
                    if (AnimationPhase(self) < 0.1f) start = true;
                    PlayOne(self, 5, start, time);
                    self->SetAnimationMultiplier(1.15f, 1);
                    break;
            }
            self->walkPair = pair;
        } else {
            switch (self->walkPair) {
                case 0:
                    break;
                case 1:
                    self->SetAnimationMultiplier(WalkRate(self), 1);
                    break;
                case 5:
                    self->SetAnimationMultiplier(1.15f, 1);
                    break;
                case 2: case 3: case 4:
                    animator->SetBlend(blend);
                    break;
            }
        }
    } else {
        self->walkPair = 0;
    }
}
