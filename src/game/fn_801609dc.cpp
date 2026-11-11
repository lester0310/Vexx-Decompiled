extern const char lbl_80275FDC[];
extern const char lbl_8027605C[];
extern const char lbl_80276064[];
extern const char lbl_8027606C[];
extern const char lbl_80276074[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void* parser, void* obj, const void* prop);
int fn_800588B4(void* obj, void* parser);
int fn_800827C4(void* m38, void* parser, const char* s1, const char* s2);

static inline int ParserMatch(void* parser, const char* str) {
    char* vtable = *(char**)parser;
    short offset = *(short*)(vtable + 0x58);
    typedef int (*Func)(void*, const char*);
    Func func = *(Func*)(vtable + 0x5C);
    return func((char*)parser + offset, str);
}

static inline void ParserReadVal(void* parser, void* out) {
    char* vtable = *(char**)parser;
    short offset = *(short*)(vtable + 0xA0);
    typedef void (*Func)(void*, void*);
    Func func = *(Func*)(vtable + 0xA4);
    func((char*)parser + offset, out);
}

int fn_801609DC(void* thisPtr, void* parser) {
    char* self = (char*)thisPtr;
    int ret = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, thisPtr, lbl_80275FDC) != 0) {
        ret = 1;
    } else if (ParserMatch(parser, lbl_8027605C) != 0) {
        ret = 1;
        ParserReadVal(parser, (char*)__builtin_alloca(0) + 8);
        unsigned int raw = *(unsigned int*)((char*)__builtin_alloca(0) + 8);
        unsigned char bytes[4];
        bytes[0] = (unsigned char)raw;
        bytes[1] = (unsigned char)(raw >> 8);
        bytes[2] = (unsigned char)(raw >> 16);
        bytes[3] = (unsigned char)(raw >> 24);
        *(unsigned int*)(self + 0x30) = *(unsigned int*)bytes;
        *(unsigned char*)(self + 0x33) = 0xFF;
    } else if (ParserMatch(parser, lbl_80276064) != 0) {
        ret = 1;
        ParserReadVal(parser, (char*)__builtin_alloca(0) + 0x10);
        unsigned int raw = *(unsigned int*)((char*)__builtin_alloca(0) + 0x10);
        unsigned char bytes[4];
        bytes[0] = (unsigned char)raw;
        bytes[1] = (unsigned char)(raw >> 8);
        bytes[2] = (unsigned char)(raw >> 16);
        bytes[3] = (unsigned char)(raw >> 24);
        *(unsigned int*)(self + 0x34) = *(unsigned int*)bytes;
        *(unsigned char*)(self + 0x37) = 0xFF;
    } else if (fn_800588B4(thisPtr, parser) != 0) {
        ret = 1;
    } else if (fn_800827C4(self + 0x38, parser, lbl_8027606C, lbl_80276074) != 0) {
        ret = 1;
    }
    return ret;
}
}
