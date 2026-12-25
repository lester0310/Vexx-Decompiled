extern "C" {
extern void* _g_JinxedGame;
int IsActive__17CVexxFireBallMode(void*);
void Activate__17CVexxFireBallModeFi(void*, int);
int fn_80180470(void*);
}

class CPlayerObject {
public:
    int AttemptToHandleMightyGauntlets();
};

int CPlayerObject::AttemptToHandleMightyGauntlets() {
    char* p = (char*)this;
    int kind = 0;
    char* actor = *(char**)(p + 0x144);
    if (actor != 0) {
        kind = *(int*)actor;
    }

    if (kind != 0x1B) {
        void* fbMode = p + 0xDA0;
        if (IsActive__17CVexxFireBallMode(fbMode)) {
            Activate__17CVexxFireBallModeFi(fbMode, 0);
        } else if (fn_80180470(this)) {
            int kind2 = 0;
            char* actor2 = *(char**)(p + 0x144);
            if (actor2 != 0) {
                kind2 = *(int*)actor2;
            }
            if (kind2 == 0x18 && *(int*)((char*)_g_JinxedGame + 0x114) != 0) {
                char* vtable = *(char**)(p + 0x260);
                short offset = *(short*)(vtable + 0x260);
                typedef void (*Callback)(void*, int);
                Callback callback = *(Callback*)(vtable + 0x264);
                callback(p + offset, 0xF2);
            } else {
                char* vtable = *(char**)(p + 0x260);
                short offset = *(short*)(vtable + 0x260);
                typedef void (*Callback)(void*, int);
                Callback callback = *(Callback*)(vtable + 0x264);
                callback(p + offset, 0xF0);
            }
        }
    }

    return 1;
}
