#include "game/view.hpp"

#ifdef TARGET_GC
extern const f32 lbl_80258AD8 __asm__("lbl_80258AD8");
extern const f32 lbl_80258AEC __asm__("lbl_80258AEC");
extern const f32 lbl_80258AF0 __asm__("lbl_80258AF0");
extern const f32 lbl_80258AF4 __asm__("lbl_80258AF4");
extern "C" void GetProjection(view*, f32&, f32&, f32&, f32&) __asm__("GetProjection__4viewFRfRfRfRf");
#else
static const f32 lbl_80258AD8 = 0.01745329238474369f;
static const f32 lbl_80258AEC = 0.01f;
static const f32 lbl_80258AF0 = -0.01f;
static const f32 lbl_80258AF4 = 0.0f;
static inline void GetProjection(view* self, f32& PXC0, f32& PXC1, f32& PYC0, f32& PYC1) {
    PXC0 = (self->m_ViewR + self->m_ViewL) * 0.5f;
    PXC1 = (self->m_ViewR - self->m_ViewL) * 0.5f;
    PYC0 = (self->m_ViewB + self->m_ViewT) * 0.5f;
    PYC1 = (self->m_ViewB - self->m_ViewT) * 0.5f;
}
#endif


void view::SetMatrixLocked(xbool locked)
{
    m_Pad04 = locked;
}

void view::SetViewport(s32 Left, s32 Top, s32 Right, s32 Bottom)
{
    m_ViewL = Left;
    m_ViewT = Top;
    m_ViewR = Right;
    m_ViewB = Bottom;
    m_DirtyFlags |= (DIRTY_PROJECT | DIRTY_FRUSTUM | DIRTY_YFOV);
}

void view::SetPixelSize(f32 pixelSize)
{
    m_AspectRatio = pixelSize;
    m_DirtyFlags |= (DIRTY_PROJECT | DIRTY_FRUSTUM | DIRTY_YFOV);
}

void view::SetXFOV(radian XFOV)
{
    m_XFOV = XFOV;
    if (m_XFOV < lbl_80258AD8)
        m_XFOV = lbl_80258AD8;
    m_DirtyFlags |= (DIRTY_PROJECT | DIRTY_FRUSTUM | DIRTY_PLANES | DIRTY_EDGES | DIRTY_YFOV);
}

void view::SetZLimits(float param_1, float param_2)
{
    m_ZNear = param_1;
    m_ZFar = param_2;
}

void view::SetPosition(system source, const vector3& position)
{
    if (!m_Pad04) {
        ConvertPoint(V_WORLD, m_WorldPos, source, position);
        m_DirtyFlags |= DIRTY_W2V | DIRTY_V2W | DIRTY_PLANES | DIRTY_EDGES;
    }
}

void view::GetMatrix(matrix4* matrix) const
{
    *matrix = m_WorldOrient;
}

void view::PointToScreen(system System, const vector3& P, vector3& ScreenP)
{
    f32 PXC0, PXC1, PYC0, PYC1;
    vector3 V;

    ConvertPoint(V_CAMERA, V, System, P);
    ::GetProjection(this, PXC0, PXC1, PYC0, PYC1);

    if (V.Z >= lbl_80258AEC)
    {
        ScreenP.X = PXC0 + PXC1 * (V.X / V.Z);
        ScreenP.Y = PYC0 + PYC1 * (V.Y / V.Z);
        ScreenP.Z = V.Z;
    }
    else
    {
        f32 SZ = V.Z;

        if (SZ > lbl_80258AF0)
            SZ = lbl_80258AEC;

        if (SZ < lbl_80258AF4)
            SZ = -SZ;

        ScreenP.X = PXC0 + PXC1 * (V.X / SZ);
        ScreenP.Y = PYC0 + PYC1 * (V.Y / SZ);
        ScreenP.Z = SZ;
    }
}
