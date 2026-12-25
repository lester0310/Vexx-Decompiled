extern const char lbl_80281444[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int ParseProperty__9CCreatureFR15CTextFileParser(void*, void*);
int ParseProperty__Q26Bosses10CMummyBallFR15CTextFileParser(void* self, void* parser);
}

int ParseProperty__Q26Bosses10CMummyBallFR15CTextFileParser(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80281444)) {
        res = 1;
    } else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser)) {
        res = 1;
    }
    return res;
}
