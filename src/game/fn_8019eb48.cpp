// Vexx (GJXP51)
extern "C" {
void* fn_80198314(void*);
void fn_801F0828(void*, void*);

void fn_8019EB48(void* self, void* cam, void* actor) {
    int flag = 1;
    if (*(void**)((char*)cam + 0x288) == 0) flag = 0;
    if (flag) {
        fn_801F0828(fn_80198314(cam), actor);
    }
}
}
