extern "C" {
extern void* lbl_8027D788;
int GetProperty__15CTextFileParserFPvPC9CProperty(void* parser, void* self, void* prop);
int fn_800C9194(void* self, void* parser);

int fn_8019E804(void* self, void* parser) {
    register void* s __asm__("r30") = self;
    register void* p __asm__("r29") = parser;
    register int res __asm__("r31") = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(p, s, &lbl_8027D788) || fn_800C9194(s, p)) {
        res = 1;
    }
    return res;
}
}
