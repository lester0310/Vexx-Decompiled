struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_802825A4; // 2.75f
extern const float lbl_802825A8; // 0.0f
extern char m_pCitadelRegion__Q26Bosses9CBaseYabu;

char* __rf__17safe_ptrCFv(void* sp);
void SetActive__6CActorFi(void* actor, int active);
void SetPosition__6CActorFRC7vector3(void* actor, const Vec3* pos);
char* __cl__Ct8safe_ptr1Z6CActor(const void* sp);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* out, const void* quat);
float x_atan2__Fff(float y, float x);
void SetHealth__6CActorFfii(void* self, int a, int b, float f);

void TransformIntoMonsterYabu__Q26Bosses12CNormalYabu1Fv(char* self) {
    struct {
        Vec3 pos;
        int pad0;
        Vec3 diff;
        int pad1;
        Vec3 ang;
        int pad2[2];
    } loc;

    char* sp = self + 0x61C;
    const float* pk = &lbl_802825A4;
    SetActive__6CActorFi(__rf__17safe_ptrCFv(sp), 1);

    int idx = *(int*)(self + 0x5C8);
    int off = idx * 12 + 0x580;
    loc.pos = *(Vec3*)(self + off);
    loc.pos.y += *pk;
    SetPosition__6CActorFRC7vector3(__rf__17safe_ptrCFv(sp), &loc.pos);

    loc.diff = loc.pos;
    char* target = __cl__Ct8safe_ptr1Z6CActor(&m_pCitadelRegion__Q26Bosses9CBaseYabu);
    const Vec3* tPos = (const Vec3*)(target + 0x48);
    float zero = lbl_802825A8;
    loc.diff.x -= tPos->x;
    loc.diff.y -= tPos->y;
    loc.diff.z -= tPos->z;
    loc.diff.y = zero;

    char* obj = __rf__17safe_ptrCFv(sp);
    *(unsigned char*)(obj + 0x32) |= 2;
    if (*(int*)(obj + 0xF4) != 0) {
        *(int*)(obj + 0xF4) = 0;
        BuildAngles__15CSchizoRotationFRC10quaternion(&loc.ang, obj + 0xF8);
        int a0 = ((int*)&loc.ang)[0];
        int a1 = ((int*)&loc.ang)[1];
        int a2 = ((int*)&loc.ang)[2];
        int* d = (int*)(obj + 0x108);
        d[0] = a0;
        d[1] = a1;
        d[2] = a2;
    }

    Vec3* rot = (Vec3*)(obj + 0x108);
    rot->y = x_atan2__Fff(loc.diff.x, loc.diff.z);
    *(unsigned char*)(self + 0x3AD) = 1;
    SetHealth__6CActorFfii(self, 1, 1, zero);

    char* other = __rf__17safe_ptrCFv(self + 0x610);
    typedef void (*VFn0)(void*);
    char* vt = *(char**)(other + 0x260);
    ((VFn0)*(void**)(vt + 0x1BC))(other + *(short*)(vt + 0x1B8));
}
}
