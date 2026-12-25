extern "C" {
extern void* __vt__Q26Bosses6CSumo1;
extern char m_pSumo__Q26Bosses6CSumo1;
extern const float lbl_80281EEC;

void* __nw__FUi(unsigned int);
void __ct__Q26Bosses5CSumoFPCcPCcPCc(void* self, void* a, void* b, void* c);
void __t8safe_ptr1Z6CActor(void* self);
short link__t8safe_ptr1Z6CActorP6CActor(void* self, void* target);
void* __cl__Ct8safe_ptr1Z6CActor(const void* self);

void* Make__Q26Bosses6CSumo1FPCcPCcPCc(void* a, void* b, void* c) {
    char* obj = (char*)__nw__FUi(0x680);
    __ct__Q26Bosses5CSumoFPCcPCcPCc(obj, a, b, c);
    *(void**)(obj + 0x260) = &__vt__Q26Bosses6CSumo1;
    __t8safe_ptr1Z6CActor(obj + 0x648);
    __t8safe_ptr1Z6CActor(obj + 0x654);
    float z = lbl_80281EEC;
    *(float*)(obj + 0x668) = z;
    *(float*)(obj + 0x670) = z;
    *(float*)(obj + 0x674) = z;
    link__t8safe_ptr1Z6CActorP6CActor(obj + 0x648, 0);
    link__t8safe_ptr1Z6CActorP6CActor(&m_pSumo__Q26Bosses6CSumo1, obj);
    return __cl__Ct8safe_ptr1Z6CActor(&m_pSumo__Q26Bosses6CSumo1);
}
}
