struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const Vec3 m_ZeroVector__6CActor;
extern const float lbl_8027BEC0; // 0.0f

static inline int ReadMode(const int* m, int isNull) {
    int v = 0;
    if (!isNull)
        v = *m;
    return v;
}

int AttemptToHandlePulseJump__13CPlayerObjectFv(char* self) {
    int* pMode = *(int**)(self + 0x144);
    int isNull = (pMode == 0);
    int startMode = ReadMode(pMode, isNull);
    int changed = 0;

    if (*(int*)(self + 0x8AC) != 2) {
        typedef void (*VFn)(void*, int);
        switch (ReadMode(pMode, isNull)) {
        case 24:
        case 57:
        case 58:
        case 59:
        case 60:
        case 62:
        case 80:
        case 213:
        case 220:
        case 223:
        case 224:
        case 230:
        case 231:
        case 232:
        case 233:
        case 234: {
            const char* phys = *(const char* const*)(self + 0x114);
            const Vec3* vel = (phys != 0) ? (const Vec3*)(phys + 0x1C) : &m_ZeroVector__6CActor;
            Vec3 v = *vel;
            float zero = lbl_8027BEC0;
            v.y = zero;
            int atRest = 0;
            if (*(float*)(self + 0x5A4) == zero) {
                atRest = (*(float*)(self + 0x5A8) == zero);
            }
            Vec3* pv = &v;
            if (atRest == 0 && (pv->x * pv->x + pv->y * pv->y + pv->z * pv->z) != zero) {
                char* vt = *(char**)(self + 0x260);
                ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 37);
            } else {
                char* vt = *(char**)(self + 0x260);
                ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 85);
            }
            break;
        }
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 25: {
            if (*(int*)(self + 0xB0C) == 0) {
                float zero = lbl_8027BEC0;
                int atRest = 0;
                if (*(float*)(self + 0x5A4) == zero) {
                    atRest = (*(float*)(self + 0x5A8) == zero);
                }
                if (atRest == 0) {
                    char* vt = *(char**)(self + 0x260);
                    ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 37);
                    break;
                }
            }
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 85);
            break;
        }
        case 38: {
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 41);
            break;
        }
        }
    }

    int* curPtr = *(int**)(self + 0x144);
    int curMode = curPtr ? *curPtr : 0;
    if (curMode != startMode)
        changed = 1;
    return changed;
}
}
