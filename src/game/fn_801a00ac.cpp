extern const char lbl_8027DAD8[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int fn_8019E804(void*, void*);
int fn_801A00AC(void* self, void* parser);
}

int fn_801A00AC(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8027DAD8)) {
        res = 1;
    } else if (fn_8019E804(self, parser)) {
        res = 1;
    }
    return res;
}
