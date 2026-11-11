// Vexx (GJXP51) - Span Area 1: fn_801aa534
// Address: 0x801AA534 - 0x801AA578 (size 0x44)
// Symbol: fn_801AA534 (fn_801AA534)



extern "C" {
void Setup__6CActorFv(void* actor);

struct Vec3 {
    int x, y, z;
};

void fn_801AA534(void* object) {
    char* bytes = (char*)object;
    *(Vec3*)(bytes + 0x268) = *(Vec3*)(bytes + 0x48);
    Setup__6CActorFv(object);
}
}
