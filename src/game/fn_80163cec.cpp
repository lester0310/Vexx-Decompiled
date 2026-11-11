// Vexx (GJXP51)
extern "C" {
extern void* m_EmptyData__Q25x_std6string;
extern void* lbl_802B3B90;
void* fn_80059CCC(void*);

void* fn_80163CEC(char* self) {
    fn_80059CCC(self);
    *(void**)(self + 0x30) = m_EmptyData__Q25x_std6string;
    *(void**)(self + 0x28) = &lbl_802B3B90;
    return self;
}
}
