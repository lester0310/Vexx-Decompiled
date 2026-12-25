extern "C" {
extern float lbl_80282CB8;

void* Player__6CLevelCFi(void* level, int index);
void* __cl__Ct8safe_ptr1Z6CActor(void* sp);

static inline void CheckPlayerAndTransition(char* self) {
    typedef int (*VFn0)(void*);
    typedef int (*VFn1)(void*, int);
    char* vt = *(char**)(self + 0x260);
    if (((VFn0)*(void**)(vt + 0x764))(self + *(short*)(vt + 0x760)) != 0) {
        vt = *(char**)(self + 0x260);
        ((VFn1)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 22);
    } else {
        char* player = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);
        char* p200 = *(char**)(player + 0x200);
        float val = (p200 != 0) ? *(float*)(p200 + 0x18) : lbl_80282CB8;
        if (val > lbl_80282CB8) {
            if (*(int*)(self + 0x5FC) != 0) {
                *(int*)(self + 0x5FC) = 0;
                vt = *(char**)(self + 0x260);
                ((VFn1)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 13);
            }
        } else {
            *(int*)(self + 0x5FC) = 1;
        }
    }
}

void AdvanceIdle2Mode__Q26Bosses12CNormalYabu2Ff(char* self) {
    if (*(int*)(self + 0x638) != 0) {
        CheckPlayerAndTransition(self);
    } else {
        int transitioned = 0;
        if (*(int*)(self + 0x640) == 0) {
            char* other = (char*)__cl__Ct8safe_ptr1Z6CActor(self + 0x628);
            if (other == 0 || *(unsigned char*)(other + 0x594) != 0) {
                typedef int (*VFn1)(void*, int);
                char* vt = *(char**)(self + 0x260);
                transitioned = ((VFn1)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 28);
            }
        }
        if (transitioned == 0) {
            CheckPlayerAndTransition(self);
        }
    }
}
}
