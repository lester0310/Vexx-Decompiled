// NONMATCHING: 84/87 instructions (+12 bytes)
// BLOCKER: bool-idiom
// NOTES: fn_80189190 | 87 (84/87) | two scheduler swaps in the `fn_801746A0` argument copy (0x6c/0x74) plus callee symb

extern "C" {
extern const float lbl_8027C30C;
extern const float lbl_8027C310;
extern const float lbl_8027C314;
extern const float lbl_802A7AD8[];

void* fn_800D2ACC(void* self);
int fn_8018F064(void* self);
void fn_801744CC(float* position, void* self);
void fn_801EE2D0(void* subobject);

struct CliffVector
{
    float x;
    float y;
    float z;
};

void fn_801746A0(void* self, const float* position, float distance);
void OrientPlayerOnCliff(void* self);

#define DISPATCH_EVENT(player, event)                                     \
    {                                                                      \
        char* descriptor = *reinterpret_cast<char**>((char*)(player) + 0x260); \
        short thisOffset = *reinterpret_cast<short*>(descriptor + 0x260);  \
        void (*callback)(void*, int) =                                    \
            *reinterpret_cast<void (**)(void*, int)>(descriptor + 0x264); \
        callback((char*)(player) + thisOffset, (event));                   \
    }

void fn_80189190(void* self) {
    void* queryObject = fn_800D2ACC(self);
    char* queryDescriptor = *reinterpret_cast<char**>((char*)queryObject + 0x58);
    short queryOffset = *reinterpret_cast<short*>(queryDescriptor + 0x100);
    int (*query)(void*) =
        *reinterpret_cast<int (**)(void*)>(queryDescriptor + 0x104);

    if (query((char*)queryObject + queryOffset) != 0) {
        DISPATCH_EVENT(self, 0x2E);
        return;
    }

    if (fn_8018F064(self) != 0)
        return;

    float position[3];
    fn_801744CC(position, self);
    float copy[3];
    reinterpret_cast<int*>(copy)[0] = reinterpret_cast<int*>(position)[0];
    reinterpret_cast<int*>(copy)[1] = reinterpret_cast<int*>(position)[1];
    reinterpret_cast<int*>(copy)[2] = reinterpret_cast<int*>(position)[2];
    fn_801746A0(self, copy, lbl_802A7AD8[0]);
    OrientPlayerOnCliff(self);

    char* p = (char*)self;
    void* physics = *reinterpret_cast<void**>(p + 0x144);
    float physicsValue;
    if (physics != 0)
        physicsValue = *reinterpret_cast<float*>((char*)physics + 0x10);
    else
        physicsValue = lbl_8027C30C;

    if (physicsValue > lbl_8027C310) {
        float lateral = *reinterpret_cast<float*>(p + 0x5A8);
        if (lateral < lbl_8027C314) {
            DISPATCH_EVENT(self, 0x2A);
            return;
        }
        if (lateral > lbl_8027C310) {
            DISPATCH_EVENT(self, 0x2B);
            return;
        }

        float vertical = *reinterpret_cast<float*>(p + 0x5A4);
        if (vertical < lbl_8027C314) {
            DISPATCH_EVENT(self, 0x2C);
            return;
        }
        if (vertical > lbl_8027C310) {
            DISPATCH_EVENT(self, 0x2D);
            return;
        }
    }

    if (*reinterpret_cast<void**>(p + 0x37FC) != 0)
        fn_801EE2D0(p + 0xF68);
}
}
