extern const char lbl_80281444[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int fn_801CDF4C(void*, void*);
int fn_801B08B0(void* self, void* parser);
}

int fn_801B08B0(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80281444)) {
        res = 1;
    } else if (fn_801CDF4C(self, parser)) {
        res = 1;
    }
    return res;
}
