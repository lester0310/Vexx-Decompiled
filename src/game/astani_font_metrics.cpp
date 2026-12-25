
struct Color {
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;

    inline void SetFromU32(unsigned int raw) {
        b3 = raw >> 24;
        b2 = (raw & 0x00FF0000) >> 16;
        b1 = (raw & 0x0000FF00) >> 8;
        b0 = raw;
    }
};

extern "C" {
extern char m_MemberProperties__10CVexxDeity[];
extern char lbl_80274FA0[];

int GetProperty__15CTextFileParserFPvPC9CProperty(void* parser, void* self, const void* prop);
int ParseProperty__6CDeityFR15CTextFileParser(void* self, void* parser);

int ParseProperty__10CVexxDeityFR15CTextFileParser(char* self, char* parser) {
    int handled = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, m_MemberProperties__10CVexxDeity) != 0) {
        handled = 1;
    } else {
        unsigned int raw;
        typedef int (*ReadFn)(void*, const char*, unsigned int*);
        char* vt = *(char**)parser;
        ReadFn fn = *(ReadFn*)(vt + 0x174);
        if (fn(parser + *(short*)(vt + 0x170), lbl_80274FA0, &raw) != 0) {
            Color c;
            c.SetFromU32(raw);
            *(Color*)(self + 0x2E0) = c;
            handled = 1;
        } else if (ParseProperty__6CDeityFR15CTextFileParser(self, parser) != 0) {
            handled = 1;
        }
    }
    return handled;
}
}
