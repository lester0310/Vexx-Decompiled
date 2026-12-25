// Vexx (GJXP51) - Span Area 1: fn_80167074
// Address: 0x80167074 - 0x801670C4 (size 0x50)
// Symbol: fn_80167074 (fn_80167074)



extern "C" {
void fn_8025077C(void*, void*);
void fn_80225974(void*, void*);
void reserve__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FUi(void*, int);

void* fn_80167074(char* self) {
    char buf[4];
    fn_8025077C(self, buf);
    fn_80225974(self + 16, buf + 1);
    reserve__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FUi(self + 16, 20);
    return self;
}
}
