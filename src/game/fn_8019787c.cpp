extern const char lbl_8027B5E0[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int fn_800C9194(void*, void*);
int fn_8019787C(void* self, void* parser);
}

int fn_8019787C(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8027B5E0)) {
        res = 1;
    } else if (fn_800C9194(self, parser)) {
        res = 1;
    }
    return res;
}
