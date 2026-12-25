struct Vec3 {
    float x, y, z;
};

extern "C" {
int FollowBehavior__13CJinxedCameraCFv(void*);
int SurfaceIsWall__13CPlayerObjectCF7vector3(void*, const Vec3*);
void HandleCollisionFromActor__6CActorFR6CActorRC10CCollision(void*, void*, void*);

static inline void VCall320(void* target, void* player, void* arg2) {
    char* vtable = *(char**)((char*)target + 0x260);
    short offset = *(short*)(vtable + 0x320);
    typedef void (*Func)(void*, void*, void*);
    Func func = *(Func*)(vtable + 0x324);
    func((char*)target + offset, player, arg2);
}

static inline void VCall260(void* player, int arg) {
    char* vtable = *(char**)((char*)player + 0x260);
    short offset = *(short*)(vtable + 0x260);
    typedef void (*Func)(void*, int);
    Func func = *(Func*)(vtable + 0x264);
    func((char*)player + offset, arg);
}

void HandleCollisionFromActor__13CPlayerObjectFR6CActorRC10CCollision(void* self, void* arg2, void* arg3) {
    if ((FollowBehavior__13CJinxedCameraCFv(*(void**)((char*)self + 0x58)) & 0x10) != 0) {
        void* cam = *(void**)((char*)self + 0x58);
        void* target = *(void**)((char*)cam + 0x3AC);
        VCall320(target, self, arg2);
    } else {
        int cond = 0;
        int r28 = *(int*)((char*)arg3 + 0x64);
        int type = 0;
        void* p144 = *(void**)((char*)self + 0x144);
        if (p144 != 0) {
            type = *(int*)p144;
        }
        if (type == 0x1E) {
            int flag = 1;
            if ((*(int*)((char*)arg2 + 0x34) & 0x100) == 0) {
                flag = 0;
            }
            if (flag != 0) {
                Vec3 vec = *(Vec3*)((char*)arg3 + 0x24);
                if (SurfaceIsWall__13CPlayerObjectCF7vector3(self, &vec) == 0 && r28 == 0) {
                    cond = 1;
                }
            }
        }
        if (cond != 0) {
            *(int*)((char*)self + 0x84C) = 1;
            VCall260(self, 1);
        }
    }
    HandleCollisionFromActor__6CActorFR6CActorRC10CCollision(self, arg2, arg3);
}
}
