struct vector3 {
    float x, y, z;
};

static inline vector3* AsVec(char* p) { return (vector3*)p; }

extern "C" {
extern const float lbl_802A7AA4;

void BlendRelativeHandMidpoint__13CPlayerObjectFv(char* self) {
    vector3* v37ec = AsVec(self + 0x37ec);
    vector3* v37e0 = AsVec(self + 0x37e0);
    vector3 res;
    vector3 scaled;
    vector3 diff;

    float dx = v37e0->x - v37ec->x;
    float ay = v37ec->y;
    float dz = v37e0->z - v37ec->z;
    float dy = v37e0->y - ay;
    diff.x = dx;
    diff.y = dy;
    diff.z = dz;
    float sx = diff.x * lbl_802A7AA4;
    float sy = diff.y * lbl_802A7AA4;
    float sz = diff.z * lbl_802A7AA4;
    scaled.x = sx;
    scaled.y = sy;
    scaled.z = sz;
    // Two-set pointer lever: the dead set is deleted by flow, but the pointer
    // still has two sets at sched1 (unknown alias base), so the y/z reloads
    // below stay after the stack stores; x is reused via self+0x37ec.
    v37ec = (vector3*)self;
    v37ec = (vector3*)(self + 0x37ec);
    float rx = v37ec->x + scaled.x;
    float ry = v37ec->y + scaled.y;
    float rz = v37ec->z + scaled.z;
    res.x = rx;
    res.y = ry;
    res.z = rz;

    *v37ec = res;
}
}
