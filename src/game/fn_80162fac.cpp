// Vexx (GJXP51) - Span Area 1: fn_80162fac
// Address: 0x80162FAC - 0x8016301C (size 0x70)
// Symbol: fn_80162FAC (fn_80162FAC)



extern const char lbl_80275F5C[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void* parser, void* self, const void* prop);
int fn_80166FB8(void* sub, void* parser);
int ParseProperty__10CLinkEventFR15CTextFileParser(void* self, void* parser);

int fn_80162FAC(void* self, void* parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80275F5C) ||
        fn_80166FB8((char*)self + 0x2C, parser)) {
        return 1;
    }
    return ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
}
}
