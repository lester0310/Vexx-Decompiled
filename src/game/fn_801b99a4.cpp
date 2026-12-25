extern "C" { extern const float lbl_802829A4; }
// Vexx (GJXP51) - Span Area 1: fn_801b99a4
struct vector3 {
    float x, y, z;
    void operator*=(float s) { x *= s; y *= s; z *= s; }
    void operator+=(const vector3& o) { x += o.x; y += o.y; z += o.z; }
    void operator-=(const vector3& o) { x -= o.x; y -= o.y; z -= o.z; }
};

struct matrix4 {
    float m[4][4];
    inline void GetPos(vector3& v) const {
        v.x = m[3][0];
        v.y = m[3][1];
        v.z = m[3][2];
    }
};

struct SubState {
    int mode;
    char pad[0xC];
    float value;
};

struct ActorObj {
    char pad[324];
    SubState* sub;
    inline bool IsNull() const { return sub == 0; }
    inline int GetMode() const { return !IsNull() ? sub->mode : 0; }
    inline float GetSubFloat() const { return !IsNull() ? sub->value : lbl_802829A4; }
};

extern "C" {
int x_strcmp__FPCcT0(const char*, const char*);
void SetHealth__6CActorFfii(void*, int, int, float);
void GetHotPoint__6CActorCFiR7matrix4(void*, int, matrix4*);
void* SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(void*, const char*, const char*, const vector3*, const vector3*);
void SetPosition__6CActorFRC7vector3(void*, const vector3*);
void* Player__6CLevelCFi(void*, int);
extern vector3 m_ZeroVector__6CActor;
float x_frand__Fff(float, float);
void* __cl__Ct8safe_ptr1Z6CActor(void*);
void AddPhysics__6CActorFv(void*);
void fn_801D3518(void*, int);
void HandleHey__6CActorFR6CActorP6CActorPCcf(void*, void*, void*, const char*, float);

extern const char* lbl_802A7C8C;
extern const char* lbl_802A7C90;
extern void* lbl_802A7C94;
extern void* m_pCitadelRegion__Q26Bosses9CBaseYabu;
extern const char lbl_80282980[];
extern const char lbl_80273F64[];
extern const float lbl_80282994;
extern const float lbl_802829A0;
extern const float lbl_802829A4;
extern const float lbl_802829A8;
extern const float lbl_802829AC;
extern const float lbl_802829B0;

void HandleHey__Q26Bosses12CMonsterYabuFR6CActorP6CActorPCcf(void* self, void* r4, void* r5, const char* name, float f1) {
    if (name != 0) {
        if (x_strcmp__FPCcT0(name, lbl_802A7C8C) == 0) {
            ActorObj* obj = (ActorObj*)self;
            if (obj->GetMode() == 32 || (obj->GetMode() == 12 && (float)*(int*)((char*)self + 1696) < lbl_802829A0 && obj->GetSubFloat() < lbl_80282994)) {
                        void* p512 = *(void**)((char*)self + 512);
                        float health;
                        if (p512 != 0) {
                            health = *(float*)((char*)p512 + 4);
                        } else {
                            health = lbl_802829A4;
                        }
                        float newH = health - lbl_802829A0;
                        if (newH < lbl_802829A0) {
                            *(char*)((char*)self + 941) = 1;
                        }
                        char* vtbl = *(char**)((char*)self + 608);
                        char* adj = (char*)self + *(short*)(vtbl + 608);
                        (*(void (**)(void*, int))(vtbl + 612))(adj, 33);
                        SetHealth__6CActorFfii(self, 1, 1, newH);
                        *(char*)((char*)self + 940) = 1;
                        *(float*)((char*)self + 936) = lbl_802829A4;
            }
        } else if (x_strcmp__FPCcT0(name, lbl_802A7C90) == 0) {
            matrix4 mat;
            GetHotPoint__6CActorCFiR7matrix4(self, *(int*)((char*)self + 1692), &mat);
            vector3 pos;
            mat.GetPos(pos);

            void* actor = SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(self, lbl_80282980, lbl_80273F64, 0, 0);
            SetPosition__6CActorFRC7vector3(actor, &pos);

            char* vtbl_a = *(char**)((char*)actor + 608);
            char* adj_a = (char*)actor + *(short*)(vtbl_a + 104);
            (*(void (**)(void*, int, void*, void*))(vtbl_a + 108))(adj_a, 6, actor, lbl_802A7C94);

            void* level = *(void**)((char*)self + 88);
            void* player = Player__6CLevelCFi(level, 0);
            void* phys = *(void**)((char*)player + 276);
            vector3 vel = phys ? *(vector3*)((char*)phys + 28) : m_ZeroVector__6CActor;

            const vector3* actorPos = (const vector3*)((char*)actor + 72);
            float r = x_frand__Fff(lbl_802829AC, lbl_802829B0);
            vel *= r;

            void* pActor = Player__6CLevelCFi(*(void**)((char*)self + 88), 0);
            vel += *(vector3*)((char*)pActor + 72);
            vel -= *actorPos;

            void* sActor = __cl__Ct8safe_ptr1Z6CActor(&m_pCitadelRegion__Q26Bosses9CBaseYabu);
            float speed = lbl_802829A0 / lbl_802829A8;
            vel.y = *(float*)((char*)sActor + 76) + lbl_802829A0 - actorPos->y;
            vel *= speed;

            if (*(void**)((char*)actor + 276) == 0) {
                AddPhysics__6CActorFv(actor);
            }

            void* aPhys = *(void**)((char*)actor + 276);
            *(vector3*)((char*)aPhys + 28) = vel;

            fn_801D3518((char*)self + 1368, 0);
        }
    }

    HandleHey__6CActorFR6CActorP6CActorPCcf(self, r4, r5, name, f1);
}
}
