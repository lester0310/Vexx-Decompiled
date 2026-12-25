extern const char MemberProperties__Q36Bosses15CBaseNormalYabu17CYabuShadowWraith[];
extern const char lbl_8028206C[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int ParseProperty__17CBaseShadowWraithFR15CTextFileParser(void*, void*);
}

static inline int parse_base(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_8028206C)) {
        res = 1;
    } else if (ParseProperty__17CBaseShadowWraithFR15CTextFileParser(self, parser)) {
        res = 1;
    }
    return res;
}

extern "C" int ParseProperty__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFR15CTextFileParser(void* self, void* parser) {
    int res = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__Q36Bosses15CBaseNormalYabu17CYabuShadowWraith)) {
        res = 1;
    } else if (parse_base(self, parser)) {
        res = 1;
    }
    return res;
}
