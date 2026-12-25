struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_80276FBC;
extern const float lbl_80276FC0;
extern const Vec3 ArbitraryHorizontalUnitVector__26_unnamed_PlayerAttack_cpp_;

float x_1oversqrt__Ff(float x);
void SetVelocityOverride__13CPlayerObjectFRC7vector3fi(void* actor, const Vec3* impulse, int flag, float arg);

static inline bool SafeNormalizeXZ(Vec3& v) {
    float sq = v.x * v.x + v.z * v.z;
    bool ok = (sq >= lbl_80276FC0);
    if (ok) {
        float inv = x_1oversqrt__Ff(sq);
        v.x *= inv;
        v.z *= inv;
    }
    return ok;
}

void BouncePlayerBack__13CPlayerAttackCFR13CPlayerObjectRC7vector3(const char* self, char* actor, const Vec3* origin) {
    float zero = lbl_80276FBC;
    if (*(const float*)(self + 0x18) == zero)
        return;

    const Vec3* pos = (const Vec3*)(actor + 0x48);
    Vec3 dir;
    dir.x = pos->x - origin->x;
    dir.y = pos->y - origin->y;
    dir.z = pos->z - origin->z;
    Vec3* d = &dir;
    d->y = zero;

    if (!SafeNormalizeXZ(dir)) {
        dir = ArbitraryHorizontalUnitVector__26_unnamed_PlayerAttack_cpp_;
    }

    Vec3 impulse = dir;
    float mag = *(const float*)(self + 0x18);
    impulse.x *= mag;
    impulse.y *= mag;
    impulse.z *= mag;
    SetVelocityOverride__13CPlayerObjectFRC7vector3fi(actor, &impulse, 1, *(const float*)(self + 0x1C));
}
}
