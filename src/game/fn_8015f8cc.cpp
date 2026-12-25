extern "C" {
extern void *lbl_80275B7C;
int GetProperty__15CTextFileParserFPvPC9CProperty(void *, void *, void *);
int ParseProperty__10CLinkCauseFR15CTextFileParser(void *, void *);

int ParseProperty__15CHitByVexxCauseFR15CTextFileParser(void *self, void *parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80275B7C)) {
        return 1;
    }
    ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser);
}
}
