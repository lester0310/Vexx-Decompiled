extern const char lbl_8027B5E0[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int ParseProperty__6CActorFR15CTextFileParser(void*, void*);
int ParseProperty__13CPlayerObjectFR15CTextFileParser(void* self, void* parser);
}

int ParseProperty__13CPlayerObjectFR15CTextFileParser(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8027B5E0)) {
        res = 1;
    } else if (ParseProperty__6CActorFR15CTextFileParser(self, parser)) {
        res = 1;
    }
    return res;
}
