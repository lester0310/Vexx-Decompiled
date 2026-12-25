// Vexx (GJXP51) - Span Area 1: __ct__20CRecentPlayerAttacksFv
// Address: 0x80167074 - 0x801670C4 (size 0x50)
// Symbol: __ct__20CRecentPlayerAttacksFv (__ct__20CRecentPlayerAttacksFv)



extern "C" {
void __ct__Q25x_std80vector_23CPlayerAttackDamageInfo_Q25x_std36allocator_23CPlayerAttackDamageInfo__FRCQ25x_std36allocator_23CPlayerAttackDamageInfo_(void*, void*);
void __ct__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FRCQ25x_std19allocator_P6CActor_(void*, void*);
void reserve__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FUi(void*, int);

void* __ct__20CRecentPlayerAttacksFv(char* self) {
    char buf[4];
    __ct__Q25x_std80vector_23CPlayerAttackDamageInfo_Q25x_std36allocator_23CPlayerAttackDamageInfo__FRCQ25x_std36allocator_23CPlayerAttackDamageInfo_(self, buf);
    __ct__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FRCQ25x_std19allocator_P6CActor_(self + 16, buf + 1);
    reserve__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FUi(self + 16, 20);
    return self;
}
}
