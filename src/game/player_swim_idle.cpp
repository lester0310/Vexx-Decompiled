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
};

extern "C" {
extern const float lbl_8027A558;
extern const float lbl_8027A55C;

void* GetJinxedCamera__13CPlayerObjectFv(void* self);
unsigned int FollowBehavior__13CJinxedCameraCFv(void* level);
void ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(void* level, FixedVec* outList, const BBox* box, int flags);
void fn_801ACC84(void* target, float val);

void fn_80177EDC(char* self) {
    void* target = GetJinxedCamera__13CPlayerObjectFv(self);
    if ((FollowBehavior__13CJinxedCameraCFv(*(void**)(self + 0x58)) & 0x10) == 0) {
        if (target != 0) {
            float t = *(float*)((char*)GetJinxedCamera__13CPlayerObjectFv(self) + 0x758);
            float margin = lbl_8027A558;
            float r = t + margin;
            const Vec3* pos = (const Vec3*)(self + 0x48);
            BBox box;
            BBox* pb = &box;
            box.min.x = pos->x - r;
            pb->max.x = pos->x + r;
            pb->min.y = pos->y - r;
            pb->max.y = pos->y + r;
            pb->min.z = pos->z - r;
            pb->max.z = pos->z + r;

            FixedVec list;
            list.begin = list.buf;
            list.end = list.buf;
            list.cap = list.buf + 50;
            ListCollidingActors__6CLevelCFR22CQuickVector_P6CActor_RCQ212Intersection4CBoxi(*(void**)(self + 0x58), &list, pb, 32);

            float val = lbl_8027A55C;
            if (list.begin != list.end) {
                val = margin;
            }
            fn_801ACC84(GetJinxedCamera__13CPlayerObjectFv(self), val);
        }
    } else if (target != 0) {
        fn_801ACC84(target, lbl_8027A55C);
    }
}
}
