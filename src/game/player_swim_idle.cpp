struct Vec3 {
    float x, y, z;
};

struct BBox {
    Vec3 min;
    Vec3 max;
};

struct FixedVec {
    void** begin;
    void** end;
    void** cap;
    void* buf[50];

    inline FixedVec() {
        begin = buf;
        end = buf;
        cap = buf + 50;
    }
};

extern "C" {
extern const float lbl_8027A558;
extern const float lbl_8027A55C;

void* fn_80197AB0(void* self);
unsigned int FollowBehavior__13CJinxedCameraCFv(void* level);
void fn_8004FE84(void* level, FixedVec* outList, const BBox* box, int flags);
void fn_801ACC84(void* target, float val);

void fn_80177EDC(char* self) {
    void* target = fn_80197AB0(self);
    if ((FollowBehavior__13CJinxedCameraCFv(*(void**)(self + 0x58)) & 0x10) == 0) {
        if (target != 0) {
            float margin = lbl_8027A558;
            float r = *(float*)((char*)fn_80197AB0(self) + 0x758) + margin;
            const Vec3* pos = (const Vec3*)(self + 0x48);
            BBox box;
            box.min.x = pos->x - r;
            box.max.z = pos->z + r;
            box.max.y = pos->y + r;
            box.max.x = pos->x + r;
            box.min.y = pos->y - r;
            box.min.z = pos->z - r;

            FixedVec list;
            volatile char pad[16];
            fn_8004FE84(*(void**)(self + 0x58), &list, &box, 32);

            float val = lbl_8027A55C;
            if (list.begin != list.end) {
                val = margin;
            }
            fn_801ACC84(fn_80197AB0(self), val);
        }
    } else if (target != 0) {
        fn_801ACC84(target, lbl_8027A55C);
    }
}
}
