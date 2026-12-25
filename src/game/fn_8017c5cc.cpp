struct Vec3 { float x, y, z; };
struct CCollisionSubspace { char header[24]; char* cur; char* begin; char* end; char buf[4000]; };
struct Collision104 { int words[26]; };
extern "C" {
extern const float lbl_8027A6C4;
extern const float lbl_8031E400;
int InGroundWalkingMode__13CPlayerObjectCFv(const void* self);
void SetPosition__6CActorFRC7vector3(void* self, const Vec3* pos);
void CalculateRedirectedStepParallelToWall__13CPlayerObjectCFRC10CCollisionf(Vec3* out, const void* self, const void* col, float dt);
void Move__6CActorFR18CCollisionSubspace(void* self, CCollisionSubspace* sub);
int CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision(void* self, void* col);
int HandleFootSphereWALLCollision__13CPlayerObjectFR10CCollisionf(char* self, void* col, float dt) {
    int ret = 0;
    if (InGroundWalkingMode__13CPlayerObjectCFv(self) != 0) {
        SetPosition__6CActorFRC7vector3(self, (const Vec3*)(self + 0x89C));
        Vec3 step;
        CalculateRedirectedStepParallelToWall__13CPlayerObjectCFRC10CCollisionf(&step, self, col, dt);
        Vec3* s = &step;
        Vec3* vel = (Vec3*)(self + 0x11C);
        vel->x += step.x;
        vel->y += s->y;
        vel->z += s->z;
        CCollisionSubspace sub;
        sub.cur = sub.buf;
        sub.begin = sub.buf;
        sub.end = sub.buf + 4000;
        *(int*)(self + 0xB50) = 0;
        Move__6CActorFR18CCollisionSubspace(self, &sub);
        if (*(int*)(self + 0xB50) != 0) {
            const Collision104* src = (const Collision104*)(self + 0xB54);
            Vec3 norm = *(const Vec3*)(self + 0xB78);
            float ny = norm.y;
            if (ny < lbl_8027A6C4) ny = -ny;
            int steep = 0;
            if (ny < lbl_8031E400) steep = 1;
            if (steep != 0) {
                return CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision(self, col);
            } else {
                *(Collision104*)col = *src;
                ret = 1;
            }
        }
    }
    return ret;
}
}
