extern const char MemberProperties__13CGameMaterial[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int ParseProperty__9CMaterialFR15CTextFileParser(void*, void*);
int ParseProperty__13CGameMaterialFR15CTextFileParser(void* self, void* parser);
}

int ParseProperty__13CGameMaterialFR15CTextFileParser(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__13CGameMaterial)) {
        res = 1;
    } else if (ParseProperty__9CMaterialFR15CTextFileParser(self, parser)) {
        res = 1;
    }
    return res;
}
