struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027DBB0; // 0.0f
extern const float lbl_8027DBB4; // 0.25f
extern const float lbl_8027DBB8; // 6.28319f
extern const char* lbl_802A7B6C; // actor type name string

char* SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(void* parent, const char* name, const char* type, const Vec3* pos, const Vec3* rot);
float x_frand__Fff(float min, float max);
void x_sincos__FfRfRf(float angle, float& s, float& c);
void AddPhysics__6CActorFv(void* actor);

void fn_8019F818(char* self, char* parent) {
    volatile char pad[48];

    if (parent != 0) {
        float zero = lbl_8027DBB0;
        *(int*)(self + 972) += 1;
        Vec3 pos;
        pos.x = zero;
        pos.y = zero;
        pos.z = zero;
        pos.y = *(float*)(parent + 76) + lbl_8027DBB4;

        char* actor = SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(
            parent, lbl_802A7B6C, *(const char**)(self + 912), &pos, 0
        );

        *(int*)(actor + 548) |= 8;

        float s;
        float c;
        x_sincos__FfRfRf(x_frand__Fff(zero, lbl_8027DBB8), s, c);

        float speed = x_frand__Fff(*(float*)(self + 944), *(float*)(self + 944) + *(float*)(self + 948));

        Vec3 vel;
        vel.x = s * speed;
        vel.z = c * speed;
        vel.y = x_frand__Fff(*(float*)(self + 944), *(float*)(self + 944) + *(float*)(self + 948));

        char* phys = *(char**)(actor + 276);
        if (phys == 0) {
            AddPhysics__6CActorFv(actor);
            phys = *(char**)(actor + 276);
        }
        *(Vec3*)(phys + 28) = vel;
    } else {
        float zero = lbl_8027DBB0;
        *(int*)(self + 972) += 1;
        float minR = *(float*)(self + 916);
        if (minR <= zero) {
            SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(
                self, lbl_802A7B6C, *(const char**)(self + 912), 0, 0
            );
            return;
        }

        float maxR = *(float*)(self + 920);
        if (maxR >= minR) {
            return;
        }

        float ang = x_frand__Fff(zero, lbl_8027DBB8);
        float dist = x_frand__Fff(maxR, minR);
        float s;
        float c;
        x_sincos__FfRfRf(ang, s, c);

        Vec3 pos;
        pos.x = c * dist;
        pos.z = s * dist;
        pos.y = zero;

        char* actor = SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(
            self, lbl_802A7B6C, *(const char**)(self + 912), &pos, 0
        );

        Vec3 vel;
        vel.x = zero;
        vel.y = zero;
        vel.z = zero;
        vel.y = x_frand__Fff(zero, *(float*)(self + 944));

        char* phys = *(char**)(actor + 276);
        if (phys == 0) {
            AddPhysics__6CActorFv(actor);
            phys = *(char**)(actor + 276);
        }
        *(Vec3*)(phys + 28) = vel;
    }
}
}
