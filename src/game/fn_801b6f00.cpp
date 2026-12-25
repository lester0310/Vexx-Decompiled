// Vexx (GJXP51) - Span Area 1: fn_801b6f00
struct vector3 {
    float X, Y, Z;
    vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    vector3() {}
};

struct Boss {
    char pad[1408];
    vector3 pillars[6];
};

extern "C" {
    void* Player__6CLevelCFi(void*, int);
    float x_sqrt__Ff(float);
    int x_rand2__Fii(int, int);
}

static inline int wrap6(int idx) {
    if (idx < 0) {
        idx = 6 - idx;
    }
    if (idx > 5) {
        idx -= 6;
    }
    return idx;
}

extern "C" void GetReappearPoint__Q26Bosses15CBaseNormalYabuFR7vector3(char* self, vector3* outPos) {
    void* pLevel = *(void**)(self + 88);
    char* player = (char*)Player__6CLevelCFi(pLevel, 0);

    vector3* pillars = (vector3*)(self + 1408);
    vector3* bossPos = (vector3*)(self + 72);
    vector3* playerPos = (vector3*)(player + 72);

    float dy0 = pillars[0].Y - playerPos->Y;
    float dx0 = pillars[0].X - playerPos->X;
    float dz0 = pillars[0].Z - playerPos->Z;
    float maxDist = x_sqrt__Ff(dx0 * dx0 + dy0 * dy0 + dz0 * dz0);
    int targetIdx = 0;

    float by0 = pillars[0].Y - bossPos->Y;
    float bx0 = pillars[0].X - bossPos->X;
    float bz0 = pillars[0].Z - bossPos->Z;
    float minDist = x_sqrt__Ff(bx0 * bx0 + by0 * by0 + bz0 * bz0);
    int minDistIdx = 0;

    for (int i = 1; i <= 5; ++i) {
        char* pl = (char*)Player__6CLevelCFi(*(void**)(self + 88), 0);
        vector3* plPos = (vector3*)(pl + 72);
        float d = x_sqrt__Ff(
            (pillars[i].X - plPos->X) * (pillars[i].X - plPos->X) +
            (pillars[i].Y - plPos->Y) * (pillars[i].Y - plPos->Y) +
            (pillars[i].Z - plPos->Z) * (pillars[i].Z - plPos->Z));
        if (d > maxDist) {
            maxDist = d;
            targetIdx = i;
        }

        vector3* bossPos2 = (vector3*)(self + 72);
        float by = pillars[i].Y - bossPos2->Y;
        float bx = pillars[i].X - *(float*)(self + 72);
        float bz = pillars[i].Z - bossPos2->Z;
        float bd = x_sqrt__Ff(bx * bx + by * by + bz * bz);
        if (bd < minDist) {
            minDist = bd;
            minDistIdx = i;
        }
    }

    targetIdx = targetIdx + x_rand2__Fii(-1, 1);
    targetIdx = wrap6(targetIdx);

    if (targetIdx == minDistIdx) {
        targetIdx += (x_rand2__Fii(0, 1) == 0) ? -1 : 1;
        targetIdx = wrap6(targetIdx);
    }

    if (targetIdx == *(int*)(self + 1480)) {
        if (*(int*)(self + 1512) <= 0 && *(int*)(self + 1520) == *(int*)(self + 1524) - 1) {
            int sign = (x_rand2__Fii(0, 1) == 0) ? 1 : -1;
            targetIdx += sign;
            targetIdx = wrap6(targetIdx);
            if (targetIdx == minDistIdx) {
                if (sign > 0) {
                    targetIdx -= 2;
                } else {
                    targetIdx += 2;
                }
                targetIdx = wrap6(targetIdx);
            }
        }
    }

    int off = targetIdx * 12 + 1408;
    *outPos = *(vector3*)(self + off);
}
