// Vexx (GJXP51) - Water warp screen effect
// Range: 0x801F4860 - 0x801F5930 (4304 bytes, 8 functions). Owns .rodata 0x80288168-0x802881F0.
#include "game/world_effects_front.hpp"
#include "game/platform_game_varargs.hpp"
typedef SceneActor EffectCamera;
struct EffectCameras : Portals {
    SceneActor** m_end;
};
typedef CameraFilter EffectFilter;
typedef ScreenBitmap EffectBitmap;
#include "game/fullscreen_effect_classes.hpp"

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
int lbl_802A7E38 __attribute__((aligned(8))) = 0;

class CWaterWarpFullscreenEffect : public CPostProcessing::CFullscreenEffect {
public:
    CWaterWarpFullscreenEffect();
    virtual ~CWaterWarpFullscreenEffect();
    virtual void PreRender();
    virtual void PostRender();
    virtual void Display();
    virtual void Clear();
    static CWaterWarpFullscreenEffect* Alloc();
    void Simulation();

    int m_columns, m_rows;             // 36: of squares
    int m_pointColumns, m_pointRows;   // 44
    int m_pointCount;                  // 52
    float m_margin;                    // 56: how far a wave can reach, as a part of the picture
    int m_squareCount;                 // 60
    WarpWave* m_waves;                 // 64: one for each point
    int m_users;                       // 68
    EffectBitmap* m_target;            // 72
    Vector3* m_points;                 // 76
    TexCoord* m_texCoords;             // 80
    WarpColor* m_colors;               // 84
    Vector3* m_vertices;               // 88: six for each square
    TexCoord* m_vertexTexCoords;       // 92
    WarpColor* m_vertexColors;         // 96
    unsigned char m_red, m_green, m_blue;  // 100
    float unknown104, unknown108;
};
class CWaterWarpFullscreenEffectPS2 : public CWaterWarpFullscreenEffect {
public:
    CWaterWarpFullscreenEffectPS2();
    virtual ~CWaterWarpFullscreenEffectPS2();
    virtual void PreRender();
    virtual void PostRender();
    virtual void Display();
    virtual void Clear();
    void Display(float u0, float v0, float u1, float v1, float width, float height, float left, float top);
};

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_802880F8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80288124[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80288140[] = "Filename not saved in release builds.";
}

extern "C" {
extern const char lbl_80288168[] = "Post: Waterwarp created\n";
extern const char lbl_80288184[] = "Post: Waterwarp destroyed\n";
}

