extern const char MemberProperties__Q26Bosses6CSumo1[];
extern const char MemberProperties__Q26Bosses5CSumo[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int ParseProperty__9CCreatureFR15CTextFileParser(void*, void*);
}

static inline int parse_base(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__Q26Bosses5CSumo)) {
        res = 1;
    } else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser)) {
        res = 1;
    }
    return res;
}

extern "C" int ParseProperty__Q26Bosses6CSumo1FR15CTextFileParser(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__Q26Bosses6CSumo1)) {
        res = 1;
    } else if (parse_base(self, parser)) {
        res = 1;
    }
    return res;
}
