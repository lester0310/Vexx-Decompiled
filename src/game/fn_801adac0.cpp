struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8028110C;
extern const float lbl_80281110;
extern const float lbl_80281114;
extern const float lbl_80281118;
extern const float lbl_8028111C;
extern const float lbl_80281120;
extern const float lbl_80281124;
extern const float lbl_80281128;
extern const char lbl_802810F8[];
extern char lbl_80309C0C[];

char* Camera__15CCameraBehaviorCFv(void* self);
float x_sqrt__Ff(float);
void CDebugI_PrintToScreen_802269B0(void* debug, float x, float y, const char* fmt, ...);
void LinearVector3Blend__FRC7vector3RC7vector3fi(vector3*, const vector3*, const vector3*, float, int);
void SetPosition__6CActorFRC7vector3(void* actor, const vector3& pos);

void AdjustYCoordinate__23CMiniGameCameraBehaviorFv(char* self) {
    vector3 diff;
    vector3* d = &diff;
    const float* limit = &lbl_80281114;
    diff = *(vector3*)(self + 72);
    {
        char* target = Camera__15CCameraBehaviorCFv(self);
        vector3 targetPos;
        const vector3* src = (vector3*)(target + 1356);
        int x = *(int*)(target + 1356);
        int y = *(int*)&src->y;
        int z = *(int*)&src->z;
        *(int*)&targetPos.x = x;
        *(int*)&targetPos.y = y;
        *(int*)&targetPos.z = z;
        diff.x -= targetPos.x;
        d->y -= targetPos.y;
        d->z -= targetPos.z;
        diff.y = lbl_80281118;
    }
    // Initializing from the lower bound keeps the square-root result in f1.
    float dist = lbl_8028110C;
    dist = x_sqrt__Ff(diff.x * diff.x + d->y * d->y + d->z * d->z);
    float val;
    if (dist >= *limit) {
        val = lbl_80281110;
    } else if (dist <= lbl_8028110C) {
        val = lbl_8028110C;
    } else {
        float t = (dist - lbl_8028110C) / lbl_8028111C;
        val = (t * t) * lbl_80281120 + lbl_8028110C;
    }
    CDebugI_PrintToScreen_802269B0(&lbl_80309C0C, lbl_80281114, lbl_80281124, lbl_802810F8, val);

    vector3 newPos;
    vector3 outPos;
    const vector3* current = (const vector3*)(self + 72);
    newPos = *current;
    newPos.y = val;
    LinearVector3Blend__FRC7vector3RC7vector3fi(&outPos, current, &newPos, lbl_80281128, 1);
    SetPosition__6CActorFRC7vector3(self, outPos);
}
}
