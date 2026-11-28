// Vexx (GJXP51) - Span Area 1: fn_801746a0
// Address: 0x801746A0 - 0x80174920 (size 0x280)
// Symbol: fn_801746A0

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A450; // 0.0f

void* Refresh__6CActorCFv(void*);
int Move__6CActorFRC7vector3P18CCollisionSubspacei(void*, const vector3&, void*, int);
void SetPosition__6CActorFRC7vector3(void*, const vector3&);

int fn_801746A0(char* self, const vector3& targetPos, float yOffset) {
    volatile int pad[2];
    vector3 origPos = *(vector3*)(self + 72);
    vector3 delta = targetPos;
    delta.x -= origPos.x;
    delta.y -= origPos.y;
    delta.z -= origPos.z;

    vector3 step;
    step.x = lbl_8027A450;
    step.y = lbl_8027A450;
    step.z = yOffset;

    vector3 stepCopy = step;

    if ((unsigned char)self[50]) {
        char* vtbl = *(char**)(self + 608);
        char* desc = vtbl + 776;
        char* adjusted = self + *(short*)desc;
        void* parent = *(void**)(self + 124);
        void* refreshed = parent ? Refresh__6CActorCFv(parent) : 0;
        (*(void (**)(void*, void*))(desc + 4))(adjusted, refreshed);
        self[50] = 0;
    }

    float* m = (float*)(self + 328);
    vector3 worldStep;
    worldStep.x = m[0] * stepCopy.x + m[4] * stepCopy.y + m[8] * stepCopy.z + m[12];
    worldStep.y = m[1] * stepCopy.x + m[5] * stepCopy.y + m[9] * stepCopy.z + m[13];
    worldStep.z = m[2] * stepCopy.x + m[6] * stepCopy.y + m[10] * stepCopy.z + m[14];

    vector3 move1;
    move1.x = worldStep.x - origPos.x;
    move1.y = worldStep.y - origPos.y;
    move1.z = worldStep.z - origPos.z;

    const vector3* pDelta = &delta;
    const vector3* pMove1 = &move1;

    if (Move__6CActorFRC7vector3P18CCollisionSubspacei(self, *pMove1, 0, 0)) {
        if (Move__6CActorFRC7vector3P18CCollisionSubspacei(self, *pDelta, 0, 0)) {
            move1.x = -move1.x;
            move1.y = -move1.y;
            move1.z = -move1.z;
            Move__6CActorFRC7vector3P18CCollisionSubspacei(self, *pMove1, 0, 0);
            return 1;
        }
    }

    SetPosition__6CActorFRC7vector3(self, origPos);
    return 0;
}
}
