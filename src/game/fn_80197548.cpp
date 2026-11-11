// Vexx (GJXP51)
extern "C" {
void fn_800D6B38(void* self, float val);

void fn_80197548(void* self, float val) {
    *(float*)((char*)self + 0xf5c) = val;
    fn_800D6B38(self, val);
}
}
