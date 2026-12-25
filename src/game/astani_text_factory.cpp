extern "C" {
void* __nw__FUi(unsigned int);
void* __ct__22CAstaniTranslatingTextPCc(void*, const char*);
}

class CAstaniTranslatingText {
public:
    static void* Make(const char* text, const char*, const char*);
};

void* CAstaniTranslatingText::Make(const char* text, const char*, const char*) {
    void* mem = __nw__FUi(0x358);
    return __ct__22CAstaniTranslatingTextPCc(mem, text);
}
