struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027C2BC;
extern const float lbl_8027C2C0;
int GetRelativeHandPositionForAnim__12CPlayerClimbFR7vector326ePlayerCurrentlyMovingHand(void*, Vec3*, int);
int IsClimbingHandStarted__12CPlayerClimbF26ePlayerCurrentlyMovingHand(void*, int);
void GetClimbingHandPosition__12CPlayerClimbF26ePlayerCurrentlyMovingHand(Vec3*, void*, int);
float x_sqrt__Ff(float);
void LedgeShimmyCommonAdvance__13CPlayerObjectFR7vector3(void*, Vec3*);

void LedgeShimmyRightAdvance__13CPlayerObjectFR6CActorf(char* self) {
    Vec3 move;
    Vec3* m = &move;
    const float* pScale = &lbl_8027C2BC;
    float zero = lbl_8027C2C0;
    move.x = zero;
    m->y = zero;
    int index = *(int*)(self + 2660);
    m->z = zero;
    char* sub = self + 3944;
    int* side = (int*)(self + 2660);
    if (GetRelativeHandPositionForAnim__12CPlayerClimbFR7vector326ePlayerCurrentlyMovingHand(sub, m, index) && IsClimbingHandStarted__12CPlayerClimbF26ePlayerCurrentlyMovingHand(sub, *side)) {
        Vec3 target;
        Vec3 pos;
        Vec3 delta;
        float scale = *pScale;
        move.x *= scale;
        m->y *= scale;
        m->z *= scale;
        GetClimbingHandPosition__12CPlayerClimbF26ePlayerCurrentlyMovingHand(&target, sub, *side);
        pos = *(Vec3*)(self + 72);
        target.y = zero;
        pos.y = zero;
        delta.x = target.x - pos.x;
        delta.y = zero;
        delta.z = target.z - pos.z;
        float dist = x_sqrt__Ff(delta.x * delta.x + zero + delta.z * delta.z);
        float amount;
        if (*side == 0) {
            amount = -move.x - dist;
            if (amount > zero) amount = zero;
            amount = -amount;
        } else {
            amount = move.x - dist;
            if (amount < zero) amount = zero;
        }
        move.x = amount;
        m->y = zero;
        m->z = zero;
    }
    LedgeShimmyCommonAdvance__13CPlayerObjectFR7vector3(self, &move);
}
}
