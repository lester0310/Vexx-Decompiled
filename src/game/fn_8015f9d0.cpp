// Vexx (GJXP51)
extern "C" {
extern void* m_EmptyData__Q25x_std6string;
extern void* lbl_802B3AA8;
void* fn_80057594(void*);

void* fn_8015F9D0(char* self) {
    fn_80057594(self);
    *(void**)(self + 0x14) = m_EmptyData__Q25x_std6string;
    *(void**)(self + 0x10) = &lbl_802B3AA8;
    return self;
}
}
