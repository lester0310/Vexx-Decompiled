extern const void* m_MemberProperties__23CVexxCountdownLinkEvent;
extern const char lbl_80276744[];
extern const char lbl_80276748[];
extern const char lbl_8027674C[];

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void* parser, void* self, const void* prop);
int ParseProperty__12CHistoryItemFR15CTextFileParserPCcPCc(void*, void*, const char*, const char*);
int ParseProperty__10CLinkEventFR15CTextFileParser(void* self, void* parser);
int Parse__10CSoundInfoPv(void*, void*);
}

extern "C" {
int ParseProperty__23CVexxCountdownLinkEventFR15CTextFileParser(void* self, void* parser) {
    char* p = (char*)self;
    int ret = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__23CVexxCountdownLinkEvent) != 0) {
        ret = 1;
        if (*(int*)(p + 0x30) == 0) {
            *(int*)(p + 0x30) = 1;
        }
    } else if (ParseProperty__12CHistoryItemFR15CTextFileParserPCcPCc(p + 0x48, parser, lbl_80276744, lbl_80276748) != 0) {
        ret = 1;
    } else {
        typedef int (*MatchFunc)(void*, const char*);
        char* vt1 = *(char**)parser;
        MatchFunc matchFunc = *(MatchFunc*)(vt1 + 0x5C);
        short off1 = *(short*)(vt1 + 0x58);
        if (matchFunc((char*)parser + off1, lbl_8027674C) != 0) {
            char* vt2 = *(char**)parser;
            p += 0x54;
            typedef void* (*GetTokenFunc)(void*);
            short off2 = *(short*)(vt2 + 0x50);
            GetTokenFunc getTokenFunc = *(GetTokenFunc*)(vt2 + 0x54);
            void* token = getTokenFunc((char*)parser + off2);
            if (Parse__10CSoundInfoPv(p, token) != 0) {
                ret = 1;
            }
        } else {
            ret = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
        }
    }
    return ret;
}
}
