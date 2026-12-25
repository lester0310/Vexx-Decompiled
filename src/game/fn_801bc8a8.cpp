
struct Vec3 {
    float x, y, z;
};

struct Node8 {
    int key;
    char* actor;
};

struct NodeVec {
    void* alloc;
    Node8* begin;
    Node8* end;
};

extern "C" {
extern char m_pCitadelRegion__Q26Bosses9CBaseYabu;

Node8* fn_80254E48(Node8* begin, Node8* end, Node8* target);
void GetReappearPoint__Q26Bosses15CBaseNormalYabuFR7vector3(void* self, Vec3* outPos);
void SetPosition__6CActorFRC7vector3(void* actor, const Vec3* pos);
int x_rand2__Fii(int lo, int hi);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* out, const void* quat);
void* __cl__Ct8safe_ptr1Z6CActor(const void* sp);
float fn_800D5650(void* self, void* target);
void ResetTargets__10CGeneralAiFv(void* self);
void SetRendered__6CActorFi(void* self, int rendered);

static inline void BuildAnglesW(Vec3* out, const void* q) {
    BuildAngles__15CSchizoRotationFRC10quaternion(out, q);
}
void EnterReappearMode__Q26Bosses12CNormalYabu2Fv(char* self) {
    Vec3 pos;
    Vec3 ang;

    if (*(int*)(self + 0x638) != 0) {
        NodeVec* nv = (NodeVec*)(self + 0x610);
        Node8* chosen = fn_80254E48(nv->begin, nv->end, nv->begin + 1);
        *(Node8**)(self + 0x620) = chosen;
        pos = *(const Vec3*)(chosen->actor + 0x48);
        pos.y = *(float*)(self + 0xAC);
        SetPosition__6CActorFRC7vector3(self, &pos);
    } else {
        NodeVec* nv;
        if (*(int*)(self + 0x63C) == 0 || ((nv = (NodeVec*)(self + 0x610))->end <= nv->begin)) {
            GetReappearPoint__Q26Bosses15CBaseNormalYabuFR7vector3(self, &pos);
            pos.y = *(float*)(self + 0xAC);
            SetPosition__6CActorFRC7vector3(self, &pos);
        } else {
            int count = (int)(nv->end - nv->begin);
            int idx = x_rand2__Fii(0, count - 1);
            Node8* chosen = fn_80254E48(nv->begin, nv->end, nv->begin + idx);
            *(Node8**)(self + 0x620) = chosen;
            const Vec3* pPos = (const Vec3*)(chosen->actor + 0x48);
            SetPosition__6CActorFRC7vector3(self, pPos);
            SetPosition__6CActorFRC7vector3(*(void**)(self + 0x624), pPos);
        }
    }

    *(unsigned char*)(self + 0x32) |= 2;
    Vec3* rot = (Vec3*)(self + 0x108);
    if (*(int*)(self + 0xF4) != 0) {
        *(int*)(self + 0xF4) = 0;
        BuildAnglesW(&ang, self + 0xF8);
        ((int*)rot)[0] = ((int*)&ang)[0]; ((int*)rot)[1] = ((int*)&ang)[1]; ((int*)rot)[2] = ((int*)&ang)[2];
    }

    void* target = __cl__Ct8safe_ptr1Z6CActor(&m_pCitadelRegion__Q26Bosses9CBaseYabu);
    rot->y += fn_800D5650(self, target);
    *(unsigned int*)(self + 0x21C) |= 2;
    ResetTargets__10CGeneralAiFv(self);
    SetRendered__6CActorFi(self, 1);
}
}
