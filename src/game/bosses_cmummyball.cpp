extern "C" {
extern const float lbl_802815A0;
extern const float lbl_802815A4;
extern void* lbl_802A7BD0;

void* __opP6CActor__Ct8safe_ptr1Z6CActor(void* sp);
void* Player__6CLevelCFi(void* level, int index);
void TransformBackIntoMummy__Q26Bosses10CMummyBallFv(void* self);

namespace Bosses {
struct CMummyBall {
    void AdvanceBounceMode(float time);
};
}

static inline float GetModeTime(const char* self) {
    const char* mode = *(const char* const*)(self + 0x144);
    if (mode != 0)
        return *(const float*)(mode + 0x10);
    return lbl_802815A4;
}

void Bosses::CMummyBall::AdvanceBounceMode(float) {
    char* self = (char*)this;
    if (GetModeTime(self) > lbl_802815A0) {

    char* p20C = *(char**)(self + 0x20C);
    char* sub1 = 0;
    int isNull = (p20C == 0);
    char* m2 = p20C;
    if (!isNull)
        sub1 = *(char**)(m2 + 12);
    if (*(int*)(sub1 + 20) == 0)
        return;

    char* sub2 = 0;
    m2 = 0;
    if (!isNull)
        sub2 = *(char**)(p20C + 12);
    m2 = sub2;
    void* hitActor = __opP6CActor__Ct8safe_ptr1Z6CActor(m2 + 52);
    if (hitActor == Player__6CLevelCFi(*(void**)(self + 0x58), 0))
        return;

    {
        typedef void (*VFn4)(void*, int, void*, void*);
        char* vt = *(char**)(self + 0x260);
        ((VFn4)*(void**)(vt + 0x6C))(self + *(short*)(vt + 0x68), 6, self, lbl_802A7BD0);
    }

    int count = *(int*)(self + 0x5A4) + 1;
    *(int*)(self + 0x5A4) = count;
    if (*(int*)(self + 0x59C) != 0) {
        *(int*)(self + 0x5A4) = 0;
        TransformBackIntoMummy__Q26Bosses10CMummyBallFv(self);
    } else if (count > 2) {
        *(int*)(self + 0x5A4) = 0;
        typedef void (*VFn)(void*, int);
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 5);
    } else {
        typedef void (*VFn)(void*, int);
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 0);
        vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 19);
    }
}
}
}