// 0x801F4860
void CWaterWarpFullscreenEffectPS2::Display() {
    int count = 0;
    if (!m_cameras.empty()) {
        for (SceneActor** it = m_cameras.begin(); it != m_cameras.end(); ++it) {
            SceneActor* camera = *it;
            if (!m_filter || m_filter->Accepts(camera) == 1) count++;
        }
    }
    if (IsActive() || (!m_cameras.empty() && count > 0)) {
        Simulation();
        const ScreenBitmap* bitmap = reinterpret_cast<const ScreenBitmap*>(ENG_GetRenderTarget__Fv());
        MATERIALS->ActivateMaterial(MATERIALS->defaultMaterial, 0, 0, 0.0f);
        DRAW_SetMode__FUi(0x5333333);
        if (!m_cameras.empty()) {
            if (lbl_802A7E38 == 1) {
                if (!FrameStore_Capture__FPviiiii(GetFrameStore(), 1, 0, 0, 0, 1)) return;
            } else {
                if (!FrameStore_Capture__FPviiiii(GetFrameStore(), 1, 0, 0, 0, 0)) return;
            }
        } else {
            if (lbl_802A7E38 == 1) {
                if (!FrameStore_Capture__FPviiiii(GetFrameStore(), 1, 0, 0, 1, 1)) return;
            } else {
                if (!FrameStore_Capture__FPviiiii(GetFrameStore(), 1, 0, 0, 1, 0)) return;
            }
        }
        {
            MATERIALS->ActivateMaterial(MATERIALS->defaultMaterial, 0, 0, 0.0f);
            GXSetNumTevStages(1);
            if (lbl_802A7E38 == 1) GXLoadTexObj(GetHalfColorTexture(GetFrameStore()), 0);
            else GXLoadTexObj(GetColorTexture(GetFrameStore()), 0);
            GXSetNumTexGens(1);
            GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
            GXSetTevOrder(0, 0, 0, 4);
            GXSetTevOp(0, 0);
            ENG_SetAlphaBlendEnable__Fi(1);
            GXSetZMode(1, 7, 1);
            GXSetBlendMode(1, 1, 0, 3);
            GXSetCullMode(0);
            float u, v;
            if (!m_cameras.empty()) {
                for (SceneActor** it = m_cameras.begin(); it != m_cameras.end(); ++it) {
                    SceneActor* camera = *it;
                    if (!m_filter || m_filter->Accepts(camera)) {
                        View view;
                        static_cast<ViewCopy&>(view) = camera->View();
                        int left, top, right, bottom;
                        GetViewport__C4viewRiN31(&view, left, top, right, bottom);
                        float x = left;
                        float y = top;
                        float x2 = right;
                        float y2 = bottom;
                        float width = x2 - x;
                        float height = y2 - y;
                        float scaleX = 1.0f / bitmap->Width();
                        float scaleY = 1.0f / bitmap->Height();
                        u = x;
                        v = y;
                        Display(u * scaleX, v * scaleY, x2 * scaleX, y2 * scaleY, width, height, x, y);
                    }
                }
            } else {
                float width = bitmap->Width();
                float height = bitmap->Height();
                u = 0.0f;
                v = 0.0f;
                Display(u, v, 1.0f, 1.0f, width, height, 0.0f, 0.0f);
            }
            GXSetZMode(1, 3, 1);
            GXSetBlendMode(1, 4, 5, 0);
            ENG_SetAlphaBlendEnable__Fi(0);
            MATERIALS->ActivateMaterial(MATERIALS->defaultMaterial, 0, 0, 0.0f);
        }
    }
}

