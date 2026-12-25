extern "C" {
extern const float lbl_80281E58;
void* Player__6CLevelCFi(void* level, int index);
void Update__Q26Bosses5CSumoFf(void* self, float arg);
static inline bool HasPtr(const void* p) { return p != 0; }

struct SM { int state; char pad[0x20]; int timer; };
struct SMPtr {
    SM* ptr;
    inline bool IsNull() const { return ptr == 0; }
    inline bool IsValid() const { return ptr != 0; }
    inline SM* operator->() const { return ptr; }
    inline int GetState2() const { return IsNull() ? 0 : ptr->state; }
};

struct CActor {
    char pad0[0x144];
    SM* m_pSM;
    inline bool IsNull() const { return m_pSM == 0; }
    inline bool IsValid() const { return m_pSM != 0; }
    inline int GetState() const { return IsNull() ? 0 : m_pSM->state; }
};
void fn_801B2FCC(char* self, float arg) {
    char* player = (char*)Player__6CLevelCFi(*(void**)(self + 0x58), 0);
    float* p512 = *(float**)(player + 0x200);
    int dead = (p512 == 0 || p512[1] <= lbl_80281E58);
    if (dead != 0) {
        CActor* actor = (CActor*)self;
        if (actor->GetState() != 1 && actor->GetState() != 25) {
            if (actor->IsValid()) actor->m_pSM->timer = 0;
                typedef void (*VFn)(void*, int);
                char* vt = *(char**)(self + 0x260);
                ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 25);
        }
    }
    Update__Q26Bosses5CSumoFf(self, arg);
}
}
