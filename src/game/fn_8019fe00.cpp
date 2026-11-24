struct Vec3 {
    float x, y, z;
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
        volatile char pad[24];
        diff.x = *(float*)(target + 0x48) - *(float*)(cur + 0x48);
        diff.y = *(float*)(target + 0x4C) - *(float*)(cur + 0x4C);
        diff.z = *(float*)(target + 0x50) - *(float*)(cur + 0x50);
        if (diff.y * diff.y + diff.x * diff.x + diff.z * diff.z >= lbl_8027DBC4) {
            return cur;
        }
    }

    char** arr = (char**)(self + 0x360);
    float zero = lbl_8027DBC8;
    float bestAng = zero;
    float bestDist = zero;
    char* best = 0;

    for (int i = 0; i < 6; i++) {
        char* cand = arr[i];
        if (best == 0) {
            float dz = *(float*)(target + 0x50) - *(float*)(cand + 0x50);
            float dx = *(float*)(target + 0x48) - *(float*)(cand + 0x48);
            bestDist = dx * dx + dz * dz;
            float ang = fn_800D5650(target, cand);
            if (ang < zero)
                ang = -ang;
            bestAng = ang;
            best = arr[i];
        } else {
            float dz = *(float*)(target + 0x50) - *(float*)(cand + 0x50);
            float dx = *(float*)(target + 0x48) - *(float*)(cand + 0x48);
            float dist = dx * dx + dz * dz;
            if (dist < bestDist) {
                float ang = fn_800D5650(target, cand);
                if (ang < zero)
                    ang = -ang;
                if (ang < bestAng) {
                    best = arr[i];
                    bestDist = dist;
                    bestAng = ang;
                }
            }
        }
    }
    return best;
}
}
