// Vexx (GJXP51)
extern "C" {
void fn_80197400(void* self, int arg);

void fn_80194028(char* self) {
    fn_80197400(self, 8);
    *(int*)(self + 0xB10) = 0;
}
}
