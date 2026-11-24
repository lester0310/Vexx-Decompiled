
struct Vec3 { float x, y, z; };

extern "C" {
extern const float lbl_8027D8B4;

void ForwardInWorld__6CActorCFv(Vec3* out, const void* actor);
float x_1oversqrt__Ff(float);
void AddPhysics__6CActorFv(void* actor);
void fn_80182870(void* actor);

void fn_8019DE8C(char* self, char* target, void* a3, int mode) {
    Vec3 fwd;
    ForwardInWorld__6CActorCFv(&fwd, a3);
    float sq = fwd.x * fwd.x + fwd.y * fwd.y + fwd.z * fwd.z;
    bool cond = (sq >= lbl_8027D8B4);
    if (cond) {
        float inv = x_1oversqrt__Ff(sq);
        fwd.x *= inv;
        fwd.y *= inv;
        fwd.z *= inv;
    }

    if (mode == 61 || mode == 191) {
        float s656 = *(float*)(self + 656);
        fwd.x *= s656;
        fwd.z *= s656;
        fwd.y = *(float*)(self + 648);
    } else if (mode == 57 || mode == 58) {
        fwd.y = *(float*)(self + 652);
    } else if (mode <= 59) {
        float s660 = *(float*)(self + 660);
        fwd.x = fwd.x * s660 * s660;
        fwd.y = *(float*)(self + 648);
    } else if (mode == 91) {
        fwd.y = *(float*)(self + 648);
    }

    if (*(void**)(target + 276) == 0) {
        AddPhysics__6CActorFv(target);
    }

    char* phys = *(char**)(target + 276);
    *(Vec3*)(phys + 28) = fwd;

    fn_80182870(target);
}
}
