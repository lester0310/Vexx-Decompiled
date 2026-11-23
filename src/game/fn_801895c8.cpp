struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_802A7AA4;

void fn_801895C8(char* self) {
    vector3* v37ec = (vector3*)(self + 0x37ec);
    vector3* v37e0 = (vector3*)(self + 0x37e0);

    vector3 res;
    vector3 scaled;
    vector3 diff;

    diff.y = v37e0->y - v37ec->y;
    diff.x = v37e0->x - v37ec->x;
    diff.z = v37e0->z - v37ec->z;

    scaled.z = diff.z * lbl_802A7AA4;
    scaled.x = diff.x * lbl_802A7AA4;
    scaled.y = diff.y * lbl_802A7AA4;

    res.x = v37ec->x + scaled.x;
    res.y = v37ec->y + scaled.y;
    res.z = v37ec->z + scaled.z;

    *v37ec = res;
}
}
