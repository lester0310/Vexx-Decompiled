// Vexx (GJXP51)
extern "C" {
extern const float lbl_8027CF58;
extern const float lbl_8027CF5C;
float x_ModAngle__Ff(float);

void AdvanceSwimBob__13CPlayerObjectFf(char* self, float dt) {
    float angle = dt * lbl_8027CF58 * lbl_8027CF5C + *(float*)(self + 0xca8);
    *(float*)(self + 0xca8) = angle;
    *(float*)(self + 0xca8) = x_ModAngle__Ff(angle);
}
}
