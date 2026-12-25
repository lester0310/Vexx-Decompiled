extern "C" {
extern void *lbl_80275BC8;
int GetProperty__15CTextFileParserFPvPC9CProperty(void *, void *, void *);
int ParseProperty__10CLinkCauseFR15CTextFileParser(void *, void *);

int ParseProperty__19CHitByCreatureCauseFR15CTextFileParser(void *self, void *parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80275BC8)) {
        return 1;
    }
    ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser);
}
}
