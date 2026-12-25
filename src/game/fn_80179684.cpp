struct Vec3 {
    float x, y, z;
};

struct SweepProbe {
    char pad0[44];
    char hitData[52];
    int hitFlag;
    char pad1[48];
    Vec3 origin;
    char pad2[16];
};

extern "C" {
extern float lbl_8027A604; // 0.0f
extern const float lbl_8027A608; // 1.0f
extern const float lbl_8027A60C; // 0.1f
extern float fPLAYER_COLL_SPHERE_HEAD_RADIUS; // 0.3f
extern const Vec3 lbl_8031E3C0;

int JinxCanStandHere__13CPlayerObjectFv(void* self, float arg);
void WorldDirection__6CActorCFRC7vector3(Vec3* out, const void* self, const Vec3* in);
SweepProbe* __ct__11CSpaceProbeFPC6CLevelfiRC7vector3RC7vector3RC7vector3(void* probe, void* level, int mask, const Vec3* ax, const Vec3* ay, const Vec3* az, float r);
int MoveAsFarAsPossibleBy__11CSpaceProbeFfff(void* probe, float x, float y, float z);
int GrabCliff__13CPlayerObjectFP6CActorRC10CCollision(void* self, int flag, void* hitData, float arg);

int AttemptCliffGrab__13CPlayerObjectFv(char* self) {
    if (JinxCanStandHere__13CPlayerObjectFv(self, lbl_8027A604) != 0)
        goto fail;

    {
        Vec3 start;
        Vec3 dirOut;
        Vec3 axisX;
        SweepProbe probe;
        Vec3 axisY;
        Vec3 axisZ;
        Vec3* a = &axisX;
        SweepProbe* sweep = &probe;
        const Vec3* base = &lbl_8031E3C0;
        const Vec3* pos = (const Vec3*)(self + 0x48);
        float x = pos->x + base->x;
        float y = pos->y + base->y;
        float z = pos->z + base->z;
        start.x = x;
        start.y = y;
        start.z = z;

        float zero = lbl_8027A604;
        float d = fPLAYER_COLL_SPHERE_HEAD_RADIUS;
        axisX.x = zero;
        a->y = zero;
        axisX.z = -(d + d);
        WorldDirection__6CActorCFRC7vector3(&dirOut, self, a);

        Vec3* b = &axisY;
        Vec3* c = &axisZ;
        void* level = *(void**)(self + 0x58);
        float one = lbl_8027A608;
        axisX.x = one;
        a->y = zero;
        a->z = zero;
        axisY.x = zero;
        b->y = one;
        b->z = zero;
        axisZ.x = zero;
        c->y = zero;
        c->z = one;
        __ct__11CSpaceProbeFPC6CLevelfiRC7vector3RC7vector3RC7vector3(sweep, level, 3, a, b, c, lbl_8027A60C);

        const int* words = (const int*)&start;
        int ix = *(int*)&start.x;
        int iy = words[1];
        int iz = words[2];
        *(int*)&probe.origin.x = ix;
        *(int*)&probe.origin.y = iy;
        *(int*)&probe.origin.z = iz;
        if (MoveAsFarAsPossibleBy__11CSpaceProbeFfff(sweep, dirOut.x, dirOut.y, dirOut.z) != 0) {
            float d2 = fPLAYER_COLL_SPHERE_HEAD_RADIUS;
            dirOut.y = d2 + d2;
            if (MoveAsFarAsPossibleBy__11CSpaceProbeFfff(sweep, dirOut.x, dirOut.y, dirOut.z) != 0)
                goto fail;
        }

        char* hit = probe.hitData;
        // Keep self in the same saved register through the final call.
        do {
            return GrabCliff__13CPlayerObjectFP6CActorRC10CCollision(self, *(int*)(hit + 52), hit, zero);
        } while (0);
    }
fail:
    return 0;
}
}
