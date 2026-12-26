
// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80258B48[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80258B74[] = "OS HALTED in DebugHalt()\n";
}
typedef float ps_pair __attribute__((mode(PS)));

struct vector2 {
    float X;
    float Y;
    inline vector2() {}
};

struct vector3 {
    float X;
    float Y;
    float Z;
    inline vector3() {}
    inline vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
};

// A matrix without a constructor, for the two matrices of this file: retail has no static initializer for them.
struct matrix4Data {
    union {
        float M[4][4];
        ps_pair ps[8];
    };

    inline void Identity(void) {
        M[0][1] = M[0][2] = M[0][3] =
        M[1][0] = M[1][2] = M[1][3] =
        M[2][0] = M[2][1] = M[2][3] =
        M[3][0] = M[3][1] = M[3][2] = 0.0f;
        M[0][0] = M[1][1] = M[2][2] = M[3][3] = 1.0f;
    }

    inline void SetTranslation(const vector3& T) {
        M[3][0] = T.X;
        M[3][1] = T.Y;
        M[3][2] = T.Z;
    }

    inline vector3 Transform(const vector3& P) const {
        return vector3((M[0][0] * P.X) + (M[1][0] * P.Y) + (M[2][0] * P.Z) + M[3][0],
                       (M[0][1] * P.X) + (M[1][1] * P.Y) + (M[2][1] * P.Z) + M[3][1],
                       (M[0][2] * P.X) + (M[1][2] * P.Y) + (M[2][2] * P.Z) + M[3][2]);
    }
};

struct matrix4 : matrix4Data {
    inline matrix4() {}
    inline matrix4(ps_pair p0, ps_pair p1, ps_pair p2, ps_pair p3,
                   ps_pair p4, ps_pair p5, ps_pair p6, ps_pair p7) {
        ps[0] = p0; ps[1] = p1; ps[2] = p2; ps[3] = p3;
        ps[4] = p4; ps[5] = p5; ps[6] = p6; ps[7] = p7;
    }
};

static inline matrix4 MulAffinePS(const matrix4Data& a, const matrix4Data& b) {
    ps_pair a0_xy = a.ps[0], a0_zw = a.ps[1];
    ps_pair a1_xy = a.ps[2], a1_zw = a.ps[3];
    ps_pair a2_xy = a.ps[4], a2_zw = a.ps[5];
    ps_pair a3_xy = a.ps[6], a3_zw = a.ps[7];

    ps_pair b0_xy = b.ps[0], b0_zw = b.ps[1];
    ps_pair b1_xy = b.ps[2], b1_zw = b.ps[3];
    ps_pair b2_xy = b.ps[4], b2_zw = b.ps[5];
    ps_pair b3_xy = b.ps[6], b3_zw = b.ps[7];

    ps_pair r0_xy = __builtin_ps_madds0(a2_xy, b0_zw, __builtin_ps_madds1(a1_xy, b0_xy, __builtin_ps_muls0(a0_xy, b0_xy)));
    ps_pair r0_zw = __builtin_ps_madds0(a2_zw, b0_zw, __builtin_ps_madds1(a1_zw, b0_xy, __builtin_ps_muls0(a0_zw, b0_xy)));
    ps_pair r1_xy = __builtin_ps_madds0(a2_xy, b1_zw, __builtin_ps_madds1(a1_xy, b1_xy, __builtin_ps_muls0(a0_xy, b1_xy)));
    ps_pair r1_zw = __builtin_ps_madds0(a2_zw, b1_zw, __builtin_ps_madds1(a1_zw, b1_xy, __builtin_ps_muls0(a0_zw, b1_xy)));
    ps_pair r2_xy = __builtin_ps_madds0(a2_xy, b2_zw, __builtin_ps_madds1(a1_xy, b2_xy, __builtin_ps_muls0(a0_xy, b2_xy)));
    ps_pair r2_zw = __builtin_ps_madds0(a2_zw, b2_zw, __builtin_ps_madds1(a1_zw, b2_xy, __builtin_ps_muls0(a0_zw, b2_xy)));
    ps_pair r3_xy = __builtin_ps_madds0(a2_xy, b3_zw, __builtin_ps_madds1(a1_xy, b3_xy, __builtin_ps_madds0(a0_xy, b3_xy, a3_xy)));
    ps_pair r3_zw = __builtin_ps_madds0(a2_zw, b3_zw, __builtin_ps_madds1(a1_zw, b3_xy, __builtin_ps_madds0(a0_zw, b3_xy, a3_zw)));

    return matrix4(r0_xy, r0_zw, r1_xy, r1_zw, r2_xy, r2_zw, r3_xy, r3_zw);
}

