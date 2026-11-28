struct vector3 {
    float x, y, z;
};

struct matrix4 {
    float m[4][4];
};

extern "C" {
extern const float lbl_80282944; // 0.0f
extern const float lbl_80282948; // 0.0001f
extern const float lbl_8028294C; // 1.0f
extern const float lbl_80282950; // -1.0f
extern const float lbl_80282954; // 3.14159f
extern const float lbl_80282958; // 0.1f

void* Player__6CLevelCFi(void*, int);
void fn_802213BC(matrix4*, const matrix4*, const matrix4*);
float x_sqrt__Ff(float);
float x_atan2__Fff(float, float);
float x_ModAngle2__Ff(float);
float x_MinAngleDiff__Fff(float, float);
void x_sincos__FfRfRf(float, float&, float&);
void fn_80244798(matrix4*, const matrix4*);

static inline void InvertMat(matrix4& out, const matrix4& in) {
    float c0 = in.m[1][1] * in.m[2][2] - in.m[1][2] * in.m[2][1];
    float c1 = in.m[1][0] * in.m[2][2] - in.m[1][2] * in.m[2][0];
    float c2 = in.m[1][0] * in.m[2][1] - in.m[1][1] * in.m[2][0];
    float det = in.m[0][0] * c0 - in.m[0][1] * c1 + in.m[0][2] * c2;
    float mag = (det < lbl_80282944) ? -det : det;
    if (mag < lbl_80282948) return;
    float invDet = lbl_8028294C / det;
    out.m[0][0] = invDet * c0;
    out.m[1][0] = -invDet * c1;
    out.m[2][0] = invDet * c2;
    out.m[0][1] = -invDet * (in.m[0][1] * in.m[2][2] - in.m[0][2] * in.m[2][1]);
    out.m[1][1] = invDet * (in.m[0][0] * in.m[2][2] - in.m[0][2] * in.m[2][0]);
    out.m[2][1] = -invDet * (in.m[0][0] * in.m[2][1] - in.m[0][1] * in.m[2][0]);
    out.m[0][2] = invDet * (in.m[0][1] * in.m[1][2] - in.m[0][2] * in.m[1][1]);
    out.m[1][2] = -invDet * (in.m[0][0] * in.m[1][2] - in.m[0][2] * in.m[1][0]);
    out.m[2][2] = invDet * (in.m[0][0] * in.m[1][1] - in.m[0][1] * in.m[1][0]);
    out.m[0][3] = lbl_80282944;
    out.m[1][3] = lbl_80282944;
    out.m[2][3] = lbl_80282944;
    out.m[3][0] = -(in.m[3][0] * out.m[0][0] + in.m[3][1] * out.m[1][0] + in.m[3][2] * out.m[2][0]);
    out.m[3][1] = -(in.m[3][0] * out.m[0][1] + in.m[3][1] * out.m[1][1] + in.m[3][2] * out.m[2][1]);
    out.m[3][2] = -(in.m[3][0] * out.m[0][2] + in.m[3][1] * out.m[1][2] + in.m[3][2] * out.m[2][2]);
    out.m[3][3] = lbl_8028294C;
}

matrix4* fn_801B8FD4(matrix4* out, matrix4* m1, void* unused, int boneIdx, char* self) {
    void* player = Player__6CLevelCFi(*(void**)(self + 88), 0);
    void* p512 = *(void**)((char*)player + 512);
    int dead = 0;
    if (p512 == 0 || *(float*)((char*)p512 + 4) <= lbl_80282944) {
        dead = 1;
    }
    if (dead != 0) {
        return m1;
    }

    matrix4 worldMat;
    worldMat = *(matrix4*)(self + 328);

    matrix4 boneMat;
    fn_802213BC(&boneMat, &worldMat, m1);
    *m1 = boneMat;

    vector3 trans;
    trans.x = lbl_80282944;
    trans.y = *(float*)(self + 192);
    trans.z = lbl_80282944;

    vector3 p;
    p.x = worldMat.m[0][0] * trans.x + worldMat.m[1][0] * trans.y + worldMat.m[2][0] * trans.z + m1->m[3][0];
    p.y = worldMat.m[0][1] * trans.x + worldMat.m[1][1] * trans.y + worldMat.m[2][1] * trans.z + m1->m[3][1];
    p.z = worldMat.m[0][2] * trans.x + worldMat.m[1][2] * trans.y + worldMat.m[2][2] * trans.z + m1->m[3][2];

    m1->m[3][0] = p.x;
    m1->m[3][1] = p.y;
    m1->m[3][2] = p.z;

    *(vector3*)(self + 1588) = p;

    char* p144 = *(char**)(self + 144);
    char* vtbl = *(char**)(p144 + 52);
    short off = *(short*)(vtbl + 56);
    void (*fn)(void*, int, matrix4*) = *(void (**)(void*, int, matrix4*))(vtbl + 60);
    fn(p144 + off, boneIdx - 1, &boneMat);

    matrix4 invMat;
    InvertMat(invMat, boneMat);
    invMat.m[3][0] = lbl_80282944;
    invMat.m[3][1] = lbl_80282944;
    invMat.m[3][2] = lbl_80282944;

    matrix4 tempMat;
    fn_802213BC(&tempMat, &invMat, &boneMat);
    *m1 = tempMat;

    void* player2 = Player__6CLevelCFi(*(void**)(self + 88), 0);
    vector3 playerPos = *(vector3*)((char*)player2 + 72);

    vector3 dir;
    dir.x = playerPos.x - *(float*)(self + 1588);
    dir.y = playerPos.y - *(float*)(self + 1592);
    dir.z = playerPos.z - *(float*)(self + 1596);

    vector3 localDir;
    localDir.x = lbl_80282944;
    localDir.y = lbl_80282944;
    localDir.z = lbl_80282950;

    vector3 transDir;
    transDir.x = m1->m[0][0] * localDir.x + m1->m[1][0] * localDir.y + m1->m[2][0] * localDir.z + m1->m[3][0];
    transDir.y = m1->m[0][1] * localDir.x + m1->m[1][1] * localDir.y + m1->m[2][1] * localDir.z + m1->m[3][1];
    transDir.z = m1->m[0][2] * localDir.x + m1->m[1][2] * localDir.y + m1->m[2][2] * localDir.z + m1->m[3][2];

    float dHoriz = x_sqrt__Ff(transDir.x * transDir.x + transDir.z * transDir.z);
    float pitch1 = x_atan2__Fff(transDir.y, dHoriz);
    float yaw1 = x_atan2__Fff(transDir.x, transDir.z);

    float dirHoriz = x_sqrt__Ff(dir.x * dir.x + dir.z * dir.z);
    float pitch2 = x_atan2__Fff(dir.y, dirHoriz);
    float yaw2 = x_atan2__Fff(dir.x, dir.z);

    float diffYaw = x_ModAngle2__Ff((yaw2 + lbl_80282954) - (yaw1 + lbl_80282954));
    float minYaw = *(float*)(self + 1556);
    float maxYaw = *(float*)(self + 1568);
    if (diffYaw < minYaw) {
        diffYaw = minYaw;
    } else if (diffYaw > maxYaw) {
        diffYaw = maxYaw;
    }

    float diffPitch = x_ModAngle2__Ff(pitch2 - pitch1);
    float minPitch = *(float*)(self + 1552);
    float maxPitch = *(float*)(self + 1564);
    if (diffPitch < minPitch) {
        diffPitch = minPitch;
    } else if (diffPitch > maxPitch) {
        diffPitch = maxPitch;
    }

    float curYaw = *(float*)(self + 1576);
    float yawDelta = x_MinAngleDiff__Fff(diffYaw, curYaw);
    *(float*)(self + 1576) = curYaw + yawDelta * lbl_80282958;

    float curPitch = *(float*)(self + 1580);
    float pitchDelta = x_MinAngleDiff__Fff(diffPitch, curPitch);
    *(float*)(self + 1580) = curPitch + pitchDelta * lbl_80282958;

    matrix4 currentBoneMat;
    p144 = *(char**)(self + 144);
    vtbl = *(char**)(p144 + 52);
    off = *(short*)(vtbl + 56);
    fn = *(void (**)(void*, int, matrix4*))(vtbl + 60);
    fn(p144 + off, boneIdx, &currentBoneMat);

    matrix4 rotMat;
    matrix4 temp2;
    fn_802213BC(&temp2, &currentBoneMat, &currentBoneMat);
    *(matrix4*)(self + 1488) = temp2;

    float negYaw = -*(float*)(self + 1576);
    if (negYaw != lbl_80282944) {
        float s, c;
        x_sincos__FfRfRf(negYaw, s, c);
        matrix4 yRot;
        yRot.m[0][0] = c;  yRot.m[0][1] = lbl_80282944; yRot.m[0][2] = -s; yRot.m[0][3] = lbl_80282944;
        yRot.m[1][0] = lbl_80282944; yRot.m[1][1] = lbl_8028294C; yRot.m[1][2] = lbl_80282944; yRot.m[1][3] = lbl_80282944;
        yRot.m[2][0] = s;  yRot.m[2][1] = lbl_80282944; yRot.m[2][2] = c;  yRot.m[2][3] = lbl_80282944;
        yRot.m[3][0] = lbl_80282944; yRot.m[3][1] = lbl_80282944; yRot.m[3][2] = lbl_80282944; yRot.m[3][3] = lbl_8028294C;
        matrix4 combined;
        fn_802213BC(&combined, &yRot, (matrix4*)(self + 1488));
        *(matrix4*)(self + 1488) = combined;
    }

    float pitchVal = *(float*)(self + 1580);
    if (pitchVal != lbl_80282944) {
        float s, c;
        x_sincos__FfRfRf(pitchVal, s, c);
        matrix4 xRot;
        xRot.m[0][0] = lbl_8028294C; xRot.m[0][1] = lbl_80282944; xRot.m[0][2] = lbl_80282944; xRot.m[0][3] = lbl_80282944;
        xRot.m[1][0] = lbl_80282944; xRot.m[1][1] = c;  xRot.m[1][2] = s;  xRot.m[1][3] = lbl_80282944;
        xRot.m[2][0] = lbl_80282944; xRot.m[2][1] = -s; xRot.m[2][2] = c;  xRot.m[2][3] = lbl_80282944;
        xRot.m[3][0] = lbl_80282944; xRot.m[3][1] = lbl_80282944; xRot.m[3][2] = lbl_80282944; xRot.m[3][3] = lbl_8028294C;
        matrix4 combined;
        fn_802213BC(&combined, &xRot, (matrix4*)(self + 1488));
        *(matrix4*)(self + 1488) = combined;
    }

    fn_80244798(m1, (matrix4*)(self + 1488));
    return m1;
}
}
