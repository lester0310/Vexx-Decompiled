extern "C" {
extern void *lbl_80276540;
int GetProperty__15CTextFileParserFPvPC9CProperty(void *, void *, void *);
int fn_800588B4(void *, void *);

int fn_80163464(void *self, void *parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80276540)) {
        return 1;
    }
    fn_800588B4(self, parser);
}
}