struct Color {
    unsigned char r, g, b, a;
};

static inline Color MakeColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    Color c = { r };
    c.g = g;
    c.b = b;
    c.a = a;
    return c;
}

struct view {
    void GetW2VMatrix(matrix4& dst);
    void GetV2WMatrix(matrix4& dst);
};

extern "C" {
    matrix4Data s_WorldMatrix1;
    matrix4Data s_WorldMatrix2;
    Color s_DrawColor;
    unsigned int s_DrawMode;
    int _s_bEND_FogLocked;
    int s_SavedViewportL;
    int s_SavedViewportT;
    int s_SavedViewportW;
    int s_SavedViewportH;
    int lbl_802E7B84;
    int lbl_802E7B88;

    void GetW2VMatrix__4viewFR7matrix4(view*, matrix4&);
    void GetV2WMatrix__4viewFR7matrix4(view*, matrix4&);
    void ENG_GetResolution__FRiRi(int& width, int& height);
    view* ENG_GetActiveView__Fv(void);
    int ENG_GetAlphaBlendEnable(void);
    void ENG_SetAlphaBlendEnable__Fi(int);
    void ENG_Get2DClipArea(int&, int&, int&, int&);

    void ENG_SetViewport__Fiiii(int, int, int, int);
    void ENG_GetViewport__FRiRiRiRi(int*, int*, int*, int*);
    void ENG_Set2DClipArea__Fiiii(int, int, int, int);
    void ENG_GetProjection__FR7matrix4(matrix4*);
    void ENG_GetRenderTarget__Fv(void);

    void ENG_SetConstantColor__Fif(int, float);
    void ENG_SendConstantColors__Fi(int);
    void ENG_SetStageConstantColor__Fii(int, int);

    void GXSetVtxDesc(int, int);
    void GXClearVtxDesc(void);
    void GXSetVtxAttrFmt(int, int, int, int, int);
    void GXSetTexCoordGen2(int, int, int, int, int, int);
    void GXSetNumTexGens(int);
    void GXBegin(int, int, unsigned short);
    void GXSetCullMode(int);
    void GXSetChanMatColor(int, Color);
    void GXSetNumChans(int);
    void GXSetChanCtrl(int, int, int, int, int, int, int);
    void GXSetTevOp(int, int);
    void GXSetTevColorIn(int, int, int, int, int);
    void GXSetTevAlphaIn(int, int, int, int, int);
    void GXSetTevColorOp(int, int, int, int, int, int);
    void GXSetTevAlphaOp(int, int, int, int, int, int);
    void GXSetTevOrder(int, int, int, int);
    void GXSetNumTevStages(int);
    int GXSetBlendMode(int, int, int, int);
    void GXSetColorUpdate(int);
    void GXSetAlphaUpdate(int);
    void GXSetZMode(int, int, int);
    void GXSetDstAlpha(int, int);
    void GXSetProjection(const void*, int);
    void GXLoadPosMtxImm(const void*, int);
    void GXLoadNrmMtxImm(const void*, int);
    void GXSetCurrentMtx(int);
    void PSMTXIdentity(void*);
    int PSMTXInvXpose(const void*, void*);
    void C_MTXOrtho(void*, float, float, float, float, float, float);
}

/* Hardware write-gather pipe at 0xCC008000 (provided by ldscript.ld). */
union PPCWGPipe {
    volatile unsigned char u8;
    volatile float f32;
};
extern PPCWGPipe GXWGFifo;
#define GX_FIFO_F32 (GXWGFifo.f32)
#define GX_FIFO_U8  (GXWGFifo.u8)

