extern const char m_MemberProperties__30CLinkEventToDisplayJinxMessage[];
extern const char lbl_8027605C[];
extern const char lbl_80276064[];
extern const char lbl_8027606C[];
extern const char lbl_80276074[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void* parser, void* obj, const void* prop);
int ParseProperty__10CLinkEventFR15CTextFileParser(void* obj, void* parser);
int ParseProperty__7CTextIdFR15CTextFileParserPCcPCc(void* m38, void* parser, const char* s1, const char* s2);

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

struct Colour {
    unsigned char r, g, b, a;
};

/* Unpack a packed 0xAABBGGRR word; components are widened to int before
   the byte stores, which yields retail's rlwinm extracts. */
static inline void UnpackColour(Colour* out, unsigned int raw) {
    int a = raw >> 24;
    int b = (raw >> 16) & 0xFF;
    int g = (raw >> 8) & 0xFF;
    int r = raw & 0xFF;
    Colour c;
    c.a = a;
    c.b = b;
    c.g = g;
    c.r = r;
    *out = c;
}

int ParseProperty__30CLinkEventToDisplayJinxMessageFR15CTextFileParser(void* thisPtr, void* parser) {
    char* self = (char*)thisPtr;
    int ret = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, thisPtr, m_MemberProperties__30CLinkEventToDisplayJinxMessage) != 0) {
        ret = 1;
    } else if (ParserMatch(parser, lbl_8027605C) != 0) {
        unsigned int raw;
        ret = 1;
        ParserReadVal(parser, &raw);
        UnpackColour((Colour*)(self + 0x30), raw);
        *(unsigned char*)(self + 0x33) = 0xFF;
    } else if (ParserMatch(parser, lbl_80276064) != 0) {
        unsigned int raw;
        ret = 1;
        ParserReadVal(parser, &raw);
        UnpackColour((Colour*)(self + 0x34), raw);
        *(unsigned char*)(self + 0x37) = 0xFF;
    } else if (ParseProperty__10CLinkEventFR15CTextFileParser(thisPtr, parser) != 0) {
        ret = 1;
    } else if (ParseProperty__7CTextIdFR15CTextFileParserPCcPCc(self + 0x38, parser, lbl_8027606C, lbl_80276074) != 0) {
        ret = 1;
    }
    return ret;
}
}
