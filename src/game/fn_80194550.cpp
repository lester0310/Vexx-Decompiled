extern "C" {
extern const float lbl_8027CD3C;
extern const float lbl_8027CD38;
extern const float lbl_8027CD40;

struct VtableTarget {
    char pad[0x368];
    short offset; // 0x368
    char pad2[2];
    void (*func)(void*, float, float); // 0x36c
};

struct ActorTarget {
    char pad[0x260];
    VtableTarget* vtable; // 0x260
};

ActorTarget* GetJinxedCamera__13CPlayerObjectFv(void*);
void SetDistanceBelowToBeginVerticalBlendSpeedRampUp__13CJinxedCameraFf(void*, float);

void WaterSurfaceSwimSetup__13CPlayerObjectFR6CActor(void* self) {
    ActorTarget* target = GetJinxedCamera__13CPlayerObjectFv(self);
    VtableTarget* vt = target->vtable;
    void* adjusted = (void*)((char*)target + vt->offset);
    vt->func(adjusted, lbl_8027CD38, lbl_8027CD3C);
    SetDistanceBelowToBeginVerticalBlendSpeedRampUp__13CJinxedCameraFf(GetJinxedCamera__13CPlayerObjectFv(self), lbl_8027CD40);
}
}
