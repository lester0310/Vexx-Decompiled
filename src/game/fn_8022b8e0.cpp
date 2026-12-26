// Vexx (GJXP51) - colour bytes to a vector
// Range: 0x8022B8E0 - 0x8022B978
// A shared inline copy: its constants sit with an earlier file, so tools/symfix.py checks them
// against the retail image and links the copy at 0x8025C6A8.

struct Vec3 {
    float x, y, z;
    Vec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
};
struct Color {
    unsigned int value;
    unsigned int red() const { return value >> 24; }
    unsigned int green() const { return (value >> 16) & 0xFF; }
    unsigned int blue() const { return (value >> 8) & 0xFF; }
};

extern "C" {
// 0x8022B8E0: colour bytes to the 0-1 range
// Name INFERRED (not recovered): describes what the code does.
Vec3 ColorToVector__FRC5color(const Color* color) {
    return Vec3(color->red() / 255.0f, color->green() / 255.0f, color->blue() / 255.0f);
}
}
