// NONMATCHING: 284/288 instructions (+16 bytes)
// BLOCKER: frame-size
// NOTES: csun_setup | 71/72 (284/288 B) | class 3: retail frame 64 vs compiled 56, identical saved set; residual store/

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

    scale = scale * lbl_80280D18;
    roll = roll * lbl_80280D18;
    yaw = yaw * lbl_80280D18;

    quaternion q;
    q.z = lbl_80280D14;
    q.y = lbl_80280D14;
    q.x = lbl_80280D14;
    q.w = lbl_80280D20;
    CActor_SetRotation(this, &q);

    radian3 r;
    r.x = lbl_80280D14;
    r.z = lbl_80280D14;
    r.y = lbl_80280D14;
    CActor_SetRotations(this, &r);
    CActor_SetOrientation(this, &r);
}
