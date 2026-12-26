// Vexx (GJXP51) - debug text screen: two character buffers per text size
// Range: 0x8000DC6C - 0x8000E384 (1816 bytes, 4 functions)

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_802588E8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80258914[] = "OS HALTED in DebugHalt()\n";
}

typedef void (*RenderStringFunction)(int x, int y, const char* text, int large);

enum { SCROLL_LINES = 8 };

int s_Initialized = 0;                    // times initialised
char* s_SmallText[2];
char* s_LargeText[2];
char* s_ScrollText;                  // scrolling text
int lbl_802E7990;                    // cursor
char* s_ScrollTextLine;                  // last scrolling line
int _s_Width;
int _s_Height;
int s_FontSizeX;                    // character width
int s_FontSizeY;                    // character height
int s_XPixelsIndented;                    // left margin
int s_YPixelsIndented;                    // top margin
int _s_InputBuf;
int s_OutputBuf;                    // output buffer
int _s_LargeTextMode;
RenderStringFunction s_RenderString;

extern "C" void* x_fn_malloc__FiPCci(unsigned int size, const char* file, int line);  // operator new[]
void* x_memset(void* destination, int value, int count);

static inline char* allocate(int size) { return static_cast<char*>(x_fn_malloc__FiPCci(size, "", 0)); }

extern "C" void TEXT_InitModule__FiiiiiiPFiiPCci_v(int screenWidth, int screenHeight, int characterWidth, int characterHeight,
                            int marginX, int marginY, RenderStringFunction render) {
    if (++s_Initialized == 1) {
        s_FontSizeX = characterWidth;
        s_FontSizeY = characterHeight;
        s_XPixelsIndented = marginX;
        s_YPixelsIndented = marginY;
        _s_Width = (screenWidth - 2 * s_XPixelsIndented) / s_FontSizeX;
        _s_Height = (screenHeight - 2 * s_YPixelsIndented) / s_FontSizeY;

        s_SmallText[0] = allocate((_s_Width + 1) * _s_Height);
        s_SmallText[1] = allocate((_s_Width + 1) * _s_Height);
        s_LargeText[0] = allocate((_s_Width / 2 + 1) * (_s_Height / 2));
        s_LargeText[1] = allocate((_s_Width / 2 + 1) * (_s_Height / 2));
        int scrollSize = (_s_Width + 1) * SCROLL_LINES;
        s_ScrollText = allocate(scrollSize);

        x_memset(s_SmallText[0], 0, (_s_Width + 1) * _s_Height);
        x_memset(s_SmallText[1], 0, (_s_Width + 1) * _s_Height);
        x_memset(s_LargeText[0], 0, (_s_Width / 2 + 1) * (_s_Height / 2));
        x_memset(s_LargeText[1], 0, (_s_Width / 2 + 1) * (_s_Height / 2));
        x_memset(s_ScrollText, 0, (_s_Width + 1) * SCROLL_LINES);

        _s_LargeTextMode = 0;
        lbl_802E7990 = 0;
        s_ScrollTextLine = s_ScrollText + (_s_Width + 1) * (SCROLL_LINES - 1);
        _s_InputBuf = 0;
        s_OutputBuf = 1;
        s_RenderString = render;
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
    int stepX = large ? s_FontSizeX * 2 : s_FontSizeX;
    int stepY = large ? s_FontSizeY * 2 : s_FontSizeY;
    int y = s_YPixelsIndented;
    for (int line = 0; line < lines; line++) {
        int x = s_XPixelsIndented;
        int inString = 0;
        char* text = buffer + line * (columns + 1);
        for (int column = 0; column < columns; column++) {
            if (*text != 0) {
                if (!inString) {
                    s_RenderString(x, y, text, large);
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

// Name INFERRED (not recovered): describes what the code does.
extern "C" void TEXT_Render() {
    int offset = (_s_Width + 1) * (_s_Height - SCROLL_LINES);
    int characters = (_s_Width + 1) * SCROLL_LINES;
    char* source = s_ScrollText;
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
