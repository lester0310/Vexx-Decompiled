extern "C" {
extern void* lbl_80275F70;
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, void*);
int fn_800588B4(void*, void*);

int fn_80163058(void* self, void* parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80275F70)) {
        return 1;
    }
    fn_800588B4(self, parser);
}
}
