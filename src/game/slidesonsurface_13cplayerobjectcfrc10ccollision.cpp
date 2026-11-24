extern "C" {
extern const float lbl_8027CF98;
extern char* _g_JinxedGame;

int SlidesOnSurface__13CPlayerObjectCFRC10CCollision(const char* self, const char* col) {
    int r8 = 0;
    int ret = 0;
    int r10 = 0;
    int r0 = 0;

    float* p512 = *(float**)(self + 512);
    if (p512 == 0 || p512[1] <= lbl_8027CF98) {
        r0 = 1;
    }
    if (r0 == 0) {
        const char* p0 = *(const char* const*)(col + 0);
        if (p0 != 0 && (*(const unsigned char*)(p0 + 25) & 16) != 0) {
            r8 = 1;
        }

        const char* p80 = *(const char* const*)(col + 80);
        if (p80 != 0) {
            int r9 = 1;
            if ((*(const unsigned int*)(p80 + 12) & 8) == 0) {
                r9 = 0;
            }
            if (r9 != 0) {
                r10 = 1;
            }
        }

        if (*(const int*)(_g_JinxedGame + 336) != 0) {
            if (r10 != 0 || r8 != 0) {
                ret = 1;
            }
        }
    }
    return ret;
}
}
