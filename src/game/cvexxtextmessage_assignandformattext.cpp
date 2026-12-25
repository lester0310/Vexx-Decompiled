// Vexx (GJXP51) - Span Area 1: cvexxtextmessage_assignandformattext
// Address: 0x801A2724 - 0x801A2BBC (size 0x498)
// Symbol: CVexxTextMessage::AssignAndFormatText (AssignAndFormatText)

struct FontGlyph { float w; float h; };
extern "C" {
extern int m_EnglishFontId__19CTextMessageHandler;
extern void* _g_Game;
extern const char PauseControlText[];
extern const char ButtonGraphic10Text[];
extern const char ButtonGraphic11Text[];
extern const char lbl_8027DF00[];
extern const char lbl_8027DF04[];
extern const char lbl_8027DF08[];
extern const char lbl_8027DF0C[];
extern const char lbl_8027DF10[];
extern const char lbl_8027DF14[];
extern const char lbl_8027DF18[];
extern const char lbl_8027DF1C[];
extern const char lbl_8027DF20[];
extern const char lbl_8027DF34[];
extern const char lbl_8027DF38[];
extern const char lbl_8027DF3C[];
extern const float lbl_8027DF48;
extern const float lbl_8027DF4C;
extern const float lbl_8027DF50;
extern const unsigned int npos__Q25x_std6string;

void* fn_802454E8(void*);
void* __as__Q25x_std6stringFPCc(void* str, const char* s);
void TranslateEscapeSequences__7CTextIdFRQ25x_std6string(void*);
unsigned int find__Q25x_std6stringCFPCcUi(const void* str, const char* s, unsigned int pos);
void* replace__Q25x_std6stringFUiUiUic(void* str, unsigned int pos, unsigned int n, unsigned int count, char c);
void* erase__Q25x_std6stringFUiUi(void* str, unsigned int pos, unsigned int n);
void* insert__Q25x_std6stringFUiUic(void* str, unsigned int pos, unsigned int count, char c);
void SearchAndReplaceText__16CVexxTextMessageFPCcc(char* self, const char* pattern, char repl);
void SetInputButtonCanRespond__16CVexxTextMessageFi(char* self, int index);
int fn_80082E80(int);

int AssignAndFormatText(char* self, const char* text) {
    char* game = *(char**)&_g_Game;
    int r0 = m_EnglishFontId__19CTextMessageHandler;
    char* r23;
    void* mgr = *(void**)(game + 164);
    if (r0 == 0) {
        r23 = (char*)fn_802454E8(mgr);
    } else {
        r23 = *(char**)(*(char**)((char*)mgr + 4) + (r0 << 2));
    }

    float cur_width = lbl_8027DF48;
    __as__Q25x_std6stringFPCc(self + 700, text);
    unsigned int r26 = 0;
    *(int*)(self + 656) = 1;
    int r25 = 0;
    TranslateEscapeSequences__7CTextIdFRQ25x_std6string(self + 700);

    unsigned int pos = find__Q25x_std6stringCFPCcUi(self + 700, PauseControlText, 0);
    while (pos != npos__Q25x_std6string) {
        replace__Q25x_std6stringFUiUiUic(self + 700, pos, 7, 1, 7);
        pos = find__Q25x_std6stringCFPCcUi(self + 700, PauseControlText, 0);
    }

    SearchAndReplaceText__16CVexxTextMessageFPCcc(self, lbl_8027DF00, (char)-15);
    SearchAndReplaceText__16CVexxTextMessageFPCcc(self, lbl_8027DF04, (char)-14);
    SearchAndReplaceText__16CVexxTextMessageFPCcc(self, lbl_8027DF08, (char)-13);
    SearchAndReplaceText__16CVexxTextMessageFPCcc(self, lbl_8027DF0C, (char)-12);
    SearchAndReplaceText__16CVexxTextMessageFPCcc(self, lbl_8027DF10, (char)-11);
    SearchAndReplaceText__16CVexxTextMessageFPCcc(self, lbl_8027DF14, (char)-10);
    SearchAndReplaceText__16CVexxTextMessageFPCcc(self, lbl_8027DF18, (char)-9);
    SearchAndReplaceText__16CVexxTextMessageFPCcc(self, lbl_8027DF1C, (char)-8);
    SearchAndReplaceText__16CVexxTextMessageFPCcc(self, lbl_8027DF20, (char)-7);
    SearchAndReplaceText__16CVexxTextMessageFPCcc(self, ButtonGraphic10Text, (char)-6);
    SearchAndReplaceText__16CVexxTextMessageFPCcc(self, ButtonGraphic11Text, (char)-5);

    if (*(int*)(self + 744) != 0) {
        SearchAndReplaceText__16CVexxTextMessageFPCcc(self, lbl_8027DF34, 32);
        SearchAndReplaceText__16CVexxTextMessageFPCcc(self, lbl_8027DF38, 32);
    }

    pos = find__Q25x_std6stringCFPCcUi(self + 700, lbl_8027DF3C, 0);
    if (pos != npos__Q25x_std6string) {
        do {
            replace__Q25x_std6stringFUiUiUic(self + 700, pos, 8, 1, 10);
            *(int*)(self + 748) = 1;
            if (pos != npos__Q25x_std6string) {
                if (*(char*)(*(char**)(self + 700) + pos) != 62) {
                    do {
                        char c = *(char*)(*(char**)(self + 700) + pos);
                        unsigned int diff = (unsigned int)((int)c - 49);
                        if (diff <= 3) {
                            SetInputButtonCanRespond__16CVexxTextMessageFi(self, (int)c - 48);
                        }
                        erase__Q25x_std6stringFUiUi(self + 700, pos, 1);
                    } while (pos != npos__Q25x_std6string && *(char*)(*(char**)(self + 700) + pos) != 62);
                }
            }
            if (*(char*)(*(char**)(self + 700) + pos) == 62) {
                erase__Q25x_std6stringFUiUi(self + 700, pos, 1);
            }
            pos = find__Q25x_std6stringCFPCcUi(self + 700, lbl_8027DF3C, 0);
        } while (pos != npos__Q25x_std6string);
    }

    int r30 = 0;
    if (r26 < *(unsigned int*)(*(char**)(self + 700) - 8)) {
        do {
        char c = *(char*)(*(char**)(self + 700) + r26);
        if (c == 10) {
            r30++;
            *(int*)(self + 656) += 1;
            cur_width = lbl_8027DF48;
            if (*(int*)(self + 744) != 0 && r30 >= *(int*)(self + 660)) {
                insert__Q25x_std6stringFUiUic(self + 700, r26, 1, 7);
                r26++;
                r30 = 0;
            }
        } else {
            if ((signed char)(*(char*)(*(char**)(self + 700) + r26) & ~0xf) == -16) {
                cur_width += lbl_8027DF4C;
            } else {
                if (c == 32) {
                    r25 = r26;
                }
                if (c != 7) {
                    int glyph = fn_80082E80((int)c);
                    float w;
                    if ((unsigned char)glyph < *(int*)(r23 + 8)) {
                        w = ((FontGlyph*)*(char**)(r23 + 16))[glyph].w;
                    } else {
                        w = lbl_8027DF48;
                    }
                    cur_width += w * lbl_8027DF50;
                }
            }
        }

        if (cur_width > *(float*)(self + 672)) {
            if (*(char*)(*(char**)(self + 700) + r25) == 32) {
                replace__Q25x_std6stringFUiUiUic(self + 700, r25, 1, 1, 10);
                r30++;
                if (*(int*)(self + 744) != 0 && r30 >= *(int*)(self + 660)) {
                    insert__Q25x_std6stringFUiUic(self + 700, r25, 1, 7);
                    r25++;
                    r30 = 0;
                }
                *(int*)(self + 656) += 1;
                r26 = r25;
                cur_width = lbl_8027DF48;
            }
        }
        r26++;
        } while (r26 < *(unsigned int*)(*(char**)(self + 700) - 8));
    }

    return *(int*)(*(char**)(self + 700) - 8);
}
}
