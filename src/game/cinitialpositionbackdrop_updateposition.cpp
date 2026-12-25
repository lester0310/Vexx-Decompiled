// Vexx (GJXP51) - Span Area 1: cinitialpositionbackdrop_updateposition
// Address: 0x801AA578 - 0x801AA608 (size 0x90)
// Symbol: CInitialPositionBackDrop::UpdatePosition (UpdatePosition)

struct Vec3 {
    float x;
    float y;
    float z;

    Vec3& operator+=(const Vec3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
};

extern "C" {
void GetCurrentCameraPosition__9CBackdropFR7vector3(void* self, Vec3* out);
void SetPosition__6CActorFRC7vector3(void* self, const Vec3* position);

void UpdatePosition(void* self) {
    char* bytes = (char*)self;
    Vec3 position;
    GetCurrentCameraPosition__9CBackdropFR7vector3(self, &position);
    Vec3 offset = position;
    offset += *(Vec3*)(bytes + 0x268);
    SetPosition__6CActorFRC7vector3(self, &offset);
}
}
