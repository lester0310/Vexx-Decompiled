// Vexx (GJXP51)
extern "C" {
extern const float lbl_80267CBC;

float Alpha__6CActorCFv(const char* self) {
    const char* pDraw = *(const char**)(self + 0x1E4);
    if (pDraw != 0)
        return *(const float*)(pDraw + 4);
    return lbl_80267CBC;
}
}
