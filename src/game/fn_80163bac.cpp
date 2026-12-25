extern "C" {
extern void *lbl_802768F0;
extern void *lbl_80276744;
extern void *lbl_80276748;
int GetProperty__15CTextFileParserFPvPC9CProperty(void *, void *, void *);
int ParseProperty__12CHistoryItemFR15CTextFileParserPCcPCc(void *, void *, void *, void *);
int ParseProperty__10CLinkEventFR15CTextFileParser(void *, void *);

int ParseProperty__28CSpawnOnLevelReloadLinkEventFR15CTextFileParser(void *self, void *parser) {
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_802768F0) ||
        ParseProperty__12CHistoryItemFR15CTextFileParserPCcPCc((char*)self + 0x30, parser, &lbl_80276744, &lbl_80276748)) {
        return 1;
    }
    ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
}
}
