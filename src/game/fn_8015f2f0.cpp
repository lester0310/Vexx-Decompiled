extern const char MemberProperties__12CAccentLight[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int ParseProperty__6CLightFR15CTextFileParser(void*, void*);
int ParseProperty__12CAccentLightFR15CTextFileParser(void* self, void* parser);
}

int ParseProperty__12CAccentLightFR15CTextFileParser(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__12CAccentLight)) {
        res = 1;
    } else if (ParseProperty__6CLightFR15CTextFileParser(self, parser)) {
        res = 1;
    }
    return res;
}
