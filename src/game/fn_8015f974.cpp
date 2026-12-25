extern "C" {
extern void *MemberProperties__19CHitByCreatureCause;
int GetProperty__15CTextFileParserFPvPC9CProperty(void *, void *, void *);
int ParseProperty__10CLinkCauseFR15CTextFileParser(void *, void *);

int ParseProperty__19CHitByCreatureCauseFR15CTextFileParser(void *self, void *parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__19CHitByCreatureCause)) {
        return 1;
    }
    ParseProperty__10CLinkCauseFR15CTextFileParser(self, parser);
}
}
