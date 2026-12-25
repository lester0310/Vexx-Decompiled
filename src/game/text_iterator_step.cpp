struct Span {
    int m_pad;
    void* m_begin;
    void* m_end;
};

extern "C" {
extern void* _g_Game;
void clear__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__Fv(void*);
void* Group__11CTextGroupsCFs(void*, int);
int LastNumber__10CTextGroupCFv(void*);
void reserve__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUi(void*, int);
void push_back__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FRCUi(void*, const void*);
void fn_802532B8(void*, void*);
void fn_802532F8(void*, void*, void*);

void BuildTextIdList__13CTextIteratorFv(void* self) {
    char* p = (char*)self;
    clear__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__Fv(p + 0x27C);
    char* p26c = p + 0x26C;
    short id = *(short*)(p26c + 4);
    void* c4 = *(void**)((char*)_g_Game + 0xC4);
    if (id == 0) return;
    void* item = Group__11CTextGroupsCFs(c4, id);
    if (!item) return;

    unsigned short r0 = *(unsigned short*)(p26c + 6);
    int start;
    if (r0 == 0) {
        r0 = 1;
        start = r0;
    } else {
        start = r0;
    }

    int end;
    if (*(int*)(p + 0x274) == 0) {
        end = LastNumber__10CTextGroupCFv(item);
    } else {
        end = *(unsigned short*)(p + 0x276);
    }

    if ((unsigned int)end >= (unsigned int)start) {
        reserve__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FUi(p + 0x27C, end - start + 1);
    }

    for (int cur = start; cur <= end; cur += *(int*)(p + 0x278)) {
        unsigned int val = ((unsigned int)(unsigned short)id << 16) | (unsigned short)cur;
        push_back__Q25x_std34vector_Ui_Q25x_std13allocator_Ui__FRCUi(p + 0x27C, &val);
    }

    switch (*(int*)(p + 0x268)) {
    case 0: {
        Span* span = (Span*)(p + 0x27C);
        fn_802532B8(span->m_begin, span->m_end);
        break;
    }
    case 1:
        break;
    case 2: {
        Span* span = (Span*)(p + 0x27C);
        int dummy;
        fn_802532F8(span->m_begin, span->m_end, &dummy);
        break;
    }
    }
}
}
