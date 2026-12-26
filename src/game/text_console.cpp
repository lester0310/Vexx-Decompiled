// Vexx (GJXP51) - debug text screen: two character buffers per text size
// Range: 0x8000DC6C - 0x8000E384 (1816 bytes, 4 functions)

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_802588E8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80258914[] = "OS HALTED in DebugHalt()\n";
}

typedef void (*RenderStringFunction)(int x, int y, const char* text, int large);

enum { SCROLL_LINES = 8 };

extern int lbl_8029CB28;                    // times initialised
extern char* s_SmallText[2];
extern char* s_LargeText[2];
extern char* lbl_802E798C;                  // scrolling text
extern int lbl_802E7990;                    // cursor
extern char* lbl_802E7994;                  // last scrolling line
extern int _s_Width;
extern int _s_Height;
extern int lbl_802E79A0;                    // character width
extern int lbl_802E79A4;                    // character height
extern int lbl_802E79A8;                    // left margin
extern int lbl_802E79AC;                    // top margin
extern int _s_InputBuf;
extern int s_OutputBuf;                    // output buffer
extern int _s_LargeTextMode;
extern RenderStringFunction lbl_802E79BC;

extern "C" void* fn_801386E4(unsigned int size, const char* file, int line);  // operator new[]
void* x_memset(void* destination, int value, int count);

static inline char* allocate(int size) { return static_cast<char*>(fn_801386E4(size, "", 0)); }

extern "C" void TEXT_InitModule__FiiiiiiPFiiPCci_v(int screenWidth, int screenHeight, int characterWidth, int characterHeight,
                            int marginX, int marginY, RenderStringFunction render) {
    if (++lbl_8029CB28 == 1) {
        lbl_802E79A0 = characterWidth;
        lbl_802E79A4 = characterHeight;
        lbl_802E79A8 = marginX;
        lbl_802E79AC = marginY;
        _s_Width = (screenWidth - 2 * lbl_802E79A8) / lbl_802E79A0;
        _s_Height = (screenHeight - 2 * lbl_802E79AC) / lbl_802E79A4;

        s_SmallText[0] = allocate((_s_Width + 1) * _s_Height);
        s_SmallText[1] = allocate((_s_Width + 1) * _s_Height);
        s_LargeText[0] = allocate((_s_Width / 2 + 1) * (_s_Height / 2));
        s_LargeText[1] = allocate((_s_Width / 2 + 1) * (_s_Height / 2));
        int scrollSize = (_s_Width + 1) * SCROLL_LINES;
        lbl_802E798C = allocate(scrollSize);

        x_memset(s_SmallText[0], 0, (_s_Width + 1) * _s_Height);
        x_memset(s_SmallText[1], 0, (_s_Width + 1) * _s_Height);
        x_memset(s_LargeText[0], 0, (_s_Width / 2 + 1) * (_s_Height / 2));
        x_memset(s_LargeText[1], 0, (_s_Width / 2 + 1) * (_s_Height / 2));
        x_memset(lbl_802E798C, 0, (_s_Width + 1) * SCROLL_LINES);

        _s_LargeTextMode = 0;
        lbl_802E7990 = 0;
        lbl_802E7994 = lbl_802E798C + (_s_Width + 1) * (SCROLL_LINES - 1);
        _s_InputBuf = 0;
        s_OutputBuf = 1;
        lbl_802E79BC = render;
    }
}

extern "C" void TEXT_SwitchBuffers__Fv() {
    s_OutputBuf = 1 - s_OutputBuf;
    _s_InputBuf = 1 - _s_InputBuf;
    x_memset(s_SmallText[_s_InputBuf], 0, (_s_Width + 1) * _s_Height);
    x_memset(s_LargeText[_s_InputBuf], 0, (_s_Width / 2 + 1) * (_s_Height / 2));
    _s_LargeTextMode = 0;
}

static inline void renderBuffer(char* buffer, int columns, int lines, int large) {
    int stepX = large ? lbl_802E79A0 * 2 : lbl_802E79A0;
    int stepY = large ? lbl_802E79A4 * 2 : lbl_802E79A4;
    int y = lbl_802E79AC;
    for (int line = 0; line < lines; line++) {
        int x = lbl_802E79A8;
        int inString = 0;
        char* text = buffer + line * (columns + 1);
        for (int column = 0; column < columns; column++) {
            if (*text != 0) {
                if (!inString) {
                    lbl_802E79BC(x, y, text, large);
                    inString = 1;
                }
            } else if (inString) {
                inString = 0;
            }
            text++;
            x += stepX;
        }
        y += stepY;
    }
}

extern "C" void fn_8000DFA0() {
    int offset = (_s_Width + 1) * (_s_Height - SCROLL_LINES);
    int characters = (_s_Width + 1) * SCROLL_LINES;
    char* source = lbl_802E798C;
    char* destination = s_SmallText[s_OutputBuf] + offset;
    while (characters) {
        if (*source)
            *destination = *source;
        source++;
        destination++;
        characters--;
    }
    renderBuffer(s_SmallText[s_OutputBuf], _s_Width, _s_Height, 0);
    renderBuffer(s_LargeText[s_OutputBuf], _s_Width / 2, _s_Height / 2, 1);
}

void TEXT_PrintStringAt(const char* text, int x, int y) {
    int left = x;
    if (!text)
        return;
    char* buffer;
    int width, height;
    if (_s_LargeTextMode) {
        buffer = s_LargeText[_s_InputBuf];
        width = _s_Width / 2;
        height = _s_Height / 2;
    } else {
        buffer = s_SmallText[_s_InputBuf];
        width = _s_Width;
        height = _s_Height;
    }
    if (x >= width)
        return;
    while (*text && y < height) {
        if (*text == '\b') {
            do {
                if (x < width && x >= 0 && y >= 0)
                    buffer[y * (width + 1) + x] = ' ';
                x++;
            } while (x & 7);
        } else if (*text != '\r') {
            if (*text == '\n') {
                y++;
                x = left;
            } else {
                if (x < width && x >= 0 && y >= 0)
                    buffer[y * (width + 1) + x] = *text;
                x++;
            }
        }
        text++;
    }
}

// No code of the game reads these
extern "C" {
extern const float lbl_80258934 = 0.0f;
}
