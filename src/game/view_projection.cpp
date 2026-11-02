#include "game/view.hpp"

void view::GetFrustum(f32& FrustumSX, f32& FrustumSY)
{
    if (m_DirtyFlags & DIRTY_FRUSTUM)
    {
        radian YFOV;
        GetYFOV(YFOV);
        m_FrustumSX = 1.0f / x_tan(m_XFOV * 0.5f);
        m_FrustumSY = 1.0f / x_tan(YFOV * 0.5f);
        m_DirtyFlags &= ~(DIRTY_FRUSTUM);
    }

    FrustumSX = m_FrustumSX;
    FrustumSY = m_FrustumSY;
}

void view::GetProjection(f32& ProjectXC0, f32& ProjectXC1,
                          f32& ProjectYC0, f32& ProjectYC1)
{
    if (m_DirtyFlags & DIRTY_PROJECT)
    {
        f32 FSX, FSY;
        GetFrustum(FSX, FSY);

        m_ProjectXC0 = (m_ViewR + m_ViewL) * 0.5f;
        m_ProjectYC0 = (m_ViewT + m_ViewB) * 0.5f;
        m_ProjectXC1 = -FSX * ((m_ViewR - m_ViewL) * 0.5f);
        m_ProjectYC1 = -FSY * ((m_ViewB - m_ViewT) * 0.5f);
        m_ProjectYC1 /= m_AspectRatio;

        m_DirtyFlags &= ~(DIRTY_PROJECT);
    }

    ProjectXC0 = m_ProjectXC0;
    ProjectYC0 = m_ProjectYC0;
    ProjectXC1 = m_ProjectXC1;
    ProjectYC1 = m_ProjectYC1;
}
