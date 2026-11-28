// Vexx (GJXP51) - Span Area 1: fn_801b6f00
// Address: 0x801B6F00 - 0x801B71BC (size 0x2BC)
// Symbol: fn_801B6F00 (fn_801B6F00)

struct vector3 {
    float X, Y, Z;
    vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    vector3() {}
};

extern "C" {
    void* Player__6CLevelCFi(void*, int);
    float x_sqrt__Ff(float);
    int x_rand2__Fii(int, int);
}

static inline int wrap6(int idx) {
    if (idx < 0) {
        idx += 6;
    }
    if (idx > 5) {
        idx -= 6;
    }
    return idx;
}

extern "C" void fn_801B6F00(char* self, vector3* outPos) {
    void* pLevel = *(void**)(self + 88);
    char* player = (char*)Player__6CLevelCFi(pLevel, 0);

    vector3* pillars = (vector3*)(self + 1408);
    vector3* playerPos = (vector3*)(player + 72);
    vector3* bossPos = (vector3*)(self + 72);

    float dx0 = pillars[0].X - playerPos->X;
    float dy0 = pillars[0].Y - playerPos->Y;
    float dz0 = pillars[0].Z - playerPos->Z;
    float maxDist = x_sqrt__Ff(dx0 * dx0 + dy0 * dy0 + dz0 * dz0);
    int maxDistIdx = 0;

    float bx0 = pillars[0].X - bossPos->X;
    float by0 = pillars[0].Y - bossPos->Y;
    float bz0 = pillars[0].Z - bossPos->Z;
    float minDist = x_sqrt__Ff(bx0 * bx0 + by0 * by0 + bz0 * bz0);
    int minDistIdx = 0;

    for (int i = 1; i <= 5; ++i) {
        char* pl = (char*)Player__6CLevelCFi(*(void**)(self + 88), 0);
        float dx = pillars[i].X - *(float*)(pl + 72);
        float dy = pillars[i].Y - *(float*)(pl + 76);
        float dz = pillars[i].Z - *(float*)(pl + 80);
        float d = x_sqrt__Ff(dx * dx + dy * dy + dz * dz);
        if (d > maxDist) {
            maxDist = d;
            maxDistIdx = i;
        }

        float bx = pillars[i].X - *(float*)(self + 72);
        float by = pillars[i].Y - *(float*)(self + 76);
        float bz = pillars[i].Z - *(float*)(self + 80);
        float bd = x_sqrt__Ff(bx * bx + by * by + bz * bz);
        if (bd < minDist) {
            minDist = bd;
            minDistIdx = i;
        }
    }

    int targetIdx = maxDistIdx + x_rand2__Fii(-1, 1);
    targetIdx = wrap6(targetIdx);

    if (targetIdx == minDistIdx) {
        int r = x_rand2__Fii(0, 1);
        if (r != 0) {
            targetIdx = wrap6(targetIdx + 1);
        } else {
            targetIdx = wrap6(targetIdx - 1);
        }
    }

    if (targetIdx == *(int*)(self + 1480)) {
        if (*(int*)(self + 1512) <= 0 && *(int*)(self + 1520) == *(int*)(self + 1524) - 1) {
            int sign = (x_rand2__Fii(0, 1) != 0) ? -1 : 1;
            targetIdx = wrap6(targetIdx + sign);
            if (targetIdx == minDistIdx) {
                targetIdx = wrap6(targetIdx + (sign <= 0 ? 2 : -2));
            }
        }
    }

    *outPos = pillars[targetIdx];
}
