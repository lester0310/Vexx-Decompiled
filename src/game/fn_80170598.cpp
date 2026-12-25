// Vexx (GJXP51) - Span Area 1: PoleClimbOnAdvance__13CPlayerObjectFR6CActorf
// Address: 0x80170598 - 0x801706D0 (size 0x138)

struct Vec3 {
    float x, y, z;
    void operator-=(const Vec3& o) { float ox = o.x, oy = o.y, oz = o.z; x -= ox; y -= oy; z -= oz; }
    void operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; }
};
extern "C" {
void SetPosition__6CActorFRC7vector3(void* self, const Vec3* pos);
void* Mesh__6CActorFv(void* self);
void PoleClimbOnAdvance__13CPlayerObjectFR6CActorf(void* self) {
    char* s = (char*)self;
    char* p = *(char**)(s + 0xa90);
    if (((*(unsigned*)(p + 0x21c) | *(unsigned*)(p + 0x220)) & 0x400) == 0) {
        Vec3* last = (Vec3*)(s + 0x3880);
        Vec3* pp = (Vec3*)(p + 0x48);
        float px = pp->x;
        float py = pp->y;
        float pz = pp->z;
        float ly = last->y;
        float lz = last->z;
        float lx = last->x;
        Vec3 d; d.x = px - lx; d.y = py - ly; d.z = pz - lz;
        Vec3 v = *(Vec3*)(s + 0x48);
        v += d;
        SetPosition__6CActorFRC7vector3(s, &v);
        *last = *(Vec3*)(*(char**)(s + 0xa90) + 0x48);
    }
    char* r = (char*)Mesh__6CActorFv(s);
    void* vt = *(void**)(r + 0x58);
    int (*fn)(void*) = (int (*)(void*))(*(void**)((char*)vt + 0x104));
    if (fn(r + *(short*)((char*)vt + 0x100)) != 0) {
        void* vt2 = *(void**)(s + 0x260);
        ((void (*)(void*, int))(*(void**)((char*)vt2 + 0x264)))(
            s + *(short*)((char*)vt2 + 0x260), 80);
    }
}
}
