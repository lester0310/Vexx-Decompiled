struct Color {
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;

    inline void SetFromU32(unsigned int raw) {
        b3 = (unsigned char)(raw >> 24);
        b1 = (unsigned char)(raw >> 8);
        b2 = (unsigned char)(raw >> 16);
        b0 = (unsigned char)raw;
    }
};

extern "C" {
extern char lbl_80274F90[];
extern char lbl_80274FA0[];

int GetProperty__15CTextFileParserFPvPC9CProperty(void* parser, void* self, const void* prop);
int fn_800DDC04(void* self, void* parser);

int fn_80159D60(char* self, char* parser) {
    int handled = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80274F90) != 0) {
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
        } else if (fn_800DDC04(self, parser) != 0) {
            handled = 1;
        }
    }
    return handled;
}
}
