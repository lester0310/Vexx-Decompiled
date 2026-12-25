extern "C" {
extern const float lbl_8027CF3C;

struct Vec3 {
    float x, y, z;
};

void HandleRootTranslate__6CActorFRC7vector3(void*, Vec3*);

void HandleRootTranslate__13CPlayerObjectFRC7vector3(char* self, Vec3* in_vec) {
    Vec3 vec = *in_vec;
    if (*(int*)(self + 0xd20) != 0 || *(int*)(self + 0x94c) != 0) {
        vec.x = lbl_8027CF3C;
        vec.z = lbl_8027CF3C;
    }
    HandleRootTranslate__6CActorFRC7vector3(self, &vec);
}
}
