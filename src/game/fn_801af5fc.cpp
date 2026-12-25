struct vector3 {
    float x;
    float y;
    float z;
    vector3() {}
};

extern "C" {
extern const float lbl_802831A4;
extern const float lbl_80281578;

int HasReachedMoveTarget__10CGeneralAiCFf(float);
float SignedDistanceToBoundary__7CRegionCFRC7vector3(void*, void*);

void AdvanceLockedOnMode__Q26Bosses10CMummyBallFf(char* self) {
    if (HasReachedMoveTarget__10CGeneralAiCFf(lbl_802831A4) != 0) {
        char* other = *(char**)(self + 1412);
        vector3* pos_self = (vector3*)(self + 72);
        vector3* pos_other = (vector3*)(other + 72);
        vector3 diff;
        float dy = pos_self->y - pos_other->y;
        float dx = pos_self->x - pos_other->x;
        float dz = pos_self->z - pos_other->z;
        diff.x = dx;
        diff.y = dy;
        diff.z = dz;
        float dist_sq = dz * dz + (dx * dx + dy * dy);
        float r = SignedDistanceToBoundary__7CRegionCFRC7vector3(other, pos_self);
        float denom = r * r + dist_sq;
        float ratio = dist_sq / denom;
        typedef void (*Fn)(void*, int);
        if (ratio > lbl_80281578) {
            *(int*)(self + 1440) = 1;
            char* vtable = *(char**)(self + 608);
            short off = *(short*)(vtable + 608);
            Fn fn = *(Fn*)(vtable + 612);
            fn(self + off, 0);

            vtable = *(char**)(self + 608);
            off = *(short*)(vtable + 608);
            fn = *(Fn*)(vtable + 612);
            fn(self + off, 20);
        } else {
            char* vtable = *(char**)(self + 608);
            short off = *(short*)(vtable + 608);
            Fn fn = *(Fn*)(vtable + 612);
            fn(self + off, 5);
        }
    }
}
}
