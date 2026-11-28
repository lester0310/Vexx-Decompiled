// Vexx (GJXP51) - Span Area 1: fn_8016d0f8
// Address: 0x8016D0F8 - 0x8016D41C (size 0x324)
// Symbol: fn_8016D0F8 (fn_8016D0F8)

struct vector3 {
    float X, Y, Z;
};

struct radian3 {
    float X, Y, Z;
};

struct quaternion {
    float X, Y, Z, W;
};

class CActor {
public:
    void SetRotations(const radian3& rot);
};

struct CSchizoRotation {
    static void BuildAngles(radian3* out, const quaternion& q);
};

struct CJinxedGame {
    char pad[304];
    int m_debugMode;
};

extern CJinxedGame* _g_JinxedGame;
extern vector3 lbl_8031E3C0;
extern void* lbl_80309C0C;

extern "C" {
    float x_ModAngle2__Ff(float);
    void x_sincos__FfRfRf(float angle, float& s, float& c);
    void CDebugI_PrintToScreen_802269B0(void* font, const char* fmt, float x, float y, float val);
    void fn_801777D0(void* actor);
    char* fn_80182754(void* actor);

    void fn_8016D0F8(void* self, float dt);
}

extern "C" void fn_8016D0F8(void* self, float dt) {
    char* actor = (char*)self;

    if (*(int*)(actor + 3456) == 0) {
        float f13 = *(float*)(actor + 1444);
        float step = 0.0f;
        if (f13 != 0.0f) {
            step = *(float*)(actor + 1244) * 0.0174533f * (-f13) * dt;
        }
        *(float*)(actor + 1436) = step;
        *(float*)(actor + 3416) += step;
        *(float*)(actor + 3416) = x_ModAngle2__Ff(*(float*)(actor + 3416));
    }

    float f13 = *(float*)(actor + 1448);
    float turnStep = 0.0f;
    if (f13 != 0.0f) {
        turnStep = *(float*)(actor + 1236) * 0.0174533f * f13 * dt;
    }
    *(float*)(actor + 1440) = turnStep;
    *(float*)(actor + 3420) += turnStep;

    float minAngle = *(float*)(actor + 1232) * 0.0174533f;
    if (*(float*)(actor + 3420) > 1.48353f) {
        *(float*)(actor + 3420) = 1.48353f;
    } else if (*(float*)(actor + 3420) < minAngle) {
        *(float*)(actor + 3420) = minAngle;
    }

    radian3 rot;
    if (*(int*)(actor + 244) != 0) {
        CSchizoRotation::BuildAngles(&rot, *(const quaternion*)(actor + 248));
    } else {
        rot = *(radian3*)(actor + 264);
    }

    rot.Y += *(float*)(actor + 1436);
    ((CActor*)actor)->SetRotations(rot);

    vector3 v;
    v.X = 0.0f;
    v.Y = 0.0f;
    v.Z = -1.0f;
    *(float*)(actor + 1436) = 0.0f;

    float s1, c1;
    x_sincos__FfRfRf(*(float*)(actor + 3420), s1, c1);
    float s2, c2;
    x_sincos__FfRfRf(rot.Y, s2, c2);

    float offY = c1 * v.Y - s1 * v.Z;
    float offZ = s1 * v.Y + c1 * v.Z;

    float offX = c2 * v.X + s2 * offZ;
    offZ = c2 * offZ - s2 * v.X;

    vector3 targetPos;
    const vector3* pPos = (const vector3*)(actor + 72);
    targetPos.X = offX + lbl_8031E3C0.X + pPos->X;
    targetPos.Y = offY + lbl_8031E3C0.Y + pPos->Y;
    targetPos.Z = offZ + lbl_8031E3C0.Z + pPos->Z;

    *(vector3*)(actor + 3856) = targetPos;
    *(int*)(actor + 3868) = 1;

    if (_g_JinxedGame->m_debugMode != 0) {
        CDebugI_PrintToScreen_802269B0(&lbl_80309C0C, "Rot. Ofs: %6.3f", 10.0f, 300.0f, *(float*)(actor + 3416));
    }

    fn_801777D0(actor);

    char* sub1 = fn_80182754(actor);
    *(int*)(sub1 + 1476) |= 8;
    char* sub2 = fn_80182754(actor);
    *(int*)(sub2 + 1476) |= 16;

    if (*(int*)(actor + 3456) != 0) {
        char* r9 = *(char**)(actor + 608);
        short offset = *(short*)(r9 + 608);
        typedef void (*Func)(void*, int);
        Func fn = *(Func*)(r9 + 612);
        fn(actor + offset, 63);
    }
}
