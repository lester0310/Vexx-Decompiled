#ifndef GAME_VIEW_HPP
#define GAME_VIEW_HPP

#include "game/raw_fields.hpp"

typedef float f32;
typedef int s32;
typedef unsigned int u32;
typedef int xbool;
typedef float radian;

#define VIEW_CLEAN_COUNT 500

#define DIRTY_PROJECT      ((u32)1<<0)
#define DIRTY_FRUSTUM      ((u32)1<<1)
#define DIRTY_W2V          ((u32)1<<2)
#define DIRTY_V2W          ((u32)1<<3)
#define DIRTY_PLANES       ((u32)1<<4)
#define DIRTY_EDGES        ((u32)1<<5)
#define DIRTY_YFOV         ((u32)1<<6)
#define DIRTY_CLIP_FRUSTUM ((u32)1<<7)
#define DIRTY_W2C          ((u32)1<<8)
#define DIRTY_CLIP_PLANES  ((u32)1<<9)
#define DIRTY_CLIPYFOV     ((u32)1<<10)
#define DIRTY_ALL          ((u32)0xFFFF)

struct vector3
{
    f32 X, Y, Z;

    void Zero(void) { Z = 0.0f; Y = 0.0f; X = 0.0f; }
    void Normalize(void);
};

struct matrix4
{
    f32 M[4][4];

    void Identity(void);
    void Zero(void);
    void Orthogonalize(void);
    void SetColumns(const vector3& vX, const vector3& vY, const vector3& vZ);
};

struct view 
{
    enum system
    {
        V_WORLD,
        V_CAMERA,
    };
    
    enum axis
    {
        V_AXIS_X,
        V_AXIS_Y,
        V_AXIS_Z
    };

    view(void) {}
    ~view(void) {}

    void Clean(void);
    void SetViewport(s32 Left, s32 Top, s32 Right, s32 Bottom);
    void SetZLimits(float param_1, float param_2);

    union {
        struct {
            xbool       m_Locked;
            s32         m_Pad04;
            vector3     m_WorldPos;
            s32         m_CleanCount;
            matrix4     m_WorldOrient;
            matrix4     m_W2V;
            matrix4     m_V2W;

            s32         m_ViewL;
            s32         m_ViewT;
            s32         m_ViewR;
            s32         m_ViewB;
            f32         m_AspectRatio;
            radian      m_XFOV;
        };
        char unk00[0xF0];
    };

    union {
        f32 m_ZNear;
        float unk_F0;
    };

    union {
        f32 m_ZFar;
        float unk_F4;
    };

    f32         m_ProjectXC0;
    f32         m_ProjectXC1;
    f32         m_ProjectYC0;
    f32         m_ProjectYC1;

    f32         m_FrustumSX;
    f32         m_FrustumSY;

    vector3     m_VETL, m_VEBL, m_VETR, m_VEBR;
    system      m_VESystem;

    vector3     m_TopN, m_BotN, m_LftN, m_RgtN, m_NearN, m_FarN;
    f32         m_TopD, m_BotD, m_LftD, m_RgtD, m_NearD, m_FarD;
    system      m_VPSystem;

    u32         m_DirtyFlags;
};

#endif // GAME_VIEW_HPP
