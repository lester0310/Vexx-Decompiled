struct vector3 {
    int x, y, z;
};

extern "C" {
extern const float lbl_8027CF60;
extern const float lbl_8027CF64;

int fn_80184194(void*, float*, float*);
void SetPosition__6CActorFRC7vector3(void*, const vector3&);

void fn_8019863C(char* self) {
    float* posF = (float*)(self + 0x48);
    float f18 = posF[1];
    if (*(int*)(self + 0x9a4) == 0) {
        float f1c = lbl_8027CF64;
        if (fn_80184194(self, &f18, &f1c)) {
            vector3 newPos;
            vector3* pos = (vector3*)(self + 0x48);
            newPos = *pos;
            *(float*)&newPos.y = f18 - lbl_8027CF60;
            SetPosition__6CActorFRC7vector3(self, newPos);
        }
    }
}
}
