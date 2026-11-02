#define LINES_OF_SCROLL_TEXT 8

extern "C" {
    void x_memset(void* dst, int val, int len);
}

typedef void (*render_string_fnptr)(int X, int Y, const char* S, int Large);

static int s_TextInitialized = 0;
static char* s_SmallText[2];
static char* s_LargeText[2];
static char* s_ScrollText = 0;
static int Cursor = 0;
static char* s_ScrollTextLine = 0;
static int s_Width = 0;
static int s_Height = 0;
static int s_FontSizeX = 0;
static int s_FontSizeY = 0;
static int s_XPixelsIndented = 0;
static int s_YPixelsIndented = 0;
static int s_InputBuf = 0;
static int s_OutputBuf = 1;
static int s_LargeTextMode = 0;
static render_string_fnptr s_RenderString = 0;

void fn_8000DC6C(int XRes, int YRes,
                 int FontSizeX, int FontSizeY,
                 int XPIndented, int YPIndented,
                 render_string_fnptr RenderStringFunction)
{
    if (s_TextInitialized++) {
        return;
    }

    s_FontSizeX       = FontSizeX;
    s_FontSizeY       = FontSizeY;
    s_XPixelsIndented = XPIndented;
    s_YPixelsIndented = YPIndented;
    s_Width           = (XRes - (2 * s_XPixelsIndented)) / s_FontSizeX;
    s_Height          = (YRes - (2 * s_YPixelsIndented)) / s_FontSizeY;

    s_SmallText[0] = (char*)operator new[]((s_Width + 1) * s_Height);
    s_SmallText[1] = (char*)operator new[]((s_Width + 1) * s_Height);
    s_LargeText[0] = (char*)operator new[]((s_Width / 2 + 1) * (s_Height / 2));
    s_LargeText[1] = (char*)operator new[]((s_Width / 2 + 1) * (s_Height / 2));
    s_ScrollText   = (char*)operator new[]((s_Width + 1) * LINES_OF_SCROLL_TEXT);

    x_memset(s_SmallText[0], 0, (s_Width + 1) * s_Height);
    x_memset(s_SmallText[1], 0, (s_Width + 1) * s_Height);
    x_memset(s_LargeText[0], 0, (s_Width / 2 + 1) * (s_Height / 2));
    x_memset(s_LargeText[1], 0, (s_Width / 2 + 1) * (s_Height / 2));
    x_memset(s_ScrollText, 0, (s_Width + 1) * LINES_OF_SCROLL_TEXT);

    s_LargeTextMode = 0;
    Cursor = 0;
    s_ScrollTextLine = s_ScrollText + ((s_Width + 1) * (LINES_OF_SCROLL_TEXT - 1));

    s_InputBuf = 0;
    s_OutputBuf = 1;

    s_RenderString = RenderStringFunction;
}

void fn_8000DEDC(void)
{
    s_OutputBuf = 1 - s_OutputBuf;
    s_InputBuf  = 1 - s_InputBuf;

    x_memset(s_SmallText[s_InputBuf], 0, (s_Width + 1) * s_Height);
    x_memset(s_LargeText[s_InputBuf], 0, (s_Width / 2 + 1) * (s_Height / 2));

    s_LargeTextMode = 0;
}

static void RenderTextBuffer(char* pBuffer, int Columns, int Lines, int Large)
{
    int PSizeX = Large ? s_FontSizeX * 2 : s_FontSizeX;
    int PSizeY = Large ? s_FontSizeY * 2 : s_FontSizeY;

    int Y = s_YPixelsIndented;

    for (int i = 0; i < Lines; i++) {
        int X = s_XPixelsIndented;
        int InString = 0;
        char* S = pBuffer + (i * (Columns + 1));

        for (int j = 0; j < Columns; j++) {
            if (*S != 0 && !InString) {
                s_RenderString(X, Y, S, Large);
                InString = 1;
            } else if (*S == 0 && InString) {
                InString = 0;
            }

            S++;
            X += PSizeX;
        }

        Y += PSizeY;
    }
}

void fn_8000DFA0(void)
{
    if (!s_RenderString) return;

    int DestOffset = (s_Width + 1) * (s_Height - LINES_OF_SCROLL_TEXT);
    int Characters = (s_Width + 1) * LINES_OF_SCROLL_TEXT;

    char* s = s_ScrollText;
    char* d = s_SmallText[s_OutputBuf] + DestOffset;

    while (Characters > 0) {
        if (*s) *d = *s;
        s++;
        d++;
        Characters--;
    }

    RenderTextBuffer(s_SmallText[s_OutputBuf], s_Width, s_Height, 0);
    RenderTextBuffer(s_LargeText[s_OutputBuf], s_Width / 2, s_Height / 2, 1);
}

void TEXT_PrintStringAt(const char* String, int X, int Y)
{
    if (!String) return;

    int OriginalX = X;
    int W, H;
    char* Buffer;

    if (s_LargeTextMode) {
        Buffer = s_LargeText[s_InputBuf];
        W = s_Width / 2;
        H = s_Height / 2;
    } else {
        Buffer = s_SmallText[s_InputBuf];
        W = s_Width;
        H = s_Height;
    }

    if (X >= W) return;

    while (*String && (Y < H)) {
        if (*String == 0x08) {
            do {
                if (X < W && X >= 0 && Y >= 0) {
                    Buffer[(Y * (W + 1)) + X] = ' ';
                }
                X++;
            } while (X & 0x07);
        } else if (*String == 0x0D) {
            // Carriage return: ignore
        } else if (*String == 0x0A) {
            Y++;
            X = OriginalX;
        } else {
            if (X < W && X >= 0 && Y >= 0) {
                Buffer[(Y * (W + 1)) + X] = *String;
            }
            X++;
        }
        String++;
    }
}
