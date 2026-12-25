struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027BEB8; // 0.0f
extern const float lbl_8027BEBC; // 0.5f

void ForwardInWorld__6CActorCFv(Vec3* out, const void* self);

static inline int ReadMode(const int* m, int isNull) {
    int v = 0;
    if (!isNull)
        v = *m;
    return v;
}

static inline float ReadModeTime(const char* m, int isNull) {
    if (!isNull)
        return *(const float*)(m + 0x10);
    return lbl_8027BEB8;
}

int AttemptToHandleUppercut__13CPlayerObjectFv(char* self) {
    int* pMode = *(int**)(self + 0x144);
    int isNull = (pMode == 0);
    int startMode = ReadMode(pMode, isNull);
    int changed = 0;

    if (*(int*)(self + 0x8AC) != 2) {
        typedef void (*VFn)(void*, int);
        switch (ReadMode(pMode, isNull)) {
        case 4:
        case 5:
        case 25:
        case 224: {
            float zero = lbl_8027BEB8;
            int atRest = 0;
            if (*(float*)(self + 0x5A4) == zero) {
                atRest = (*(float*)(self + 0x5A8) == zero);
            }
            if (atRest == 0) {
                char* vt = *(char**)(self + 0x260);
                ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 191);
            } else {
                char* vt = *(char**)(self + 0x260);
                ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 61);
            }
            break;
        }
        case 57:
            if (ReadModeTime((const char*)pMode, isNull) > *(float*)(self + 0x348)) {
                char* vt = *(char**)(self + 0x260);
                ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 61);
            }
            break;
        case 58:
            if (ReadModeTime((const char*)pMode, isNull) > *(float*)(self + 0x34C)) {
                char* vt = *(char**)(self + 0x260);
                ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 61);
            }
            break;
        case 1:
        case 24: {
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 61);
            break;
        }
        case 220:
        case 223: {
            float zero = lbl_8027BEB8;
            int nextMode = 61;
            int atRest = 0;
            if (*(float*)(self + 0x5A4) == zero) {
                atRest = (*(float*)(self + 0x5A8) == zero);
            }
            if (atRest == 0) {
                Vec3 fwd;
                ForwardInWorld__6CActorCFv(&fwd, self);
                const Vec3* dir = (const Vec3*)(self + 0x5C0);
                const Vec3* pf = &fwd;
                float dot = dir->x * fwd.x + dir->y * pf->y + dir->z * pf->z;
                if (dot > lbl_8027BEBC) {
                    nextMode = 191;
                }
            }
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), nextMode);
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
