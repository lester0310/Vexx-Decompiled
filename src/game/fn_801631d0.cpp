extern "C" {
extern void *lbl_8027609C;
int GetProperty__15CTextFileParserFPvPC9CProperty(void *, void *, void *);
int ParseProperty__10CLinkEventFR15CTextFileParser(void *, void *);

int ParseProperty__33CLinkEventToLockoutJinxAirControlFR15CTextFileParser(void *self, void *parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8027609C)) {
        return 1;
    }
    ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
}
}
