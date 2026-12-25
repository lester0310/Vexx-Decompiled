// Vexx (GJXP51) - Span Area 1: SurfaceIsWall__13CPlayerObjectCF7vector3
// Address: 0x80197078 - 0x801970A8 (size 0x30)
// Symbol: SurfaceIsWall__13CPlayerObjectCF7vector3 (SurfaceIsWall__13CPlayerObjectCF7vector3)



extern "C" {
extern const float lbl_8027CEA4;
extern const float lbl_8031E400;

int SurfaceIsWall__13CPlayerObjectCF7vector3(void *, void *entry) {
    float value = *(float *)((char *)entry + 0x4);
    if (value < lbl_8027CEA4)
        value = -value;
    return value < lbl_8031E400;
}
}
