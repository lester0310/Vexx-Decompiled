extern "C" {
extern const char* lbl_802A7C98;
extern const float lbl_802829BC;

int x_strcmp__FPCcT0(const char*, const char*);
void HandleDamage__9CCreatureFR11CDamageInfoi(void*, void*, void*);

namespace Bosses {
struct CMonsterYabu {
    void HandleDamage(void* damageInfo, void* arg3);
};
}

struct Array {
    char** data;
    inline char* operator[](int i) {
        return *(char**)((char*)data + (i << 2));
    }
};

void Bosses::CMonsterYabu::HandleDamage(void* damageInfo, void* arg3) {
    char* self = (char*)this;
    char* info = (char*)damageInfo;
    int idx = *(int*)(info + 16);
    if (idx != 0 && (idx = *(int*)(idx + 100)) >= 0) {
        int mode = 0;
        int* pMode = *(int**)(self + 324);
        if (pMode != 0)
            mode = *pMode;
        if (mode == 29) {
            char* p164 = *(char**)(self + 164);
            Array* table = (Array*)(p164 + 12);
            char* item = (*table)[idx];
            const char* str = *(const char**)(item + 40);
            if (x_strcmp__FPCcT0(lbl_802A7C98, str) == 0) {
                char* vptr = *(char**)(self + 608);
                short off = *(short*)(vptr + 608);
                void (*fn)(void*, int) = *(void (**)(void*, int))(vptr + 612);
                fn(self + off, 30);
            }
        }
    }

    *(float*)info = lbl_802829BC;
    HandleDamage__9CCreatureFR11CDamageInfoi(self, damageInfo, arg3);
}
}
