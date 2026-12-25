// MATCHING: 73/73 instructions (100%)
// Symbol: HandleCollisionWithPlayer__Q26Bosses5CSumoFR6CActorRC10CCollision

extern "C" {
int __cl__Ct8safe_ptr1Z6CActor(void*);
float ComputeAngleBetween__13CAngleBetweenCFv(void*, float);
void* Player__6CLevelCFi(void*, int);
extern const float lbl_802819C0;
extern const float lbl_802819C4;
extern const float lbl_802819C8;
}

typedef void (*W16Call0)(void*);
typedef void (*W16Call1)(void*, int);

static inline void w16_call0(char* self, int slot)
{
    char* tbl = *reinterpret_cast<char**>(self + 608);
    short off = *reinterpret_cast<short*>(tbl + slot);
    W16Call0 fn = *reinterpret_cast<W16Call0*>(tbl + slot + 4);
    fn(self + off);
}

static inline void w16_call1(char* self, int slot, int arg)
{
    char* tbl = *reinterpret_cast<char**>(self + 608);
    short off = *reinterpret_cast<short*>(tbl + slot);
    W16Call1 fn = *reinterpret_cast<W16Call1*>(tbl + slot + 4);
    fn(self + off, arg);
}

extern "C" void HandleCollisionWithPlayer__Q26Bosses5CSumoFR6CActorRC10CCollision(char* self, int arg)
{
    if (!__cl__Ct8safe_ptr1Z6CActor(self + 1408))
        return;
    if (*reinterpret_cast<int*>(self + 1572) == 0)
        return;

    int state;
    void* sp = *reinterpret_cast<void**>(self + 324);
    if (sp)
        state = *reinterpret_cast<int*>(sp);
    else
        state = 0;

    if (state == 24 || state == 5) {
        float* v = reinterpret_cast<float*>(self + 1508);
        float t;
        if (v[3] < lbl_802819C0)
            t = ComputeAngleBetween__13CAngleBetweenCFv(v, v[3]);
        else
            t = v[3];
        if (t < lbl_802819C4) {
            if (state == 5) {
                *reinterpret_cast<float*>(self + 796) =
                    *reinterpret_cast<float*>(self + 1476);
                w16_call0(self, 1760);
                *reinterpret_cast<float*>(self + 796) = lbl_802819C8;
            } else {
                w16_call0(self, 1760);
            }
            char* actor = static_cast<char*>(
                Player__6CLevelCFi(*reinterpret_cast<void**>(self + 88), 0));
            *reinterpret_cast<int*>(actor + 2652) = 0;
            *reinterpret_cast<float*>(self + 1484) = lbl_802819C0;
        }
    }
    w16_call1(self, 920, arg);
}
