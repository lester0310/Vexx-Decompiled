// Vexx (GJXP51) - Span Area 1: fn_801989e0
// Address: 0x801989E0 - 0x80198A50 (size 0x70)
// Symbol: ClimbLeftAdvance__13CPlayerObjectFR6CActorf (ClimbLeftAdvance__13CPlayerObjectFR6CActorf)



struct Vec3 {
    float x, y, z;
};

extern "C" {
void SetClimbingMode__12CPlayerClimbFv(void* p);
void ClimbGetNextHandDelta__12CPlayerClimbF26ePlayerCurrentlyMovingHand(Vec3* out, void* p, void* arg);
void CommonClimbAdvance__13CPlayerObjectFR7vector3(void* self, const Vec3* v);

void ClimbLeftAdvance__13CPlayerObjectFR6CActorf(void* self) {
    Vec3 copy;
    Vec3 v;
    Vec3* pv = &v;
    void* p = (char*)self + 0xF68;
    SetClimbingMode__12CPlayerClimbFv(p);
    ClimbGetNextHandDelta__12CPlayerClimbF26ePlayerCurrentlyMovingHand(pv, p, *(void**)((char*)self + 0xA64));
    copy = *pv;
    CommonClimbAdvance__13CPlayerObjectFR7vector3(self, &copy);
}
}
