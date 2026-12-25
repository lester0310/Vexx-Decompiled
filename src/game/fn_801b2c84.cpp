// 0x801B2C84 (0x70 bytes): is the current mode one of 26, 27, 28 or 31?
struct Mode {
    int kind;
};
class ModePointer {
public:
    int IsNull() const { return mode == 0; }
    int Kind() const { return IsNull() ? 0 : mode->kind; }
private:
    Mode* mode;
};
struct ModeOwner {
    char unknown0[324];
    ModePointer mode;                       // 324
};

extern "C" int IsSummoning__Q26Bosses6CSumo1CFv(const ModeOwner* self) {
    return self->mode.Kind() == 31 || self->mode.Kind() == 26 || self->mode.Kind() == 27 || self->mode.Kind() == 28;
}
