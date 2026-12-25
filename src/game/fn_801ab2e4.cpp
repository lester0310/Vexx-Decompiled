extern "C" {
extern void *m_memberProperties__4CSun;
int GetProperty__15CTextFileParserFPvPC9CProperty(void *, void *, void *);
int ParseProperty__6CActorFR15CTextFileParser(void *, void *);

int ParseProperty__4CSunFR15CTextFileParser(void *self, void *parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_memberProperties__4CSun)) {
        return 1;
    }
    ParseProperty__6CActorFR15CTextFileParser(self, parser);
}
}
