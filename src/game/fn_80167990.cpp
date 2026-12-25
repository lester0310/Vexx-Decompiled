struct vector3 {
    float x, y, z;
};

extern "C" {
extern float lbl_802A7A20;
extern float lbl_802A7A24;
extern float lbl_802A7A28;
extern float lbl_802A7A2C;
extern float lbl_802A7A38;

void AddSphereParts__18CCollisionGeometryFif(void*, int, float);
void SetPlayer__17CVexxFireBallModeFP13CPlayerObject(void*, void*);

extern vector3 lbl_8031E3A8;
extern vector3 lbl_8031E3B4;
extern vector3 lbl_8031E3C0;
extern vector3 lbl_8031E3CC;
extern vector3 lbl_8031E3E4;
extern float lbl_8031E3F0;
extern vector3 lbl_8031E3F4;

static inline void SetRadius(void* obj, float f) {
    char* vtbl = *(char**)((char*)obj + 52);
    char* adj = (char*)obj + *(short*)(vtbl + 16);
    (*(void (**)(void*, float))(vtbl + 20))(adj, f);
}

void InitializeCollisionSpheres__13CPlayerObjectFv(void* self) {
    vector3 temp;
    void* r164 = *(void**)((char*)self + 164);
    AddSphereParts__18CCollisionGeometryFif(r164, 9, 0.0f);

    void* arr = *(void**)((char*)*(void**)((char*)self + 164) + 12);
    void* o0 = ((void**)arr)[0];
    void* o1 = ((void**)arr)[1];
    void* o2 = ((void**)arr)[2];
    void* o3 = ((void**)arr)[3];
    void* o4 = ((void**)arr)[4];

    SetRadius(o0, lbl_802A7A20);
    *(vector3*)((char*)o0 + 4) = lbl_8031E3A8;
    *(char*)((char*)o0 + 49) = 1;
    *(char*)((char*)o0 + 48) = 1;

    SetRadius(o1, lbl_802A7A24);
    *(vector3*)((char*)o1 + 4) = lbl_8031E3B4;
    *(char*)((char*)o1 + 49) = 1;
    *(char*)((char*)o1 + 48) = 1;

    SetRadius(o2, lbl_802A7A28);
    *(vector3*)((char*)o2 + 4) = lbl_8031E3C0;
    *(char*)((char*)o2 + 49) = 1;
    *(char*)((char*)o2 + 48) = 1;

    SetRadius(o3, lbl_802A7A2C);
    *(vector3*)((char*)o3 + 4) = lbl_8031E3CC;
    *(char*)((char*)o3 + 48) = 1;
    *(char*)((char*)o3 + 49) = 0;

    SetRadius(o4, lbl_802A7A38);
    *(vector3*)((char*)o4 + 4) = lbl_8031E3E4;
    *(char*)((char*)o4 + 49) = 0;
    *(char*)((char*)o4 + 48) = 0;

    void* arr2 = *(void**)((char*)*(void**)((char*)self + 164) + 12);
    void* o5 = ((void**)arr2)[5];
    void* o6 = ((void**)arr2)[6];
    void* o7 = ((void**)arr2)[7];

    SetRadius(o5, lbl_802A7A20);
    *(char*)((char*)o5 + 49) = 0;
    *(char*)((char*)o5 + 48) = 0;
    temp = lbl_8031E3A8;
    {
        float y = temp.y;
        temp.y = temp.z;
        temp.z = -y;
    }
    *(vector3*)((char*)o5 + 4) = temp;

    SetRadius(o6, lbl_802A7A24);
    *(char*)((char*)o6 + 49) = 0;
    *(char*)((char*)o6 + 48) = 0;
    temp = lbl_8031E3B4;
    {
        float y = temp.y;
        temp.y = temp.z;
        temp.z = -y;
    }
    *(vector3*)((char*)o6 + 4) = temp;

    SetRadius(o7, lbl_802A7A28);
    *(char*)((char*)o7 + 49) = 0;
    *(char*)((char*)o7 + 48) = 0;
    temp = lbl_8031E3C0;
    {
        float z = temp.z;
        temp.z = -temp.y;
        temp.y = z;
    }
    *(vector3*)((char*)o7 + 4) = temp;

    void* o8 = ((void**)*(void**)((char*)*(void**)((char*)self + 164) + 12))[8];
    SetRadius(o8, lbl_8031E3F0);
    *(vector3*)((char*)o8 + 4) = lbl_8031E3F4;
    *(char*)((char*)o8 + 49) = 0;
    *(char*)((char*)o8 + 48) = 0;
    *(float*)((char*)self + 14460) = 0.0f;

    SetPlayer__17CVexxFireBallModeFP13CPlayerObject((char*)self + 3488, self);
}
}
