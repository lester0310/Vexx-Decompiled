extern "C" {
extern const float lbl_8027CF0C;

int FollowBehavior__13CJinxedCameraCFv(void*);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);

void UpdateCrushResponse__13CPlayerObjectFf(char* self, float dt) {
    if (!(*(float*)(self + 0xD8C) > lbl_8027CF0C)) {
        return;
    }
    float rem = *(float*)(self + 0xD8C) - dt;
    *(float*)(self + 0xD8C) = rem;
    if (!(rem <= lbl_8027CF0C)) {
        return;
    }
    if ((FollowBehavior__13CJinxedCameraCFv(*(void**)(self + 0x58)) & 0x10) != 0) {
        return;
    }
    link__t8safe_ptr1Z6CActorP6CActor(self + 0xD90, 0);
    *(unsigned int*)(self + 0x44) &= ~2;
}
}
