extern const char lbl_8027D638[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int ParseProperty__Q28MiniGame16CMiniGameRefereeFR15CTextFileParser(void*, void*);
int ParseProperty__Q28MiniGame20CFallAwayGameRefereeFR15CTextFileParser(void* self, void* parser);
}

int ParseProperty__Q28MiniGame20CFallAwayGameRefereeFR15CTextFileParser(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8027D638)) {
        res = 1;
    } else if (ParseProperty__Q28MiniGame16CMiniGameRefereeFR15CTextFileParser(self, parser)) {
        res = 1;
    }
    return res;
}
