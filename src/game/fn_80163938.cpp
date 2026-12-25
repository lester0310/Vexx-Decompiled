extern "C" {
extern void* m_MemberProperties__21CRespawnGameLinkEvent;
extern void* lbl_802767C0;
extern void* _g_Game;

int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, void*);
int ParseProperty__10CLinkEventFR15CTextFileParser(void*, void*);
const char* DataFileName__5CGameCFPCc(void*, const char*);
void __as__Q25x_std6stringFPCc(void*, const char*);
void RemovePathLead__5CGameFRQ25x_std6string(void*);

int ParseProperty__21CRespawnGameLinkEventFR15CTextFileParser(char* self, char* parser) {
    int ret;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &m_MemberProperties__21CRespawnGameLinkEvent)) {
        char* vtbl = *(char**)parser;
        ret = 1;
        short off = *(short*)(vtbl + 0x58);
        typedef int (*VFunc)(void*, void*);
        VFunc fn = *(VFunc*)(vtbl + 0x5c);
        if (fn(parser + off, &lbl_802767C0) != 0) {
            const char* name = *(const char**)(self + 0x30);
            const char* filename = DataFileName__5CGameCFPCc(_g_Game, name);
            void* str = self + 0x34;
            __as__Q25x_std6stringFPCc(str, filename);
            RemovePathLead__5CGameFRQ25x_std6string(str);
        }
    } else {
        ret = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return ret;
}
}

