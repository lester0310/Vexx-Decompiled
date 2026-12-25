extern "C" {
extern const char lbl_80279EC0[];

char* x_strncpy__FPcPCcUi(char *destination, const char *source, unsigned int count);
char *x_strupr__FPc(char *text);
const char *x_strstr__FPCcT0(const char *text, const char *search);
void fn_800D18A0(void *self, void *resource);
void LoadGeometry__6CActorFPCci(void *self, void *arg2, void *arg3);

void fn_8019331C(void *self, const char *arg2, void *arg3) {
    char filename[128];
    const char* pattern = lbl_80279EC0;

    x_strncpy__FPcPCcUi(filename, arg2, 0x7F);
    filename[0x7F] = 0;
    x_strupr__FPc(filename);

    int isJinx = x_strstr__FPCcT0(filename, pattern) != 0 ? 1 : 0;
    if (isJinx) {
        void* r4 = *(void**)((char*)self + 0xCB0);
        if (r4 != 0) {
            fn_800D18A0(self, r4);
            *(void**)((char*)self + 0xCB0) = 0;
            return;
        }
    } else {
        void* r9 = *(void**)((char*)self + 0xCB0);
        if (r9 == 0) {
            void* r0 = *(void**)((char*)self + 0x90);
            *(void**)((char*)self + 0x90) = r9;
            *(void**)((char*)self + 0xCB0) = r0;
            LoadGeometry__6CActorFPCci(self, (void*)arg2, arg3);
            return;
        }
    }

    LoadGeometry__6CActorFPCci(self, (void*)arg2, arg3);
}
}
