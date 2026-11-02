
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
    void fn_800148DC(void);
}

void fn_800144DC(void)
{
}

void fn_80014570(void)
{
}

void fn_800145D0(void)
{
}

void fn_800145E8(void)
{
}

void fn_80014604(void)
{
    fn_80013E98();
}

void fn_80014668(void)
{
    fn_80013E98();
}

void fn_800146B8(void)
{
    fn_80013E98();
}

void fn_80014744(void)
{
    fn_80013E98();
}

void fn_80014794(void)
{
    fn_80013E98();
}

void fn_800147E4(void)
{
}

void fn_80014860(void)
{
}

void fn_800148DC(void)
{
}

int ENG_GetBackfaceWinding(void)
{
    return 0;
}

void fn_80014A9C(void)
{
    fn_800148DC();
}

struct x_std_PlacementNewDummy {};

void* operator new(unsigned int size, x_std_PlacementNewDummy* p)
{
    return p;
}

void fn_80014AD0(void)
{
}

void fn_80014ADC(void)
{
}
