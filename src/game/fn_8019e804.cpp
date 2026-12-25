// 0x8019E804 (0x68 bytes): reads one property, or passes it to the base class
extern "C" {
extern const int MemberProperties__Q28MiniGame16CMiniGameReferee[];                    // property table
int GetProperty__15CTextFileParserFPvPC9CProperty(void* parser, void* object, const void* properties);
int ParseProperty__6CActorFR15CTextFileParser(void* self, void* parser);

int ParseProperty__Q28MiniGame16CMiniGameRefereeFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__Q28MiniGame16CMiniGameReferee))
        result = 1;
    else if (ParseProperty__6CActorFR15CTextFileParser(self, parser))
        result = 1;
    return result;
}
}
