struct Vec3 {
    float x, y, z;
};

struct CandidateList {
    char* entries[6];
};

extern "C" {
extern const float lbl_8027DBC4;
extern const float lbl_8027DBC8;

char* fn_801A046C(void* self, void* arg);
float fn_800D5650(void* a, void* b);

void* fn_8019FE00(char* self, char* arg) {
    char* target = *(char**)(arg + 0x268);
    char* cur = fn_801A046C(self, arg);
    if (cur != 0) {
        Vec3 diff;
        Vec3* targetPos = (Vec3*)(target + 0x48);
        Vec3* currentPos = (Vec3*)(cur + 0x48);
        volatile char pad[32];
        float x = targetPos->x - currentPos->x;
        float y = targetPos->y - currentPos->y;
        float z = targetPos->z - currentPos->z;
        diff.x = x;
        diff.y = y;
        diff.z = z;
        if (!(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z < lbl_8027DBC4)) {
            return cur;
        }
    }

    char** arr = (char**)(self + 0x360);
    CandidateList* list = (CandidateList*)arr;
    float zero = lbl_8027DBC8;
    float bestAng = zero;
    float bestDist = zero;
    int i = 0;
    char* best = 0;

    for (; i < 6; i++) {
        if (best == 0) {
            char* cand = arr[i];
            float dz = *(float*)(target + 0x50) - *(float*)(cand + 0x50);
            float dx = *(float*)(target + 0x48) - *(float*)(cand + 0x48);
            bestDist = dx * dx + dz * dz;
            float ang = fn_800D5650(target, cand);
            if (ang < zero)
                ang = -ang;
            bestAng = ang;
            best = list->entries[i];
        } else {
            char* cand = arr[i];
            float dz = *(float*)(target + 0x50) - *(float*)(cand + 0x50);
            float dx = *(float*)(target + 0x48) - *(float*)(cand + 0x48);
            float dist = dx * dx + dz * dz;
            if (dist < bestDist) {
                float ang = fn_800D5650(target, cand);
                if (ang < zero)
                    ang = -ang;
                if (ang < bestAng) {
                    best = list->entries[i];
                    bestDist = dist;
                    bestAng = ang;
                }
            }
        }
    }
    return best;
}
}
