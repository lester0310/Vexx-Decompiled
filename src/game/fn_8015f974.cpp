extern "C" {
extern void *lbl_80275BC8;
int GetProperty__15CTextFileParserFPvPC9CProperty(void *, void *, void *);
int fn_80057698(void *, void *);

int fn_8015F974(void *self, void *parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80275BC8)) {
        return 1;
    }
    fn_80057698(self, parser);
}
}