static inline void GXPosition3f32(float x, float y, float z) {
    GX_FIFO_F32 = x;
    GX_FIFO_F32 = y;
    GX_FIFO_F32 = z;
}

static inline void GXColor4u8(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
    GX_FIFO_U8 = r;
    GX_FIFO_U8 = g;
    GX_FIFO_U8 = b;
    GX_FIFO_U8 = a;
}

static inline void GXTexCoord2f32(float s, float t) {
    GX_FIFO_F32 = s;
    GX_FIFO_F32 = t;
}

static inline void call_ortho(matrix4& m, float b, float r) {
    C_MTXOrtho(&m, 0.0f, b, 0.0f, r, 0.0f, 1.0f);
}
static inline void call_proj(const matrix4& m, int ortho) {
    GXSetProjection(&m, ortho);
}
static inline void call_ident(float m[3][4]) {
    PSMTXIdentity(m);
}
static inline void call_pos(const float m[3][4], int id) {
    GXLoadPosMtxImm(m, id);
}
static inline void call_nrm(const float m[3][4], int id) {
    GXLoadNrmMtxImm(m, id);
}

static inline float ClampMapZ(float z) {
    if (z < 0.0f) {
        return 0.0f;
    } else if (z > 1.0f) {
        return -0.9999995f;
    } else {
        return z * -0.9999995f;
    }
}

static inline void SetPt(vector3& v, float x, float y, float z) {
    v.X = x;
    v.Y = y;
    v.Z = z;
}

