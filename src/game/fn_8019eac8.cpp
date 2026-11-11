
struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027D930;
void SetPosition__6CActorFRC7vector3(void* actor, const vector3& pos);

int fn_8019EAC8(void* dummy, void* actor) {
    char* a = (char*)actor;
    char* cam = *(char**)(a + 0x288);
    int flag = 1;
    if (cam == 0) flag = 0;
    const vector3* src = flag ? (const vector3*)(cam + 0x48) : (const vector3*)(a + 0xa8);
    vector3 pos = *src;
    pos.y += lbl_8027D930;
    SetPosition__6CActorFRC7vector3(actor, pos);
    return 1;
}
}
