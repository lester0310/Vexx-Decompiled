extern const char lbl_80276C2C[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int fn_80070FE4(void*, void*);
int fn_80163F44(void* self, void* parser);
}

int fn_80163F44(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80276C2C)) {
        res = 1;
    } else if (fn_80070FE4(self, parser)) {
        res = 1;
    }
    return res;
}
