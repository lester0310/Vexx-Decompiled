extern "C" {
extern void *lbl_80275C30;
int GetProperty__15CTextFileParserFPvPC9CProperty(void *, void *, void *);
int ParseProperty__10CLinkCauseFR15CTextFileParser(void *, void *);

int fn_8015FB00(void *self, void *parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80275C30)) {
        return 1;
    }
    ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser);
}
}
