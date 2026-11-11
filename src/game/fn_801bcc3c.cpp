extern const char lbl_8028206C[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int fn_801DB5B4(void*, void*);
int fn_801BCC3C(void* self, void* parser);
}

int fn_801BCC3C(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8028206C)) {
        res = 1;
    } else if (fn_801DB5B4(self, parser)) {
        res = 1;
    }
    return res;
}
