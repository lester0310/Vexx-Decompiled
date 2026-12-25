// Vexx (GJXP51) - Span Area 1: fn_80162fac
// Address: 0x80162FAC - 0x8016301C (size 0x70)
// Symbol: ParseProperty__33CLinkEventToApplyJinxAttackDamageFR15CTextFileParser (ParseProperty__33CLinkEventToApplyJinxAttackDamageFR15CTextFileParser)



extern const char m_MemberProperties__33CLinkEventToApplyJinxAttackDamage[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void* parser, void* self, const void* prop);
int ParseProperty__13CPlayerAttackFR15CTextFileParser(void* sub, void* parser);
int ParseProperty__10CLinkEventFR15CTextFileParser(void* self, void* parser);

int ParseProperty__33CLinkEventToApplyJinxAttackDamageFR15CTextFileParser(void* self, void* parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, m_MemberProperties__33CLinkEventToApplyJinxAttackDamage) ||
        ParseProperty__13CPlayerAttackFR15CTextFileParser((char*)self + 0x2C, parser)) {
        return 1;
    }
    return ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
}
}
