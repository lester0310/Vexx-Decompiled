// Vexx (GJXP51) - Span Area 1: fn_80167990
// Address: 0x80167990 - 0x80167D38 (size 0x3A8)

struct vector3 {
    float x, y, z;
};

extern "C" {
void fn_8011D320(void*, int, float);
void fn_80167504(void*, void*);

extern vector3 lbl_8031E3A8;
extern vector3 lbl_8031E3B4;
extern vector3 lbl_8031E3C0;
extern vector3 lbl_8031E3CC;
extern vector3 lbl_8031E3E4;
extern float lbl_8031E3F0;
extern vector3 lbl_8031E3F4;

static inline void CallMember(void* obj, float f) {
    char* vtbl = *(char**)((char*)obj + 52);
    char* adj = (char*)obj + *(short*)(vtbl + 16);
    (*(void (**)(void*, float))(vtbl + 20))(adj, f);
}

void fn_80167990(void* self) {
    void* r164 = *(void**)((char*)self + 164);
    fn_8011D320(r164, 9, 0.0f);

    void* arr = *(void**)((char*)*(void**)((char*)self + 164) + 12);
    void* o0 = ((void**)arr)[0];
    void* o1 = ((void**)arr)[1];
    void* o2 = ((void**)arr)[2];
    void* o3 = ((void**)arr)[3];
    void* o4 = ((void**)arr)[4];

    CallMember(o0, 0.3f);
    *(vector3*)((char*)o0 + 4) = lbl_8031E3A8;
    *(char*)((char*)o0 + 48) = 1;
    *(char*)((char*)o0 + 49) = 1;

    CallMember(o1, 0.3f);
    *(vector3*)((char*)o1 + 4) = lbl_8031E3B4;
    *(char*)((char*)o1 + 48) = 1;
    *(char*)((char*)o1 + 49) = 1;

    CallMember(o2, 0.3f);
    *(vector3*)((char*)o2 + 4) = lbl_8031E3C0;
    *(char*)((char*)o2 + 48) = 1;
    *(char*)((char*)o2 + 49) = 1;

    CallMember(o3, 0.75f);
    *(vector3*)((char*)o3 + 4) = lbl_8031E3CC;
    *(char*)((char*)o3 + 48) = 1;
    *(char*)((char*)o3 + 49) = 0;

    CallMember(o4, 0.3f);
    *(vector3*)((char*)o4 + 4) = lbl_8031E3E4;
    *(char*)((char*)o4 + 48) = 0;
    *(char*)((char*)o4 + 49) = 0;

    void* arr2 = *(void**)((char*)*(void**)((char*)self + 164) + 12);
    void* o5 = ((void**)arr2)[5];
    void* o6 = ((void**)arr2)[6];
    void* o7 = ((void**)arr2)[7];

    CallMember(o5, 0.3f);
    *(char*)((char*)o5 + 49) = 0;
    *(char*)((char*)o5 + 48) = 0;
    vector3 v5 = lbl_8031E3A8;
    v5.z = -v5.y;
    v5.y = lbl_8031E3A8.z;
    *(vector3*)((char*)o5 + 4) = v5;

    CallMember(o6, 0.3f);
    *(char*)((char*)o6 + 49) = 0;
    *(char*)((char*)o6 + 48) = 0;
    vector3 v6 = lbl_8031E3B4;
    v6.z = -v6.y;
    v6.y = lbl_8031E3B4.z;
    *(vector3*)((char*)o6 + 4) = v6;

    CallMember(o7, lbl_8031E3F0);
    *(char*)((char*)o7 + 49) = 0;
    *(char*)((char*)o7 + 48) = 0;
    vector3 v7 = lbl_8031E3C0;
    v7.z = -v7.y;
    v7.y = lbl_8031E3C0.z;
    *(vector3*)((char*)o7 + 4) = v7;

    void* o8 = ((void**)*(void**)((char*)*(void**)((char*)self + 164) + 12))[8];
    CallMember(o8, 0.0f);
    *(vector3*)((char*)o8 + 4) = lbl_8031E3F4;
    *(char*)((char*)o8 + 48) = 0;
    *(char*)((char*)o8 + 49) = 0;
    *(float*)((char*)self + 14460) = 0.0f;

    fn_80167504((char*)self + 3488, self);
}
}