extern "C" {

int DRAW_Init__Fv(void)
{
    s_DrawMode = 0;
    s_WorldMatrix1.Identity();
    s_WorldMatrix2.Identity();
    s_DrawColor.r = 255;
    s_DrawColor.g = 255;
    s_DrawColor.b = 255;
    s_DrawColor.a = 255;
    _s_bEND_FogLocked = 0;
    return 1;
}

void DRAW_SetL2W__FPC7matrix4PC7matrix4(const matrix4* m1, const matrix4* m2)
{
    matrix4 w2v;
    matrix4 prod;
    float mtx1[3][4];
    float mtx2[3][4];

    if (m1 == 0) {
        s_WorldMatrix1.Identity();
    } else {
        s_WorldMatrix1 = *m1;
    }

    if (m2 == 0) {
        s_WorldMatrix2.Identity();
    } else {
        s_WorldMatrix2 = *m2;
    }

    GetW2VMatrix__4viewFR7matrix4(ENG_GetActiveView__Fv(), w2v);
    prod = MulAffinePS(w2v, s_WorldMatrix1);

    mtx1[0][0] = -prod.M[0][0]; mtx1[1][0] = prod.M[0][1]; mtx1[2][0] = -prod.M[0][2];
    mtx1[0][1] = -prod.M[1][0]; mtx1[1][1] = prod.M[1][1]; mtx1[2][1] = -prod.M[1][2];
    mtx1[0][2] = -prod.M[2][0]; mtx1[1][2] = prod.M[2][1]; mtx1[2][2] = -prod.M[2][2];
    mtx1[0][3] = -prod.M[3][0]; mtx1[1][3] = prod.M[3][1]; mtx1[2][3] = -prod.M[3][2];

    PSMTXInvXpose(mtx1, mtx2);
    GXLoadNrmMtxImm(mtx2, 18);
    GXLoadPosMtxImm(mtx1, 18);
    GXSetCurrentMtx(18);
}

void DRAW_SetMode__FUi(unsigned int flags)
{
    int condA = 0;
    if ((flags & 0x30000) == 0x30000) condA = 1;
    int condB = 1;
    s_DrawMode = flags;
    if ((flags & 0x3000) == 0x3000) {
        condB = 0;
    }
    if ((flags & 0x30000000) == 0x30000000) {
        condB = 0;
    }

    if (condA) {
        if (condB) {
            GXSetZMode(1, 3, 1);
        } else {
            GXSetZMode(1, 3, 0);
        }
    } else {
        if (condB) {
            GXSetZMode(1, 7, 1);
        } else {
            GXSetZMode(0, 7, 0);
        }
    }

    GXSetCullMode(0);

    if ((s_DrawMode & 0x300) == 0x300) {
        if (!ENG_GetAlphaBlendEnable()) {
            GXSetNumChans(1);
            GXSetNumTexGens(1);
            GXSetNumTevStages(2);
            GXSetTevOrder(0, 0, 0, 4);
            GXSetTevOrder(1, 0, 0, 4);
            GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
            GXSetTevColorOp(0, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
            GXSetTevColorIn(0, 15, 10, 8, 15);
            GXSetTevAlphaIn(0, 7, 5, 4, 7);
            GXSetTevColorOp(1, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
            ENG_SetStageConstantColor__Fii(1, 0);
            ENG_SetConstantColor__Fif(0, 0.75f);
            ENG_SendConstantColors__Fi(1);
            GXSetTevColorIn(1, 15, 0, 14, 15);
            GXSetTevAlphaIn(1, 7, 7, 7, 0);
        }
    } else {
        if (!ENG_GetAlphaBlendEnable()) {
            GXSetNumChans(1);
            GXSetNumTexGens(0);
            GXSetNumTevStages(1);
            GXSetTevOrder(0, 255, 255, 4);
            GXSetTevColorOp(0, 0, 0, 0, 1, 0);
            GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
            GXSetTevColorIn(0, 15, 15, 15, 10);
            GXSetTevAlphaIn(0, 7, 7, 7, 5);
        }
    }
}

}

struct Dead11F2CRodata {
    double d;
    float f0, f1, f2, f3;
};
extern const Dead11F2CRodata dead_11F2C_rodata = {
    4503601774854144.0, 0.0f, 1.0f, -0.9999995f, 0.0f
};

extern "C" {

// Name INFERRED (not recovered): describes what the code does.
void DRAW_Primitives__FiiPC7vector3PC5color(int primType, int count, const vector3* verts, const Color* colors)
{
    matrix4 savedProj;

    if ((s_DrawMode & 3) == 3) {
        ENG_GetProjection__FR7matrix4(&savedProj);
        int w, h;
        ENG_GetResolution__FRiRi(w, h);
        ENG_GetViewport__FRiRiRiRi(&s_SavedViewportL, &s_SavedViewportT, &s_SavedViewportW, &s_SavedViewportH);
        ENG_SetViewport__Fiiii(0, 0, w, h);

        matrix4 ortho;
        call_ortho(ortho, (float)(h - 1), (float)(w - 1));
        call_proj(ortho, 1);

        float ident[3][4];
        call_ident(ident);
        call_pos(ident, 21);
        call_nrm(ident, 21);
        GXSetCurrentMtx(21);
    }

    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(7, 9, 1, 4, 0);

    if (colors) {
        GXSetVtxDesc(11, 1);
        GXSetVtxAttrFmt(7, 11, 1, 5, 0);
    } else {
        Color c = { 255 };
        c.g = 255;
        c.b = 255;
        c.a = 255;
        GXSetChanMatColor(4, c);
    }

    GXSetChanCtrl(4, 0, 0, (colors != 0) ? 1 : 0, 0, 0, 2);
    GXBegin(primType, 7, (unsigned short)count);

    if (colors) {
        if ((s_DrawMode & 3) == 3) {
            for (int i = 0; i < count; i++) {
                const vector3* v = &verts[i];
                const Color* col = &colors[i];
                float z = ClampMapZ(v->Z);
                GXPosition3f32(v->X, v->Y, z);
                GXColor4u8(col->r, col->g, col->b, col->a);
            }
        } else {
            for (int i = 0; i < count; i++) {
                const vector3* v = &verts[i];
                const Color* col = &colors[i];
                GXPosition3f32(v->X, v->Y, v->Z);
                GXColor4u8(col->r, col->g, col->b, col->a);
            }
        }
    } else {
        if ((s_DrawMode & 3) == 3) {
            for (int i = 0; i < count; i++) {
                const vector3* v = &verts[i];
                float z = ClampMapZ(v->Z);
                GXPosition3f32(v->X, v->Y, z);
            }
        } else {
            for (int i = 0; i < count; i++) {
                const vector3* v = &verts[i];
                GXPosition3f32(v->X, v->Y, v->Z);
            }
        }
    }

    if ((s_DrawMode & 3) == 3) {
        GXSetProjection(&savedProj, 0);
        GXSetCurrentMtx(18);
        ENG_SetViewport__Fiiii(s_SavedViewportL, s_SavedViewportT, s_SavedViewportW, s_SavedViewportH);
    }
}

// Name INFERRED (not recovered): describes what the code does.
void DRAW_TexturedPrimitives__FiiPC7vector3PC5colorPC7vector2i(int primType, int count, const vector3* verts, const Color* colors, const vector2* uvs, int unused)
{
    matrix4 savedProj;

    if ((s_DrawMode & 3) == 3) {
        ENG_GetProjection__FR7matrix4(&savedProj);
        int w, h;
        ENG_GetResolution__FRiRi(w, h);
        ENG_GetViewport__FRiRiRiRi(&s_SavedViewportL, &s_SavedViewportT, &s_SavedViewportW, &s_SavedViewportH);
        ENG_SetViewport__Fiiii(0, 0, w, h);

        matrix4 ortho;
        call_ortho(ortho, (float)(h - 1), (float)(w - 1));
        call_proj(ortho, 1);

        float ident[3][4];
        call_ident(ident);
        call_pos(ident, 21);
        call_nrm(ident, 21);
        GXSetCurrentMtx(21);
    }

    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(7, 9, 1, 4, 0);

    if (colors) {
        GXSetVtxDesc(11, 1);
        GXSetVtxAttrFmt(7, 11, 1, 5, 0);
    } else {
        if (s_DrawColor.r != 255 || s_DrawColor.g != 255 || s_DrawColor.b != 255 || s_DrawColor.a != 255) {
            Color c;
            c.r = s_DrawColor.r;
            c.g = s_DrawColor.g;
            c.b = s_DrawColor.b;
            c.a = s_DrawColor.a;
            GXSetChanMatColor(4, c);
        } else {
            Color c = { 255 };
            c.g = 255;
            c.b = 255;
            c.a = 255;
            GXSetChanMatColor(4, c);
        }
    }

    if (uvs) {
        GXSetVtxDesc(13, 1);
        GXSetVtxAttrFmt(7, 13, 1, 4, 0);
    }

    GXSetChanCtrl(4, 0, 0, (colors != 0) ? 1 : 0, 0, 0, 2);
    GXBegin(primType, 7, (unsigned short)count);

    if ((s_DrawMode & 3) == 3) {
        for (int i = 0; i < count; i++) {
            float offX = (float)lbl_802E7B84;
            float offY = (float)lbl_802E7B88;
            const vector3* v = &verts[i];
            const Color* col = &colors[i];
            const vector2* uv = &uvs[i];
            float x = v->X + offX;
            float y = v->Y + offY;
            float z = ClampMapZ(v->Z);
            GXPosition3f32(x, y, z);
            if (colors) {
                GXColor4u8(col->r, col->g, col->b, col->a);
            }
            if (uvs) {
                GXTexCoord2f32(uv->X, uv->Y);
            }
        }
    } else {
        for (int i = 0; i < count; i++) {
            const vector3* v = &verts[i];
            const Color* col = &colors[i];
            const vector2* uv = &uvs[i];
            GXPosition3f32(v->X, v->Y, v->Z);
            if (colors) {
                GXColor4u8(col->r, col->g, col->b, col->a);
            }
            if (uvs) {
                GXTexCoord2f32(uv->X, uv->Y);
            }
        }
    }

    if ((s_DrawMode & 3) == 3) {
        GXSetProjection(&savedProj, 0);
        GXSetCurrentMtx(18);
        ENG_SetViewport__Fiiii(s_SavedViewportL, s_SavedViewportT, s_SavedViewportW, s_SavedViewportH);
    }
}

void DRAW_SpriteUV__Ffffffffff5color(Color c, float x, float y, float z, float w, float h, float u0, float v0, float u1, float v1)
{
    matrix4 savedProj;
    vector3 pts[4];

    if ((s_DrawMode & 3) == 3) {
        ENG_GetProjection__FR7matrix4(&savedProj);
        int resW, resH;
        ENG_GetResolution__FRiRi(resW, resH);
        ENG_GetViewport__FRiRiRiRi(&s_SavedViewportL, &s_SavedViewportT, &s_SavedViewportW, &s_SavedViewportH);
        ENG_SetViewport__Fiiii(0, 0, resW, resH);

        matrix4 ortho;
        call_ortho(ortho, (float)(resH - 1), (float)(resW - 1));
        call_proj(ortho, 1);

        float ident[3][4];
        call_ident(ident);
        call_pos(ident, 21);
        call_nrm(ident, 21);
        GXSetCurrentMtx(21);

        z = ClampMapZ(z);

        pts[0].X = x;     pts[0].Y = y;     pts[0].Z = z;
        pts[1].X = x + w; pts[1].Y = y;     pts[1].Z = z;
        pts[2].X = x + w; pts[2].Y = y + h; pts[2].Z = z;
        pts[3].X = x;     pts[3].Y = y + h; pts[3].Z = z;
    } else {
        matrix4 v2w;
        GetV2WMatrix__4viewFR7matrix4(ENG_GetActiveView__Fv(), v2w);

        v2w.SetTranslation(vector3(x, y, z));

        float hw = w * 0.5f;
        float hh = h * 0.5f;
        float nhw = -w * 0.5f;
        float nhh = -h * 0.5f;

        SetPt(pts[0], hw, hh, 0.0f);
        SetPt(pts[1], nhw, hh, 0.0f);
        SetPt(pts[2], nhw, nhh, 0.0f);
        SetPt(pts[3], hw, nhh, 0.0f);

        pts[0] = v2w.Transform(pts[0]);
        pts[1] = v2w.Transform(pts[1]);
        pts[2] = v2w.Transform(pts[2]);
        pts[3] = v2w.Transform(pts[3]);
    }

    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(7, 9, 1, 4, 0);
    GXSetVtxAttrFmt(7, 11, 1, 5, 0);
    GXSetVtxAttrFmt(7, 13, 1, 4, 0);
    GXBegin(128, 7, 4);

    GXPosition3f32(pts[0].X, pts[0].Y, pts[0].Z);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXTexCoord2f32(u0, v0);

    GXPosition3f32(pts[1].X, pts[1].Y, pts[1].Z);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXTexCoord2f32(u1, v0);

    GXPosition3f32(pts[2].X, pts[2].Y, pts[2].Z);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXTexCoord2f32(u1, v1);

    GXPosition3f32(pts[3].X, pts[3].Y, pts[3].Z);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXTexCoord2f32(u0, v1);

    if ((s_DrawMode & 3) == 3) {
        GXSetProjection(&savedProj, 0);
        GXSetCurrentMtx(18);
        ENG_SetViewport__Fiiii(s_SavedViewportL, s_SavedViewportT, s_SavedViewportW, s_SavedViewportH);
    }
}

void DRAW_Rectangle__Ffffff5color5color5color5color(Color c0, Color c1, Color c2, Color c3, float x, float y, float z, float w, float h)
{
    matrix4 savedProj;
    vector3 pts[4];

    if ((s_DrawMode & 3) == 3) {
        ENG_GetProjection__FR7matrix4(&savedProj);
        int resW, resH;
        ENG_GetResolution__FRiRi(resW, resH);
        ENG_GetViewport__FRiRiRiRi(&s_SavedViewportL, &s_SavedViewportT, &s_SavedViewportW, &s_SavedViewportH);
        ENG_SetViewport__Fiiii(0, 0, resW, resH);

        matrix4 ortho;
        call_ortho(ortho, (float)(resH - 1), (float)(resW - 1));
        call_proj(ortho, 1);

        float ident[3][4];
        call_ident(ident);
        call_pos(ident, 21);
        call_nrm(ident, 21);
        GXSetCurrentMtx(21);

        z = ClampMapZ(z);

        pts[0].X = x;     pts[0].Y = y;     pts[0].Z = z;
        pts[1].X = x + w; pts[1].Y = y;     pts[1].Z = z;
        pts[2].X = x + w; pts[2].Y = y + h; pts[2].Z = z;
        pts[3].X = x;     pts[3].Y = y + h; pts[3].Z = z;
    } else {
        matrix4 v2w;
        GetV2WMatrix__4viewFR7matrix4(ENG_GetActiveView__Fv(), v2w);

        v2w.SetTranslation(vector3(x, y, z));

        float hw = w * 0.5f;
        float hh = h * 0.5f;
        float nhw = -w * 0.5f;
        float nhh = -h * 0.5f;

        SetPt(pts[0], hw, hh, 0.0f);
        SetPt(pts[1], nhw, hh, 0.0f);
        SetPt(pts[2], nhw, nhh, 0.0f);
        SetPt(pts[3], hw, nhh, 0.0f);

        pts[0] = v2w.Transform(pts[0]);
        pts[1] = v2w.Transform(pts[1]);
        pts[2] = v2w.Transform(pts[2]);
        pts[3] = v2w.Transform(pts[3]);
    }

    GXSetChanCtrl(4, 0, 0, 1, 0, 0, 2);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxAttrFmt(7, 9, 1, 4, 0);
    GXSetVtxAttrFmt(7, 11, 1, 5, 0);
    GXBegin(128, 7, 4);

    GXPosition3f32(pts[0].X, pts[0].Y, pts[0].Z);
    GXColor4u8(c0.r, c0.g, c0.b, c0.a);

    GXPosition3f32(pts[1].X, pts[1].Y, pts[1].Z);
    GXColor4u8(c1.r, c1.g, c1.b, c1.a);

    GXPosition3f32(pts[2].X, pts[2].Y, pts[2].Z);
    GXColor4u8(c3.r, c3.g, c3.b, c3.a);

    GXPosition3f32(pts[3].X, pts[3].Y, pts[3].Z);
    GXColor4u8(c2.r, c2.g, c2.b, c2.a);

    if ((s_DrawMode & 3) == 3) {
        GXSetProjection(&savedProj, 0);
        GXSetCurrentMtx(18);
        ENG_SetViewport__Fiiii(s_SavedViewportL, s_SavedViewportT, s_SavedViewportW, s_SavedViewportH);
    }
}

struct CColor {
    unsigned char r, g, b, a;
    inline CColor() {}
};

// Name INFERRED (not recovered): describes what the code does.
void DRAW_ClearScreen__Fiiiffiiiiii(int p0, int p1, int p2, float z, float alpha, int p3, int p4, int p5, int p6, int p7, int p8)
{
    ENG_SetAlphaBlendEnable__Fi(1);

    unsigned int flags = (p2 ? 0x3333U : 0x5333U) | (p1 ? 0x05530000U : 0x05550000U);
    DRAW_SetMode__FUi(flags);

    if (p0) {
        if (p4) {
            GXSetNumTevStages(1);
            GXSetTevOrder(0, 255, 255, 4);
            GXSetTevOp(0, 4);
        }
        GXSetColorUpdate(1);
    } else {
        GXSetColorUpdate(0);
    }

    if (p1) {
        GXSetZMode(1, p8 ? 7 : 3, 1);
    } else {
        GXSetZMode(1, p8 ? 7 : 3, 0);
    }

    if (p2) {
        if (p3) {
            GXSetDstAlpha(1, (unsigned char)(int)(alpha * 255.0f));
        } else {
            GXSetDstAlpha(0, 0);
        }
        GXSetAlphaUpdate(1);
    } else {
        GXSetDstAlpha(0, 0);
        GXSetAlphaUpdate(0);
    }

    GXSetBlendMode(1, 1, 0, 3);
    ENG_GetRenderTarget__Fv();

    static const float s_zero = 0.0f;
    static const float s_one = 1.0f;

    int w, h;
    ENG_GetResolution__FRiRi(w, h);
    int clipL, clipT, clipR, clipB;
    ENG_Get2DClipArea(clipL, clipT, clipR, clipB);

    float wf = (float)w;
    float hf = (float)h;
    float xEnd = wf - s_one;
    float yEnd = hf - s_one;
    if (p5) {
        xEnd = wf * 0.5f;
        yEnd = hf * 0.5f;
    }

    float du = (s_one / wf) * 0.5f;
    float dv = (s_one / hf) * 0.5f;

    vector3 verts[6];
    vector2 uvs[6];
    CColor colors[6];

    unsigned char a = (unsigned char)(int)(alpha * 255.0f);

    int k = 0;
    verts[k].X = s_zero; verts[k].Y = s_zero; verts[k].Z = z;
    uvs[k].X = du + s_zero; uvs[k].Y = dv + s_zero;
    colors[k].r = 0; colors[k].g = 0; colors[k].b = 0; colors[k].a = a;
    k++;

    verts[k].X = xEnd; verts[k].Y = s_zero; verts[k].Z = z;
    uvs[k].X = s_one - du; uvs[k].Y = dv + s_zero;
    colors[k].r = 0; colors[k].g = 0; colors[k].b = 0; colors[k].a = a;
    k++;

    verts[k].X = xEnd; verts[k].Y = yEnd; verts[k].Z = z;
    uvs[k].X = s_one - du; uvs[k].Y = s_one - dv;
    colors[k].r = 0; colors[k].g = 0; colors[k].b = 0; colors[k].a = a;
    k++;

    verts[k].X = s_zero; verts[k].Y = s_zero; verts[k].Z = z;
    uvs[k].X = du + s_zero; uvs[k].Y = dv + s_zero;
    colors[k].r = 0; colors[k].g = 0; colors[k].b = 0; colors[k].a = a;
    k++;

    verts[k].X = xEnd; verts[k].Y = yEnd; verts[k].Z = z;
    uvs[k].X = s_one - du; uvs[k].Y = s_one - dv;
    colors[k].r = 0; colors[k].g = 0; colors[k].b = 0; colors[k].a = a;
    k++;

    verts[k].X = s_zero; verts[k].Y = yEnd; verts[k].Z = z;
    uvs[k].X = du + s_zero; uvs[k].Y = s_one - dv;
    colors[k].r = 0; colors[k].g = 0; colors[k].b = 0; colors[k].a = a;

    if (p6 == 1) {
        k = 0;
        colors[k].r = 0;   colors[k].g = 255; colors[k].b = 0;   k++;
        colors[k].r = 0;   colors[k].g = 0;   colors[k].b = 255; k++;
        colors[k].r = 255; colors[k].g = 0;   colors[k].b = 0;   k++;
        colors[k].r = 0;   colors[k].g = 255; colors[k].b = 0;   k++;
        colors[k].r = 0;   colors[k].g = 0;   colors[k].b = 255; k++;
        colors[k].r = 255; colors[k].g = 0;   colors[k].b = 0;
    }
    if (p7 == 1) {
        k = 0;
        colors[k].r = 127; colors[k].g = 127; colors[k].b = 127; k++;
        colors[k].r = 127; colors[k].g = 127; colors[k].b = 127; k++;
        colors[k].r = 127; colors[k].g = 127; colors[k].b = 127; k++;
        colors[k].r = 127; colors[k].g = 127; colors[k].b = 127; k++;
        colors[k].r = 127; colors[k].g = 127; colors[k].b = 127; k++;
        colors[k].r = 127; colors[k].g = 127; colors[k].b = 127;
    }

    ENG_Set2DClipArea__Fiiii(0, 0, w, h);
    unsigned int savedFlags = s_DrawMode;
    s_DrawMode = (savedFlags & ~4U) | 3;
    DRAW_TexturedPrimitives__FiiPC7vector3PC5colorPC7vector2i(144, 6, verts, (const Color*)colors, uvs, 0);
    s_DrawMode = savedFlags;

    DRAW_SetMode__FUi(0x05533335U);
    ENG_Set2DClipArea__Fiiii(clipL, clipT, clipR, clipB);
    ENG_SetAlphaBlendEnable__Fi(0);
    GXSetZMode(1, 3, 1);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
    GXSetDstAlpha(0, 0);
    GXSetBlendMode(1, 4, 5, 0);
}

}

extern const float dead_137F8_rodata = 255.0f;
