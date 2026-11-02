#include "game/view.hpp"

#ifdef TARGET_GC
extern "C" xbool fn_8003C3E8(vector3* pDest, s32& NDest,
                             const vector3* pSrc, s32 NSrc,
                             f32 A, f32 B, f32 C, f32 D);
inline xbool ClipPolyToPlane(vector3* pDest, s32& NDest,
                             const vector3* pSrc, s32 NSrc,
                             f32 A, f32 B, f32 C, f32 D)
{
    return fn_8003C3E8(pDest, NDest, pSrc, NSrc, A, B, C, D);
}
#else
inline xbool ClipPolyToPlane(vector3* pDest, s32& NDest,
                             const vector3* pSrc, s32 NSrc,
                             f32 A, f32 B, f32 C, f32 D)
{
    return TRUE;
}
#endif

xbool view::PolyInView(vector3* pVert, s32 NVerts,
                        vector3& TopN,  f32& TopD,
                        vector3& BotN,  f32& BotD,
                        vector3& LftN,  f32& LftD,
                        vector3& RgtN,  f32& RgtD,
                        vector3& NearN, f32& NearD,
                        vector3& FarN,  f32& FarD)
{
    static vector3 DstV0[4 * 3 * 2];
    vector3* DstV1;

    DstV1 = DstV0 + NVerts * 3;

    ClipPolyToPlane(DstV0, NVerts, pVert, NVerts, NearN.X, NearN.Y, NearN.Z, NearD);
    if (NVerts == 0) return FALSE;

    ClipPolyToPlane(DstV1, NVerts, DstV0, NVerts, LftN.X, LftN.Y, LftN.Z, LftD);
    if (NVerts == 0) return FALSE;

    ClipPolyToPlane(DstV0, NVerts, DstV1, NVerts, BotN.X, BotN.Y, BotN.Z, BotD);
    if (NVerts == 0) return FALSE;

    ClipPolyToPlane(DstV1, NVerts, DstV0, NVerts, RgtN.X, RgtN.Y, RgtN.Z, RgtD);
    if (NVerts == 0) return FALSE;

    ClipPolyToPlane(DstV0, NVerts, DstV1, NVerts, TopN.X, TopN.Y, TopN.Z, TopD);
    if (NVerts == 0) return FALSE;

    ClipPolyToPlane(DstV1, NVerts, DstV0, NVerts, FarN.X, FarN.Y, FarN.Z, FarD);
    if (NVerts == 0) return FALSE;

    return TRUE;
}
