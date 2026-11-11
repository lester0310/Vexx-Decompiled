extern const char lbl_802820A4[];
extern const char lbl_8028206C[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int fn_801DB5B4(void*, void*);
}

static inline int parse_base(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8028206C)) {
        res = 1;
    } else if (fn_801DB5B4(self, parser)) {
        res = 1;
    }
    return res;
}

extern "C" int fn_801BD018(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_802820A4)) {
        res = 1;
    } else if (parse_base(self, parser)) {
        res = 1;
    }
    return res;
}
