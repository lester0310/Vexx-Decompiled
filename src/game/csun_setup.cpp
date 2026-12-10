struct quaternion {
    float x, y, z, w;
};

struct radian3 {
    float x, y, z;
};

extern const float lbl_80280D14;  // 0.0f
extern const float lbl_80280D18;  // 0.017453292f
extern const float lbl_80280D1C;  // 6.2831855f
extern const float lbl_80280D20;  // 1.0f

extern "C" {
void CActor_Setup(void*);
void CActor_SetRotation(void*, const quaternion*);
void CActor_SetRotations(void*, const radian3*);
void CActor_SetOrientation(void*, const radian3*);
}

class CSun {
public:
    void Setup();

private:
    char pad0[0x58];
    int flag;          // 0x58
    char pad1[0x268 - 0x5C];
    float angle;       // 0x268
    char pad2[0x274 - 0x26C];
    float pitch;       // 0x274
    float roll;        // 0x278
    float yaw;         // 0x27C
    float scale;       // 0x280
};

void CSun::Setup() {
    CActor_Setup(this);

    if (flag != 0 && angle <= lbl_80280D14) {
        pitch = pitch * lbl_80280D18 / lbl_80280D1C;
    } else {
        pitch = pitch * lbl_80280D18 * angle / lbl_80280D1C;
    }

    roll = roll * lbl_80280D18;
    yaw = yaw * lbl_80280D18;
    scale = scale * lbl_80280D18;

    // Leading locals struct: q at 8, r at 24, 8 bytes of pad (frame 64).
    struct { quaternion q; radian3 r; float pad[2]; } loc;
    // Constants read through hoisted pointers: the loads are no longer
    // fixed-address scalars, so they stay after the member stores (retail).
    const float* pz = &lbl_80280D14;
    const float* po = &lbl_80280D20;
    float zero = *pz;
    quaternion* pq = &loc.q;
    pq->z = zero;
    pq->y = zero;
    loc.q.x = zero;
    pq->w = *po;
    CActor_SetRotation(this, pq);

    radian3* pr = &loc.r;
    loc.r.x = zero;
    pr->y = zero;
    pr->z = zero;
    CActor_SetRotations(this, pr);
    CActor_SetOrientation(this, pr);
}
