extern "C" {
extern void *lbl_8027609C;
int GetProperty__15CTextFileParserFPvPC9CProperty(void *, void *, void *);
int fn_800588B4(void *, void *);

int fn_801631D0(void *self, void *parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8027609C)) {
        return 1;
    }
    fn_800588B4(self, parser);
}
}
