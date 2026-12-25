extern "C" {
extern void* m_MemberProperties__28CLinkEventToApplyJinxImpulse;
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, void*);
int ParseProperty__10CLinkEventFR15CTextFileParser(void*, void*);

int ParseProperty__28CLinkEventToApplyJinxImpulseFR15CTextFileParser(void* self, void* parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__28CLinkEventToApplyJinxImpulse)) {
        return 1;
    }
    ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
}
}
