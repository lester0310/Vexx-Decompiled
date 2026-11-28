// Vexx (GJXP51) - Span Area 1: fn_801744cc
// Address: 0x801744CC - 0x801746A0 (size 0x1D4)
// Symbol: fn_801744CC

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A44C; // 0.5f

void Position__12CWallClimberFR7vector3(void* self, vector3& out);
void Refresh__6CActorCFv(void* self);

void fn_801744CC(vector3& outVec, char* player) {
    vector3 pos1, pos2;
    Position__12CWallClimberFR7vector3(*(void**)(player + 0x9B4), pos1);
    Position__12CWallClimberFR7vector3(*(void**)(player + 0x9B8), pos2);

    float half = lbl_8027A44C;
    vector3 mid;
    mid.x = (pos1.x + pos2.x) * half;
    mid.y = (pos1.y + pos2.y) * half;
    mid.z = (pos1.z + pos2.z) * half;

    if (*(unsigned char*)(player + 0x32) != 0) {
        typedef void (*VFunc)(char*, void*);
        char* vtable = *(char**)(player + 0x260);
        short offset = *(short*)(vtable + 0x308);
        VFunc fn = *(VFunc*)(vtable + 0x30C);
        void* target = *(void**)(player + 0x7C);
        if (target != 0) {
            Refresh__6CActorCFv(target);
        }
        fn(player + offset, target);
        *(unsigned char*)(player + 0x32) = 0;
    }

    char* matrix = player + 0x148;
    float fx = *(float*)(player + 0x37EC);
    float fy = *(float*)(player + 0x37F0);
    float fz = *(float*)(player + 0x37F4);

    float tx = *(float*)(matrix + 0x00) * fx + *(float*)(matrix + 0x10) * fy + *(float*)(matrix + 0x20) * fz + *(float*)(matrix + 0x30);
    float ty = *(float*)(matrix + 0x04) * fx + *(float*)(matrix + 0x14) * fy + *(float*)(matrix + 0x24) * fz + *(float*)(matrix + 0x34);
    float tz = *(float*)(matrix + 0x08) * fx + *(float*)(matrix + 0x18) * fy + *(float*)(matrix + 0x28) * fz + *(float*)(matrix + 0x38);

    vector3 pPos = *(vector3*)(player + 0x48);
    outVec.x = (mid.x + tx) - pPos.x;
    outVec.y = (mid.y + ty) - pPos.y;
    outVec.z = (mid.z + tz) - pPos.z;
}
}
