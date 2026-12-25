extern "C" {
int x_rand__Fv(void);

float Formula_360Trand__Fv(void) {
    return (float)x_rand__Fv() * 4.6566129e-10f * 360.0f;
}
}
