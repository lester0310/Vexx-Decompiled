// 0x8019E804 (0x68 bytes): reads one property, or passes it to the base class
extern "C" {
extern const int lbl_8027D788[];                    // property table
int GetProperty__15CTextFileParserFPvPC9CProperty(void* parser, void* object, const void* properties);
int fn_800C9194(void* self, void* parser);

int fn_8019E804(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8027D788))
        result = 1;
    else if (fn_800C9194(self, parser))
        result = 1;
    return result;
}
}
