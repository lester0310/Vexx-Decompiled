// Vexx (GJXP51) - Span Area 1: fn_80171cb0
// Address: 0x80171CB0 - 0x80172058 (size 0x3A8)

struct vector3 {
    float x, y, z;
};

struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

struct matrix4 {
    float m[4][4];
};

extern "C" {
void fn_8016A064(void*);
void BuildAngles__15CSchizoRotationFRC10quaternion(vector3*, const quaternion*);
int FollowBehavior__13CJinxedCameraCFv(void*);
void fn_8017F180(vector3*, void*, float);
void WorldPosition__6CActorCFRC7vector3(void*, vector3*, const vector3*);
void fn_801171C0(vector3*, void*, const vector3*, float, int);
void SetPosition__6CActorFRC7vector3(void*, const vector3*);
float fn_801976A0(void*, float);
float x_ModAngle2__Ff(float);
void SetRotations__6CActorFRC7radian3(void*, const radian3*);
void GetHotPoint__6CActorCFiR7matrix4(void*, int, matrix4*);
void LocalPosition__6CActorCFRC7vector3(void*, vector3*, const vector3*);

void fn_80171CB0(void* self, float dt) {
    fn_8016A064(self);

    void* r9_324 = *(void**)((char*)self + 324);
    float speedVal = r9_324 ? *(float*)((char*)r9_324 + 16) : 0.0f;

    void* a3376 = *(void**)((char*)self + 3376);
    vector3 angles;
    if (*(int*)((char*)a3376 + 244) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&angles, (const quaternion*)((char*)a3376 + 248));
    } else {
        angles = *(vector3*)((char*)a3376 + 264);
    }

    void* cam = *(void**)((char*)self + 88);
    if ((FollowBehavior__13CJinxedCameraCFv(cam) & 16) == 0) {
        void* r9 = *(void**)((char*)self + 324);
        float s = r9 ? *(float*)((char*)r9 + 16) : 0.0f;
        if (s > 0.35f) {
            vector3 vOffset;
            vOffset.x = 0.0f;
            vOffset.y = -0.05f;
            vOffset.z = 0.21f;

            vOffset.x *= speedVal;
            vOffset.y *= speedVal;
            vOffset.z *= speedVal;

            float r16 = r9 ? *(float*)((char*)r9 + 16) : 0.0f;
            vector3 pos56;
            fn_8017F180(&pos56, self, r16);

            vector3 pos40;
            pos40.x = pos56.x + vOffset.x;
            pos40.y = pos56.y + vOffset.y;
            pos40.z = pos56.z + vOffset.z;

            vector3 worldPos;
            WorldPosition__6CActorCFRC7vector3(self, &worldPos, &pos40);

            vector3 finalPos;
            void* a3376_2 = *(void**)((char*)self + 3376);
            fn_801171C0(&finalPos, (char*)a3376_2 + 72, &worldPos, 0.3f, 1);
            SetPosition__6CActorFRC7vector3(a3376_2, &finalPos);

            void* r9_2 = *(void**)((char*)self + 324);
            float s2 = r9_2 ? *(float*)((char*)r9_2 + 16) : 0.0f;
            angles.x = fn_801976A0(self, s2) - (speedVal * -0.20944f);
        }
    }

    void* r9_3 = *(void**)((char*)self + 324);
    float s3 = r9_3 ? *(float*)((char*)r9_3 + 16) : 0.0f;
    if (s3 > 0.35f) {
        vector3 selfAngles;
        if (*(int*)((char*)self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&selfAngles, (const quaternion*)((char*)self + 248));
        } else {
            selfAngles = *(vector3*)((char*)self + 264);
        }

        float diffAngle = angles.y - selfAngles.y;
        float modA = x_ModAngle2__Ff(diffAngle);
        float absModA = (modA < 0.0f) ? -modA : modA;

        if (absModA > 0.01f) {
            vector3 sAng;
            if (*(int*)((char*)self + 244) != 0) {
                BuildAngles__15CSchizoRotationFRC10quaternion(&sAng, (const quaternion*)((char*)self + 248));
            } else {
                sAng = *(vector3*)((char*)self + 264);
            }

            float m = x_ModAngle2__Ff(sAng.y);
            float d = *(float*)((char*)self + 3408) - m;
            float absD = (d < 0.0f) ? -d : d;
            float step = absD * 1.53846f * dt;
            if (d <= 0.0f) {
                step = -step;
            }
            angles.y += step;
        }
    }

    SetRotations__6CActorFRC7radian3(*(void**)((char*)self + 3376), (const radian3*)&angles);

    if (*(int*)((char*)self + 2612) != 0) {
        matrix4 hotMat;
        GetHotPoint__6CActorCFiR7matrix4(self, *(int*)((char*)self + 3380), &hotMat);

        vector3 localP;
        vector3 hotP;
        hotP.x = hotMat.m[3][0];
        hotP.y = hotMat.m[3][1];
        hotP.z = hotMat.m[3][2];
        LocalPosition__6CActorCFRC7vector3(self, &localP, &hotP);

        *(vector3*)((char*)self + 3384) = localP;
        *(vector3*)((char*)self + 3396) = *(vector3*)((char*)self + 3396);
        *(float*)((char*)self + 3396) = 0.0f;
        *(float*)((char*)self + 3400) = 0.0f;
        *(float*)((char*)self + 3404) = 0.0f;

        char* vtbl = *(char**)((char*)self + 608);
        char* adj = (char*)self + *(short*)(vtbl + 608);
        (*(void (**)(void*, int))(vtbl + 612))(adj, 8);
    }
}
}
