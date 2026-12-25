struct vector3 {
    float x;
    float y;
    float z;
    inline void Zero(float f) {
        z = f;
        y = f;
        x = f;
    }
};

struct block104 {
    int words[26];
};

extern "C" {
extern const float lbl_8027A700;
extern const float lbl_8027A704;

void BuildAngles__15CSchizoRotationFRC10quaternion(void* out, const void* src);
float x_atan2__Fff(float y, float x);
void SetRotations__6CActorFRC7radian3(void* self, const void* rot);
void AddPhysics__6CActorFv(void* self);

void GoToWallSneak__13CPlayerObjectFRC10CCollision(void* self, void* arg) {
    char* s = (char*)self;
    char* a = (char*)arg;
    vector3 v;
    if (*(int*)(s + 0xf4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&v, s + 0xf8);
    } else {
        const int* src = (const int*)(s + 0x108);
        int x = src[0];
        int y = src[1];
        int z = src[2];
        *(int*)&v.x = x;
        *(int*)&v.y = y;
        *(int*)&v.z = z;
    }
    v.y = x_atan2__Fff(*(float*)(a + 0x24), *(float*)(a + 0x2c)) + lbl_8027A700;
    SetRotations__6CActorFRC7radian3(s, &v);
    if (*(int*)(s + 0x114) == 0) {
        AddPhysics__6CActorFv(s);
    }
    ((vector3*)(*(char**)(s + 0x114) + 0x1c))->Zero(lbl_8027A704);
    *(block104*)(s + 0xcb8) = *(block104*)a;

    void* vt = *(void**)(s + 0x260);
    ((void (*)(void*, int))(*(void**)((char*)vt + 0x264)))(
        s + *(short*)((char*)vt + 0x260), 230);
}
}
