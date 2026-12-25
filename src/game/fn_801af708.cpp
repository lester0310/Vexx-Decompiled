struct vector3 {
    float x, y, z;

    vector3& operator+=(const vector3& v) { x += v.x; y += v.y; z += v.z; return *this; }
    vector3& operator-=(const vector3& v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
    vector3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
};
extern "C" {
extern const float lbl_8028157C;
extern const float lbl_80281580;
extern const float lbl_80281584;
extern const float lbl_80281588;
extern const float lbl_8028158C;
extern const float lbl_80281590;
extern const float lbl_80281594;

void* Player__6CLevelCFi(void*, int);
extern vector3 m_ZeroVector__6CActor;
float SignedDistanceToBoundary__7CRegionCFRC7vector3(void*, const vector3*);
void SetActive__6CActorFi(void*, int);
void SetPosition__6CActorFRC7vector3(void*, const vector3*);
void Set__Q210CGeneralAi7CTargetFRC7vector3(void*, const vector3*);
int FindLaunchForPath__10TrajectoryFR7vector3RC7vector3fff(vector3*, const vector3*, float, float, float);
void FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(vector3*, const vector3*, float, float);
void AddPhysics__6CActorFv(void*);
void fn_801D3518(void*, void*);
void UseGroundInfo__6CActorFi(void*, int);
void SetGravityEffect__6CActorf(void*, float);

void EnterBounceMode__Q26Bosses10CMummyBallFv(char* self) {
    int fallback = 1;
    vector3 pos, vel, predicted, launch;
    if (*(int*)(self + 1408)) {
        char* player = (char*)Player__6CLevelCFi(*(void**)(self + 88), 0);
        char* physics = *(char**)(player + 276);
        vel = physics ? *(vector3*)(physics + 28) : m_ZeroVector__6CActor;
        const float* threshold = &lbl_80281584;
        vel.x *= lbl_8028157C;
        vel.y = lbl_80281580;
        vel.z *= lbl_8028157C;

        vector3* origin = (vector3*)(player + 72);
        predicted = *origin;
        predicted.y = *(float*)(self + 76);
        predicted += vel;
        float height = SignedDistanceToBoundary__7CRegionCFRC7vector3(*(void**)(self + 1412), &predicted);
        float limit = *threshold;
        if (height < limit) {
            pos = predicted;
            fallback = 0;
        } else if (SignedDistanceToBoundary__7CRegionCFRC7vector3(*(void**)(self + 1412), origin) < limit) {
            fallback = 0;
            pos = *origin;
        }
    }
    vector3* center = (vector3*)(self + 72);
    if (fallback) {
        char* parent = *(char**)(self + 1412);
        pos = *(vector3*)(parent + 72);
        pos += *center;
        pos *= lbl_80281588;
    }
    pos.y = *(float*)(*(char**)(self + 1412) + 76);
    SetActive__6CActorFi(*(void**)(self + 1420), 1);
    vel = pos;
    vel.y += lbl_8028157C;
    SetPosition__6CActorFRC7vector3(*(void**)(self + 1420), &vel);
    Set__Q210CGeneralAi7CTargetFRC7vector3(self + 1368, &pos);
    pos -= *center;
    char* phys = *(char**)(self + 276);
    float gravity = phys ? *(float*)(phys + 12) : lbl_80281580;
    gravity = -gravity;
    gravity = gravity * *(float*)(*(char**)(self + 88) + 56);
    int solved = FindLaunchForPath__10TrajectoryFR7vector3RC7vector3fff(&launch, &pos, lbl_80281588, lbl_8028158C, gravity);
    // Preserve the first solution’s vertical component when it succeeded.
    int vertical = *(int*)&launch.y;
    FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(&launch, &pos, lbl_80281590, gravity);
    if (solved) *(int*)&launch.y = vertical;
    if (!*(char**)(self + 276)) AddPhysics__6CActorFv(self);
    char* body = *(char**)(self + 276);
    vector3* dst = (vector3*)(body + 28);
    int ix = *(int*)&launch.x;
    int iy = *(int*)&launch.y;
    int iz = *(int*)&launch.z;
    *(int*)(body + 28) = ix;
    *(int*)&dst->y = iy;
    *(int*)&dst->z = iz;
    const float* strength = &lbl_80281594;
    void* pl = Player__6CLevelCFi(*(void**)(self + 88), 0);
    fn_801D3518(self + 1368, pl);
    fn_801D3518(self + 1340, 0);
    UseGroundInfo__6CActorFi(self, 1);
    vector3* reset = (vector3*)(self + 1168);
    float zero = *(const volatile float*)&lbl_80281580;
    float effect = *(const volatile float*)strength;
    reset->z = zero;
    reset->y = zero;
    reset->x = zero;
    SetGravityEffect__6CActorf(self, effect);
}
}
