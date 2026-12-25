extern "C" {
extern const float lbl_8027D8B4;
float x_1oversqrt__Ff(float);
}

struct Vec3 {
    float x, y, z;
    inline bool Normalise() {
        float sq = x * x + y * y + z * z;
        bool cond = (sq >= lbl_8027D8B4);
        if (cond) {
            float inv = x_1oversqrt__Ff(sq);
            x *= inv;
            y *= inv;
            z *= inv;
        }
        return cond;
    }
};

extern "C" {
void ForwardInWorld__6CActorCFv(Vec3* out, const void* actor);
void AddPhysics__6CActorFv(void* actor);
void HandleKnocked__13CPlayerObjectFv(void* actor);

void KnockPlayerBack__Q28MiniGame16CMiniGameRefereeCFP13CPlayerObjectPC6CActori(char* self, char* target, void* a3, int mode) {
    Vec3 fwd;
    ForwardInWorld__6CActorCFv(&fwd, a3);
    fwd.Normalise();

    if (mode == 61 || mode == 191) {
        float s656 = *(float*)(self + 656);
        fwd.x *= s656;
        fwd.y = *(float*)(self + 648);
        fwd.z *= s656;
    } else if (mode == 57 || mode == 58) {
        fwd.y = *(float*)(self + 652);
    } else if (mode <= 59) {
        fwd.x *= *(float*)(self + 660);
        fwd.x *= *(float*)(self + 660);
        fwd.y = *(float*)(self + 648);
    } else if (mode == 91) {
        fwd.y = *(float*)(self + 648);
    }

    if (*(void**)(target + 276) == 0) {
        AddPhysics__6CActorFv(target);
    }

    char* phys = *(char**)(target + 276);
    *(Vec3*)(phys + 28) = fwd;

    HandleKnocked__13CPlayerObjectFv(target);
}
}
