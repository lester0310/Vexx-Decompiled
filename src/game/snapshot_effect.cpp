// Render-state stacks and their setters.
//
// Each StateStack holds ten saved values and the index of the current one.
// The file-scope stacks below are built by the compiler-generated static
// initializer (fn_800148DC), which is run through fn_80014A9C.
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

StateStack<int> lbl_802E7B90;
StateStack<int> lbl_802E7BBC;
StateStack<int> lbl_802E7BE8;
StateStack<int> lbl_802E7C14;
StateStack<int> lbl_802E7C40;
StateStack<unsigned char> lbl_802E7C6C;
StateStack<int> lbl_802E7C7C;
StateStack<int> lbl_802E7CA8;
StateStack<int> lbl_802E7CD4;
StateStack<int> lbl_802E7D00;   // backface winding
StateStack<int> lbl_802E7D2C;
StateStack<int> lbl_802E7D58;
StateStack<int> lbl_802E7D84;   // fog enabled
StateStack<int> lbl_802E7DB0;   // fog mode
StateStack<RGBA> lbl_802E7DDC;  // fog color
StateStack<float> lbl_802E7E08; // fog start
StateStack<float> lbl_802E7E34; // fog end
StateStack<float> lbl_802E7E60;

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

void fn_80013E98(void);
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
    lbl_802E7D00.Set(value);
}

void fn_800145E8(int value)
{
    lbl_8029CB30 = (value != 0);
}

void fn_80014604(int value)
{
    if (!lbl_8029CB30) {
        int old = lbl_802E7D84.Set(value);
        if (old ? !value : value) {
            fn_80013E98();
        }
    }
}

void fn_80014668(int value)
{
    if (!lbl_8029CB30) {
        int old = lbl_802E7DB0.Set(value);
        if (old != value) {
            fn_80013E98();
        }
    }
}

void fn_800146B8(RGBA color)
{
    if (!lbl_8029CB30) {
        RGBA old = lbl_802E7DDC.Set(color);
        if (old.r != color.r || old.g != color.g || old.b != color.b) {
            fn_80013E98();
        }
    }
}

void fn_80014744(float value)
{
    if (!lbl_8029CB30) {
        float old = lbl_802E7E08.Set(value);
        if (old != value) {
            fn_80013E98();
        }
    }
}

void fn_80014794(float value)
{
    if (!lbl_8029CB30) {
        float old = lbl_802E7E34.Set(value);
        if (old != value) {
            fn_80013E98();
        }
    }
}

void fn_800147E4(int arg, int index)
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

void fn_80014860(int arg, int index)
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
extern const int lbl_80258D0C[3] = { 4, 5, 2 }; // fog mode table, read by fn_80013E98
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
    return lbl_802E7D00.Get();
}
