extern "C" {
extern char *m_EmptyData__Q25x_std6string;
extern const char lbl_8027D890[];
void Delete__Q25x_std6stringFv(void *object);
void Render__6CActorFv();
int fn_8019EA50(void*);
void* Player__6CLevelCFi(void*, int);
void* fn_8019ECF0(void*, void*);
void x_format__Q25x_std6stringFPCce(void*, const char*, ...);
void RenderTextOverActor__Q28MiniGame17CRingsGameRefereeFP6CActorPCc(void*, void*, const char*);
}

namespace x_std {
class string {
public:
    char *m_data;
    string() : m_data(m_EmptyData__Q25x_std6string) {}
    ~string() {
        if (m_data != m_EmptyData__Q25x_std6string) {
            Delete__Q25x_std6stringFv(this);
        }
    }
};
}

extern "C" {
void Render__Q28MiniGame17CRingsGameRefereeFv(void* thisPtr) {
    char* p = (char*)thisPtr;
    Render__6CActorFv();
    if (*(int*)(p + 0x2C4) != 0 && fn_8019EA50(thisPtr) == 0) {
        for (int i = 0; i < *(int*)(p + 0x2AC) + 1; ++i) {
            void* level = *(void**)(p + 0x58);
            void* player = Player__6CLevelCFi(level, i);
            if (*(unsigned char*)((char*)player + 0x2E) != 0) {
                x_std::string str;
                void* arg = fn_8019ECF0(thisPtr, player);
                x_format__Q25x_std6stringFPCce(&str, lbl_8027D890, arg);
                RenderTextOverActor__Q28MiniGame17CRingsGameRefereeFP6CActorPCc(thisPtr, player, str.m_data);
            }
        }
    }
}
}
