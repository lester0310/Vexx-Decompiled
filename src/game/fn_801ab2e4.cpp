extern "C" {
extern void *lbl_80280C94;
int GetProperty__15CTextFileParserFPvPC9CProperty(void *, void *, void *);
int ParseProperty__6CActorFR15CTextFileParser(void *, void *);

int ParseProperty__4CSunFR15CTextFileParser(void *self, void *parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80280C94)) {
        return 1;
    }
    ParseProperty__6CActorFR15CTextFileParser(self, parser);
}
}
