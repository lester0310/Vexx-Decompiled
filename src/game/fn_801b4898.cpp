extern const char lbl_80281BF0[];
extern const char lbl_80281890[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int ParseProperty__9CCreatureFR15CTextFileParser(void*, void*);
}

static inline int parse_base(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80281890)) {
        res = 1;
    } else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser)) {
        res = 1;
    }
    return res;
}

extern "C" int ParseProperty__Q26Bosses6CSumo1FR15CTextFileParser(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80281BF0)) {
        res = 1;
    } else if (parse_base(self, parser)) {
        res = 1;
    }
    return res;
}
