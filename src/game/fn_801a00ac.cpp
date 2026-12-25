extern const char MemberProperties__Q28MiniGame17CRingsGameReferee[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int ParseProperty__Q28MiniGame16CMiniGameRefereeFR15CTextFileParser(void*, void*);
int ParseProperty__Q28MiniGame17CRingsGameRefereeFR15CTextFileParser(void* self, void* parser);
}

int ParseProperty__Q28MiniGame17CRingsGameRefereeFR15CTextFileParser(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__Q28MiniGame17CRingsGameReferee)) {
        res = 1;
    } else if (ParseProperty__Q28MiniGame16CMiniGameRefereeFR15CTextFileParser(self, parser)) {
        res = 1;
    }
    return res;
}
