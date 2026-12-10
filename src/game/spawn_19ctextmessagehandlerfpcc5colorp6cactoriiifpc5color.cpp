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

void* __ct__16CVexxTextMessageFPCc5colorP6CActoriiifPC5color(
    void* self,
    const char* text,
    color col,
    CActor* parent,
    // Retail passes 4 ints + 2 floats + a stack arg (customCol). maxWidth is
    // listed before the ints so its f1 move lands between parent and a in the
    // arg-setup RTL: that sets the pseudo live lengths that give retail's
    // r28 (text) / r27-r25 (b,c,d) allocation.
    float maxWidth, int a, int b, int c, int d, float timeout,
    const color* customCol
);

void Spawn__19CTextMessageHandlerFPCc5colorP6CActoriiifPC5color(
    char* handler,
    const char* text,
    color col,
    CActor* parent,
    int a, int b, int c, int d,
    float timeout,
    const color* customCol)
{
    float f0 = lbl_8027DF84;
    // Frame spacer (+8): spacer's address escapes after push_back's &msg, so
    // purge_addressof places it after msg (24); the acc/acc2 cycle survives
    // cse1 and is deleted by flow, emitting no code.
    long long spacer;
    int acc, acc2;

    if (timeout < f0) {
        char* active = *(char**)(handler + 0x27C);
        if (active != 0) {
            *(int*)(active + 0x2A4) = 1;
            *(int*)(*(char**)(handler + 0x27C) + 0x2A8) = 1;
        }

        if (m_Messages__19CTextMessageHandler != 0) {
            if (m_Messages__19CTextMessageHandler->_end_of_storage > m_Messages__19CTextMessageHandler->_finish) do {
                CVexxTextMessage* last = *(m_Messages__19CTextMessageHandler->_end_of_storage - 1);
                if (last != 0) {
                    typedef void (*VFunc)(void*, int);
                    char* vtable = *(char**)((char*)last + 0x260);
                    short off = *(short*)(vtable + 0x2D8);
                    VFunc fn = *(VFunc*)(vtable + 0x2DC);
                    fn((char*)last + off, 3);
                }
                m_Messages__19CTextMessageHandler->pop_back();
                acc2 = acc;
            } while (m_Messages__19CTextMessageHandler->_end_of_storage > m_Messages__19CTextMessageHandler->_finish);
        }
        return;
    }

    CVexxTextMessage* msg = (CVexxTextMessage*)__ct__16CVexxTextMessageFPCc5colorP6CActoriiifPC5color(
        __nw__FUi(776), text, col, parent, m_MaximumTextWidth__19CTextMessageHandler, a, b, c, d, timeout, customCol
    );

    if (m_Messages__19CTextMessageHandler == 0) {
        void* vecMem = __nw__FUi(16);
        x_std::allocator<CVexxTextMessage*> alloc;
        m_Messages__19CTextMessageHandler = new (vecMem) x_std::vector<CVexxTextMessage*, x_std::allocator<CVexxTextMessage*> >(alloc);
        m_Messages__19CTextMessageHandler->reserve(5);
    }

    m_Messages__19CTextMessageHandler->push_back(msg);
    acc = acc2 + ((char*)&spacer)[4];
}
}
