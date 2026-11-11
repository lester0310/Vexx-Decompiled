extern const char lbl_80275D4C[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int fn_80057F30(void*, void*);
int fn_80160078(void* self, void* parser);
}

int fn_80160078(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80275D4C)) {
        res = 1;
    } else if (fn_80057F30(self, parser)) {
        res = 1;
    }
    return res;
}
