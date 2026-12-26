// Vexx (GJXP51) - Water warp screen effect
// Range: 0x801F4860 - 0x801F5930 (4304 bytes, 8 functions). Owns .rodata 0x80288168-0x802881F0.
#include "game/world_effects_front.hpp"
#include "game/platform_game_varargs.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_802880F8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80288124[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80288140[] = "Filename not saved in release builds.";
}

extern "C" {
extern const char lbl_80288168[] = "Post: Waterwarp created\n";
extern const char lbl_80288184[] = "Post: Waterwarp destroyed\n";

void Display__29CWaterWarpFullscreenEffectPS2Fv(WaterWarp* self) {
    int count = 0;
    if (!self->cameras.empty()) {
        for (SceneActor** it = self->cameras.begin(); it != self->cameras.end(); ++it) {
            SceneActor* camera = *it;
            if (!self->filter || self->filter->Accepts(camera) == 1) count++;
        }
    }
    if (self->state - 1 <= 1 || (!self->cameras.empty() && count > 0)) {
        Simulation__26CWaterWarpFullscreenEffectFv(self);
        const ScreenBitmap* bitmap = reinterpret_cast<const ScreenBitmap*>(ENG_GetRenderTarget__Fv());
        MATERIALS->ActivateMaterial(MATERIALS->defaultMaterial, 0, 0, 0.0f);
        DRAW_SetMode__FUi(0x5333333);
        if (!self->cameras.empty()) {
            if (lbl_802A7E38 == 1) {
                if (!fn_801F6988(GetFrameStore(), 1, 0, 0, 0, 1)) return;
            } else {
                if (!fn_801F6988(GetFrameStore(), 1, 0, 0, 0, 0)) return;
            }
        } else {
            if (lbl_802A7E38 == 1) {
                if (!fn_801F6988(GetFrameStore(), 1, 0, 0, 1, 1)) return;
            } else {
                if (!fn_801F6988(GetFrameStore(), 1, 0, 0, 1, 0)) return;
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
            if (!self->cameras.empty()) {
                for (SceneActor** it = self->cameras.begin(); it != self->cameras.end(); ++it) {
                    SceneActor* camera = *it;
                    if (!self->filter || self->filter->Accepts(camera)) {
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
                        fn_801F4F64(self, u * scaleX, v * scaleY, x2 * scaleX, y2 * scaleY, width, height, x, y);
                    }
                }
            } else {
                float width = bitmap->Width();
                float height = bitmap->Height();
                u = 0.0f;
                v = 0.0f;
                fn_801F4F64(self, u, v, 1.0f, 1.0f, width, height, 0.0f, 0.0f);
            }
            GXSetZMode(1, 3, 1);
            GXSetBlendMode(1, 4, 5, 0);
            ENG_SetAlphaBlendEnable__Fi(0);
            MATERIALS->ActivateMaterial(MATERIALS->defaultMaterial, 0, 0, 0.0f);
        }
    }
}

void fn_801F4F64(WaterWarp* self, float u0, float v0, float u1, float v1, float width, float height, float left, float top) {
    u0 += self->margin;
    v0 += self->margin;
    u1 -= self->margin;
    v1 -= self->margin;
    float stepX = width / self->columns;
    float stepY = height / self->rows;
    float stepU = (u1 - u0) / self->columns;
    float stepV = (v1 - v0) / self->rows;
    int row, column;
    WorldMatrix matrix;
    Vector3 angles;
    Vector3 offset;
    angles.x = 0.0f;
    angles.y = 0.0f;
    float y = top;
    float v = v0;
    for (row = 0; row < self->pointRows; row++) {
        float x = left;
        float u = u0;
        for (column = 0; column < self->pointColumns; column++) {
            self->points[row * self->pointColumns + column].x = x;
            self->points[row * self->pointColumns + column].y = y;
            self->points[row * self->pointColumns + column].z = 1.0f;
            angles.z = self->waves[row * self->pointColumns + column].angle;
            matrix.Identity();
            matrix.Rotate(angles);
            offset.x = self->waves[row * self->pointColumns + column].offset;
            offset.y = 0.0f;
            offset.z = 0.0f;
            matrix.Transform(&offset, 1);
            self->uvs[row * self->pointColumns + column].u = u + offset.x;
            self->uvs[row * self->pointColumns + column].v = v + offset.y;
            self->colors[row * self->pointColumns + column].r = self->r;
            self->colors[row * self->pointColumns + column].g = self->g;
            self->colors[row * self->pointColumns + column].b = self->b;
            self->colors[row * self->pointColumns + column].a = 255;
            x += stepX;
            u += stepU;
        }
        y += stepY;
        v += stepV;
    }
    int quad = 0;
    for (row = 0; row < self->rows; row++) {
        for (column = 0; column < self->columns; column++) {
            int a = 0;
            a += row * self->pointColumns;
            a += column;
            int b = 0;
            b += row * self->pointColumns;
            b += 1;
            b += column;
            int c = 0;
            c += (row + 1) * self->pointColumns;
            c += 1;
            c += column;
            int d = (row + 1) * self->pointColumns + column;
            self->vertices[quad * 6 + 0] = self->points[a];
            self->vertexUvs[quad * 6 + 0] = self->uvs[a];
            self->vertexColors[quad * 6 + 0] = self->colors[a];
            self->vertices[quad * 6 + 1] = self->points[b];
            self->vertexUvs[quad * 6 + 1] = self->uvs[b];
            self->vertexColors[quad * 6 + 1] = self->colors[b];
            self->vertices[quad * 6 + 2] = self->points[c];
            self->vertexUvs[quad * 6 + 2] = self->uvs[c];
            self->vertexColors[quad * 6 + 2] = self->colors[c];
            self->vertices[quad * 6 + 3] = self->points[a];
            self->vertexUvs[quad * 6 + 3] = self->uvs[a];
            self->vertexColors[quad * 6 + 3] = self->colors[a];
            self->vertices[quad * 6 + 4] = self->points[c];
            self->vertexUvs[quad * 6 + 4] = self->uvs[c];
            self->vertexColors[quad * 6 + 4] = self->colors[c];
            self->vertices[quad * 6 + 5] = self->points[d];
            self->vertexUvs[quad * 6 + 5] = self->uvs[d];
            self->vertexColors[quad * 6 + 5] = self->colors[d];
            quad++;
        }
    }
    int clipLeft, clipTop, clipRight, clipBottom, screenWidth, screenHeight;
    ENG_Get2DClipArea(clipLeft, clipTop, clipRight, clipBottom);
    ENG_GetResolution__FRiRi(screenWidth, screenHeight);
    ENG_Set2DClipArea__Fiiii(0, 0, screenWidth, screenHeight);
    fn_80013DC0(self->numTriangles * 6, self->vertices, self->vertexColors, self->vertexUvs, 0, 0);
    ENG_Set2DClipArea__Fiiii(clipLeft, clipTop, clipRight, clipBottom);
}

int Alloc__26CWaterWarpFullscreenEffectFv() {
    Result___nw__FUi* value10 = static_cast<Result___nw__FUi*>(operator new(112));
    return __ct__29CWaterWarpFullscreenEffectPS2Fv(reinterpret_cast<Argument0_fn_801F5804*>(value10));
}

int __ct__29CWaterWarpFullscreenEffectPS2Fv(Argument0_fn_801F5804* argument0) {
    __ct__26CWaterWarpFullscreenEffectFv(argument0);
    argument0->field32 = reinterpret_cast<int>(&__vt__29CWaterWarpFullscreenEffectPS2);
    x_printf__FPCce(&lbl_80288168[0]);
    argument0->field72 = ENG_GetRenderTarget__Fv();
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F6D4C(reinterpret_cast<Argument0_fn_801F6D4C*>(lbl_802A7E40));
    return reinterpret_cast<int>(argument0);
}

void __dt__29CWaterWarpFullscreenEffectPS2Fv(Argument0_fn_801F5804* argument0, int argument1) {
    argument0->field32 = reinterpret_cast<int>(&__vt__29CWaterWarpFullscreenEffectPS2);
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F59DC(reinterpret_cast<FrameStore*>(lbl_802A7E40));
    x_printf__FPCce(&lbl_80288184[0]);
    __dt__26CWaterWarpFullscreenEffectFv(argument0, argument1);
}

void PreRender__29CWaterWarpFullscreenEffectPS2Fv(Argument0_fn_801F58E4* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    argument0->field68 = argument0->field68 + 1;
}

void PostRender__29CWaterWarpFullscreenEffectPS2Fv(Argument0_fn_801F5904* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    if (argument0->field68 <= 0) {
        return;
    }
    argument0->field68 = argument0->field68 - 1;
}

void fn_801F592C() {
}

// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_802881C8[] = "Blocking on an async load for CRC=%x.\n";
}
