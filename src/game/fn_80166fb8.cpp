// Vexx (GJXP51) - Span Area 1: fn_80166fb8
// Address: 0x80166FB8 - 0x80167070 (size 0xB8)
// Symbol: fn_80166FB8 (fn_80166FB8)

extern "C" {
extern const char lbl_80276E84[];
extern const char lbl_80276F74[];
extern const float lbl_8027705C;

int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);

int fn_80166FB8(void* self, void* parser) {
    char* c = (char*)self;
    int r = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80276E84)) {
        r = 1;

        void** vt = *(void***)parser;
        short adj = *(short*)((char*)vt + 0x58);
        int (*fn)(void*, const void*) =
            *(int (**)(void*, const void*))((char*)vt + 0x5C);
        if (fn((char*)parser + adj, lbl_80276F74)) {
            *(int*)(c + 0x20) += 1;
        }

        float k = lbl_8027705C;
        if (!(*(float*)(c + 0x2C) == k &&
              *(float*)(c + 0x30) == k &&
              *(float*)(c + 0x34) == k)) {
            *(int*)(c + 0x28) = 1;
        }
    }
    return r;
}
}
