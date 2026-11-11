extern "C" {
extern void *lbl_80280C94;
int GetProperty__15CTextFileParserFPvPC9CProperty(void *, void *, void *);
int fn_800C9194(void *, void *);

int fn_801AB2E4(void *self, void *parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80280C94)) {
        return 1;
    }
    fn_800C9194(self, parser);
}
}
