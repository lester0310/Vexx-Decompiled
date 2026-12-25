extern const char MemberProperties__Q26Bosses6CMummy[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int ParseProperty__9CCreatureFR15CTextFileParser(void*, void*);
int ParseProperty__Q26Bosses6CMummyFR15CTextFileParser(void* self, void* parser);
}

int ParseProperty__Q26Bosses6CMummyFR15CTextFileParser(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__Q26Bosses6CMummy)) {
        res = 1;
    } else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser)) {
        res = 1;
    }
    return res;
}
