// Vexx (GJXP51) - Span Area 1: fn_8019eee0
// Address: 0x8019EEE0 - 0x8019EF10 (size 0x30)
// Symbol: fn_8019EEE0 (fn_8019EEE0)



extern "C" {
extern char lbl_802B6888;
void fn_8019B91C(void *object, unsigned int flags);

void fn_8019EEE0(void *object, unsigned int flags) {
    *(void **)object = &lbl_802B6888;
    fn_8019B91C(object, flags);
}
}
