extern "C" {
extern void *lbl_80275B7C;
int GetProperty__15CTextFileParserFPvPC9CProperty(void *, void *, void *);
int fn_80057698(void *, void *);

int fn_8015F8CC(void *self, void *parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80275B7C)) {
        return 1;
    }
    fn_80057698(self, parser);
}
}
