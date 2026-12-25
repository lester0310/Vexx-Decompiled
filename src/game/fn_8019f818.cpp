struct Vec3 {
    float x, y, z;
    void Set(float ax, float ay, float az) {
        x = ax;
        y = ay;
        z = az;
    }
};

struct CPhysics {
    char pad[28];
    Vec3 vel;
    void SetVelocity(const Vec3& v) { vel = v; }
};

extern "C" {
extern const float lbl_8027DBB0; // 0.0f
extern const float lbl_8027DBB4; // 0.25f
extern const float lbl_8027DBB8; // 6.28319f
extern const char* RING_PICKUP_ACTOR_NAME__30_unnamed_RingsGameReferee_cpp_; // actor type name string

char* SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(void* parent, const char* name, const char* type, const Vec3* pos, const Vec3* rot);
float x_frand__Fff(float min, float max);
void x_sincos__FfRfRf(float angle, float& s, float& c);
void AddPhysics__6CActorFv(void* actor);

void SpawnRing__Q28MiniGame17CRingsGameRefereeFP6CActor(char* self, char* parent) {
    Vec3 pos;
    Vec3 vel1;
    float s1;
    float c1;
    float s2;
    float c2;
    if (parent != 0) {
        *(int*)(self + 972) += 1;
        float zero = lbl_8027DBB0;
        pos.Set(zero, zero, zero);
        pos.y = *(float*)(parent + 76) + lbl_8027DBB4;

        char* actor = SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(
            parent, RING_PICKUP_ACTOR_NAME__30_unnamed_RingsGameReferee_cpp_, *(const char**)(self + 912), &pos, 0
        );

        *(int*)(actor + 548) |= 8;

        x_sincos__FfRfRf(x_frand__Fff(zero, lbl_8027DBB8), s1, c1);

        float speed = x_frand__Fff(*(float*)(self + 944), *(float*)(self + 944) + *(float*)(self + 948));

        vel1.x = s1 * speed;
        vel1.z = c1 * speed;
        vel1.y = x_frand__Fff(*(float*)(self + 944), *(float*)(self + 944) + *(float*)(self + 948));

        if (*(char**)(actor + 276) == 0) {
            AddPhysics__6CActorFv(actor);
        }
        (*(CPhysics**)(actor + 276))->SetVelocity(vel1);
    } else {
        *(int*)(self + 972) += 1;
        float zero = lbl_8027DBB0;
        if (*(float*)(self + 916) > zero) {
            if (*(float*)(self + 920) < *(float*)(self + 916)) {
                float ang = x_frand__Fff(zero, lbl_8027DBB8);
                float dist = x_frand__Fff(*(float*)(self + 920), *(float*)(self + 916));
                x_sincos__FfRfRf(ang, s2, c2);

                pos.Set(c2 * dist, zero, s2 * dist);

                char* actor = SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(
                    self, RING_PICKUP_ACTOR_NAME__30_unnamed_RingsGameReferee_cpp_, *(const char**)(self + 912), &pos, 0
                );

                Vec3 vel2;
                Vec3& vr = vel2;
                vr.Set(zero, zero, zero);
                vel2.y = x_frand__Fff(zero, *(float*)(self + 944));

                if (*(char**)(actor + 276) == 0) {
                    AddPhysics__6CActorFv(actor);
                }
                (*(CPhysics**)(actor + 276))->SetVelocity(vel2);
            }
        } else {
            SpawnActor__6CActorFPCcPCcPC7vector3PC7vector3(
                self, RING_PICKUP_ACTOR_NAME__30_unnamed_RingsGameReferee_cpp_, *(const char**)(self + 912), 0, 0
            );
        }
    }
}
}
