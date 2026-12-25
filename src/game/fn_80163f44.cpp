extern const char lbl_80276C2C[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int ParseProperty__9CMaterialFR15CTextFileParser(void*, void*);
int ParseProperty__13CGameMaterialFR15CTextFileParser(void* self, void* parser);
}

int ParseProperty__13CGameMaterialFR15CTextFileParser(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80276C2C)) {
        res = 1;
    } else if (ParseProperty__9CMaterialFR15CTextFileParser(self, parser)) {
        res = 1;
    }
    return res;
}
