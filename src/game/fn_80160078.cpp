extern const char lbl_80275D4C[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int ParseProperty__16CLinkConditionalFR15CTextFileParser(void*, void*);
int ParseProperty__31CVexxSpecialCaseLinkConditionalFR15CTextFileParser(void* self, void* parser);
}

int ParseProperty__31CVexxSpecialCaseLinkConditionalFR15CTextFileParser(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80275D4C)) {
        res = 1;
    } else if (ParseProperty__16CLinkConditionalFR15CTextFileParser(self, parser)) {
        res = 1;
    }
    return res;
}