// 0x801F4F64
void CWaterWarpFullscreenEffectPS2::Display(float u0, float v0, float u1, float v1, float width, float height, float left, float top) {
    u0 += m_margin;
    v0 += m_margin;
    u1 -= m_margin;
    v1 -= m_margin;
    float stepX = width / m_columns;
    float stepY = height / m_rows;
    float stepU = (u1 - u0) / m_columns;
    float stepV = (v1 - v0) / m_rows;
    int row, column;
    WorldMatrix matrix;
    Vector3 angles;
    Vector3 offset;
    angles.x = 0.0f;
    angles.y = 0.0f;
    float y = top;
    float v = v0;
    for (row = 0; row < m_pointRows; row++) {
        float x = left;
        float u = u0;
        for (column = 0; column < m_pointColumns; column++) {
            m_points[row * m_pointColumns + column].x = x;
            m_points[row * m_pointColumns + column].y = y;
            m_points[row * m_pointColumns + column].z = 1.0f;
            angles.z = m_waves[row * m_pointColumns + column].angle;
            matrix.Identity();
            matrix.Rotate(angles);
            offset.x = m_waves[row * m_pointColumns + column].offset;
            offset.y = 0.0f;
            offset.z = 0.0f;
            matrix.Transform(&offset, 1);
            m_texCoords[row * m_pointColumns + column].u = u + offset.x;
            m_texCoords[row * m_pointColumns + column].v = v + offset.y;
            m_colors[row * m_pointColumns + column].r = m_red;
            m_colors[row * m_pointColumns + column].g = m_green;
            m_colors[row * m_pointColumns + column].b = m_blue;
            m_colors[row * m_pointColumns + column].a = 255;
            x += stepX;
            u += stepU;
        }
        y += stepY;
        v += stepV;
    }
    int quad = 0;
    for (row = 0; row < m_rows; row++) {
        for (column = 0; column < m_columns; column++) {
            int a = 0;
            a += row * m_pointColumns;
            a += column;
            int b = 0;
            b += row * m_pointColumns;
            b += 1;
            b += column;
            int c = 0;
            c += (row + 1) * m_pointColumns;
            c += 1;
            c += column;
            int d = (row + 1) * m_pointColumns + column;
            m_vertices[quad * 6 + 0] = m_points[a];
            m_vertexTexCoords[quad * 6 + 0] = m_texCoords[a];
            m_vertexColors[quad * 6 + 0] = m_colors[a];
            m_vertices[quad * 6 + 1] = m_points[b];
            m_vertexTexCoords[quad * 6 + 1] = m_texCoords[b];
            m_vertexColors[quad * 6 + 1] = m_colors[b];
            m_vertices[quad * 6 + 2] = m_points[c];
            m_vertexTexCoords[quad * 6 + 2] = m_texCoords[c];
            m_vertexColors[quad * 6 + 2] = m_colors[c];
            m_vertices[quad * 6 + 3] = m_points[a];
            m_vertexTexCoords[quad * 6 + 3] = m_texCoords[a];
            m_vertexColors[quad * 6 + 3] = m_colors[a];
            m_vertices[quad * 6 + 4] = m_points[c];
            m_vertexTexCoords[quad * 6 + 4] = m_texCoords[c];
            m_vertexColors[quad * 6 + 4] = m_colors[c];
            m_vertices[quad * 6 + 5] = m_points[d];
            m_vertexTexCoords[quad * 6 + 5] = m_texCoords[d];
            m_vertexColors[quad * 6 + 5] = m_colors[d];
            quad++;
        }
    }
    int clipLeft, clipTop, clipRight, clipBottom, screenWidth, screenHeight;
    ENG_Get2DClipArea(clipLeft, clipTop, clipRight, clipBottom);
    ENG_GetResolution__FRiRi(screenWidth, screenHeight);
    ENG_Set2DClipArea__Fiiii(0, 0, screenWidth, screenHeight);
    DRAW_2DTriangles__FiPC7vector3PC5colorPC7vector2PC7vector3i(m_squareCount * 6, m_vertices, m_vertexColors, m_vertexTexCoords, 0, 0);
    ENG_Set2DClipArea__Fiiii(clipLeft, clipTop, clipRight, clipBottom);
}

// 0x801F57DC
CWaterWarpFullscreenEffect* CWaterWarpFullscreenEffect::Alloc() { return new CWaterWarpFullscreenEffectPS2; }

// 0x801F5804
CWaterWarpFullscreenEffectPS2::CWaterWarpFullscreenEffectPS2() {
    x_printf__FPCce(lbl_80288168);
    m_target = reinterpret_cast<EffectBitmap*>(ENG_GetRenderTarget__Fv());
    FrameStore_AddUser__FPv(reinterpret_cast<Argument0_fn_801F6D4C*>(GetFrameStore()));
}

// 0x801F5874
CWaterWarpFullscreenEffectPS2::~CWaterWarpFullscreenEffectPS2() {
    FrameStore_Release__FPv(GetFrameStore());
    x_printf__FPCce(lbl_80288184);
}

// 0x801F58E4
void CWaterWarpFullscreenEffectPS2::PreRender() {
    if (!IsActive())
        return;
    ++m_users;
}

// 0x801F5904
void CWaterWarpFullscreenEffectPS2::PostRender() {
    if (!IsActive())
        return;
    if (m_users <= 0)
        return;
    --m_users;
}

// 0x801F592C
void CWaterWarpFullscreenEffectPS2::Clear() {}

// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_802881C8[] = "Blocking on an async load for CRC=%x.\n";
