// Vexx (GJXP51) - Span Area 1: fn_8016b124
// Address: 0x8016B124 - 0x8016B604 (size 0x4E0)
// Symbol: fn_8016B124 (fn_8016B124)

struct vector3 {
    float x, y, z;
};

struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

extern "C" {
extern const float lbl_8027A040; // 0.0f
extern const float lbl_8027A044; // -1.0f
extern const float lbl_8027A048; // 50.0f
extern const vector3 m_ZeroVector__6CActor;

float fn_8017F8D8(void*);
float fn_8016B604(void*);
void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion*);
void x_sincos__FfRfRf(float, float&, float&);
float x_sqrt__Ff(float);
void ForwardInWorld__6CActorCFv(vector3*, void*);
float fn_8016A860(void*);
void RightwardInWorld__6CActorCFv(vector3*, void*);
float fn_8016A95C(void*);
void AddPhysics__6CActorFv(void*);
}

extern "C" void fn_8016B124(char* self, int r4, float dt) {
    *(float*)(self + 2824) -= dt;
    if (*(float*)(self + 2816) > lbl_8027A040) {
        return;
    }

    float f29 = *(float*)(self + 2808);
    if (f29 == lbl_8027A044) {
        f29 = fn_8017F8D8(self);
    }

    float f28 = lbl_8027A040;
    if (*(float*)(self + 1444) != lbl_8027A040 || *(float*)(self + 1448) != lbl_8027A040) {
        if (*(int*)(self + 648) == 0) {
            f28 = fn_8016B604(self) * f29;
        }
    }

    vector3* pPhysVel = *(vector3**)(self + 276);
    vector3 vel;
    if (pPhysVel != 0) {
        vel = *(vector3*)((char*)pPhysVel + 28);
    } else {
        vel = m_ZeroVector__6CActor;
    }

    float f30 = (f29 / *(float*)(self + 772)) * dt;

    vector3 stickDir;
    stickDir.x = *(float*)(self + 1472);
    stickDir.y = lbl_8027A040;
    stickDir.z = *(float*)(self + 1472 + 8);
    stickDir = *(vector3*)(self + 1472);

    if (r4 != 0) {
        stickDir.x = *(float*)(self + 1444);
        stickDir.z = *(float*)(self + 1448);
        radian3 rot;
        if (*(int*)(self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, (const quaternion*)(self + 248));
        } else {
            rot = *(radian3*)(self + 264);
        }
        float s, c;
        x_sincos__FfRfRf(rot.y, s, c);
        float origZ = stickDir.z;
        float origX = stickDir.x;
        stickDir.z = c * origZ - s * origX;
        stickDir.x = c * origX + s * origZ;
    }

    float stickLen = x_sqrt__Ff(stickDir.x * stickDir.x + stickDir.y * stickDir.y + stickDir.z * stickDir.z);
    float invStickLen;
    if (stickLen > lbl_8027A040) {
        invStickLen = f28 / stickLen;
    } else {
        invStickLen = lbl_8027A040;
    }

    stickDir.y *= invStickLen;
    stickDir.x *= invStickLen;
    stickDir.z *= invStickLen;

    vector3 diff;
    diff.y = stickDir.y - vel.y;
    diff.x = stickDir.x - vel.x;
    diff.z = stickDir.z - vel.z;

    float diffLen = x_sqrt__Ff(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    float velLen = x_sqrt__Ff(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);

    if (diffLen <= velLen / lbl_8027A048) {
        return;
    }

    float diffLen2 = x_sqrt__Ff(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    float diffScale;
    if (diffLen2 > lbl_8027A040) {
        diffScale = f30 / diffLen2;
    } else {
        diffScale = lbl_8027A040;
    }

    diff.x *= diffScale;
    diff.y *= diffScale;
    diff.z *= diffScale;

    vector3 fwd;
    ForwardInWorld__6CActorCFv(&fwd, self);
    float fwdScale = fn_8016A860(self);

    float fwdDotDiff = diff.x * fwd.x + diff.y * fwd.y + diff.z * fwd.z;
    float fwdFactor = fwdDotDiff * fwdScale - fwdDotDiff;

    vector3 fwdAdj;
    fwdAdj.z = fwd.z * fwdFactor;
    fwdAdj.x = fwd.x * fwdFactor;
    fwdAdj.y = fwd.y * fwdFactor;

    diff.x += fwdAdj.x;
    diff.y += fwdAdj.y;
    diff.z += fwdAdj.z;

    vector3 right;
    RightwardInWorld__6CActorCFv(&right, self);
    float rightScale = fn_8016A95C(self);

    float rightDotDiff = diff.x * right.x + diff.y * right.y + diff.z * right.z;
    float rightFactor = rightDotDiff * rightScale - rightDotDiff;

    vector3 rightAdj;
    rightAdj.z = right.z * rightFactor;
    rightAdj.x = right.x * rightFactor;
    rightAdj.y = right.y * rightFactor;

    diff.x += rightAdj.x;
    diff.y += rightAdj.y;
    diff.z += rightAdj.z;

    vel.x += diff.x;
    vel.y += diff.y;
    vel.z += diff.z;

    float newVelLen = x_sqrt__Ff(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
    if (newVelLen > f29) {
        float f1_max = fn_8017F8D8(self);
        float currentVelLen = x_sqrt__Ff(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
        float clampScale;
        if (currentVelLen > lbl_8027A040) {
            clampScale = f1_max / currentVelLen;
        } else {
            clampScale = lbl_8027A040;
        }
        vel.x *= clampScale;
        vel.y *= clampScale;
        vel.z *= clampScale;
    }

    if (*(void**)(self + 276) == 0) {
        AddPhysics__6CActorFv(self);
    }
    vector3* phys = *(vector3**)(self + 276);
    *(vector3*)((char*)phys + 28) = vel;
}
