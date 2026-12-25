extern "C" {
extern void* lbl_80275F70;
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, void*);
int ParseProperty__10CLinkEventFR15CTextFileParser(void*, void*);

int ParseProperty__28CLinkEventToApplyJinxImpulseFR15CTextFileParser(void* self, void* parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80275F70)) {
        return 1;
    }
    ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
}
}
