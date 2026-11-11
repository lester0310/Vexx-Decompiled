// Vexx (GJXP51) - Span Area 1: fn_801a31e8
// Address: 0x801A31E8 - 0x801A3278 (size 0x90)
// Symbol: fn_801A31E8 (fn_801A31E8)

extern "C" {
extern const unsigned int npos__Q25x_std6string;
unsigned int find__Q25x_std6stringCFPCcUi(void*, const char*, unsigned int);
unsigned int x_strlen__FPCc(const char*);
void replace__Q25x_std6stringFUiUiUic(void*, unsigned int, unsigned int, unsigned int, char);

void fn_801A31E8(char* self, const char* pattern, char repl) {
    char* str = self + 0x2BC;
    unsigned int pos = find__Q25x_std6stringCFPCcUi(str, pattern, 0);
    while (pos != npos__Q25x_std6string) {
        unsigned int len = x_strlen__FPCc(pattern);
        replace__Q25x_std6stringFUiUiUic(str, pos, len, 1, repl);
        pos = find__Q25x_std6stringCFPCcUi(str, pattern, 0);
    }
}
}
