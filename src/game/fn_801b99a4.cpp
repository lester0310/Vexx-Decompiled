// Vexx (GJXP51) - Span Area 1: fn_801b99a4
// Address: 0x801B99A4 - 0x801B9D48 (size 0x3A4)

struct vector3 {
    float x, y, z;
};

struct matrix4 {
    float m[4][4];
};

extern "C" {
int x_strcmp__FPCcT0(const char*, const char*);
void fn_800CB864(void*, int, int, float);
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
extern void* lbl_8031EB48;

void fn_801B99A4(void* self, void* r4, void* r5, const char* name, float f1) {
    if (name != 0) {
        if (x_strcmp__FPCcT0(name, lbl_802A7C8C) == 0) {
            void* obj324 = *(void**)((char*)self + 324);
            int val0 = obj324 ? *(int*)obj324 : 0;
            if (val0 == 32 || val0 == 12) {
                if ((float)*(int*)((char*)self + 1696) < 1.0f) {
                    float f16 = obj324 ? *(float*)((char*)obj324 + 16) : 0.0f;
                    if (f16 < 2.3f) {
                        void* p512 = *(void**)((char*)self + 512);
                        float health = p512 ? *(float*)((char*)p512 + 4) : 0.0f;
                        float newH = health - 1.0f;
                        if (newH < 1.0f) {
                            *(char*)((char*)self + 941) = 1;
                        }
                        char* vtbl = *(char**)((char*)self + 608);
                        char* adj = (char*)self + *(short*)(vtbl + 608);
                        (*(void (**)(void*, int))(vtbl + 612))(adj, 33);
                        fn_800CB864(self, 1, 1, newH);
                        *(char*)((char*)self + 940) = 1;
                        *(float*)((char*)self + 936) = 0.0f;
                    }
                }
            }
        } else if (x_strcmp__FPCcT0(name, lbl_802A7C90) == 0) {
            matrix4 mat;
            GetHotPoint__6CActorCFiR7matrix4(self, *(int*)((char*)self + 1692), &mat);
            vector3 pos;
            pos.x = mat.m[3][0];
            pos.y = mat.m[3][1];
            pos.z = mat.m[3][2];

            void* actor = SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(self, "Fire", "", 0, 0);
            SetPosition__6CActorFRC7vector3(actor, &pos);

            char* vtbl_a = *(char**)((char*)actor + 608);
            char* adj_a = (char*)actor + *(short*)(vtbl_a + 104);
            (*(void (**)(void*, int, void*, void*))(vtbl_a + 108))(adj_a, 6, actor, lbl_802A7C94);

            void* level = *(void**)((char*)self + 88);
            void* player = Player__6CLevelCFi(level, 0);
            void* phys = *(void**)((char*)player + 276);
            vector3 vel = phys ? *(vector3*)((char*)phys + 28) : m_ZeroVector__6CActor;

            float r = x_frand__Fff(*(float*)((char*)self + 1372), *(float*)((char*)self + 1376));
            vel.x *= r;
            vel.y *= r;
            vel.z *= r;

            void* pActor = Player__6CLevelCFi(*(void**)((char*)self + 88), 0);
            vel.x += *(float*)((char*)pActor + 72);
            vel.y += *(float*)((char*)pActor + 76);
            vel.z += *(float*)((char*)pActor + 80);

            vel.x -= *(float*)((char*)actor + 72);
            vel.y -= *(float*)((char*)actor + 76);
            vel.z -= *(float*)((char*)actor + 80);

            void* sActor = __cl__Ct8safe_ptr1Z6CActor(&lbl_8031EB48);
            float speed = 1.0f / 0.22f;
            float dy = *(float*)((char*)sActor + 76) + 1.0f - *(float*)((char*)actor + 76);

            vel.z *= speed;
            vel.x *= speed;
            vel.y = dy * speed;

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
