// Vexx (GJXP51)
extern "C" {
float x_sqrt__Ff(float f);

float GetVelocityOverrideRemaining__13CPlayerObjectCFv(char* self) {
    float* p = (float*)(self + 0x808);
    float x = p[0];
    float y = p[1];
    float z = p[2];
    return x_sqrt__Ff(x * x + y * y + z * z);
}
}
