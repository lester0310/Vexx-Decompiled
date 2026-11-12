// NONMATCHING: 180/184 instructions (+16 bytes)
// BLOCKER: register-matrix
// NOTES: fn_80194dd8 | 0/46 | 184 | BLOCKED | class 4 register matrix: first diff `lwz r9,0x114` vs `lwz r10,0x114`, th

extern "C" {
extern const float m_ZeroVector__6CActor[3];
extern const float lbl_8027CD88;
extern const float lbl_802A7A40;

void fn_8016B124(void* self, int mode);
void fn_8017A820(void* self, int mode);

void fn_80194DD8(void* self) {
    fn_8016B124(self, 0);

    void* physics = *(void**)((char*)self + 0x114);
    const float* source = physics != 0
        ? reinterpret_cast<const float*>(static_cast<char*>(physics) + 0x1C)
        : m_ZeroVector__6CActor;

    if (source[1] <= lbl_8027CD88)
        *(float*)((char*)physics + 0xC) = lbl_802A7A40;

    if (*(int*)((char*)self + 0xA34) == 0)
        return;

    if (*(int*)((char*)self + 0x84C) == 0) {
        fn_8017A820(self, 1);
    } else {
        void* table = *(void**)((char*)self + 0x260);
        short offset = *(short*)((char*)table + 0x260);
        void (*method)(void*, int) =
            *(void (**)(void*, int))((char*)table + 0x264);
        method((char*)self + offset, 1);
    }
}
}
