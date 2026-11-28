inline void* operator new(unsigned int, void* p) { return p; }
// Vexx (GJXP51) - Span Area 1: spawn_19ctextmessagehandlerfpcc5colorp6cactoriiifpc5color
// Address: 0x801A03EC - 0x801A0558 (size 0x16C)
// Symbol: CTextMessageHandler::Spawn(const char*, color, CActor*, int, int, int, float, const color*)

struct color {
    unsigned int rgba;
};

class CVexxTextMessage;
class CActor;

namespace x_std {
    template <class T, class Alloc>
    struct vector {
        T* _start;
        T* _finish;
        T* _end_of_storage;
        vector(const Alloc& a = Alloc());
        void pop_back();
        void reserve(unsigned int n);
        void push_back(const T& x);
    };
    template <class T>
    struct allocator {};
}

extern "C" {
extern const float lbl_8027DF84; // 0.0f
extern x_std::vector<CVexxTextMessage*, x_std::allocator<CVexxTextMessage*> >* m_Messages__19CTextMessageHandler;
extern float m_MaximumTextWidth__19CTextMessageHandler;

void* __nw__FUi(unsigned int size);

void __ct__16CVexxTextMessageFPCc5colorP6CActoriiifPC5color(
    void* self,
    const char* text,
    color col,
    CActor* parent,
    int a, int b, int c,
    float maxWidth,
    float timeout,
    const color* customCol
);

void Spawn__19CTextMessageHandlerFPCc5colorP6CActoriiifPC5color(
    char* handler,
    const char* text,
    color col,
    CActor* parent,
    int a, int b, int c,
    float timeout,
    const color* customCol)
{
    float f0 = lbl_8027DF84;
    const char* s_text = text;
    CActor* s_parent = parent;
    int s_a = a;
    int s_b = b;
    int s_c = c;
    const color* s_customCol = customCol;

    if (timeout < f0) {
        char* active = *(char**)(handler + 0x27C);
        if (active != 0) {
            *(int*)(active + 0x2A4) = 1;
            *(int*)(*(char**)(handler + 0x27C) + 0x2A8) = 1;
        }

        if (m_Messages__19CTextMessageHandler != 0) {
            while (m_Messages__19CTextMessageHandler->_end_of_storage > m_Messages__19CTextMessageHandler->_finish) {
                CVexxTextMessage* last = *(m_Messages__19CTextMessageHandler->_end_of_storage - 1);
                if (last != 0) {
                    typedef void (*VFunc)(void*, int);
                    char* vtable = *(char**)((char*)last + 0x260);
                    short off = *(short*)(vtable + 0x2D8);
                    VFunc fn = *(VFunc*)(vtable + 0x2DC);
                    fn((char*)last + off, 3);
                }
                m_Messages__19CTextMessageHandler->pop_back();
                if (m_Messages__19CTextMessageHandler->_end_of_storage <= m_Messages__19CTextMessageHandler->_finish) {
                    break;
                }
            }
        }
        return;
    }

    void* mem = __nw__FUi(776);
    __ct__16CVexxTextMessageFPCc5colorP6CActoriiifPC5color(
        mem, s_text, col, s_parent, s_a, s_b, s_c, m_MaximumTextWidth__19CTextMessageHandler, timeout, s_customCol
    );

    if (m_Messages__19CTextMessageHandler == 0) {
        void* vecMem = __nw__FUi(16);
        x_std::allocator<CVexxTextMessage*> alloc;
        m_Messages__19CTextMessageHandler = new (vecMem) x_std::vector<CVexxTextMessage*, x_std::allocator<CVexxTextMessage*> >(alloc);
        m_Messages__19CTextMessageHandler->reserve(5);
    }

    CVexxTextMessage* msg = (CVexxTextMessage*)mem;
    m_Messages__19CTextMessageHandler->push_back(msg);
}
}
