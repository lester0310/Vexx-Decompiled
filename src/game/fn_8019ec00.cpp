// Vexx (GJXP51)
extern "C" {
void* fn_80198314(void*);
void fn_801F07E0(void*, void*);

void fn_8019EC00(void* dummy, void* cam, void* dummy2, void* actor) {
    int flag = 1;
    if (*(void**)((char*)cam + 0x288) == 0) flag = 0;
    if (flag) {
        fn_801F07E0(fn_80198314(cam), actor);
    }
}
}
