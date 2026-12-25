struct Vec3 {
    float x, y, z;
};

extern "C" {
extern float lbl_8027C2E8; // 0.0f
extern const float lbl_8027C2EC; // 1.0f
extern const float lbl_8027C2F0; // 0.5f
extern const float lbl_8027C2F4; // pi
extern const float lbl_802A7AA8; // -3.7f

void AddPhysics__6CActorFv(void* self);
int CheckForDropFromWall__13CPlayerObjectFv(void* self);
int AttemptCliffGrab__13CPlayerObjectFv(void* self);
void Fall__13CPlayerObjectFi(void* self, int flag);
int LeapFindAndHugWall__13CPlayerObjectFv(void* self);
int JinxCanStandHere__13CPlayerObjectFv(void* self, float arg);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* out, const void* quat);

void ClimbDownAdvance__13CPlayerObjectFR6CActorf(char* self) {
    Vec3 vel;
    Vec3 tmp;
    float zero = lbl_8027C2E8;
    Vec3* v = &vel;
    vel.x = zero;
    v->y = lbl_802A7AA8;
    v->z = zero;

    if (*(void**)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);
    *(Vec3*)(*(char**)(self + 0x114) + 0x1C) = *v;
    *(float*)(self + 0x894) = lbl_8027C2EC;

    if (CheckForDropFromWall__13CPlayerObjectFv(self) == 0) {
        if (*(float*)(self + 0x5A8) < lbl_8027C2F0) {
            *(float*)(self + 0x894) = zero;
            if (AttemptCliffGrab__13CPlayerObjectFv(self) == 0) {
                *(float*)(self + 0x284) = zero;
                Fall__13CPlayerObjectFi(self, 1);
            }
        }

        typedef void (*VFn)(void*, int);
        if (LeapFindAndHugWall__13CPlayerObjectFv(self) == 0) {
            *(float*)(self + 0x284) = lbl_8027C2E8;
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 30);
        }

        if (JinxCanStandHere__13CPlayerObjectFv(self, lbl_8027C2E8) != 0) {
            *(float*)(self + 0x284) = lbl_8027C2E8;
            *(unsigned char*)(self + 0x32) |= 2;
            float pi = lbl_8027C2F4;
            Vec3* rot = (Vec3*)(self + 0x108);
            if (*(int*)(self + 0xF4) != 0) {
                *(int*)(self + 0xF4) = 0;
                BuildAngles__15CSchizoRotationFRC10quaternion(&tmp, self + 0xF8);
                int x = *(int*)&tmp.x;
                int y = *(int*)&tmp.y;
                int z = *(int*)&tmp.z;
                *(int*)&rot->x = x;
                *(int*)&rot->y = y;
                *(int*)&rot->z = z;
            }
            rot->y += pi;
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 1);
        }
    }
}
}
