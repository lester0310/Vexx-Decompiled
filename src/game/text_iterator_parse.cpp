// Vexx (GJXP51) - Span Area 1: text_iterator_parse
// Address: 0x801A0AD8 - 0x801A0B64 (size 0x8C)
// Symbol: CTextIterator::ParseProperty

extern "C" {
extern char m_MemberProperties__13CTextIterator[];
extern char lbl_8027DCD8[];
extern char lbl_8027DCE0[];
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, void*);
int ParseProperty__7CTextIdFR15CTextFileParserPCcPCc(void*, void*, void*, void*);
int ParseProperty__6CActorFR15CTextFileParser(void*, void*);

int ParseProperty__13CTextIteratorP9CProperty(void* self, void* prop) {
    int ret = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(prop, self, m_MemberProperties__13CTextIterator) != 0) {
        ret = 1;
    } else if (ParseProperty__7CTextIdFR15CTextFileParserPCcPCc((char*)self + 0x26C, prop, lbl_8027DCD8, lbl_8027DCE0) != 0) {
        ret = 1;
    } else if (ParseProperty__6CActorFR15CTextFileParser(self, prop) != 0) {
        ret = 1;
    }
    return ret;
}
}
