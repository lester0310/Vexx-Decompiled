extern "C" {
extern const float lbl_80281634;

struct TargetObj {
    char pad[0x5b4];
    float arr[3];
};

float TurningSpeed__Q26Bosses10CMummyBallCFv(TargetObj* self)
{
    void* p1 = *(void**)((char*)self + 0x588);
    void* p2 = *(void**)((char*)p1 + 0x200);

    float val;
    if (p2 != 0) {
        val = *(float*)((char*)p2 + 4);
    } else {
        val = lbl_80281634;
    }

    int idx = (int)val - 1;
    return self->arr[idx % 3];
}
}
