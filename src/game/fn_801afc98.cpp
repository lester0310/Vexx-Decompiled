// Vexx (GJXP51) - Span Area 1: fn_801afc98
// Address: 0x801AFC98 - 0x801AFD84 (size 0xEC)
// Symbol: Update__Q26Bosses10CBaseMummyFf (Update__Q26Bosses10CBaseMummyFf)

extern "C" {
extern const char* lbl_8028120C;

void* Player__6CLevelCFi(void*, int);
int size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(const void*);
void* Region__6CActorCFi(void*, int);
int x_strcmp__FPCcT0(const char*, const char*);
int MoveTowardsTarget__9CCreatureFf(void*, float);
void Update__9CCreatureFf(void*, float);

void Update__Q26Bosses10CBaseMummyFf(void* self, float dt) {
    char pad[3];
    (void)pad;

    char* p = (char*)self;
    void* level = *(void**)(p + 0x58);
    if (Player__6CLevelCFi(level, 0) == 0) {
        return;
    }

    if (*(void**)(p + 0x584) == 0) {
        void* listPtr = *(void**)(p + 0x208);
        int total;
        if (listPtr != 0) {
            total = size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor((char*)listPtr + 0x3C);
        } else {
            total = 0;
        }

        for (int i = 0; i < total; ++i) {
            char* item = (char*)Region__6CActorCFi(self, i);
            if (item != 0) {
                const char* itemName = *(const char**)(item + 0x74);
                if (x_strcmp__FPCcT0((const char*)&lbl_8028120C, itemName) == 0) {
                    *(void**)(p + 0x584) = item;
                    break;
                }
            }
        }
    }

    char* vtable = *(char**)(p + 0x260);
    short offset = *(short*)(vtable + 0x3D0);
    typedef void (*VFunc)(void*, float);
    VFunc vfunc = *(VFunc*)(vtable + 0x3D4);
    vfunc(p + offset, dt);

    MoveTowardsTarget__9CCreatureFf(self, dt);
    Update__9CCreatureFf(self, dt);
}
}
