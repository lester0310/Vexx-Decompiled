// Vexx (GJXP51)
extern "C" {
float x_frand__Fff(float a, float b);

void fn_801981A4(char* self) {
    *(float*)(self + 0x270) = x_frand__Fff(*(float*)(self + 0x4FC), *(float*)(self + 0x500));
}
}
