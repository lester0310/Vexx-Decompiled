extern "C" {
extern void *lbl_80276750;
int GetProperty__15CTextFileParserFPvPC9CProperty(void *, void *, void *);
int ParseProperty__10CLinkEventFR15CTextFileParser(void *, void *);

int ParseProperty__24CVexxConstraintLinkEventFR15CTextFileParser(void *self, void *parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80276750)) {
        return 1;
    }
    ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
}
}
