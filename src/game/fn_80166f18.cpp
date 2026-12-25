
extern "C" {
extern const float lbl_80277054;
extern const float lbl_80277050;
extern int lbl_8031D0C8;

struct Vec3 { float x, y, z; };
extern Vec3 ArbitraryHorizontalUnitVector__26_unnamed_PlayerAttack_cpp_;

void fn_80166F18(int a, int b) {
    if (b != 0xFFFF) return;
    if (a == 0) return;
    float f13 = lbl_80277054;
    float f0 = lbl_80277050;
    lbl_8031D0C8 = 0;
    ArbitraryHorizontalUnitVector__26_unnamed_PlayerAttack_cpp_.x = f0; float* p = (float*)&ArbitraryHorizontalUnitVector__26_unnamed_PlayerAttack_cpp_; p[2] = p[1] = f13;
}
}
