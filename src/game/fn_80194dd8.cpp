
extern "C" {
extern const float m_ZeroVector__6CActor[3];
extern const float lbl_8027CD88;
extern const float lbl_802A7A40;

void CalculateAirborneMovement__13CPlayerObjectFfi(void* self, int mode);
void Fall__13CPlayerObjectFi(void* self, int mode);

void FlareKickAdvance__13CPlayerObjectFR6CActorf(void* self) {
    CalculateAirborneMovement__13CPlayerObjectFfi(self, 0);

    void* physics = *(void**)((char*)self + 0x114);
    const float* source = physics != 0
        ? reinterpret_cast<const float*>(static_cast<char*>(physics) + 0x1C)
        : m_ZeroVector__6CActor;

    if (source[1] <= lbl_8027CD88)
        *(float*)(*(char**)((char*)self + 0x114) + 0xC) = lbl_802A7A40;

    if (*(int*)((char*)self + 0xA34) == 0)
        return;

    if (*(int*)((char*)self + 0x84C) != 0) {
        void* table = *(void**)((char*)self + 0x260);
        short offset = *(short*)((char*)table + 0x260);
        void (*method)(void*, int) =
            *(void (**)(void*, int))((char*)table + 0x264);
        method((char*)self + offset, 1);
    } else {
        Fall__13CPlayerObjectFi(self, 1);
    }
}
}
