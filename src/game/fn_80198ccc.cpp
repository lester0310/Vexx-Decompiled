struct Vector3 {
    float x, y, z;
};

extern "C" {
extern const Vector3 lbl_8031E410;
extern const float lbl_802A7A28;

void fn_800D1EE8(void*, int);

void LedgeHangExit__13CPlayerObjectFR6CActor(void* self) {
    char* p = (char*)self;
    *(Vector3*)(p + 0x37E0) = lbl_8031E410;

    int flags = *(int*)(p + 0x40);
    fn_800D1EE8(self, flags | 0x1C);

    *(int*)(p + 0xFBC) = 0;

    char* a = *(char**)(p + 0xA4);
    char* b = *(char**)(a + 0xC);
    char* c = *(char**)(b + 8);
    char* vtable = *(char**)(c + 0x34);
    short offset = *(short*)(vtable + 0x10);
    void (*method)(void*, float) = *(void(**)(void*, float))(vtable + 0x14);
    method(c + offset, lbl_802A7A28);
}
}
