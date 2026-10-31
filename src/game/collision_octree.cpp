#include "game/Q_CollisionOctree.hpp"

extern u8 g_NonCollidingFaceFlags __asm__("lbl_802A6478");

namespace CollisionOctree
{
    void SetNonCollidingFaceFlags(u8 flags)
    {
        g_NonCollidingFaceFlags = flags;
    }

    u8 NonCollidingFaceFlags()
    {
        return g_NonCollidingFaceFlags;
    }
} // namespace CollisionOctree
