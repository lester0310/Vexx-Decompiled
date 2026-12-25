extern "C" {
extern void *lbl_80275C0C;
int GetProperty__15CTextFileParserFPvPC9CProperty(void *, void *, void *);
int ParseProperty__10CLinkCauseFR15CTextFileParser(void *, void *);

int ParseProperty__23CVexxCountdownLinkCauseFR15CTextFileParser(void *self, void *parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80275C0C)) {
        return 1;
    }
    ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser);
}
}
