// 4x4 matrix product. Retail is hand-written paired-single assembly, which C++ cannot reproduce, so this unit
// stays NonMatching.
extern "C" void fn_802213BC(float* result, const float* a, const float* b) {
    float product[16];
    for (int row = 0; row < 4; ++row) {
        for (int column = 0; column < 4; ++column) {
            const float* scale = b + row * 4;
            product[row * 4 + column] = a[column] * scale[0] + a[4 + column] * scale[1] + a[8 + column] * scale[2]
                + a[12 + column] * scale[3];
        }
    }
    for (int i = 0; i < 16; ++i)
        result[i] = product[i];
}
