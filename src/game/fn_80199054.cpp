// Vexx (GJXP51)
extern "C" {
int IsCollisionClimbable__13CPlayerObjectCFRC10CCollision(void* dummy, char* r4) {
    char* r9 = *(char**)(r4 + 0x50);
    if (r9 != 0) {
        int r0 = *(int*)(r9 + 0xc);
        int flag = 1;
        if ((r0 & 1) == 0) flag = 0;
        if (flag != 0) return 1;
    }
    r4 = *(char**)r4;
    if (r4 != 0) {
        if (*(unsigned char*)(r4 + 0x19) & 4)
            return 1;
    }
    return 0;
}
}
