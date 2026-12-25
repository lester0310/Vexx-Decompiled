extern "C" {
extern const float lbl_8027BF18;
void AddFloatingPhysics__6CActor(void*);

void GivePowerup__13CPlayerObjectFQ213CPlayerObject17PlayerPowerupType(char* p, int arg) {
    *(int*)(p + 2220) = arg;
    if (arg == 2) {
        char* phys = *(char**)(p + 280);
        float v1;
        if (phys != 0) {
            v1 = *(float*)(phys + 24);
        } else {
            v1 = lbl_8027BF18;
        }
        *(float*)(p + 2224) = v1;

        phys = *(char**)(p + 280);
        float v2;
        if (phys != 0) {
            v2 = *(float*)(phys + 4);
        } else {
            v2 = lbl_8027BF18;
        }
        *(float*)(p + 2228) = v2;

        if (*(void**)(p + 280) == 0) {
            AddFloatingPhysics__6CActor(p);
        }
        *(float*)(*(char**)(p + 280) + 24) = *(float*)(p + 1172);

        if (*(void**)(p + 280) == 0) {
            AddFloatingPhysics__6CActor(p);
        }
        *(float*)(*(char**)(p + 280) + 4) = *(float*)(p + 1176);
    }
}
}
