// Vexx (GJXP51)
extern "C" {
void fn_800D6450(void*, int);
void Setup__6CActorFv(void*);

void Setup__12CScreenSlashFv(void* self) {
    fn_800D6450(self, 0x71);
    Setup__6CActorFv(self);
}
}
