extern "C" {
int x_rand__Fv(void);

float Formula_1Srand__Fv(void) {
    return 1.0f - (float)x_rand__Fv() * 4.6566129e-10f;
}
}
