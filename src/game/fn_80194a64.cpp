// Vexx (GJXP51) - Span Area 1: fn_80194a64
extern "C" {
extern const float lbl_8027CD64;
extern const float lbl_8027CD68;

struct vector3 {
    float x;
    float y;
    float z;
};

void SetPosition__6CActorFRC7vector3(void*, const vector3*);
void* GetBlendedCamera__13CPlayerObjectFv(void*);

void PoleClimbOnExit__13CPlayerObjectFR6CActor(char* self) {
    vector3 pos = *(vector3*)(self + 0x48);
    pos.y += lbl_8027CD64;
    SetPosition__6CActorFRC7vector3(self, &pos);
    if (GetBlendedCamera__13CPlayerObjectFv(self) != 0) {
        *(float*)((char*)GetBlendedCamera__13CPlayerObjectFv(self) + 0x528) = lbl_8027CD68;
    }
}
}
