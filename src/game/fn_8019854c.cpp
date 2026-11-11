
extern "C" {
void fn_80168B1C(void*);
void fn_800D6F20(void*, float);


void fn_8019854C(void* self, float dt) {
    volatile int pad;
    fn_80168B1C(self);
    fn_800D6F20(self, dt);
}

}
