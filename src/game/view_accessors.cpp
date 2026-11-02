#include "game/view.hpp"

#ifdef TARGET_GC
extern float x_tan(float);
extern float x_atan(float);
#else
#include <cmath>
static float x_tan(float value) { return std::tan(value); }
static float x_atan(float value) { return std::atan(value); }
#endif


void view::GetViewport(s32& left, s32& top, s32& right, s32& bottom) const
{
    left = m_ViewL;
    top = m_ViewT;
    bottom = m_ViewB;
    right = m_ViewR;
}

void view::GetPosition(vector3& position) const
{
    position = m_WorldPos;
}

void view::GetXFOV(f32& fov) const
{
    fov = m_XFOV;
}

void view::GetYFOV(f32& fov) const
{
    const f32 width = (f32)(m_ViewR - m_ViewL);
    const f32 height = (f32)(m_ViewB - m_ViewT);
    const f32 scaledHeight = height * m_AspectRatio;
    fov = 2.0f * x_atan(x_tan(m_XFOV * 0.5f) * (scaledHeight / width));
    float pad[4];
    (void)pad;
}

f32 view::CalculatePixelSizeForYFOV(f32 fov) const
{
    f32 result = fov / m_XFOV;
    result *= (f32)(m_ViewR - m_ViewL);
    result /= (f32)(m_ViewB - m_ViewT);
    return result;
}

void view::GetZLimits(f32& nearZ, f32& farZ) const
{
    nearZ = m_ZNear;
    farZ = m_ZFar;
}
