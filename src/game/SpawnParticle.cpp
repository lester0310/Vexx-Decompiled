// Vexx (GJXP51) - spawn_particle_params
// INFERRED: the file name, from the class.
// Address: 0x8012BD70 - 0x8012BDEC, 1 function.

extern "C" {
extern void link__t8safe_ptr1Z6CActorP6CActor(void*, int);
    extern void Clear__14CSpawnParticleFf(void*, float);
extern const float lbl_8026FCA8;

// 0x8012BD70 (124 bytes): Clear__14CSpawnParticleFf — zero the word fields
// in retail store order, set the two floats, set two flag words to 1,
// link the safe_ptr at +116, then zero +136/+132.
void Clear__14CSpawnParticleFf(void* self, float a) {
    char* s = (char*)self;
    *(int*)s = 0;
    *(int*)(s + 4) = 0;
    *(int*)(s + 8) = 0;
    *(int*)(s + 12) = 0;
    *(int*)(s + 24) = 0;
    *(int*)(s + 28) = 0;
    *(int*)(s + 96) = 0;
    *(int*)(s + 100) = 0;
    *(float*)(s + 16) = a;
    *(float*)(s + 20) = lbl_8026FCA8;
    *(int*)(s + 104) = 1;
    *(int*)(s + 140) = 1;
    link__t8safe_ptr1Z6CActorP6CActor(s + 116, 0);
    *(int*)(s + 132) = 0;
    *(int*)(s + 136) = 0;
}
}
