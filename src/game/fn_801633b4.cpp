extern "C" {
extern void *lbl_802760F4;
int GetProperty__15CTextFileParserFPvPC9CProperty(void *, void *, void *);
int ParseProperty__10CLinkEventFR15CTextFileParser(void *, void *);

int ParseProperty__21CSpecialCaseLinkEventFR15CTextFileParser(void *self, void *parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_802760F4)) {
        return 1;
    }
    ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
}
}
