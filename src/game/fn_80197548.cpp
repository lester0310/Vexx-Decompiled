// Vexx (GJXP51)
extern "C" {
void SetGravityEffect__6CActorf(void* self, float val);

void fn_80197548(void* self, float val) {
    *(float*)((char*)self + 0xf5c) = val;
    SetGravityEffect__6CActorf(self, val);
}
}
