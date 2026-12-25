// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B3E60;
void __ct__10CLinkEventFv(void*);
void fn_80166F64(void*);

void* fn_80162F68(char* self) {
    __ct__10CLinkEventFv(self);
    *(void**)(self + 0x28) = &lbl_802B3E60;
    fn_80166F64(self + 0x2c);
    return self;
}
}
