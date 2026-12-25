// Vexx (GJXP51) - Span Area 1: fn_80197b68
// Address: 0x80197B68 - 0x80197C18 (size 0xB0)
// Symbol: CameraTrackingPosition__13CPlayerObjectFv (CameraTrackingPosition__13CPlayerObjectFv)

struct vector3 {
    float X, Y, Z;
    vector3& operator+=(const vector3& V) {
        X += V.X;
        Y += V.Y;
        Z += V.Z;
        return *this;
    }
};

extern "C" {
vector3 CameraTrackingPosition__13CPlayerObjectFv(char* player) {
    vector3 result = *(vector3*)(player + 2160);
    vector3* pos = (vector3*)(player + 72);
    void* phys = *(void**)(player + 324);

    result += *pos;

    int type;
    if (phys != 0) {
        type = *(int*)phys;
    } else {
        type = 0;
    }
    if (type == 27) {
        result.Y = pos->Y;
    } else {
        result.Y = *(float*)(player + 2180);
    }
    return result;
}
}
