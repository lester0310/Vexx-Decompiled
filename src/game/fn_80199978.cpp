// Vexx (GJXP51) - Span Area 1: fn_80199978
// Address: 0x80199978 - 0x80199CA8 (size 0x330)

struct vector3 {
    float x, y, z;
};

extern "C" {
extern int lbl_8031E39C;
extern vector3 lbl_8031E3A0;
extern vector3 lbl_8031E3A8;
extern vector3 lbl_8031E3B4;
extern vector3 lbl_8031E3C0;
extern vector3 lbl_8031E3CC;
extern vector3 lbl_8031E3D8;
extern vector3 lbl_8031E3E4;
extern float lbl_8031E3F0;
extern vector3 lbl_8031E3F4;
extern float lbl_8031E400;
extern float lbl_8031E404;
extern float lbl_8031E408;
extern float lbl_8031E40C;
extern vector3 lbl_8031E410;
extern vector3 lbl_8031E41C;
extern vector3 lbl_8031E428;
extern vector3 lbl_8031E434;
extern vector3 lbl_8031E440;
extern vector3 lbl_8031E44C;
extern vector3 lbl_8031E458;
extern vector3 lbl_8031E464;
extern vector3 lbl_8031E470;
extern vector3 lbl_8031E47C;
extern vector3 lbl_8031E488;
extern vector3 lbl_8031E494;
extern void* g_PlayerParameters;

float x_sin__Ff(float);
void fn_80251558(void*);

void fn_80199978(void* actor, int val) {
    volatile float pad[4];
    (void)pad;
    if (val != 0xFFFF || actor == 0) {
        return;
    }

    lbl_8031E3A0.x = 90.0f;
    lbl_8031E3A0.y = 100.0f;
    lbl_8031E39C = 0;

    lbl_8031E3D8.z = 0.16f;
    lbl_8031E3F0 = -(-0.32f) + 0.3f;

    lbl_8031E3A8.x = 0.0f;
    lbl_8031E3A8.z = 0.0f;

    lbl_8031E3B4.x = 0.0f;
    lbl_8031E3B4.y = -0.02f;
    lbl_8031E3B4.z = 0.0f;

    lbl_8031E3C0.x = 0.0f;
    lbl_8031E3C0.y = 0.26f;
    lbl_8031E3C0.z = 0.0f;

    lbl_8031E3CC.x = 0.0f;
    lbl_8031E3CC.y = 0.51f;
    lbl_8031E3CC.z = 0.0f;

    lbl_8031E3D8.x = 0.0f;

    lbl_8031E3E4.x = 0.0f;
    lbl_8031E3E4.y = -0.14f;
    lbl_8031E3E4.z = 0.0f;

    lbl_8031E3F4.x = 0.0f;
    lbl_8031E3A8.y = -0.32f;
    lbl_8031E3D8.y = 0.16f;
    lbl_8031E3F4.y = 0.0f;
    lbl_8031E3F4.z = 0.0f;

    
    float half_pi = 1.5708f;
    float sin1 = x_sin__Ff(half_pi - 0.785398f);

    lbl_8031E400 = sin1;

    float sin2 = x_sin__Ff(half_pi - 80.0f);
    lbl_8031E404 = sin2;

    lbl_8031E408 = 1.1f * 1.1f;
    lbl_8031E40C = 0.4f * 0.4f;

    lbl_8031E410.z = 0.4f;
    lbl_8031E41C.z = 0.25f;
    lbl_8031E434.z = 0.2f;
    lbl_8031E410.x = 0.0f;
    lbl_8031E410.y = -0.85f;
    lbl_8031E41C.x = 0.0f;
    lbl_8031E428.x = 0.0f;
    lbl_8031E428.z = 0.2f;
    lbl_8031E440.x = 0.0f;
    lbl_8031E434.x = 0.0f;
    lbl_8031E440.y = -0.35f;
    lbl_8031E440.z = 0.0f;
    lbl_8031E44C.x = 0.0f;
    lbl_8031E44C.y = -0.95f;
    lbl_8031E44C.z = 0.0f;
    lbl_8031E458.x = 0.0f;
    lbl_8031E458.y = -0.3f;
    lbl_8031E41C.y = -0.5f;
    lbl_8031E428.y = -0.5f;
    lbl_8031E434.y = -0.35f;
    lbl_8031E458.z = 0.07f;
    lbl_8031E464.z = -0.219518f;
    lbl_8031E470.z = -6.0f;
    lbl_8031E47C.z = -16.0f;
    lbl_8031E488.z = -0.5f;
    lbl_8031E494.x = 0.0f;
    lbl_8031E494.z = -8.0f;
    lbl_8031E464.x = 0.0f;
    lbl_8031E464.y = 0.901352f;
    lbl_8031E470.x = 0.0f;
    lbl_8031E47C.x = 0.0f;
    lbl_8031E47C.y = 3.0f;
    lbl_8031E488.x = 0.0f;
    lbl_8031E488.y = 0.5f;
    lbl_8031E494.y = 8.0f;
    lbl_8031E470.y = 3.0f;

    fn_80251558(&g_PlayerParameters);
}
}
