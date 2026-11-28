// Vexx (GJXP51) - Span Area 1: fn_801aac70
// Address: 0x801AAC70 - 0x801AAF68 (size 0x2F8)
// Symbol: fn_801AAC70 (fn_801AAC70)

struct vector3 {
    float X, Y, Z;
};

class CActor {
public:
    void Update(float dt);
};

struct CJinxedGame {
    char pad[472];
    float m_gameTime;
};

extern CJinxedGame* _g_JinxedGame;

extern "C" {
    float x_ModAngle__Ff(float);
    float x_cos__Ff(float);
    float x_sin__Ff(float);
    void x_sincos__FfRfRf(float angle, float& s, float& c);

    void fn_801AAC70(void* self, float dt);
}

extern "C" void fn_801AAC70(void* self, float dt) {
    char* actor = (char*)self;
    ((CActor*)actor)->Update(dt);

    char* level = *(char**)(actor + 88);
    float period = *(float*)(actor + 616);
    float angle;

    if (level != 0 && period > 0.0f) {
        char* sync = *(char**)(level + 420);
        int a0 = *(int*)(sync + 0);
        int a1 = *(int*)(sync + 4);
        int a2 = *(int*)(sync + 8);
        int b1 = *(int*)(sync + 20);
        int b2 = *(int*)(sync + 24);

        int denom = a0 * (a1 * a2);
        int num = a2 * (b1 + a1 * b2);

        float syncVal = *(float*)(sync + 16);
        float frac = (syncVal + (float)num) / (float)denom;
        angle = (frac + *(float*)(actor + 628)) * 6.2831855f;
    } else {
        float gameTime = _g_JinxedGame->m_gameTime;
        angle = (gameTime + *(float*)(actor + 628)) * 6.2831855f / period;
    }

    angle = x_ModAngle__Ff(angle);

    vector3 localPos;
    localPos.X = x_cos__Ff(angle) * *(float*)(actor + 620);
    localPos.Y = 0.0f;
    localPos.Z = x_sin__Ff(angle) * *(float*)(actor + 624);

    *(vector3*)(actor + 644) = localPos;

    float sx, cx, sy, cy, sz, cz;
    x_sincos__FfRfRf(*(float*)(actor + 632), sx, cx);
    x_sincos__FfRfRf(*(float*)(actor + 636), sy, cy);
    x_sincos__FfRfRf(*(float*)(actor + 640), sz, cz);

    float m[4][4];
    m[0][0] = cy * cz;
    m[0][1] = cx * sz + sx * sy * cz;
    m[0][2] = sx * sz - cx * sy * cz;
    m[0][3] = 0.0f;

    m[1][0] = -cy * sz;
    m[1][1] = cx * cz - sx * sy * sz;
    m[1][2] = sx * cz + cx * sy * sz;
    m[1][3] = 0.0f;

    m[2][0] = sy;
    m[2][1] = -sx * cy;
    m[2][2] = cx * cy;
    m[2][3] = 0.0f;

    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;

    vector3 worldPos;
    worldPos.X = m[0][0] * localPos.X + m[1][0] * localPos.Y + m[2][0] * localPos.Z + m[3][0];
    worldPos.Y = m[0][1] * localPos.X + m[1][1] * localPos.Y + m[2][1] * localPos.Z + m[3][1];
    worldPos.Z = m[0][2] * localPos.X + m[1][2] * localPos.Y + m[2][2] * localPos.Z + m[3][2];

    *(vector3*)(actor + 644) = worldPos;
}
