extern "C" {
extern int lbl_8031EAF0;
extern float PICKUP_DIST_SQRD_2841;
extern const float lbl_80281D04;
extern const float lbl_80281D08;
extern const float lbl_80281D0C;
extern const float lbl_80281D10;

void* Player__6CLevelCFi(void* level, int index);
int fn_80198354(void* player);
void fn_801B2CF4(void* self);

void AdvanceSummonPlayerMode__Q26Bosses6CSumo1Ff(char* self, float dt) {
    char* player = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    float t = *(float*)(self + 0x660);
    if (t >= lbl_80281D04) {
        if (t < lbl_80281D08) {
            *(float*)(self + 0x660) = t + dt;
            return;
        }
        *(int*)(player + 0xA5C) = 0;
        *(float*)(self + 0x660) = lbl_80281D0C;
    }

    *(float*)(self + 0x664) += dt;
    typedef void (*VFn)(void*, int);
    if (fn_80198354(player) != 0) {
        char* vt = *(char**)(player + 0x260);
        ((VFn)*(void**)(vt + 0x264))(player + *(short*)(vt + 0x260), 1);
    } else {
        fn_801B2CF4(self);
        if (lbl_8031EAF0 == 0) {
            float r = lbl_80281D10;
            lbl_8031EAF0 = 1;
            PICKUP_DIST_SQRD_2841 = r * r;
        }

        float dx = *(float*)(self + 0x48) - *(float*)(player + 0x48);
        float dz = *(float*)(self + 0x50) - *(float*)(player + 0x50);
        if (dx * dx + dz * dz < PICKUP_DIST_SQRD_2841) {
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 26);
        } else if (*(float*)(self + 0x664) > *(float*)(self + 0x668)) {
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 4);
        }
    }
}
}
