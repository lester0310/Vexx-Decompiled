// Vexx (GJXP51) - Span Area 1: fn_801a3124
// Address: 0x801A3124 - 0x801A31F0 (size 0xCC)
// Symbol: __dt__16CVexxTextMessageFv (__dt__16CVexxTextMessageFv)

extern "C" {
extern void* m_Messages__19CTextMessageHandler;
extern void* m_EmptyData__Q25x_std6string;
extern char __vt__16CVexxTextMessage[];
void* fn_80253518(void*, void*, void*);
void fn_80253484(void*, void*);
void __builtin_vec_delete(void*);
void Delete__Q25x_std6stringFv(void*);
void destroy_safe_actor_pointer(void*, int) __asm__("_._t8safe_ptr1Z6CActor");
void __dt__6CActorFv(void*, int);

void __dt__16CVexxTextMessageFv(char* self, int flag) {
    *(void**)(self + 0x260) = __vt__16CVexxTextMessage;
    if (*(int*)(self + 0x7C) != 0) {
        void* msgs = m_Messages__19CTextMessageHandler;
        if (msgs != 0) {
            void* end = *(void**)((char*)msgs + 8);
            void* begin = *(void**)((char*)msgs + 4);
            void* item = self;
            void* found = fn_80253518(begin, end, &item);
            void* msgs2 = m_Messages__19CTextMessageHandler;
            void* end2 = *(void**)((char*)msgs2 + 8);
            if (found != end2) {
                fn_80253484(msgs2, found);
            }
        }
    }
    if (*(int*)(self + 0x2B4) != 0) {
        __builtin_vec_delete(*(void**)(self + 0x2B4));
    }
    {
        char* str = self + 0x2BC;
        if (*(void**)str != m_EmptyData__Q25x_std6string) {
            Delete__Q25x_std6stringFv(str);
        }
    }
    destroy_safe_actor_pointer(self + 0x268, 2);
    __dt__6CActorFv(self, flag);
}
}
