// Render-state stacks and their setters.
//
// Each StateStack holds ten saved values and the index of the current one.
// The file-scope stacks below are built by the compiler-generated static
// initializer (__sinit_snapshot_effect_cpp), which is run through _GLOBAL__I_snapshot_effect_cpp.
struct RGBA {
    unsigned char r, g, b, a;
    RGBA() {}
    RGBA(int v) { r = g = b = a = v; }
};

template <class T>
struct StateStack {
    T value[10];
    int index;
    StateStack() : index(0) { value[0] = T(-1); }
    const T& Get() const { return value[index]; }
    // Returns the previous value.
    T Set(const T& v)
    {
        T old = value[index];
        value[index] = v;
        return old;
    }
};

StateStack<int> QStackZEnable;
StateStack<int> QStackZWriteEnable;
StateStack<int> QStackZFunc;
StateStack<int> QStackAlphaTestFunc;
StateStack<int> QStackAlphaTestEnable;
StateStack<unsigned char> QStackAlphaTestRef;
StateStack<int> QStackAlphaBlendEnable;
StateStack<int> QStackAlphaBlendFunc;
StateStack<int> QStackCullMode;
StateStack<int> QStackBackfaceWinding;   // backface winding
StateStack<int> QStackDitherEnable;
StateStack<int> QStackShadeMode;
StateStack<int> QStackFogEnable;   // fog enabled
StateStack<int> QStackFogType;   // fog mode
StateStack<RGBA> QStackFogColor;  // fog color
StateStack<float> QStackFogStart; // fog start
StateStack<float> QStackFogEnd; // fog end
StateStack<float> QStackGlobalAlpha;

extern int lbl_8029CB30; // fog state locked

struct x_bitmap;

struct CSnapshotEffect {
    x_bitmap* m_pBitmap;
    void ConstrainXY(int& x, int& y);
};

void CSnapshotEffect::ConstrainXY(int& x, int& y)
{
}

extern "C" {

void ENG_ApplyFog__Fv(void);
void GXSetCullMode(int);
void GXSetTevKColorSel(int, int);
void GXSetTevKAlphaSel(int, int);
void GXSetBlendMode(int, int, int, int);

void ENG_SetAlphaBlendFunc__F10qblendfunc(int mode)
{
    switch (mode) {
    case 0:
        GXSetBlendMode(1, 1, 0, 15);
        break;
    case 1:
        GXSetBlendMode(1, 2, 0, 15);
        break;
    case 2:
        GXSetBlendMode(1, 2, 2, 15);
        break;
    case 3:
        GXSetBlendMode(1, 4, 4, 15);
        break;
    }
}

void ENG_SetCullMode__F9qcullmodei(int mode)
{
    switch (mode) {
    case 0:
        GXSetCullMode(0);
        break;
    case 1:
        GXSetCullMode(1);
        break;
    case 2:
        GXSetCullMode(2);
        break;
    }
}

void ENG_SetBackfaceWinding__F16qbackfacewinding(int value)
{
    QStackBackfaceWinding.Set(value);
}

// Name INFERRED (not recovered): describes what the code does.
void ENG_SetFogStateLocked__Fi(int value)
{
    lbl_8029CB30 = (value != 0);
}

// Name INFERRED (not recovered): describes what the code does.
void ENG_SetFogEnable__Fi(int value)
{
    if (!lbl_8029CB30) {
        int old = QStackFogEnable.Set(value);
        if (old ? !value : value) {
            ENG_ApplyFog__Fv();
        }
    }
}

// Name INFERRED (not recovered): describes what the code does.
void ENG_SetFogMode__Fi(int value)
{
    if (!lbl_8029CB30) {
        int old = QStackFogType.Set(value);
        if (old != value) {
            ENG_ApplyFog__Fv();
        }
    }
}

// Name INFERRED (not recovered): describes what the code does.
void ENG_SetFogColor__F5color(RGBA color)
{
    if (!lbl_8029CB30) {
        RGBA old = QStackFogColor.Set(color);
        if (old.r != color.r || old.g != color.g || old.b != color.b) {
            ENG_ApplyFog__Fv();
        }
    }
}

// Name INFERRED (not recovered): describes what the code does.
void ENG_SetFogStart__Ff(float value)
{
    if (!lbl_8029CB30) {
        float old = QStackFogStart.Set(value);
        if (old != value) {
            ENG_ApplyFog__Fv();
        }
    }
}

// Name INFERRED (not recovered): describes what the code does.
void ENG_SetFogEnd__Ff(float value)
{
    if (!lbl_8029CB30) {
        float old = QStackFogEnd.Set(value);
        if (old != value) {
            ENG_ApplyFog__Fv();
        }
    }
}

// Name INFERRED (not recovered): describes what the code does.
void ENG_SetStageConstantColor__Fii(int arg, int index)
{
    int modes[18] = {
        16, 20, 24, 28,
        17, 21, 25, 29,
        18, 22, 26, 30,
        19, 23, 27, 31,
        0, 0,
    };
    GXSetTevKColorSel(arg, modes[index]);
}

// Name INFERRED (not recovered): describes what the code does.
void ENG_SetStageConstantAlpha__Fii(int arg, int index)
{
    int modes[18] = {
        16, 20, 24, 28,
        17, 21, 25, 29,
        18, 22, 26, 30,
        19, 23, 27, 31,
        0, 0,
    };
    GXSetTevKAlphaSel(arg, modes[index]);
}

extern const int lbl_80258CF0[7] = { 0, 1, 2, 3, 4, 6, 7 };
extern const int lbl_80258D0C[3] = { 4, 5, 2 }; // fog mode table, read by ENG_ApplyFog__Fv
// String literals from x_debug.hpp.
extern const char lbl_80258D18[72] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp\0OS HALTED in DebugHalt()\n";

}

// Inline in the original: retail emits it with the deferred inlines, after the
// static initializer. The pragmas make this file its home, so it is a normal
// global in .text and not a linkonce copy.
#pragma implementation
#pragma interface
inline int ENG_GetBackfaceWinding(void)
{
    return QStackBackfaceWinding.Get();
}
