struct Vector3 {
    float x, y, z;
};

extern "C" {
extern Vector3 m_ZeroVector__6CActor;
void PlayAnyModeAnimationFrom__6CActorFi(void*, int);
int ShouldBeginGliding__13CPlayerObjectFv(void*);
void fn_801979FC(void*);
void CalculateAirborneMovement__13CPlayerObjectFfi(void*, int, float);
void EnterWater__13CPlayerObjectFv(void*);

void FallAdvance__13CPlayerObjectFR6CActorf(void* self, float f1) {
    char* p = (char*)self;
    float f13 = *(float*)(p + 644);
    float f0 = *(float*)(p + 788);

    if (f13 >= f0) {
        Vector3* v = *(Vector3**)(p + 276);
        Vector3* vec = (v != 0) ? (Vector3*)((char*)v + 28) : &m_ZeroVector__6CActor;
        if (vec->y < *(float*)(p + 812)) {
            int state = *(int*)(p + 2620);
            if (state == 0 || state == 86) {
                *(int*)(p + 2620) = 110;
                PlayAnyModeAnimationFrom__6CActorFi(self, 110);
            }
        }
    }

    if (*(int*)(p + 2620) == 110) {
        Vector3* v = *(Vector3**)(p + 276);
        Vector3* vec = (v != 0) ? (Vector3*)((char*)v + 28) : &m_ZeroVector__6CActor;
        if (vec->y > *(float*)(p + 812)) {
            *(int*)(p + 2620) = 30;
            PlayAnyModeAnimationFrom__6CActorFi(self, 30);
        }
    }

    if (ShouldBeginGliding__13CPlayerObjectFv(self)) {
        fn_801979FC(self);
    }

    if (*(int*)(p + 2668) & 1) {
        CalculateAirborneMovement__13CPlayerObjectFfi(self, 0, f1);
    }

    if (*(unsigned char*)(p + 105) & 32) {
        EnterWater__13CPlayerObjectFv(self);
    }
}
}
