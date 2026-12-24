// Vexx (GJXP51): world_effects_front
// Range: 0x801F4698 - 0x801FEF00 (43112 bytes, 120 functions). An empty body is a stub: that function is not written yet.
#include "game/world_effects_front.hpp"
#include "game/platform_game_varargs.hpp"

extern "C" {
int fn_801F4698(Argument0_fn_801F4698* argument0, int argument1) {
    fn_80218AA0(argument0, argument1);
    argument0->field32 = reinterpret_cast<int>(&lbl_802D1710);
    return reinterpret_cast<int>(argument0);
}

void fn_801F46D4(Argument0_fn_801F46D4* argument0, int argument1) {
    argument0->field32 = reinterpret_cast<int>(&lbl_802D1710);
    fn_80218BB0(argument0, argument1);
}

void fn_801F4704() {
}

void fn_801F4708() {
}

void fn_801F470C() {
}

void fn_801F4710() {
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    lbl_802A7E40->field36 = 0;
    ENG_SetAlphaBlendEnable__Fi(0);
    _g_pMaterialManager->Slot10(_g_pMaterialManager->field12496, 0, 0, 0.0f);
    fn_8002E9CC(1, 4, 5, 0);
    fn_8002A8BC();
}

int fn_801F47A8(float number1, float number2) {
    Result___nw__FUi* value20 = static_cast<Result___nw__FUi*>(operator new(140));
    return fn_801F47F0(reinterpret_cast<Argument0_fn_801F47F0*>(value20), number1, number2);
}

int fn_801F47F0(Argument0_fn_801F47F0* argument0, float number1, float number2) {
    fn_8007D2EC(argument0, number1);
    argument0->field32 = reinterpret_cast<int>(&lbl_802D1790);
    return reinterpret_cast<int>(argument0);
}

void fn_801F482C(Argument0_fn_801F482C* argument0, int argument1) {
    argument0->field32 = reinterpret_cast<int>(&lbl_802D1790);
    fn_8007D890(argument0, argument1);
}

void fn_801F485C() {
}

void fn_801F4860(WaterWarp* self) {
    int count = 0;
    if (!self->cameras.empty()) {
        for (SceneActor** it = self->cameras.begin(); it != self->cameras.end(); ++it) {
            SceneActor* camera = *it;
            if (!self->filter || self->filter->Accepts(camera) == 1) count++;
        }
    }
    if (self->state - 1 <= 1 || (!self->cameras.empty() && count > 0)) {
        fn_8007E588(self);
        const ScreenBitmap* bitmap = reinterpret_cast<const ScreenBitmap*>(fn_8000630C());
        MATERIALS->ActivateMaterial(MATERIALS->defaultMaterial, 0, 0, 0.0f);
        fn_80011F2C(0x5333333);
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
            fn_8002E6E8(1);
            if (lbl_802A7E38 == 1) fn_8002CE7C(GetHalfColorTexture(GetFrameStore()), 0);
            else fn_8002CE7C(GetColorTexture(GetFrameStore()), 0);
            fn_8002A56C(1);
            fn_8002A29C(0, 1, 4, 60, 0, 125);
            fn_8002E50C(0, 0, 0, 4);
            fn_8002DCE4(0, 0);
            ENG_SetAlphaBlendEnable__Fi(1);
            fn_8002EB50(1, 7, 1);
            fn_8002E9CC(1, 1, 0, 3);
            fn_8002AED4(0);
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
            fn_8002EB50(1, 3, 1);
            fn_8002E9CC(1, 4, 5, 0);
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
    fn_8000601C(0, 0, screenWidth, screenHeight);
    fn_80013DC0(self->numTriangles * 6, self->vertices, self->vertexColors, self->vertexUvs, 0, 0);
    fn_8000601C(clipLeft, clipTop, clipRight, clipBottom);
}

int fn_801F57DC() {
    Result___nw__FUi* value10 = static_cast<Result___nw__FUi*>(operator new(112));
    return fn_801F5804(reinterpret_cast<Argument0_fn_801F5804*>(value10));
}

int fn_801F5804(Argument0_fn_801F5804* argument0) {
    fn_8007DE70(argument0);
    argument0->field32 = reinterpret_cast<int>(&lbl_802D17E0);
    x_printf__FPCce("Post: Waterwarp created\n");
    argument0->field72 = fn_8000630C();
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F6D4C(reinterpret_cast<Argument0_fn_801F6D4C*>(lbl_802A7E40));
    return reinterpret_cast<int>(argument0);
}

void fn_801F5874(Argument0_fn_801F5804* argument0, int argument1) {
    argument0->field32 = reinterpret_cast<int>(&lbl_802D17E0);
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F59DC(reinterpret_cast<FrameStore*>(lbl_802A7E40));
    x_printf__FPCce("Post: Waterwarp destroyed\n");
    fn_8007E70C(argument0, argument1);
}

void fn_801F58E4(Argument0_fn_801F58E4* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    argument0->field68 = argument0->field68 + 1;
}

void fn_801F5904(Argument0_fn_801F5904* argument0) {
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

int fn_801F5930(Result___nw__FUi* memory) {
    FrameStore* self = reinterpret_cast<FrameStore*>(memory);
    self->color = 0;
    self->depth = 0;
    self->alphaMask = 0;
    self->auxColor = 0;
    self->auxDepth = 0;
    self->auxWidth = 320;
    self->auxHeight = 240;
    self->auxOpaque = 0;
    self->isColorValid = 0;
    self->isAuxBusy = 0;
    self->users = 0;
    self->auxUsers = 0;
    ENG_GetResolution__FRiRi(self->width, self->height);
    if (!self->color) fn_801F5BC8(self);
    if (!self->auxColor) fn_801F6370(self);
    fn_801F6D4C(reinterpret_cast<Argument0_fn_801F6D4C*>(self));
    fn_801F6D5C(reinterpret_cast<Argument0_fn_801F6D5C*>(self));
    return reinterpret_cast<int>(self);
}

void fn_801F59DC(FrameStore* self) {
    if (self->users > 0) {
        self->users--;
        if (self->users == 0) {
            FreeFrameTexture(self->color);
            FreeFrameTexture(self->depth);
            FreeFrameTexture(self->alphaMask);
            self->isColorValid = 0;
        }
    }
}

void fn_801F5AEC(FrameStore* self) {
    if (self->auxUsers > 0) {
        self->auxUsers--;
        if (self->auxUsers == 0) {
            FreeFrameTexture(self->auxColor);
            FreeFrameTexture(self->auxDepth);
            self->auxWidth = 256;
            self->auxOpaque = 0;
            self->auxHeight = 256;
            self->isAuxBusy = 0;
        }
    }
}

void fn_801F5BC8(FrameStore* self) {
    if (!self->color) {
        self->color = new FrameTexture;
        if (!self->color) {
            x_printf__FPCce("FrameStore: -----------------------------\n");
            x_printf__FPCce("FrameStore: Color Buffer Allocation Failed\n");
            x_printf__FPCce("FrameStore: -----------------------------\n");
            fn_801F6DA4(self);
            return;
        }
        self->color->capacity = fn_8002C658(self->width, self->height, 6, 0, 0);
        self->color->pixels = new char[self->color->capacity];
        if (!self->color || !self->color->pixels) {
            if (self->color) {
                delete self->color;
                self->color = 0;
            }
            x_printf__FPCce("FrameStore: -----------------------------\n");
            x_printf__FPCce("FrameStore: Color Buffer Allocation 2 Failed\n");
            x_printf__FPCce("FrameStore: -----------------------------\n");
            fn_801F6DA4(self);
            return;
        }
        fn_8002C87C(self->color->object, self->color->pixels, self->width, self->height, 6, 0, 0, 0);
        fn_8002CB38(self->color->object, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        fn_8002C87C(self->color->halfObject, self->color->pixels, self->width / 2, self->height / 2, 6, 0, 0, 0);
        fn_8002CB38(self->color->halfObject, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    }
}

void fn_801F5D8C(FrameStore* self) {
    if (!self->depth) {
        self->depth = new FrameTexture;
        if (!self->depth) {
            x_printf__FPCce("FrameStore: -----------------------------\n");
            x_printf__FPCce("FrameStore: Depth Buffer Allocation Failed\n");
            x_printf__FPCce("FrameStore: -----------------------------\n");
            fn_801F6DA4(self);
            return;
        }
        self->depth->capacity = fn_8002C658(self->width, self->height, 22, 0, 0);
        self->depth->pixels = new char[self->depth->capacity];
        if (!self->depth || !self->depth->pixels) {
            if (self->depth) {
                delete self->depth;
                self->depth = 0;
            }
            x_printf__FPCce("FrameStore: -----------------------------\n");
            x_printf__FPCce("FrameStore: Depth Buffer Allocation 2 Failed\n");
            x_printf__FPCce("FrameStore: -----------------------------\n");
            fn_801F6DA4(self);
            return;
        }
        fn_8002C87C(self->depth->object, self->depth->pixels, self->width, self->height, 22, 0, 0, 0);
        fn_8002CB38(self->depth->object, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    }
}

void fn_801F5EE4(FrameStore* self) {
    if (!self->alphaMask) {
        self->alphaMask = new FrameTexture;
        if (!self->alphaMask) {
            x_printf__FPCce("FrameStore: -----------------------------\n");
            x_printf__FPCce("FrameStore: AlphaMask Buffer Allocation Failed\n");
            x_printf__FPCce("FrameStore: -----------------------------\n");
            fn_801F6DA4(self);
            return;
        }
        self->alphaMask->capacity = fn_8002C658(self->width, self->height, 0, 0, 0);
        self->alphaMask->pixels = new char[self->alphaMask->capacity];
        if (!self->alphaMask || !self->alphaMask->pixels) {
            if (self->alphaMask) {
                delete self->alphaMask;
                self->alphaMask = 0;
            }
            x_printf__FPCce("FrameStore: -----------------------------\n");
            x_printf__FPCce("FrameStore: AlphaMask Buffer Allocation 2 Failed\n");
            x_printf__FPCce("FrameStore: -----------------------------\n");
            fn_801F6DA4(self);
            return;
        }
        fn_8002C87C(self->alphaMask->object, self->alphaMask->pixels, self->width, self->height, 0, 0, 0, 0);
        fn_8002CB38(self->alphaMask->object, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    }
}

void fn_801F603C(FrameStore* self, int width, int height, int opaque, int isHalf) {
    if (isHalf) {
        width /= 2;
        height /= 2;
    }
    if (self->auxWidth != width || self->auxHeight != height || self->auxOpaque != opaque) {
        self->auxWidth = width;
        self->auxHeight = height;
        self->auxOpaque = opaque;
        if (self->auxColor) {
            if (opaque == 0)
                self->auxColor->capacity = fn_8002C658(self->auxWidth, self->auxHeight, 4, 0, 0);
            else
                self->auxColor->capacity = fn_8002C658(self->auxWidth, self->auxHeight, 3, 0, 0);
            if (self->auxColor->size < self->auxColor->capacity) {
                if (self->auxColor->pixels) __builtin_vec_delete(self->auxColor->pixels);
                self->auxColor->size = self->auxColor->capacity;
                self->auxColor->pixels = new char[self->auxColor->capacity];
                if (!self->auxColor || !self->auxColor->pixels) {
                    if (self->auxColor) {
                        delete self->auxColor;
                        self->auxColor = 0;
                    }
                    x_printf__FPCce("FrameStore: -----------------------------\n");
                    x_printf__FPCce("FrameStore: Auxiliary Color Buffer Reallocation Failed\n");
                    x_printf__FPCce("FrameStore: -----------------------------\n");
                    fn_801F6DA4(self);
                    return;
                }
            }
            if (((self->auxWidth - 1) & self->auxWidth) == 0 && ((self->auxHeight - 1) & self->auxHeight) == 0) {
                if (self->auxOpaque == 0)
                    fn_8002C87C(self->auxColor->object, self->auxColor->pixels, self->auxWidth, self->auxHeight, 4, 1, 1, 0);
                else
                    fn_8002C87C(self->auxColor->object, self->auxColor->pixels, self->auxWidth, self->auxHeight, 3, 1, 1, 0);
            } else {
                if (self->auxOpaque == 0)
                    fn_8002C87C(self->auxColor->object, self->auxColor->pixels, self->auxWidth, self->auxHeight, 4, 0, 0, 0);
                else
                    fn_8002C87C(self->auxColor->object, self->auxColor->pixels, self->auxWidth, self->auxHeight, 3, 0, 0, 0);
            }
            fn_8002CB38(self->auxColor->object, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        }
        if (self->auxDepth) {
            self->auxDepth->capacity = fn_8002C658(self->auxWidth, self->auxHeight, 22, 0, 0);
            if (self->auxDepth->size < self->auxDepth->capacity) {
                if (self->auxDepth->pixels) __builtin_vec_delete(self->auxDepth->pixels);
                self->auxDepth->size = self->auxDepth->capacity;
                self->auxDepth->pixels = new char[self->auxDepth->capacity];
                if (!self->auxDepth || !self->auxDepth->pixels) {
                    if (self->auxDepth) {
                        delete self->auxDepth;
                        self->auxDepth = 0;
                    }
                    x_printf__FPCce("FrameStore: -----------------------------\n");
                    x_printf__FPCce("FrameStore: Auxiliary Depth Buffer Reallocation Failed\n");
                    x_printf__FPCce("FrameStore: -----------------------------\n");
                    fn_801F6DA4(self);
                    return;
                }
            }
            fn_8002C87C(self->auxDepth->object, self->auxDepth->pixels, self->auxWidth, self->auxHeight, 22, 0, 0, 0);
        }
        fn_8002A898();
        fn_8002D11C();
    }
}

void fn_801F6370(FrameStore* self) {
    if (!self->auxColor) {
        self->auxColor = new FrameTexture;
        if (!self->auxColor) {
            x_printf__FPCce("FrameStore: -----------------------------\n");
            x_printf__FPCce("FrameStore: Auxiliary Color Buffer Allocation Failed\n");
            x_printf__FPCce("FrameStore: -----------------------------\n");
            fn_801F6DA4(self);
            return;
        }
        if (self->auxOpaque == 0)
            self->auxColor->capacity = fn_8002C658(self->auxWidth, self->auxHeight, 4, 0, 0);
        else
            self->auxColor->capacity = fn_8002C658(self->auxWidth, self->auxHeight, 3, 0, 0);
        self->auxColor->size = self->auxColor->capacity;
        self->auxColor->pixels = new char[self->auxColor->capacity];
        if (!self->auxColor || !self->auxColor->pixels) {
            if (self->auxColor) {
                delete self->auxColor;
                self->auxColor = 0;
            }
            x_printf__FPCce("FrameStore: -----------------------------\n");
            x_printf__FPCce("FrameStore: Auxiliary Color Buffer Allocation 2 Failed\n");
            x_printf__FPCce("FrameStore: -----------------------------\n");
            fn_801F6DA4(self);
            return;
        }
        if (((self->auxWidth - 1) & self->auxWidth) == 0 && ((self->auxHeight - 1) & self->auxHeight) == 0) {
            if (self->auxOpaque == 0)
                fn_8002C87C(self->auxColor->object, self->auxColor->pixels, self->auxWidth, self->auxHeight, 4, 1, 1, 0);
            else
                fn_8002C87C(self->auxColor->object, self->auxColor->pixels, self->auxWidth, self->auxHeight, 3, 1, 1, 0);
        } else {
            if (self->auxOpaque == 0)
                fn_8002C87C(self->auxColor->object, self->auxColor->pixels, self->auxWidth, self->auxHeight, 4, 0, 0, 0);
            else
                fn_8002C87C(self->auxColor->object, self->auxColor->pixels, self->auxWidth, self->auxHeight, 3, 0, 0, 0);
        }
        fn_8002CB38(self->auxColor->object, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    }
}

void fn_801F6594(FrameStore* self) {
    if (!self->auxDepth) {
        self->auxDepth = new FrameTexture;
        if (!self->auxDepth) {
            x_printf__FPCce("FrameStore: -----------------------------\n");
            x_printf__FPCce("FrameStore: Auxiliary Depth Buffer Allocation Failed\n");
            x_printf__FPCce("FrameStore: -----------------------------\n");
            fn_801F6DA4(self);
            return;
        }
        self->auxDepth->capacity = fn_8002C658(self->auxWidth, self->auxHeight, 22, 0, 0);
        self->auxDepth->size = self->auxDepth->capacity;
        self->auxDepth->pixels = new char[self->auxDepth->capacity];
        if (!self->auxDepth || !self->auxDepth->pixels) {
            if (self->auxDepth) {
                delete self->auxDepth;
                self->auxDepth = 0;
            }
            x_printf__FPCce("FrameStore: -----------------------------\n");
            x_printf__FPCce("FrameStore: Auxiliary Depth Buffer Allocation 2 Failed\n");
            x_printf__FPCce("FrameStore: -----------------------------\n");
            fn_801F6DA4(self);
            return;
        }
        fn_8002C87C(self->auxDepth->object, self->auxDepth->pixels, self->auxWidth, self->auxHeight, 22, 0, 0, 0);
    }
}

void fn_801F66C8(FrameStore* self, void* color, void* depth, void* alphaMask, int useColor, int useDepth, int useAlphaMask, int width, int height, int isCleared, int isHalf) {
    fn_8002B76C(0, 0, 0, 0);
    if (useColor == 1) {
        void* auxPixels = 0;
        if (self->auxColor) auxPixels = self->auxColor->pixels;
        if (color == auxPixels) {
            if (self->auxOpaque == 0) {
                int clear = isCleared;
                if (useDepth == 1 || useAlphaMask == 1) clear = 0;
                fn_8002B04C(0, 0, self->width, self->height);
                if (isHalf) fn_8002B150(width, height, 4, 1);
                else fn_8002B150(width, height, 4, 0);
                fn_8002BB20(color, clear == 1);
            } else {
                int clear = isCleared;
                if (useDepth == 1 || useAlphaMask == 1) clear = 0;
                fn_8002B04C(0, 0, self->width, self->height);
                if (isHalf) fn_8002B150(width, height, 43, 1);
                else fn_8002B150(width, height, 43, 0);
                fn_8002BB20(color, clear == 1);
            }
        } else {
            int clear = isCleared;
            if (useDepth == 1 || useAlphaMask == 1) clear = 0;
            if (isHalf) {
                fn_8002B04C(0, 0, self->width, self->height);
                fn_8002B150(width / 2, height / 2, 6, 1);
                fn_8002BB20(color, clear == 1);
            } else {
                fn_8002B04C(0, 0, self->width, self->height);
                fn_8002B150(width, height, 6, 0);
                fn_8002BB20(color, clear == 1);
            }
        }
    }
    if (useDepth == 1) {
        int clear = isCleared;
        if (useAlphaMask == 1) clear = 0;
        fn_8002B04C(0, 0, self->width, self->height);
        fn_8002B150(width, height, 22, 0);
        fn_8002BB20(depth, clear == 1);
    }
    if (useAlphaMask == 1) {
        fn_8002B04C(0, 0, self->width, self->height);
        fn_8002B150(width, height, 32, 0);
        fn_8002BB20(alphaMask, isCleared == 1);
    }
    fn_8002A898();
    fn_8002D11C();
    unsigned char* mode = VIDEO_GetRenderMode();
    fn_8002B76C(mode[25], mode + 26, 1, mode + 50);
}

int fn_801F6988(FrameStore* self, int useColor, int useDepth, int useAlphaMask, int isCleared, int isHalf) {
    if (self->isColorValid) return 0;
    if (useColor == 1 && !GetColorPixels(self)) return 0;
    if (useDepth == 1 && !GetDepthPixels(self)) return 0;
    if (useAlphaMask == 1 && !GetAlphaMaskPixels(self)) return 0;
    void* color = useColor == 1 ? GetColorPixels(self) : 0;
    void* depth = useDepth == 1 ? GetDepthPixels(self) : 0;
    void* alphaMask = useAlphaMask == 1 ? GetAlphaMaskPixels(self) : 0;
    fn_801F66C8(self, color, depth, alphaMask, useColor, useDepth, useAlphaMask, self->width, self->height, isCleared, isHalf);
    return 1;
}

int fn_801F6B88(FrameStore* self, int useColor, int useDepth, int argument3, int argument4) {
    if (self->isAuxBusy) return 0;
    if (useColor == 1 && !GetAuxColorPixels(self)) return 0;
    if (useDepth == 1 && !GetAuxDepthPixels(self)) return 0;
    void* color = useColor == 1 ? GetAuxColorPixels(self) : 0;
    void* depth = useDepth == 1 ? GetAuxDepthPixels(self) : 0;
    fn_801F66C8(self, color, depth, 0, useColor, useDepth, 0, self->auxWidth, self->auxHeight, argument3, argument4);
    return 1;
}

void fn_801F6D08() {
    if (lbl_802A7E40 == 0) {
        Result___nw__FUi* value24 = static_cast<Result___nw__FUi*>(operator new(60));
        lbl_802A7E40 = reinterpret_cast<Data_lbl_802A7E40*>(fn_801F5930(value24));
    }
}

void fn_801F6D4C(Argument0_fn_801F6D4C* argument0) {
    argument0->field52 = argument0->field52 + 1;
}

void fn_801F6D5C(Argument0_fn_801F6D5C* argument0) {
    argument0->field56 = argument0->field56 + 1;
}

void fn_801F6D6C(Argument0_fn_801F6D6C* argument0, int argument1) {
    argument0->field0 = 0;
    argument0->field4 = 0;
    argument0->field72 = 0;
    if ((argument1 & 1) != 0) {
        operator delete(argument0);
    }
}

void fn_801F6DA4(FrameStore*) {
    _s_pPostProcessing__15CPostProcessing->field144 = 0;
    FrameStore* store = GetFrameStore();
    store->users = 1;
    store->auxUsers = 1;
    fn_801F59DC(store);
    fn_801F5AEC(store);
}

void fn_801F6E0C(void* actor) {
    if (FOG) FOG->Slot3();
    fn_800137F8(0, 1, 0, 1.0f, 1.0f, 0, 0, 0, 0, 0, 1);
    fn_8002EAD0(0);
    if (MATERIALS) MATERIALS->DeferredRender(1, 1);
    if (MATERIALS) sym_CMaterialManager_DeferredPreRender(MATERIALS);
    SetRendered__6CActorFi(actor, 1);
    fn_800C812C(actor);
    if (MATERIALS) MATERIALS->DeferredRender(1, 1);
    SetRendered__6CActorFi(actor, 0);
    MATERIALS->ActivateMaterial(MATERIALS->defaultMaterial, 0, 0, 0.0f);
    fn_8002EAD0(1);
}

int fn_801F6F68(PortalRenderer* self, SceneActor* camera) {
    self->active = 0;
    if (GetFrameStore()->isColorValid == 1) return 1;
    if (fn_800E7B78(self->manager) || self->portals->size() == 0) return 1;
    SortObjects objects = EmptyAllocator();
    fn_80243FC8(&objects, self->portals->last - self->portals->first);
    int i;
    for (i = 0; i < self->portals->size(); i++) {
        WorldMatrix matrix;
        Vector3 position;
        matrix = MulAffine(camera->Inverse(), (*self->portals)[i]->Inverse());
        position = matrix.Transform(*reinterpret_cast<Vector3*>((*self->portals)[i]->position));
        SortObject object;
        object.portal = i;
        object.key = static_cast<int>(position.z * 10000.0f + 10000000.0f);
        fn_80244464(&objects, object);
    }
    fn_800E6FFC(self, objects);
    int numOpen = 0;
    fn_800E7B84(self->manager);
    for (i = objects.size(); i != 0; i--) {
        SceneActor* portal = (*self->portals)[objects[i - 1].portal];
        if (fn_800E75C4(portal)) {
            if (numOpen > 0) {
                x_printf__FPCce("**************************\n");
                x_printf__FPCce("*** WARNING *** PORTAL ***\n");
                x_printf__FPCce("**************************\n");
                x_printf__FPCce("More than one portal WillRender(). Only one may be active at a time on this platform.\n");
                x_printf__FPCce("Active portals are:\n");
                for (int j = objects.size(); j > 0; j--) {
                    SceneActor* other = (*self->portals)[objects[j - 1].portal];
                    if (fn_800E75C4(other)) x_printf__FPCce(" '%s'\n", other->name);
                }
                x_printf__FPCce("**************************\n");
            }
            if (!fn_800E7664(portal)) numOpen++;
            if (fn_800E3998(portal, camera) == 1) {
                if (!fn_800E7664(portal)) {
                    fn_800E3468(portal, camera, fn_800E7B78(self->manager));
                    fn_800E35E8(portal, camera, fn_800E7B78(self->manager));
                }
                portal->RenderPass(camera, fn_800E7B78(self->manager));
                if (!fn_800E7664(portal)) {
                    portal->Slot105();
                    fn_800E7D18(self->manager);
                    portal->Slot106();
                    fn_800E7464(portal, camera, fn_800E7B78(self->manager));
                    self->active = portal;
                }
            }
        }
    }
    fn_800E7B98(self->manager);
    fn_80244404(&objects);
    return 0;
}

void fn_801F75A4(Enemy* self, int argument1) {
    self->field608 = reinterpret_cast<int>(&lbl_802D1830);
    fn_800E25E4(self, argument1);
}

void fn_801F75D4() {
    if (_g_pFogManager) FOG->Slot3();
    fn_800137F8(1, 1, 0, 1.0f, 1.0f, 0, 1, 0, 0, 0, 1);
}

void fn_801F7650() {
}

void fn_801F7654() {
}

void fn_801F7658() {
}

void fn_801F765C() {
}

int fn_801F7660(Argument0_fn_801F7660* argument0, int argument1, int argument2) {
    fn_800E7DD0(argument0, argument1, argument2);
    argument0->field56 = 0;
    argument0->field96 = 0;
    argument0->field136 = 0;
    argument0->field16 = reinterpret_cast<int>(&lbl_802D1B90);
    return reinterpret_cast<int>(argument0);
}

void fn_801F76AC(Argument0_fn_801F76AC* argument0, int argument1) {
    argument0->field16 = reinterpret_cast<int>(&lbl_802D1B90);
    fn_800E7E2C(argument0, 0);
    if ((argument1 & 1) != 0) {
        sym_dl__19CGameClassAllocatorPv(argument0);
    }
}

int fn_801F76FC(Argument0_fn_801F76FC* argument0, int argument1) {
    int value18 = argument0->field12;
    if (fn_800E7B78(value18) == 0) {
        int value28 = argument0->field140;
        if (value28 != 0) {
            int value34 = argument0->field12;
            fn_800E73B8(value28, argument1, fn_800E7B78(value34));
        }
    }
    return 0;
}

int fn_801F7760() {
    return 0;
}

int fn_801F7768(Argument0_fn_801F7768* argument0, int argument1) {
    int value18 = argument0->field12;
    if (fn_800E7B78(value18) == 0) {
        Argument0_fn_801F7768_140* value28 = argument0->field140;
        if (value28 != 0) {
            int value34 = argument0->field12;
            fn_800E7514(value28, argument1, fn_800E7B78(value34));
            argument0->field140->Slot105();
            fn_800E7D18(argument0->field12);
            argument0->field140->Slot106();
        }
    }
    return 0;
}

int fn_801F780C(Argument0_fn_801F780C* argument0, int argument1, int argument2, int argument3) {
    Result___nw__FUi* value24 = static_cast<Result___nw__FUi*>(operator new(904));
    fn_800E7198(value24, argument1, argument2, argument3, argument0->field12);
    value24->field888 = 0;
    value24->field608 = reinterpret_cast<int>(&lbl_802D1830);
    value24->field896 = reinterpret_cast<int>(argument0);
    return reinterpret_cast<int>(value24);
}

void* fn_801F787C(Iff* iff, int argument1, int argument2, int* sizeOut) {
    int type = -1;
    CacheManager* manager;
    StaticMeshResource* resource = 0;
    int size = 0;
    void* handle = 0;
    seekChunk__3IffFPCci(iff, "TYPE", 1);
    readS32_pointer(iff, &type, 1);
    exitChunk__3IffFv(iff);
    switch (type) {
        case 1:
            size = 200;
            manager = lbl_802A7E48;
            handle = manager->AllocateCounted(200, "C:/Projects/NewTech/Shared/System/GC/Render/MeshLoader.cpp", 67);
            fn_801FA5A4(static_cast<Argument0_fn_801FA5A4*>(manager->Resolve(handle)));
            resource = static_cast<StaticMeshResource*>(lbl_802A7E48->Resolve(handle));
            resource->Slot2(iff, argument1, argument2);
            break;
        case 2:
            size = 164;
            manager = lbl_802A7E48;
            handle = manager->AllocateCounted(164, "C:/Projects/NewTech/Shared/System/GC/Render/MeshLoader.cpp", 75);
            fn_80203DF0(manager->Resolve(handle));
            resource = static_cast<StaticMeshResource*>(lbl_802A7E48->Resolve(handle));
            resource->Slot2(iff, argument1, argument2);
            break;
        case 3:
            break;
    }
    resource->type = type;
    if (sizeOut) *sizeOut = size;
    return handle;
}

void fn_801F7AA8() {
    *reinterpret_cast<int*>(fn_801FBD2C(operator new(360))) = 3;
}

void fn_801F7AD8(Argument0_fn_801F7AD8* argument0) {
    if (argument0 != 0) {
        argument0->Slot1(3);
    }
}

int fn_801F7B18(Argument0_fn_801F7B18* argument0) {
    int value74r3 = 0;
    switch (argument0->field32) {
        case 1: {
            value74r3 = fn_801FA7B8(static_cast<Argument0_fn_801FA7B8*>(operator new(360)), argument0);
            break;
        }
        case 2: {
            value74r3 = fn_802028C4(operator new(1008), argument0);
            break;
        }
        case 3: {
            value74r3 = fn_801FBD2C(operator new(360));
            break;
        }
    }
    return value74r3;
}

void fn_801F7BA0(const WorldMatrix& world, int) {
    WorldMatrix viewMatrix, m;
    float out[12];
    GetW2VMatrix__4viewFR7matrix4(ENG_GetActiveView__Fv(), viewMatrix);
    m = MulAffine(viewMatrix, world);
    MakeViewRotation(out, m);
    fn_8002F03C(out, 18);
}

void fn_801F7DBC(QuadRenderer* self) {
    fn_80200B78(MATERIALS, 0, 1.0f);
    if (lbl_802A7E54) lbl_802A7E54 = 0;
    if (self->count) {
        Color grey;
        grey.r = 127;
        grey.g = 127;
        grey.b = 127;
        grey.a = 255;
        fn_8002C0F4(0, grey);
        fn_8002C25C(0, grey);
        fn_8002C410(0, 1, 0, 1, 0, 0, 2);
        fn_8002C410(2, 0, 1, 1, 0, 0, 2);
        fn_800297F8();
        fn_80028DE8(9, 1);
        fn_80028DE8(11, 1);
        fn_80028DE8(13, 1);
        fn_8002F0B8(18);
        fn_80029844(7, 9, 1, 4, 0);
        fn_80029844(7, 11, 1, 5, 0);
        fn_80029844(7, 13, 1, 4, 0);
        Color saved = FOG->color;
        for (int i = self->firstList; i <= self->lastList; i++) {
            PortalQuad* quad = self->lists.At(i).first;
            if (quad) {
                MATERIALS->ActivateMaterial(static_cast<QuadTexture*>(quad->texture)->owner->set->At(i), 0, 0, 0.0f);
                switch (quad->flags & 7) {
                    case 0:
                        fn_8002E9CC(1, 4, 5, 0);
                        break;
                    case 1:
                        fn_8002E9CC(1, 4, 1, 0);
                        FOG->SetColor(Color(0, 0, 0, 0));
                        break;
                    case 2:
                        fn_8002E9CC(3, 4, 5, 0);
                        FOG->SetColor(Color(0, 0, 0, 0));
                        break;
                }
                fn_8002EB50(1, 3, 0);
                fn_8002AED4(0);
                fn_8002C410(0, 0, 1, 1, 0, 0, 2);
                fn_8002C410(2, 0, 1, 1, 0, 0, 2);
                fn_801F8138(quad);
                FOG->SetColor(saved);
            }
        }
        fn_80011F2C(0x5335335);
        fn_8002EB50(1, 6, 0);
        lbl_802A7E50 = 0;
    }
}

void fn_801F8138(PortalQuad* first) {
    int count = 0;
    int blend = -1;
    struct {
        Vector3 position;
        Vector2 uv;
        unsigned int color;
        int unknown24;
    } vertices[4];
    PortalQuad* quad;
    for (quad = first; quad; quad = quad->next) count++;
    if (count) {
        for (quad = first; quad; quad = quad->next) {
            lbl_802A7E50++;
            if (blend != (quad->flags & 7)) blend = quad->flags & 7;
            if (quad->flags & 8) {
                fn_8012BC80(quad->texture);
            } else if (quad->matrix.m[3][3] == 1.0f) {
                fn_801F7BA0(quad->matrix, 0);
                fn_8002AC4C(128, 7, 4);
                QuadTexture* texture = static_cast<QuadTexture*>(quad->texture);
                FrameSheet* sheet = texture->sheet;
                if (!texture->IsSet(0x100000)) fn_80099D20(texture);
                FrameRect& rect = sheet->frames[texture->frame & (sheet->size * sheet->size - 1)];
                Vector2 topLeft, bottomRight;
                topLeft.Set(rect.left, rect.top);
                bottomRight.Set(rect.right, rect.bottom);
                vertices[0].uv.Set(topLeft.x, bottomRight.y);
                vertices[1].uv.Set(bottomRight.x, bottomRight.y);
                vertices[2].uv.Set(bottomRight.x, topLeft.y);
                vertices[3].uv.Set(topLeft.x, topLeft.y);
                for (int i = 0; i < 4; i++) {
                    vertices[i].position.x = quad->corners[i].x;
                    vertices[i].position.y = quad->corners[i].y;
                    vertices[i].position.z = 0.0f;
                    vertices[i].color = quad->color;
                    WritePosition(vertices[i].position.x, vertices[i].position.y, vertices[i].position.z);
                    WRITE_PIPE.u32 = vertices[i].color;
                    WRITE_PIPE.f32 = vertices[i].uv.x;
                    WRITE_PIPE.f32 = vertices[i].uv.y;
                }
            }
        }
        fn_8002A62C();
        fn_8002E9CC(1, 4, 5, 0);
    }
}

void fn_801F8364(const WorldMatrix& matrix, const unsigned int& color, const Vector2& a, const Vector2& b, const Vector2& c, const Vector2& d, const Vector2& uvMin, const Vector2& uvMax) {
    Vector3 positions[4];
    Vector2 uvs[4];
    positions[0].x = a.x;
    positions[0].y = a.y;
    positions[0].z = 0.0f;
    uvs[0].x = uvMin.x;
    uvs[0].y = uvMax.y;
    positions[1].x = b.x;
    positions[1].y = b.y;
    positions[1].z = 0.0f;
    uvs[1] = uvMax;
    positions[2].x = c.x;
    positions[2].y = c.y;
    positions[2].z = 0.0f;
    uvs[2].x = uvMax.x;
    uvs[2].y = uvMin.y;
    positions[3].x = d.x;
    positions[3].y = d.y;
    positions[3].z = 0.0f;
    uvs[3] = uvMin;
    unsigned int value = color;
    fn_801F7BA0(matrix, 0);
    fn_8002AC4C(128, 7, 4);
    for (int i = 0; i < 4; i++) {
        WritePosition(positions[i].x, positions[i].y, positions[i].z);
        WRITE_PIPE.u32 = value;
        WRITE_PIPE.f32 = uvs[i].x;
        WRITE_PIPE.f32 = uvs[i].y;
    }
}

void fn_801F84D4() {
}

void fn_801F84D8() {
}

void fn_801F84DC(int argument0, int argument1, int argument2, int argument3, int argument4, int argument5) {
    if (lbl_8031ED5C == 0) {
        lbl_8031ED54.field0 = 0.0f;
        lbl_8031ED5C = 1;
        lbl_8031ED54.field4 = 0.0f;
    }
    if (lbl_8031ED68 == 0) {
        lbl_8031ED60.field0 = 1.0f;
        lbl_8031ED68 = 1;
        lbl_8031ED60.field4 = 1.0f;
    }
    fn_801F8364(*reinterpret_cast<const WorldMatrix*>(argument0), *reinterpret_cast<const unsigned int*>(argument1), *reinterpret_cast<const Vector2*>(argument2),
                *reinterpret_cast<const Vector2*>(argument3), *reinterpret_cast<const Vector2*>(argument4), *reinterpret_cast<const Vector2*>(argument5),
                reinterpret_cast<const Vector2&>(lbl_8031ED54), reinterpret_cast<const Vector2&>(lbl_8031ED60));
}

void fn_801F856C(MeshNode* self, int flags) {
    for (int i = 0; i < 8; i++) {
        if (self->children[i]) fn_801F856C(self->children[i], 3);
    }
    if (self->buckets) delete[] self->buckets;
    if (self->subsets) delete[] self->subsets;
    self->buckets = 0;
    self->subsets = 0;
    fn_801FA53C(self);
    if (flags & 1) __builtin_delete(self);
}

void fn_801F86B4(Argument0_fn_801FA5E8* argument0) {
    StaticMeshResource* self = reinterpret_cast<StaticMeshResource*>(argument0);
    fn_801FA71C(self, self->root);
    if (self->lods) delete[] self->lods;
    fn_801F8798(self, self->root);
    self->matrix = -1;
    self->numDetails = 0;
    self->field188 = 0;
    self->root = 0;
    self->lods = 0;
}

void fn_801F8798(StaticMeshResource* self, MeshNode* node) {
    if (node) {
        if (node->buckets) delete[] node->buckets;
        if (node->subsets) delete[] node->subsets;
        node->buckets = 0;
        node->subsets = 0;
        for (unsigned int i = 0; i < 8; i++) {
            if (node->children[i]) fn_801F8798(self, node->children[i]);
            node->children[i] = 0;
        }
        if (node) fn_801F856C(node, 3);
    }
}

void fn_801F88FC(StaticMeshResource* self, Iff* iff, MeshLod* lod) {
    int isShared = 0;
    if (seekChunk__3IffFPCci(iff, "ID", 1)) {
        fn_800B402C(iff, &lod->id, 1);
        exitChunk__3IffFv(iff);
    }
    if (seekChunk__3IffFPCci(iff, "MTID", 1)) {
        readS32_pointer(iff, &lod->field4, 1);
        exitChunk__3IffFv(iff);
    }
    if (seekChunk__3IffFPCci(iff, "ALEN", 0)) {
        int length;
        readS32_pointer(iff, &length, 1);
        lod->field12 = length;
        lod->field24 = length;
        lod->field36 = length;
        lod->numNormals = length;
        lod->numColors = length;
        isShared = 1;
        exitChunk__3IffFv(iff);
    }
    if (seekChunk__3IffFPCci(iff, "POS", 1)) {
        readS32_pointer(iff, &lod->isShortPosition, 1);
        if (!isShared) readS32_pointer(iff, &lod->field12, 1);
        if (lod->isShortPosition) {
            lod->positions = new short[lod->field12 * 3];
            fn_800B3FC0(iff, static_cast<short*>(lod->positions), lod->field12 * 3);
            fn_80031814(lod->positions, lod->field12 * 6);
        } else {
            lod->positions = new float[lod->field12 * 3];
            readF32_pointer(iff, static_cast<float*>(lod->positions), lod->field12 * 3);
            fn_80031814(lod->positions, lod->field12 * 12);
        }
        exitChunk__3IffFv(iff);
    }
    if (seekChunk__3IffFPCci(iff, "UV0", 1)) {
        readS32_pointer(iff, &lod->isShortTexture, 1);
        if (!isShared) readS32_pointer(iff, &lod->field24, 1);
        if (lod->isShortTexture) {
            lod->textures = new short[lod->field24 * 2];
            fn_800B3FC0(iff, static_cast<short*>(lod->textures), lod->field24 * 2);
            fn_80031814(lod->textures, lod->field24 * 4);
        } else {
            lod->textures = new float[lod->field24 * 2];
            readF32_pointer(iff, static_cast<float*>(lod->textures), lod->field24 * 2);
            fn_80031814(lod->textures, lod->field24 * 8);
        }
        exitChunk__3IffFv(iff);
    }
    if (seekChunk__3IffFPCci(iff, "UV1", 0)) {
        readS32_pointer(iff, &lod->isShortTexture2, 1);
        if (!isShared) readS32_pointer(iff, &lod->field36, 1);
        if (lod->isShortTexture2) {
            lod->textures2 = new short[lod->field36 * 2];
            fn_800B3FC0(iff, static_cast<short*>(lod->textures2), lod->field36 * 2);
            exitChunk__3IffFv(iff);
            fn_80031814(lod->textures2, lod->field36 * 4);
        } else {
            lod->textures2 = new float[lod->field36 * 2];
            readF32_pointer(iff, static_cast<float*>(lod->textures2), lod->field36 * 2);
            exitChunk__3IffFv(iff);
            fn_80031814(lod->textures2, lod->field36 * 8);
        }
    }
    if (seekChunk__3IffFPCci(iff, "RGBA", 1)) {
        if (!isShared) readS32_pointer(iff, &lod->numColors, 1);
        lod->colors = new int[lod->numColors];
        fn_800B402C(iff, static_cast<int*>(lod->colors), lod->numColors);
        exitChunk__3IffFv(iff);
        fn_80031814(lod->colors, lod->numColors * 4);
    }
    for (int i = 0; i < lod->numColors; i++) {
        unsigned int color = static_cast<unsigned int*>(lod->colors)[i];
        unsigned int r = color >> 24;
        unsigned int g = (color >> 16) & 255;
        unsigned int b = (color >> 8) & 255;
        unsigned int a = color & 255;
        r = static_cast<unsigned int>(x_pow__Fff(r, 1.2f));
        g = static_cast<unsigned int>(x_pow__Fff(g, 1.2f));
        b = static_cast<unsigned int>(x_pow__Fff(b, 1.2f));
        r += static_cast<unsigned int>((255 - r) * 0.3f);
        g += static_cast<unsigned int>((255 - g) * 0.3f);
        b += static_cast<unsigned int>((255 - b) * 0.3f);
        if (r > 255) r = 255;
        if (g > 255) g = 255;
        if (b > 255) b = 255;
        if (a > 255) a = 255;
        color = (r << 24) | (g << 16) | (b << 8) | a;
        static_cast<unsigned int*>(lod->colors)[i] = color;
    }
    fn_80031814(lod->colors, lod->numColors * 4);
    if (seekChunk__3IffFPCci(iff, "NORM", 1)) {
        if (!isShared) readS32_pointer(iff, &lod->numNormals, 1);
        lod->normals = new char[lod->numNormals * 3];
        sceSifLoadStartModule(iff, static_cast<char*>(lod->normals), lod->numNormals * 3);
        exitChunk__3IffFv(iff);
        fn_80031814(lod->normals, lod->numNormals * 3);
    }
}

void fn_801F9028(StaticMeshResource* self, Iff* iff, MeshBucket* bucket) {
    int id = 0;
    if (seekChunk__3IffFPCci(iff, "MTRL", 1)) {
        fn_800B402C(iff, &bucket->materialIndex, 1);
        fn_800B402C(iff, &id, 1);
        exitChunk__3IffFv(iff);
    }
    bucket->lod = 0;
    for (int i = 0; i < self->numLods; i++) {
        if (id == self->lods[i].id) bucket->lod = &self->lods[i];
    }
    if (seekChunk__3IffFPCci(iff, "SUBS", 0)) {
        readS32_pointer(iff, &bucket->material, 1);
        exitChunk__3IffFv(iff);
    }
    if (seekChunk__3IffFPCci(iff, "STRP", 0)) {
        bucket->stripLength = chunkLength__3IffFv(iff);
        bucket->strips = new short[bucket->stripLength / 2];
        fn_800B3FE4(iff, bucket->strips, bucket->stripLength / 2);
        exitChunk__3IffFv(iff);
        fn_80031814(bucket->strips, bucket->stripLength / 2 * 2);
    }
    if (seekChunk__3IffFPCci(iff, "TRIS", 0)) {
        bucket->triangleLength = chunkLength__3IffFv(iff);
        bucket->triangles = new short[bucket->triangleLength / 2];
        fn_800B3FE4(iff, bucket->triangles, bucket->triangleLength / 2);
        exitChunk__3IffFv(iff);
        fn_80031814(bucket->triangles, bucket->triangleLength / 2 * 2);
    }
    if (seekChunk__3IffFPCci(iff, "CENT", 0)) {
        int length = chunkLength__3IffFv(iff);
        bucket->numCenters = length / 12;
        bucket->centers = new float[length / 4u];
    }
}

void fn_801F9264(StaticMeshResource* self, Iff* iff, MeshNode* node) {
    if (iff) {
        seekChunk__3IffFPCci(iff, "BBOX", 1);
        readF32_pointer(iff, &node->low.x, 1);
        readF32_pointer(iff, &node->low.y, 1);
        readF32_pointer(iff, &node->low.z, 1);
        readF32_pointer(iff, &node->high.x, 1);
        readF32_pointer(iff, &node->high.y, 1);
        readF32_pointer(iff, &node->high.z, 1);
        exitChunk__3IffFv(iff);
        Vector3 center;
        center.x = (node->low.x + node->high.x) * 0.5f;
        center.y = (node->low.y + node->high.y) * 0.5f;
        center.z = (node->low.z + node->high.z) * 0.5f;
        float radius = x_sqrt__Ff((node->high.x - center.x) * (node->high.x - center.x) + (node->high.y - center.y) * (node->high.y - center.y)
            + (node->high.z - center.z) * (node->high.z - center.z));
        node->sphere.center = center;
        node->sphere.radius = radius;
        if (seekForm__3IffFPCci(iff, "NODE", 0)) {
            exitForm__3IffPointer(iff);
            node->buckets = 0;
            int i = 0;
            for (int isFound = seekFirstForm__3IffFPCci(iff, "NODE", 0); isFound; isFound = seekNextForm__3IffFPCci(iff, "NODE", 0)) {
                if (i <= 8) {
                    node->children[i] = new MeshNode;
                    fn_801F9264(self, iff, node->children[i]);
                }
                i++;
                exitForm__3IffPointer(iff);
            }
        } else {
            int isFound = seekFirstForm__3IffFPCci(iff, "GEOM", 0);
            int count = 0;
            while (isFound) {
                count++;
                exitForm__3IffPointer(iff);
                isFound = seekNextForm__3IffFPCci(iff, "GEOM", 0);
            }
            node->numBuckets = count;
            node->buckets = new MeshBucket[count];
            int i = 0;
            for (isFound = seekFirstForm__3IffFPCci(iff, "GEOM", 0); isFound; isFound = seekNextForm__3IffFPCci(iff, "GEOM", 0)) {
                fn_801F9028(self, iff, &node->buckets[i]);
                i++;
                exitForm__3IffPointer(iff);
            }
            isFound = seekFirstForm__3IffFPCci(iff, "AGEO", 0);
            count = 0;
            while (isFound) {
                count++;
                exitForm__3IffPointer(iff);
                isFound = seekNextForm__3IffFPCci(iff, "AGEO", 0);
            }
            node->numSubsets = count;
            if (count) {
                node->subsets = new MeshSubset[count];
                i = 0;
                for (isFound = seekFirstForm__3IffFPCci(iff, "AGEO", 0); isFound; isFound = seekNextForm__3IffFPCci(iff, "AGEO", 0)) {
                    LoadSubset(iff, &node->subsets[i]);
                    i++;
                    exitForm__3IffPointer(iff);
                }
            }
        }
    }
}

void fn_801F9740(StaticMeshResource* self, Iff* iff, int isSkybox, int argument3) {
    x_printf__FPCce("Attempting CStaticMeshResource::load\n");
    if (iff) {
        char message[1024];
        char date[1024];
        float version;
        seekChunk__3IffFPCci(iff, "VERS", 1);
        readF32_pointer(iff, &version, 1);
        exitChunk__3IffFv(iff);
        if (version != 1.6f) {
            seekChunk__3IffFPCci(iff, "DATE", 1);
            fn_800B4098(iff, date, chunkLength__3IffFv(iff));
            exitChunk__3IffFv(iff);
            x_sprintf__FPcPCce(message, "This static mesh is out of date: %s (version: %5.2f != %5.2f)", iff->name, version, 1.6f);
        }
        if (isSkybox)
            self->field196 = lbl_8031ED6C = 4;
        else
            self->field196 = lbl_8031ED6C = 1;
        if (seekForm__3IffFPCci(iff, "MTRL", 0)) {
            MATERIALS->LoadMaterials(iff, self, 0, self, self->field196, reinterpret_cast<char*>(self) + 56);
            exitForm__3IffPointer(iff);
        }
        int count = 0;
        for (int isFound = seekFirstForm__3IffFPCci(iff, "VARY", 0); isFound; isFound = seekNextForm__3IffFPCci(iff, "VARY", 0)) {
            count++;
            exitForm__3IffPointer(iff);
        }
        self->numLods = count;
        self->lods = new MeshLod[count];
        if (seekFirstForm__3IffFPCci(iff, "VARY", 0)) {
            int i = 0;
            do {
                fn_801F88FC(self, iff, &self->lods[i]);
                i++;
                exitForm__3IffPointer(iff);
            } while (seekNextForm__3IffFPCci(iff, "VARY", 0));
        }
        if (seekForm__3IffFPCci(iff, "NODE", 0)) {
            MeshNode* node = new MeshNode;
            self->root = node;
            fn_801F9264(self, iff, node);
            exitForm__3IffPointer(iff);
        }
        if (seekForm__3IffFPCci(iff, "LOD", 0)) {
            self->numDetails = 0;
            float last = 0.0f;
            int limit = 10;
            while (fn_800B396C(iff, "HDR", 0) && self->numDetails < 10 && self->numDetails < limit) {
                x_printf__FPCce("*********************\nLOADING LOD %i\n********************* \n", self->numDetails);
                readF32_pointer(iff, &self->details[self->numDetails].size, 1);
                fn_800B402C(iff, &limit, 1);
                if (self->details[self->numDetails].size < last) break;
                last = self->details[self->numDetails].size;
                exitChunk__3IffFv(iff);
                if (seekNextForm__3IffFPCci(iff, "NODE", 0)) {
                    self->details[self->numDetails].node = new MeshNode;
                    fn_801F9264(self, iff, self->details[self->numDetails].node);
                    exitForm__3IffPointer(iff);
                }
                self->numDetails++;
            }
            exitForm__3IffPointer(iff);
        } else {
            self->numDetails = 0;
        }
    }
    fn_801FA658(self, self->root, argument3);
}

void fn_801F9B74(BucketRenderer* self) {
    MeshBucket* bucket = self->bucket;
    if (bucket->hidden >= 0) {
        int isShortPosition = bucket->lod->isShortPosition;
        int isShortTexture = bucket->lod->isShortTexture;
        int isShortTexture2 = bucket->lod->isShortTexture2;
        int format = 1;
        if (isShortPosition) format |= 8;
        if (isShortTexture) format |= 16;
        if (isShortTexture2) format |= 32;
        if (format != MATERIALS->vertexFormat) {
            MATERIALS->vertexFormat = format;
            fn_800297F8();
            fn_80028DE8(9, 3);
            fn_80028DE8(10, 3);
            fn_80028DE8(11, 3);
            fn_80028DE8(13, 3);
            fn_80028DE8(14, 3);
            if (isShortPosition) fn_80029844(6, 9, 1, 3, 9);
            else fn_80029844(6, 9, 1, 4, 0);
            fn_80029844(6, 10, 0, 1, 0);
            fn_80029844(6, 11, 1, 5, 0);
            if (isShortTexture) fn_80029844(6, 13, 1, 3, 9);
            else fn_80029844(6, 13, 1, 4, 0);
            if (isShortTexture2) fn_80029844(6, 14, 1, 3, 9);
            else fn_80029844(6, 14, 1, 4, 0);
        }
        if (isShortPosition) fn_8002A200(9, bucket->lod->positions, 6);
        else fn_8002A200(9, bucket->lod->positions, 12);
        fn_8002A200(10, bucket->lod->normals, 3);
        fn_8002A200(11, bucket->lod->colors, 4);
        if (isShortTexture) fn_8002A200(13, bucket->lod->textures, 4);
        else fn_8002A200(13, bucket->lod->textures, 8);
        if (isShortTexture2) fn_8002A200(14, bucket->lod->textures2, 4);
        else fn_8002A200(14, bucket->lod->textures2, 8);
        if (bucket->strips) fn_8021922C(bucket->strips, bucket->stripLength);
        if (bucket->triangles) fn_8021922C(bucket->triangles, bucket->triangleLength);
    }
}

void fn_801F9E04(StaticMeshResource* self, MeshBucket* bucket, const WorldMatrix&, float alpha, const AnimTimers* timers, int isShadowed) {
    if (bucket && bucket->hidden >= 0) {
        int material = self->MaterialAt(bucket->materialIndex);
        int index = bucket->materialIndex;
        void* timer = 0;
        if (index < timers->Count() && index >= 0) timer = timers->At(index);
        int flags = GetFadeFlags();
        if ((_g_Game->renderFlags & 0x50000) == 0x50000) {
            if ((_g_Game->renderFlags & 0x50000000) == 0x50000000) flags |= 32;
        }
        if (sym_CMesh_GetShadowType(self->mesh) && isShadowed) flags |= 8;
        if (self->mesh->material >= 0)
            fn_80073B48(MATERIALS, &bucket->field36, self->mesh->material);
        else
            fn_80073B48(MATERIALS, &bucket->field36, material);
        MATERIALS->SetDeferredLight(&self->mesh->field96, 0, 0, 0);
        MATERIALS->client->alpha = alpha;
        MATERIALS->SetDeferredState(flags, 0, FOG->isActive != 0, MATERIALS->unknown12568);
        MATERIALS->client->timer = timer;
        MATERIALS->client->time = _g_Game->time;
        void* mesh = self->mesh;
        MATERIALS->client->mesh = mesh;
        MATERIALS->SetDeferredMatrix(self->matrix, 2);
        fn_80073C78(MATERIALS);
    }
}

void fn_801F9FFC(StaticMeshResource* self, MeshNode* node, const WorldMatrix& world, float alpha, const AnimTimers* timers) {
    view* active = ENG_GetActiveView__Fv();
    Vector3 low(node->low.x, node->low.y, node->low.z);
    Vector3 high(node->high.x, node->high.y, node->high.z);
    fn_802088D4(world, low, high);
    if (IsBoxVisible(active, low, high)) {
        int isShadowed = fn_80010FAC(MATERIALS->shadowView + 16, low, high);
        for (unsigned int i = 0; i < node->numBuckets; i++) {
            fn_801F9E04(self, &node->buckets[i], world, alpha, timers, isShadowed);
        }
        for (unsigned int i = 0; i < node->numSubsets; i++) {
            RenderSubset(self, &node->subsets[i]);
        }
        for (unsigned int i = 0; i < 8; i++) {
            if (node->children[i]) fn_801F9FFC(self, node->children[i], world, alpha, timers);
        }
    }
}

void fn_801FA1DC(StaticMeshResource* self, const WorldMatrix& world, const AnimTimers* timers, float alpha) {
    self->matrix = fn_800750FC(MATERIALS, 2);
    WorldMatrix* matrices = &MATERIALS->matrices[self->matrix];
    matrices[0] = world;
    fn_801FF7B8(MATERIALS, world, matrices[1]);
    self->shadow = fn_800F3FD4(lbl_8030A0B4, world);
    float angle;
    GetXFOV__C4viewRf(ENG_GetActiveView__Fv(), angle);
    float size = self->sizeScale * x_tan__Ff(angle * 0.5f);
    if (self->numDetails && self->details[0].size < size) {
        int i = 0;
        while (i + 2 <= self->numDetails && self->details[i + 1].size < size) i++;
        fn_801F9FFC(self, self->details[i].node, world, alpha, timers);
    } else {
        fn_801F9FFC(self, self->root, world, alpha, timers);
    }
}

void fn_801FA388(void* self, MeshNode* node, int isHidden, int count, const int* materials) {
    int hasChildren = 0;
    for (int i = 0; i < 8; i++) {
        if (node->children[i]) {
            fn_801FA388(self, node->children[i], isHidden, count, materials);
            hasChildren = 1;
        }
    }
    if (!hasChildren) {
        MeshBucket* buckets = node->buckets;
        for (int i = 0; i < node->numBuckets; i++) {
            for (int j = 0; j < count; j++) {
                if (buckets[i].material == materials[j]) {
                    buckets[i].hidden += isHidden ? 1 : -1;
                    break;
                }
            }
        }
        MeshSubset* subsets = node->subsets;
        for (int i = 0; i < node->numSubsets; i++) {
            for (int j = 0; j < count; j++) {
                if (subsets[i].material == materials[j]) {
                    subsets[i].hidden += isHidden ? 1 : -1;
                    break;
                }
            }
        }
    }
}

void fn_801FA4E4(MeshBucket* self) {
    self->materialIndex = -1;
    self->stripLength = -1;
    self->triangleLength = -1;
    self->strips = 0;
    self->triangles = 0;
    self->field32 = 0;
    self->centers = 0;
    self->field24 = 0;
    self->numCenters = 0;
    self->material = -1;
    self->hidden = 0;
}

void fn_801FA51C(MeshSubset* self) {
    self->numTriangles = 0;
    self->triangles = 0;
    self->materialIndex = -1;
    self->material = -1;
    self->hidden = 0;
}

void fn_801FA53C(MeshNode* self) {
    x_memset__FPvii(self->children, 0, sizeof(self->children));
    x_memset__FPvii(&self->low, 0, sizeof(self->low) + sizeof(self->high));
    x_memset__FPvii(&self->sphere, 0, sizeof(self->sphere));
    self->numBuckets = 0;
    self->buckets = 0;
    self->subsets = 0;
    self->numSubsets = 0;
}

int fn_801FA5A4(Argument0_fn_801FA5A4* argument0) {
    sym_CMeshResource___ct(argument0);
    argument0->field76 = reinterpret_cast<int>(&lbl_802D1D58);
    fn_801FA638(reinterpret_cast<Argument0_fn_801FA638*>(argument0));
    return reinterpret_cast<int>(argument0);
}

void fn_801FA5E8(Argument0_fn_801FA5E8* argument0, int argument1) {
    argument0->field76 = reinterpret_cast<int>(&lbl_802D1D58);
    fn_801F86B4(argument0);
    fn_801FA638(reinterpret_cast<Argument0_fn_801FA638*>(argument0));
    fn_800FBBE4(argument0, argument1);
}

void fn_801FA638(Argument0_fn_801FA638* argument0) {
    argument0->field104 = 0;
    argument0->field188 = 0;
    argument0->field100 = 0;
    argument0->field84 = 0;
    argument0->field88 = -1;
}

void fn_801FA658(StaticMeshResource* self, MeshNode* node, int value) {
    if (node) {
        int hasChildren = 0;
        for (int i = 0; i < 8; i++) {
            if (node->children[i]) {
                fn_801FA658(self, node->children[i], value);
                hasChildren = 1;
            }
        }
        if (!hasChildren) {
            for (int i = 0; i < node->numBuckets; i++) {
                node->buckets[i].field36 = self->field196;
                node->buckets[i].field40 = &node->buckets[i];
                node->buckets[i].field44 = 0;
            }
        }
    }
}

void fn_801FA71C(StaticMeshResource* self, MeshNode* node) {
    if (node) {
        for (int i = 0; i < 8; i++) {
            if (node->children[i]) fn_801FA71C(self, node->children[i]);
        }
    }
}

int fn_801FA774(StaticMesh* self, int index) {
    StaticMeshResource* resource = self->resource;
    return index < 0 ? -1 : resource->materials.At(index).id;
}

int fn_801FA79C(Argument0_fn_801FA79C* argument0) {
    return reinterpret_cast<Argument0_fn_801FA79C_92*>(argument0->field92)->field16.DoArgument0_fn_801FA79C_92In160();
}

int fn_801FA7B8(Argument0_fn_801FA7B8* argument0, Argument0_fn_801F7B18* argument1) {
    fn_8020D410(argument0, argument1);
    argument0->field88 = reinterpret_cast<int>(&lbl_802D1BD0);
    fn_801FA84C(argument0);
    return reinterpret_cast<int>(argument0);
}

void fn_801FA7FC(Argument0_fn_801FA7FC* argument0, int argument1) {
    argument0->field88 = reinterpret_cast<int>(&lbl_802D1BD0);
    fn_801FA850();
    fn_801FA84C(argument0);
    fn_800FB4DC(argument0, argument1);
}

void fn_801FA84C(void* argument0) {
}

void fn_801FA850() {
}

void fn_801FA854(StaticMesh* self, int argument1, float argument2) {
    if (self->resource && reinterpret_cast<RenderFlags*>(&lbl_8030AA38)->isMeshEnabled) {
        fn_801FEF00(reinterpret_cast<Enemy*>(_g_pMaterialManager), reinterpret_cast<Local8_fn_80200B18*>(self->field96), argument1, self->resource->field196);
        if (self->resource) {
            self->resource->mesh = self;
            self->resource->Slot3(argument1, argument2, self->field68);
        }
    }
}

void fn_801FA8F8(Argument0_fn_801FA8F8* argument0, int argument1, int argument2) {
    fn_801FA940(reinterpret_cast<Argument0_fn_801FA940*>(argument0->field92), argument1, argument2);
}

void fn_801FA91C(Argument0_fn_801FA91C* argument0, int argument1, int argument2) {
    fn_801FA970(reinterpret_cast<Argument0_fn_801FA970*>(argument0->field92), argument1, argument2);
}

void fn_801FA940(Argument0_fn_801FA940* argument0, int argument1, int argument2) {
    fn_801FA388(argument0, reinterpret_cast<MeshNode*>(argument0->field100), 1, argument1, reinterpret_cast<const int*>(argument2));
}

void fn_801FA970(Argument0_fn_801FA970* argument0, int argument1, int argument2) {
    fn_801FA388(argument0, reinterpret_cast<MeshNode*>(argument0->field100), 0, argument1, reinterpret_cast<const int*>(argument2));
}

void fn_801FA9A0() {
    WorldMatrix viewMatrix, m;
    float out[12];
    GetW2VMatrix__4viewFR7matrix4(ENG_GetActiveView__Fv(), viewMatrix);
    m = viewMatrix;
    MakeViewRotation(out, m);
    fn_8002F03C(out, 18);
    fn_8002F0B8(18);
}

void fn_801FAAC8(RibbonBatches* self) {
    fn_800297F8();
    fn_80028DE8(9, 1);
    fn_80028DE8(11, 1);
    fn_80028DE8(13, 1);
    fn_80029844(7, 9, 1, 4, 0);
    fn_80029844(7, 11, 1, 3, 0);
    fn_80029844(7, 13, 1, 1, 6);
    Color saved = FOG->color;
    FOG->SetColor(Color(0, 0, 0, 0));
    fn_8002AED4(0);
    fn_8002EB50(1, 3, 0);
    fn_801FA9A0();
    fn_80011F2C(0x5333335);
    lbl_8031ED70 = 0;
    for (unsigned int i = 0; i < self->count; i++) {
        fn_801FAFF0(&self->entries.At(i));
        lbl_8031ED70 = self->entries.At(i).source;
    }
    FOG->SetColor(saved);
    fn_80011F2C(0x5335335);
    fn_8002E9CC(1, 4, 5, 0);
}

int fn_801FAC5C(RibbonBatch* self) {
    switch (self->source->settings->kind) {
        case 2:
            break;
        case 0:
        case 1:
        if (self->source->material == -1) {
            x_std::string path;
            x_std::string base(self->source->settings->texture);
            path.format("%s%03d%s", base.Left(base.length() - 4).c_str(), self->source->frame + 1, base.Right(4).c_str());
            int index = sym_CLoadParticle_FindTexSetNumList(self->source->owner->textures, path);
            if (index >= 0) self->source->material = self->source->owner->textures->At(index);
        }
        if (self->source->material != -1) {
            MATERIALS->ActivateMaterial(self->source->material, 0, 0, 0.0f);
        }
    }
    return 1;
}

void fn_801FAE14(RibbonBatch* self) {
    fn_8002AED4(0);
    switch (self->source->settings->blend) {
        case 0:
            fn_8002E9CC(1, 4, 5, 0);
            break;
        case 1:
            fn_8002E9CC(1, 4, 1, 0);
            break;
        case 2:
            fn_8002E9CC(3, 4, 5, 0);
            break;
    }
    fn_8002AC4C(152, 7, self->count * 2);
    for (unsigned int i = 0; i < self->count; i++) {
        const RibbonVertex& vertex = self->vertices[i];
        unsigned int color0 = vertex.color0;
        unsigned int color1 = vertex.color1;
        WritePosition(vertex.position0.x, vertex.position0.y, vertex.position0.z);
        WriteColor(PackColor(color0));
        WriteTexCoord(static_cast<int>(vertex.u0 * 64.0f), static_cast<int>(vertex.v * 64.0f));
        WritePosition(vertex.position1.x, vertex.position1.y, vertex.position1.z);
        WriteColor(PackColor(color1));
        WriteTexCoord(static_cast<int>(vertex.u1 * 64.0f), static_cast<int>(vertex.v * 64.0f));
    }
}

void fn_801FAFF0(RibbonBatch* self) {
    if (lbl_8031ED70 != self->source) {
        fn_801FB040();
    }
    fn_801FB044(self);
    lbl_8031ED70 = self->source;
}

void fn_801FB040() {
}

void fn_801FB044(RibbonBatch* self) {
    if (fn_801FAC5C(self) != 0) {
        fn_801FAE14(self);
    }
}

void fn_801FB080(WaterResource* self) {
    float stepU = lbl_8028A100 / (self->width - 1);
    float stepV = lbl_8028A100 / (self->height - 1);
    x_printf__FPCce("watersize = %3.2f x %3.2f\n", stepU, stepV);
    self->current = self->vertices = new WaterVertex[289];
    int i = 0;
    for (float v = 0.0f; v <= 1.0f; v += 0.0625f) {
        for (float u = 0.0f; u <= 1.0f; u += 0.0625f) {
            WaterVertex* vertex = &self->vertices[i++];
            vertex->left = u * stepU;
            vertex->u = u;
            vertex->height = 0.0f;
            vertex->top = v * stepV;
            vertex->x = 0.0f;
            vertex->y = 1.0f;
            vertex->z = 0.0f;
            vertex->r = 255;
            vertex->g = 128;
            vertex->b = 0;
            vertex->a = 200;
            vertex->v = v;
        }
    }
}

int fn_801FB1E8(WaterResource* self, unsigned int* index, WaterHit* hit, const Vector3& start, const Vector3& direction, float radius) {
    float stepX = lbl_8028A100 / (self->width - 1);
    float stepZ = lbl_8028A100 / (self->height - 1);
    float step = stepX <= stepZ ? stepX : stepZ;
    float reach = step * 0.707f;
    float square = radius * radius;
    int first, last;
    if (direction.z > 0.0f) {
        first = static_cast<int>((start.z + lbl_8028A104 - stepZ) * self->height);
        last = static_cast<int>((start.z + direction.z + lbl_8028A104 + stepZ) * self->height);
    } else {
        first = static_cast<int>((start.z + direction.z + lbl_8028A104 - stepZ) * self->height);
        last = static_cast<int>((start.z + lbl_8028A104 + stepZ) * self->height);
    }
    if (first < 0) first = 0;
    if (last > self->height - 1) last = self->height - 1;
    for (int row = first; row < last; row++) {
        for (unsigned int i = self->rows[row]; i < self->rows[row + 1]; i++) {
            Vector3 point(self->cells[i].x, 0.0f, self->cells[i].z);
            float time;
            if (LineDistance(point, start, direction, &time) <= square + reach) {
                hit->time = time;
                hit->SetPoint(start + direction * time);
                Vector3& normal = hit->normal;
                normal.x = 0.0f;
                normal.y = 1.0f;
                normal.z = 0.0f;
                *index = i;
                return 1;
            }
        }
    }
    return 0;
}

int fn_801FB5A4(WaterResource* self, Vector3* point) {
    float stepX = lbl_8028A100 / (self->width - 1);
    float stepZ = lbl_8028A100 / (self->height - 1);
    int row = static_cast<int>((point->z + lbl_8028A104 - stepZ) * self->height);
    for (unsigned int i = self->rows[row]; i < self->rows[row + 1]; i++) {
        float x = point->x - self->cells[i].x;
        float z = point->z - self->cells[i].z;
        if (x >= 0.0f && x < stepX && z >= 0.0f && z < stepZ) {
            int column = static_cast<int>(x / stepX * 17.0f) & 15;
            int line = static_cast<int>(z / stepZ * 17.0f) & 15;
            point->y = lbl_8028A108[self->phases[line * 16 + column]] * self->scale;
            return 1;
        }
    }
    return 0;
}

void fn_801FB750(WaterRenderer* self) {
    if (reinterpret_cast<RenderFlags*>(&lbl_8030AA38)->isWaterEnabled) {
        int format = 4;
        WaterVertex* vertices = self->vertices;
        if (format != MATERIALS->vertexFormat) {
            MATERIALS->vertexFormat = format;
            fn_800297F8();
            fn_80028DE8(9, 1);
            fn_80028DE8(10, 1);
            fn_80028DE8(13, 3);
            fn_80029844(5, 9, 1, 4, 0);
            fn_80029844(5, 10, 0, 1, 6);
            fn_80029844(5, 13, 1, 4, 0);
        }
        fn_8002A200(13, &vertices->u, 36);
        fn_8002AC4C(128, 5, 1024);
        for (unsigned int y = 0; y < 16; y++) {
            unsigned int index = y * 17;
            for (unsigned int x = 0; x < 16; x++) {
                WriteWaterVertex(vertices, index);
                WriteWaterVertex(vertices, index + 17);
                WriteWaterVertex(vertices, index + 18);
                WriteWaterVertex(vertices, index + 1);
                index++;
            }
        }
    }
}

void fn_801FBA90(WaterResource* self, const WorldMatrix& world, const AnimTimers* timers, float alpha) {
    void* timer = 0;
    if (timers && timers->last > timers->first) timer = timers->first[0];
    const void* renderer = self->Renderer();
    for (unsigned int i = 0; i < self->renderCount; i++) {
        int index = fn_800750FC(MATERIALS, 1);
        WorldMatrix& matrix = MATERIALS->matrices[index];
        matrix = world;
        matrix.Translate(self->cells[i]);
        fn_80073B48(MATERIALS, renderer, self->material);
        MATERIALS->SetDeferredLight(&self->mesh->field96, 0, 0, 0);
        MATERIALS->client->alpha = alpha;
        MATERIALS->client->timer = timer;
        MATERIALS->SetDeferredState(4, 0, 1, 0);
        MATERIALS->client->matrix = index;
        MATERIALS->client->matrixCount = 1;
        MATERIALS->client->unknown20 = 0;
        void* mesh = self->mesh;
        MATERIALS->client->mesh = mesh;
        fn_80073C78(MATERIALS);
    }
}

int fn_801FBD2C(void* memory) {
    WaterMesh* self = static_cast<WaterMesh*>(memory);
    fn_8020E47C(self);
    self->table = &lbl_802D1D80;
    self->resource = fn_801FBE7C(static_cast<WaterResource*>(operator new(336)), self);
    self->resource->references++;
    return reinterpret_cast<int>(self);
}

void fn_801FBD8C(Argument0_fn_801FBD8C* argument0, int argument1) {
    argument0->field88 = reinterpret_cast<int>(&lbl_802D1D80);
    fn_8020E4C0(argument0, argument1);
}

void fn_801FBDBC(WaterMesh* self, int argument1, int argument2) {
    self->resource = fn_801FBE14(static_cast<WaterResource*>(operator new(336)), argument1, self, argument2);
    self->resource->references++;
}

WaterResource* fn_801FBE14(WaterResource* self, int argument1, void* mesh, int argument3) {
    fn_8020E7C0(self, argument1, mesh, argument3);
    *reinterpret_cast<void**>(reinterpret_cast<char*>(self) + 312) = &lbl_802D1F38;
    self->flags = 0x100001;
    self->current = self->vertices;
    fn_801FBF48(self, argument1, argument3);
    return self;
}

WaterResource* fn_801FBE7C(WaterResource* self, void* mesh) {
    fn_8020E830(self, mesh);
    *reinterpret_cast<void**>(reinterpret_cast<char*>(self) + 312) = &lbl_802D1F38;
    self->flags = 0x100001;
    self->current = self->vertices;
    return self;
}

void fn_801FBECC(WaterResource* self, int flags) {
    *reinterpret_cast<void**>(reinterpret_cast<char*>(self) + 312) = &lbl_802D1F38;
    if (self->vertices) __builtin_vec_delete(self->vertices);
    self->vertices = 0;
    fn_8020E8A0(self, flags);
}

void fn_801FBF28(int argument0) {
    fn_8020E984(argument0);
}

void fn_801FBF48(WaterResource*, int, int) {
}

void fn_801FBF4C(WaterResource* self, const FloatVector* source) {
    for (int i = 0; i < 289; i++) {
        self->vertices[i].height = source->w * self->scale;
        self->vertices[i].x = source->x;
        self->vertices[i].y = source->y;
        self->vertices[i].z = source->z;
        source++;
    }
}

void fn_801FBFB0() {
}

int fn_801FBFB4(int argument0) {
    return argument0 + 320;
}

void fn_801FBFBC(WaterMesh* self, int argument1, float argument2) {
    fn_801FEF00(reinterpret_cast<Enemy*>(_g_pMaterialManager), reinterpret_cast<Local8_fn_80200B18*>(self->field96), argument1, 0x100001);
    self->resource->mesh = self;
    self->resource->Slot5(argument1, argument2, self->field68);
}

void fn_801FC040(const char* format, ...) {
    char text[4096];
    PlatformVaList arguments;
    platform_va_start(arguments, format);
    fn_8003C0AC(text, format, arguments);
    platform_va_end(arguments);
    fn_80219344("%s", text);
    fn_800325F4(text);
}

void Fatal__FPCce(const char* format, ...) {
    char text[4096];
    PlatformVaList arguments;
    platform_va_start(arguments, format);
    fn_8003C0AC(text, format, arguments);
    platform_va_end(arguments);
    fn_80219344("FATAL: %s\n", text);
    fn_800325F4("FATAL : ");
    fn_800325F4(text);
    fn_800325F4("\n");
    fn_80032674("C:/Projects/NewTech/Shared/System/GC/first.cpp", 61, "HALTED");
}

void fn_801FC1FC(AnimatedTexture* self, int stage, float time, const TextureTimer* timer, int isBlended) {
    int flags = 0;
    lbl_802A7E6C = isBlended;
    if (self->bitmapCount) {
        float fraction = 1.0f;
        float position = 0.0f;
        int frame = 0;
        int next = 0;
        float nextPosition = 0.0f;
        if (self->bitmapCount > 1) {
            if (timer) {
                flags = timer->flags;
                position = fn_800F9D24(timer, time);
                if (isBlended) nextPosition = fn_800FA2F0(timer, time);
                fraction = self->bitmapCount * nextPosition;
                fraction -= static_cast<float>(fn_801363D8(fraction));
            } else if (self->timer) {
                flags = self->timer->flags;
                position = fn_800F9D24(self->timer, time);
                if (isBlended) nextPosition = fn_800FA2F0(self->timer, time);
                fraction = self->bitmapCount * nextPosition;
                fraction -= static_cast<float>(fn_801363D8(fraction));
            }
            frame = static_cast<int>(self->bitmapCount * position);
            next = static_cast<int>(self->bitmapCount * nextPosition);
            if (frame > self->bitmapCount - 1) frame = self->bitmapCount - 1;
            if (next > self->bitmapCount - 1) next = self->bitmapCount - 1;
        } else {
            isBlended = 0;
        }
        if (isBlended) {
            int first, second;
            if (flags & 4) {
                if ((flags & 1) && position > nextPosition) {
                    first = frame;
                    second = next;
                } else if (nextPosition > position) {
                    first = next;
                    second = frame;
                } else {
                    first = frame;
                    second = next;
                }
            } else if (flags & 1) {
                first = next;
                second = frame;
            } else {
                first = frame;
                second = next;
            }
            if (first > self->bitmapCount || first < 0) fn_8000D220(fn_80074678(self, 0), stage);
            else fn_8000D220(fn_80074678(self, first), stage);
            if (second > self->bitmapCount || second < 0) fn_8000D220(fn_80074678(self, 0), stage);
            else fn_8000D220(fn_80074678(self, second), stage + 1);
            lbl_802A7E68 = fraction;
        } else {
            if (frame > self->bitmapCount || frame < 0) fn_8000D220(fn_80074678(self, 0), stage);
            else fn_8000D220(fn_80074678(self, frame), stage);
        }
    }
}

void fn_801FC4FC(int stage, int mode, int isDetailed, int, int isAdded, int isModulated, int isAlphaFixed, float opacity, int isChained, int isAlphaKept) {
    if (mode == 7) opacity = *reinterpret_cast<const float*>(reinterpret_cast<const char*>(&lbl_8030AA38) + 88);
    lbl_802A7E74[stage] = mode;
    int previous = 3;
    if (isChained && stage != 0 && lbl_802A7E74[stage - 1] == 12) previous = 2;
    if (ENG_GetAlphaBlendEnable() == 1) return;
    int color = 10;
    int alpha = 5;
    if (mode != 20 && mode != 21 && static_cast<unsigned int>(stage) <= 10) {
        fn_80013FC4(stage, opacity);
        fn_800147E4(stage, stage);
        if (!isChained && opacity < 1.0f) fn_80014860(stage, stage);
        else fn_80014860(stage, 17);
    }
    if (stage != 0) {
        color = 0;
        alpha = 0;
    }
    switch (mode) {
        case 20:
            fn_80014860(stage, 13);
            fn_8002DE88(stage, 15, 15, 12, 0);
            fn_8002DF08(stage, 7, 6, 0, 7);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 21:
            fn_80014860(stage, 14);
            fn_8002DE88(stage, 15, 15, 12, 0);
            fn_8002DF08(stage, 7, 6, 0, 7);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 9:
            alpha = 5;
            if (opacity < 1.0f) alpha = 6;
            if (isDetailed) {
                fn_8002DE88(stage, 15, 8, 4, isAdded ? 0 : 15);
                if (isModulated) {
                    fn_8002DF08(stage, 7, 6, 6, isAdded ? 0 : 7);
                } else {
                    fn_8002DF08(stage, 7, 4, isAlphaFixed ? 6 : (isAlphaKept ? 6 : alpha), isAdded ? 0 : 7);
                }
            } else {
                fn_8002DE88(stage, 15, 8, 10, isAdded ? 0 : 15);
                fn_8002DF08(stage, 7, isModulated ? 6 : 4, isAlphaFixed ? 6 : (isAlphaKept ? 6 : alpha), isAdded ? 0 : 7);
            }
            if (isDetailed) {
                fn_8002DF8C(stage, 0, 0, 1, 1, 0);
            } else {
                fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            }
            fn_8002E04C(stage, 0, 0, 0, 1, isAlphaFixed ? 1 : 0);
            break;
        case 10:
            if (isDetailed) {
                fn_8002DE88(stage, 15, 8, 12, 15);
                fn_8002DF08(stage, 7, isModulated ? 6 : 4, isAlphaKept ? 6 : 5, 7);
            } else {
                fn_8002DE88(stage, 15, 8, 12, 15);
                fn_8002DF08(stage, 7, isModulated ? 6 : 4, isAlphaKept ? 6 : 5, 7);
            }
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, isAlphaFixed ? 1 : 0);
            break;
        case 11:
            fn_8002DE88(stage, 8, 0, isChained ? previous : 11, 15);
            fn_8002DF08(stage, 7, isAlphaKept ? 6 : 5, isAlphaKept ? 6 : 0, 7);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, isAlphaFixed ? 1 : 0);
            break;
        case 12:
            fn_8002DE88(stage, 15, 14, 8, 15);
            fn_8002DF08(stage, 7, 6, 4, 7);
            fn_8002DF8C(stage, 0, 0, 0, 1, 1);
            fn_8002E04C(stage, 0, 0, 0, 1, 1);
            break;
        case 13:
            fn_8002DE88(stage, 15, previous, 8, 0);
            fn_8002DF08(stage, 7, 7, 7, alpha);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 14:
            fn_8002DE88(stage, 15, isChained ? previous : 14, 8, 0);
            fn_8002DF08(stage, 7, 7, 7, isChained ? 5 : alpha);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 15:
            {
                int source = isChained ? 5 : 0;
                fn_8002DE88(stage, 15, 8, 0, 15);
                fn_8002DF08(stage, 7, 4, source, 7);
                fn_8002DF8C(stage, 0, 0, 0, 1, 0);
                fn_8002E04C(stage, 0, 0, 0, 1, 0);
            }
            break;
        case 1:
            if (stage == 0) {
                fn_8002DE88(stage, 15, 13, 8, 15);
                fn_8002DF08(stage, 7, 4, 5, 7);
            } else {
                fn_8002DE88(stage, 15, isChained ? previous : 14, 8, 0);
                fn_8002DF08(stage, 7, 6, isChained ? 6 : 4, alpha);
            }
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 16:
            fn_8002DE88(stage, 15, 0, 4, 15);
            fn_8002DF08(stage, 7, 7, 7, 0);
            fn_8002DF8C(stage, 0, 0, 1, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 17:
            fn_8002DE88(stage, 15, 0, 10, 15);
            fn_8002DF08(stage, 7, 7, 7, 6);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 6:
            fn_8002DE88(stage, 15, 12, 13, 10);
            fn_8002DF08(stage, 7, 6, 6, 7);
            fn_8002DF8C(stage, 1, 0, 1, 0, 2);
            fn_8002E04C(stage, 0, 0, 0, 1, 2);
            break;
        case 7:
            if (lbl_802A7E64) {
                fn_8002DE88(1, 8, 12, 14, 4);
                fn_8002DF08(1, 7, 6, 6, 7);
                fn_8002DF8C(1, 0, 0, 0, 1, 2);
                fn_8002E04C(1, 0, 0, 0, 1, 0);
            } else {
                fn_8002DE88(stage, 15, 8, 10, 15);
                fn_8002DF08(stage, 7, 6, 6, 7);
                fn_8002DF8C(stage, 0, 0, 0, 1, 2);
                fn_8002E04C(stage, 0, 0, 0, 1, 0);
            }
            break;
        case 8:
            if (lbl_802A7E64) {
                fn_8002DE88(stage, 8, 15, 7, 4);
                fn_8002DF08(stage, 7, 6, 6, 7);
                fn_8002DF8C(stage, 0, 0, 0, 1, 2);
                fn_8002E04C(stage, 0, 0, 0, 1, 0);
            } else {
                fn_8002DE88(stage, 15, 8, 10, 15);
                fn_8002DF08(stage, 7, 6, 6, 7);
                fn_8002DF8C(stage, 0, 0, 0, 1, 2);
                fn_8002E04C(stage, 0, 0, 0, 1, 0);
            }
            break;
        case 0:
            fn_8002DE88(stage, 15, 0, 8, 15);
            fn_8002DF08(stage, 7, 4, alpha, 7);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 2:
            fn_8002DE88(stage, color, 8, 9, 15);
            fn_8002DF08(stage, 7, 7, 7, alpha);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 3:
            fn_8002DE88(stage, color, 12, 8, 15);
            fn_8002DF08(stage, 7, 4, alpha, 7);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 4:
            fn_8002DE88(stage, 15, 15, 15, 8);
            fn_8002DF08(stage, 7, 7, 7, 4);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 5:
            fn_8002DE88(stage, 15, 15, 15, color);
            fn_8002DF08(stage, 7, 7, 7, alpha);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 18:
            fn_800147E4(stage, 12);
            fn_8002DE88(stage, 15, 14, 8, 15);
            fn_8002DF08(stage, 7, 6, 4, 7);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 19:
            fn_800147E4(stage, 12);
            fn_8002DE88(stage, 8, 14, 15, 0);
            fn_8002DF08(stage, 7, 4, 6, 0);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
        case 22:
            fn_8002DE88(stage, 15, 15, 15, 15);
            fn_8002DF08(stage, 7, 5, 4, 7);
            fn_8002DF8C(stage, 0, 0, 0, 1, 3);
            fn_8002E04C(stage, 0, 0, 0, 1, 3);
            break;
        case 23:
            fn_8002DE88(stage, 0, 15, 7, 15);
            fn_8002DF08(stage, 7, 7, 7, 0);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 3);
            break;
        case 24:
            fn_8002DE88(stage, 15, 10, 8, 15);
            fn_8002DF08(stage, 7, 4, 5, 7);
            fn_8002DF8C(stage, 0, 0, 0, 1, 0);
            fn_8002E04C(stage, 0, 0, 0, 1, 0);
            break;
    }
}

void fn_801FD0C8(RenderStage* self, int, int mode, float, float opacity) {
    int lastMap = 0;
    int numTev = 0;
    int hasDetail = 0;
    int count = 0;
    int numColors = 0;
    int numPasses = 0;
    int order[16] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
    int i;
    float identity[3][4];
    fn_8002FE50(identity);
    if (lbl_802A7E70 == 1) {
        fn_8002DB48(0);
        fn_8002DB1C(0);
        lbl_802A7E70 = 0;
    }
    for (i = 0; i < self->stageCount; i++) {
        TextureStage& stage = self->stages[i];
        if (stage.uv.type) fn_800711DC(&stage.uv);
    }
    if (lbl_802A7E6C) {
        fn_80013FC4(12, lbl_802A7E68);
        if (!ENG_GetAlphaBlendEnable()) {
            fn_8002A29C(lbl_802A7F14[0], 0, 4, 60, 0, 125);
            fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[0], lbl_802A7EF4[0], 4);
        }
        fn_801FC4FC(lbl_802A7EB4[numTev], 18, 0, 0, 0, 0, 0, 1.0f, 0, 1);
        numTev++;
        if (!ENG_GetAlphaBlendEnable()) fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[0], lbl_802A7EF4[1], 4);
        fn_801FC4FC(lbl_802A7EB4[numTev], 19, 0, 0, 0, 0, 0, 1.0f, 0, 1);
        numTev++;
        lastMap = 1;
    } else {
        for (i = 0; i < self->stageCount; i++) {
            int operation = self->stages[i].operation;
            if (operation == 3) hasDetail = 1;
        }
        if (EFFECT_FLAG(0) && !self->isShadowed) {
            for (i = 0; i < self->stageCount; i++) {
                int operation = self->stages[i].operation;
                if (operation == 3 && self->stages[0].operation != 20) {
                    order[count] = i;
                    if (lbl_802A7E64) count++;
                    count++;
                    hasDetail = 1;
                }
            }
        }
        if (EFFECT_FLAG(5)) {
            for (i = 0; i < self->stageCount; i++) {
                switch (self->stages[i].operation) {
                    case 1:
                    case 2:
                        if (!(self->isShadowed && count > 0)) {
                            int isPaired = 0;
                            if (i > 0 && (self->stages[i - 1].operation == 4 || self->stages[i - 1].operation == 15)) isPaired = 1;
                            if (IsNewStage(order, count, i) && !isPaired) {
                                if (numColors == 2) count--;
                                order[count++] = i;
                                numColors++;
                            }
                        }
                        break;
                }
            }
        }
        if (EFFECT_FLAG(4)) {
            for (i = 0; i < self->stageCount; i++) {
                switch (self->stages[i].operation) {
                    case 4:
                    case 5:
                    case 15:
                        order[count++] = i;
                        if (i + 1 < self->stageCount) order[count++] = i + 1;
                        break;
                }
            }
        }
        if (EFFECT_FLAG(3)) {
            for (i = 0; i < self->stageCount; i++) {
                switch (self->stages[i].operation) {
                    case 20:
                    case 21:
                        if (IsNewStage(order, count, i) && numPasses <= 3 && numColors <= 3) {
                            order[count++] = i;
                            numPasses++;
                        }
                        break;
                }
            }
        }
        if (EFFECT_FLAG(2) && !self->isShadowed) {
            for (i = 0; i < self->stageCount; i++) {
                switch (self->stages[i].operation) {
                    case 6:
                    case 7:
                    case 19:
                        if (IsNewStage(order, count, i)) order[count++] = i;
                        break;
                }
            }
        }
        if (EFFECT_FLAG(1)) {
            for (i = 0; i < self->stageCount; i++) {
                switch (self->stages[i].operation) {
                    case 10:
                    case 11:
                        if (IsNewStage(order, count, i) && numPasses <= 3 && numColors <= 3) {
                            order[count++] = i;
                            numPasses++;
                        }
                        break;
                }
            }
        }
        for (i = 0; i < self->stageCount; i++) {
            switch (self->stages[i].operation) {
                case 0:
                    if (count == 0 && IsNewStage(order, count, i) && numPasses <= 3) {
                        order[count++] = i;
                        numPasses++;
                    }
                    break;
            }
        }
        if (!self->isShadowed && MATERIALS->hasShadow && MATERIALS->shadowView) {
            order[count++] = 1024;
            order[count++] = 1025;
        }
        int isMaskReady = 0;
        int isMasked = 0;
        int isPair = 0;
        int numTextures = 0;
        int wasPair = 0;
        int position = 0;
        while (position < count) {
            int index = order[position];
            int isLit = mode == 0;
            int filter = 4;
            TextureStage* stage = &self->stages[index];
            TextureStage* nextStage = stage;
            int next = order[position + 1];
            if (next < self->stageCount) nextStage = &self->stages[next];
            if (index < self->stageCount) {
                switch (stage->filter) {
                    case 0:
                        break;
                    case 1:
                        filter = 5;
                        break;
                }
            }
            if (isPair) {
                isPair = 0;
                wasPair = 1;
            } else if (wasPair) {
                wasPair = 0;
            }
            if (index == 1024) {
                index = self->stageCount;
                if (index > lastMap) lastMap = index;
                fn_8000D26C(0, 0, index);
                fn_8000D220(*reinterpret_cast<void**>(MATERIALS->shadowView + 456), index);
                fn_8000D26C(1, 1, index);
                if (!ENG_GetAlphaBlendEnable()) {
                    fn_8002A29C(lbl_802A7F14[index], 0, 0, lbl_802A7F34[9], 0, 125);
                    fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[index], lbl_802A7EF4[index], 5);
                }
                fn_801FC4FC(lbl_802A7EB4[numTev], 22, 0, 0, 0, 0, 0, 1.0f, 0, 1);
                numTev++;
                position++;
            } else if (index == 1025) {
                if (!ENG_GetAlphaBlendEnable()) fn_8002E50C(lbl_802A7EB4[numTev], 255, 255, 4);
                fn_801FC4FC(lbl_802A7EB4[numTev], 23, 0, 0, 0, 0, 0, 1.0f, 0, 1);
                numTev++;
                position++;
            } else {
                switch (self->stages[index].operation) {
                case 3:
                    if (index > lastMap) lastMap = index;
                    if (lbl_802A7E64) {
                        if (!ENG_GetAlphaBlendEnable()) {
                            fn_8002A29C(lbl_802A7F14[index], 1, filter, 60, 0, 125);
                            fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[index], lbl_802A7EF4[index], 4);
                        }
                        fn_801FC4FC(lbl_802A7EB4[numTev], 6, hasDetail, 0, 0, 0, 0, 1.0f, 0, 1);
                        numTev++;
                        position++;
                    }
                    if (!ENG_GetAlphaBlendEnable()) {
                        fn_8002A29C(lbl_802A7F14[index], 1, filter, 60, 0, 125);
                        fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[index], lbl_802A7EF4[index], 4);
                    }
                    fn_801FC4FC(lbl_802A7EB4[numTev], 7, hasDetail, 0, 0, 0, 0, 1.0f, 0, 1);
                    numTev++;
                    position++;
                    hasDetail = 1;
                    break;
                case 15:
                    if (count - position > 1 && self->stageCount > 1 &&
                        (self->stages[index + 1].operation == 1 ||
                            self->stages[index + 1].operation == 20 ||
                            self->stages[index + 1].operation == 6 ||
                            self->stages[index + 1].operation == 19 ||
                            self->stages[index + 1].operation == 10)) {
                        isPair = 1;
                        wasPair = 0;
                        isLit = 0;
                    } else {
                        isPair = 0;
                        wasPair = 0;
                        isLit = 1;
                    }
                case 1:
                case 2:
                    {
                        float alpha = stage->bias;
                        if (self->stages[index].operation == 15) alpha = nextStage->bias;
                        {
                            float scale[3][4];
                            float translation[3][4];
                            float matrix[3][4];
                            fn_80030078(scale, self->stages[index].scale.x, self->stages[index].scale.y, 0.0f);
                            fn_80030044(translation, self->stages[index].uv.value.x, self->stages[index].uv.value.y, 1.0f);
                            fn_8002FEB0(scale, translation, matrix);
                            if (!ENG_GetAlphaBlendEnable()) fn_8002F0F4(matrix, lbl_802A7F34[index], 1);
                        }
                        if (index > lastMap) lastMap = index;
                        if (!ENG_GetAlphaBlendEnable()) {
                            fn_8002A29C(lbl_802A7F14[index], 1, filter, lbl_802A7F34[index], 0, 125);
                            fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[index], lbl_802A7EF4[index], 4);
                        }
                        if (numTextures == 0) {
                            if (numColors > 1) {
                                fn_801FC4FC(lbl_802A7EB4[numTev], 10, hasDetail, 0, isMasked, isLit, isPair, alpha, wasPair, 1);
                            } else {
                                fn_801FC4FC(lbl_802A7EB4[numTev], 9, hasDetail, 0, isMasked, isLit, isPair, alpha, wasPair, mode == 2 ? 0 : 1);
                            }
                        } else if (numTextures == 1) {
                            fn_801FC4FC(lbl_802A7EB4[numTev], 11, hasDetail, 0, isMasked, isLit, isPair, 1.0f, wasPair, 1);
                        }
                        numTextures++;
                        numTev++;
                        position++;
                        if (isMasked) isMasked = 0;
                        break;
                    }
                case 20:
                case 21:
                    {
                        float scale[3][4];
                        float translation[3][4];
                        float matrix[3][4];
                        fn_80030078(scale, self->stages[index].scale.x, self->stages[index].scale.y, 0.0f);
                        fn_80030044(translation, self->stages[index].uv.value.x, self->stages[index].uv.value.y, 1.0f);
                        fn_8002FEB0(scale, translation, matrix);
                        if (!ENG_GetAlphaBlendEnable()) fn_8002F0F4(matrix, lbl_802A7F34[index], 1);
                    }
                    if (index > lastMap) lastMap = index;
                    if (!ENG_GetAlphaBlendEnable()) {
                        fn_8002A29C(lbl_802A7F14[index], 1, filter, lbl_802A7F34[index], 0, 125);
                        fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[index], lbl_802A7EF4[index], 4);
                    }
                    fn_801FC4FC(lbl_802A7EB4[numTev], 1, hasDetail, 1, isMasked, 0, 0, stage->bias, wasPair, 1);
                    numTev++;
                    position++;
                    if (isMasked) isMasked = 0;
                    break;
                case 10:
                case 11:
                    {
                        float scale[3][4];
                        float translation[3][4];
                        float matrix[3][4];
                        fn_80030078(scale, self->stages[index].scale.x, self->stages[index].scale.y, 0.0f);
                        fn_80030044(translation, self->stages[index].uv.value.x, self->stages[index].uv.value.y, 1.0f);
                        fn_8002FEB0(scale, translation, matrix);
                        if (!ENG_GetAlphaBlendEnable()) fn_8002F0F4(matrix, lbl_802A7F34[index], 1);
                    }
                    if (index > lastMap) lastMap = index;
                    if (!ENG_GetAlphaBlendEnable()) {
                        fn_8002A29C(lbl_802A7F14[index], 1, filter, lbl_802A7F34[index], 0, 125);
                        fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[index], lbl_802A7EF4[index], 4);
                    }
                    if (numTextures == 0) {
                        if (numColors > 1) {
                            fn_801FC4FC(lbl_802A7EB4[numTev], 10, hasDetail, 0, isMasked, 0, 0, 1.0f, 0, 1);
                        } else {
                            fn_801FC4FC(lbl_802A7EB4[numTev], 15, hasDetail, 0, isMasked, 0, 0, stage->bias, wasPair, 1);
                        }
                    } else {
                        fn_801FC4FC(lbl_802A7EB4[numTev], 15, hasDetail, 0, isMasked, 0, 0, stage->bias, wasPair, 1);
                    }
                    numTev++;
                    position++;
                    if (isMasked) isMasked = 0;
                    break;
                case 0:
                    {
                        float scale[3][4];
                        float translation[3][4];
                        float matrix[3][4];
                        fn_80030078(scale, self->stages[index].scale.x, self->stages[index].scale.y, 0.0f);
                        fn_80030044(translation, self->stages[index].uv.value.x, self->stages[index].uv.value.y, 1.0f);
                        fn_8002FEB0(scale, translation, matrix);
                        if (!ENG_GetAlphaBlendEnable()) fn_8002F0F4(matrix, lbl_802A7F34[index], 1);
                    }
                    if (index > lastMap) lastMap = index;
                    if (!ENG_GetAlphaBlendEnable()) {
                        fn_8002A29C(lbl_802A7F14[index], 1, filter, lbl_802A7F34[index], 0, 125);
                        fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[index], lbl_802A7EF4[index], 4);
                    }
                    fn_801FC4FC(lbl_802A7EB4[numTev], 24, hasDetail, 0, isMasked, 0, 0, 1.0f, 0, 1);
                    numTev++;
                    position++;
                    if (isMasked) isMasked = 0;
                    break;
                case 4:
                case 5:
                    {
                        float scale[3][4];
                        float translation[3][4];
                        float matrix[3][4];
                        fn_80030078(scale, self->stages[index].scale.x, self->stages[index].scale.y, 0.0f);
                        fn_80030044(translation, self->stages[index].uv.value.x, self->stages[index].uv.value.y, 1.0f);
                        fn_8002FEB0(scale, translation, matrix);
                        if (!ENG_GetAlphaBlendEnable()) fn_8002F0F4(matrix, lbl_802A7F34[index], 1);
                    }
                    if (index > lastMap) lastMap = index;
                    if (!ENG_GetAlphaBlendEnable()) {
                        fn_8002A29C(lbl_802A7F14[index], 1, filter, lbl_802A7F34[index], 0, 125);
                        fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[index], lbl_802A7EF4[index], 4);
                    }
                    isPair = 1;
                    fn_801FC4FC(lbl_802A7EB4[numTev], 12, hasDetail, 1, 0, 0, 0, nextStage->bias, 0, 1);
                    position++;
                    wasPair = 0;
                    numTev++;
                    isMaskReady = 1;
                    break;
                case 6:
                case 7:
                case 19:
                    {
                        WorldMatrix camera;
                        float normal[3][4];
                        GetCurrentCameraMatrix(MATERIALS->level, camera.m);
                        fn_8002FE7C(camera.m, normal);
                        if (!ENG_GetAlphaBlendEnable()) fn_8002F0F4(normal, lbl_802A7F34[index], 0);
                        float translation[3][4];
                        float scale[3][4];
                        float matrix[3][4];
                        fn_80030078(scale, 0.5f, -0.5f, 0.0f);
                        fn_80030044(translation, 0.5f, 0.5f, 1.0f);
                        fn_8002FEB0(translation, scale, matrix);
                        if (!ENG_GetAlphaBlendEnable()) fn_8002F0F4(matrix, lbl_802A7F5C[index], 0);
                        if (index > lastMap) lastMap = index;
                        if (!ENG_GetAlphaBlendEnable()) {
                            fn_8002A29C(lbl_802A7F14[index], 0, 1, lbl_802A7F34[index], 0, lbl_802A7F5C[index]);
                            fn_8002E50C(lbl_802A7EB4[numTev], lbl_802A7F14[index], lbl_802A7EF4[index], 4);
                        }
                        if (isMaskReady) {
                            fn_801FC4FC(lbl_802A7EB4[numTev], 13, hasDetail, 1, 0, 0, 0, stage->bias, 1, 1);
                        } else {
                            fn_801FC4FC(lbl_802A7EB4[numTev], 14, hasDetail, 0, 0, 0, 0, stage->bias, wasPair, 1);
                        }
                        numTev++;
                        position++;
                        if (isMaskReady) {
                            isMaskReady = 0;
                            isMasked = 1;
                        }
                        break;
                    }
                default:
                    position++;
                    break;
                }
            }
        }
        if (numTextures > 1) {
            if (hasDetail) {
                if (!ENG_GetAlphaBlendEnable()) fn_8002E50C(lbl_802A7EB4[numTev], 255, 255, 4);
                fn_801FC4FC(lbl_802A7EB4[numTev], 16, hasDetail, 0, 0, 0, 0, 1.0f, 0, 1);
                numTev++;
            } else {
                if (!ENG_GetAlphaBlendEnable()) fn_8002E50C(lbl_802A7EB4[numTev], 255, 255, 4);
                fn_801FC4FC(lbl_802A7EB4[numTev], 17, 0, 0, 0, 0, 0, 1.0f, 0, 1);
                numTev++;
            }
        }
        if (opacity < 1.0f && MATERIALS->isFogged) {
            if (!ENG_GetAlphaBlendEnable()) fn_8002E50C(lbl_802A7EB4[numTev], 255, 255, 4);
            fn_80013FC4(14, opacity);
            fn_801FC4FC(lbl_802A7EB4[numTev], 21, 0, 0, 0, 0, 0, 1.0f, 0, 1);
            numTev++;
        } else if (MATERIALS->isFogged) {
            if (!ENG_GetAlphaBlendEnable()) fn_8002E50C(lbl_802A7EB4[numTev], 255, 255, 4);
            fn_801FC4FC(lbl_802A7EB4[numTev], 20, 0, 0, 0, 0, 0, 1.0f, 0, 1);
            numTev++;
        } else if (opacity < 1.0f) {
            if (!ENG_GetAlphaBlendEnable()) fn_8002E50C(lbl_802A7EB4[numTev], 255, 255, 4);
            fn_80013FC4(14, opacity);
            fn_801FC4FC(lbl_802A7EB4[numTev], 21, 0, 0, 0, 0, 0, 1.0f, 0, 1);
            numTev++;
        }
    }
    if (!ENG_GetAlphaBlendEnable()) {
        if (MATERIALS->hasShadow) fn_8002C3C4(2);
        else fn_8002C3C4(1);
    }
    if (numTev == 0) {
        if (!ENG_GetAlphaBlendEnable()) {
            fn_8002E6E8(self->stageCount);
            fn_8002A56C(self->stageCount);
        }
    } else if (!ENG_GetAlphaBlendEnable()) {
        fn_8002E6E8(numTev);
        fn_8002A56C(lastMap + 1);
    }
    if (self->isShadowed) {
        fn_80013FC4(0, 0.8980392f);
        fn_80014860(lbl_802A7EB4[0], 0);
        fn_8002DF08(lbl_802A7EB4[0], 7, 6, 5, 7);
        fn_8002E04C(lbl_802A7EB4[0], 0, 0, 0, 1, 0);
        fn_8002A56C(2);
        fn_8002A29C(lbl_802A7F14[1], 1, 4, 60, 0, 125);
        fn_8002D9E4(0, lbl_802A7F14[1], lbl_802A7EF4[1]);
        fn_8002D810(0, 0, 0);
        fn_8002DB90(lbl_802A7EB4[0], 0, 1, 0, 1);
        float matrix[2][3];
        float size = 0.5f;
        matrix[0][2] = 0.0f;
        matrix[1][1] = 0.05f * size;
        matrix[0][0] = 0.05f * size;
        matrix[1][2] = 0.0f;
        matrix[1][0] = 0.0f;
        matrix[0][1] = 0.0f;
        fn_8002DB1C(1);
        fn_8002D6B0(1, matrix, 1);
        lbl_802A7E70 = 1;
    }
    fn_800142B8(0);
    lbl_802A7E6C = 0;
    const int* debug = reinterpret_cast<const int*>(&lbl_8030AA38);
    if (debug[10]) {
        int isBright = lbl_802A7E60 / 30 & 1;
        PlainColor colors[10] = {
            {0, 0, 255, 255}, {0, 128, 128, 255}, {0, 192, 0, 255}, {255, 255, 0, 255}, {255, 128, 0, 255},
            {255, 0, 0, 255}, {255, 0, 255, 255}, {255, 255, 255, 255}, {GetFlash(isBright), 0, 0, 255}, {GetFlash(isBright), GetFlash(isBright), 0, 255},
        };
        fn_8002E6E8(1);
        fn_8002A56C(0);
        fn_8002E1F4(0, reinterpret_cast<const Color&>(colors[numTev]));
        fn_8002DE88(0, 15, 15, 15, 14);
        fn_8002DF08(0, 7, 7, 7, 6);
        fn_8002DF8C(0, 0, 0, 0, 1, 0);
        fn_8002E04C(0, 0, 0, 0, 1, 0);
        fn_8002E268(0, 12);
        fn_8002E2D4(0, 0);
    } else if (debug[11]) {
        PlainColor color = {0, 0, 32, 32};
        fn_8002E6E8(1);
        fn_8002A56C(0);
        fn_8002E1F4(0, reinterpret_cast<const Color&>(color));
        fn_8002DE88(0, 15, 15, 15, 14);
        fn_8002DF08(0, 7, 7, 7, 6);
        fn_8002DF8C(0, 0, 0, 0, 1, 0);
        fn_8002E04C(0, 0, 0, 0, 1, 0);
        fn_8002E268(0, 12);
        fn_8002E2D4(0, 28);
        fn_8002E9CC(1, 4, 1, 0);
    } else if (debug[9]) {
        if (hasDetail) {
            fn_8002E6E8(2);
            fn_8002A56C(1);
            for (int i = 0; i < numTev; i++) {
                if (self->stages[i].operation == 3) {
                    fn_8002A29C(0, 1, 5, 60, 0, 125);
                    fn_8002E50C(0, 0, lbl_802A7EF4[i], 4);
                    fn_8002E50C(1, 0, lbl_802A7EF4[i], 4);
                }
            }
            fn_8002DE88(0, 15, 12, 13, 10);
            fn_8002DF08(0, 7, 6, 6, 7);
            fn_8002DF8C(0, 1, 0, 1, 0, 0);
            fn_8002E04C(0, 0, 0, 0, 1, 0);
            fn_8002DE88(1, 15, 12, 8, 0);
            fn_8002DF08(1, 7, 6, 6, 7);
            fn_8002DF8C(1, 0, 0, 0, 1, 0);
            fn_8002E04C(1, 0, 0, 0, 1, 0);
        } else {
            fn_8002E6E8(1);
            fn_8002A56C(0);
            fn_8002DE88(0, 15, 12, 10, 15);
            fn_8002DF08(0, 7, 6, 6, 7);
            fn_8002DF8C(0, 0, 0, 0, 1, 0);
            fn_8002E04C(0, 0, 0, 0, 1, 0);
        }
    }
}
}
