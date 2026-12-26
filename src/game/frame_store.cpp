// Vexx (GJXP51) - FrameStore: copies of the screen, depth and alpha mask
// Range: 0x801F5930 - 0x801F6E0C (5340 bytes, 17 functions). Owns .rodata 0x80288260-0x8028850C.
#include "game/world_effects_front.hpp"
#include "game/platform_game_varargs.hpp"

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
Data_lbl_802A7E40* s_pFrameStore __attribute__((aligned(8))) = 0;  // the frame store that all effects share

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_802881F0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028821C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80288238[] = "Filename not saved in release builds.";
}

extern "C" {
// Name INFERRED (not recovered): describes what the code does.
int FrameStore_Construct__FPv(Result___nw__FUi* memory) {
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
    if (!self->color) FrameStore_AllocateColor__FPv(self);
    if (!self->auxColor) FrameStore_AllocateAuxColor__FPv(self);
    FrameStore_AddUser__FPv(reinterpret_cast<Argument0_fn_801F6D4C*>(self));
    FrameStore_AddAuxUser__FPv(reinterpret_cast<Argument0_fn_801F6D5C*>(self));
    return reinterpret_cast<int>(self);
}

// Name INFERRED (not recovered): describes what the code does.
void FrameStore_Release__FPv(FrameStore* self) {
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

// Name INFERRED (not recovered): describes what the code does.
void FrameStore_ReleaseAux__FPv(FrameStore* self) {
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

// Name INFERRED (not recovered): describes what the code does.
void FrameStore_AllocateColor__FPv(FrameStore* self) {
    if (!self->color) {
        self->color = new FrameTexture;
        if (!self->color) {
            x_printf__FPCce("FrameStore: -----------------------------\n");
            x_printf__FPCce("FrameStore: Color Buffer Allocation Failed\n");
            x_printf__FPCce("FrameStore: -----------------------------\n");
            FrameStore_HandleFailure__FPv(self);
            return;
        }
        self->color->capacity = GXGetTexBufferSize(self->width, self->height, 6, 0, 0);
        self->color->pixels = new char[self->color->capacity];
        if (!self->color || !self->color->pixels) {
            if (self->color) {
                delete self->color;
                self->color = 0;
            }
            x_printf__FPCce("FrameStore: -----------------------------\n");
            x_printf__FPCce("FrameStore: Color Buffer Allocation 2 Failed\n");
            x_printf__FPCce("FrameStore: -----------------------------\n");
            FrameStore_HandleFailure__FPv(self);
            return;
        }
        GXInitTexObj(self->color->object, self->color->pixels, self->width, self->height, 6, 0, 0, 0);
        GXInitTexObjLOD(self->color->object, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        GXInitTexObj(self->color->halfObject, self->color->pixels, self->width / 2, self->height / 2, 6, 0, 0, 0);
        GXInitTexObjLOD(self->color->halfObject, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    }
}

// Name INFERRED (not recovered): describes what the code does.
void FrameStore_AllocateDepth__FPv(FrameStore* self) {
    if (!self->depth) {
        self->depth = new FrameTexture;
        if (!self->depth) {
            x_printf__FPCce("FrameStore: -----------------------------\n");
            x_printf__FPCce("FrameStore: Depth Buffer Allocation Failed\n");
            x_printf__FPCce("FrameStore: -----------------------------\n");
            FrameStore_HandleFailure__FPv(self);
            return;
        }
        self->depth->capacity = GXGetTexBufferSize(self->width, self->height, 22, 0, 0);
        self->depth->pixels = new char[self->depth->capacity];
        if (!self->depth || !self->depth->pixels) {
            if (self->depth) {
                delete self->depth;
                self->depth = 0;
            }
            x_printf__FPCce("FrameStore: -----------------------------\n");
            x_printf__FPCce("FrameStore: Depth Buffer Allocation 2 Failed\n");
            x_printf__FPCce("FrameStore: -----------------------------\n");
            FrameStore_HandleFailure__FPv(self);
            return;
        }
        GXInitTexObj(self->depth->object, self->depth->pixels, self->width, self->height, 22, 0, 0, 0);
        GXInitTexObjLOD(self->depth->object, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    }
}

// Name INFERRED (not recovered): describes what the code does.
void FrameStore_AllocateAlphaMask__FPv(FrameStore* self) {
    if (!self->alphaMask) {
        self->alphaMask = new FrameTexture;
        if (!self->alphaMask) {
            x_printf__FPCce("FrameStore: -----------------------------\n");
            x_printf__FPCce("FrameStore: AlphaMask Buffer Allocation Failed\n");
            x_printf__FPCce("FrameStore: -----------------------------\n");
            FrameStore_HandleFailure__FPv(self);
            return;
        }
        self->alphaMask->capacity = GXGetTexBufferSize(self->width, self->height, 0, 0, 0);
        self->alphaMask->pixels = new char[self->alphaMask->capacity];
        if (!self->alphaMask || !self->alphaMask->pixels) {
            if (self->alphaMask) {
                delete self->alphaMask;
                self->alphaMask = 0;
            }
            x_printf__FPCce("FrameStore: -----------------------------\n");
            x_printf__FPCce("FrameStore: AlphaMask Buffer Allocation 2 Failed\n");
            x_printf__FPCce("FrameStore: -----------------------------\n");
            FrameStore_HandleFailure__FPv(self);
            return;
        }
        GXInitTexObj(self->alphaMask->object, self->alphaMask->pixels, self->width, self->height, 0, 0, 0, 0);
        GXInitTexObjLOD(self->alphaMask->object, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    }
}

// Name INFERRED (not recovered): describes what the code does.
void FrameStore_ReallocateAux__FPviiii(FrameStore* self, int width, int height, int opaque, int isHalf) {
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
                self->auxColor->capacity = GXGetTexBufferSize(self->auxWidth, self->auxHeight, 4, 0, 0);
            else
                self->auxColor->capacity = GXGetTexBufferSize(self->auxWidth, self->auxHeight, 3, 0, 0);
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
                    FrameStore_HandleFailure__FPv(self);
                    return;
                }
            }
            if (((self->auxWidth - 1) & self->auxWidth) == 0 && ((self->auxHeight - 1) & self->auxHeight) == 0) {
                if (self->auxOpaque == 0)
                    GXInitTexObj(self->auxColor->object, self->auxColor->pixels, self->auxWidth, self->auxHeight, 4, 1, 1, 0);
                else
                    GXInitTexObj(self->auxColor->object, self->auxColor->pixels, self->auxWidth, self->auxHeight, 3, 1, 1, 0);
            } else {
                if (self->auxOpaque == 0)
                    GXInitTexObj(self->auxColor->object, self->auxColor->pixels, self->auxWidth, self->auxHeight, 4, 0, 0, 0);
                else
                    GXInitTexObj(self->auxColor->object, self->auxColor->pixels, self->auxWidth, self->auxHeight, 3, 0, 0, 0);
            }
            GXInitTexObjLOD(self->auxColor->object, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
        }
        if (self->auxDepth) {
            self->auxDepth->capacity = GXGetTexBufferSize(self->auxWidth, self->auxHeight, 22, 0, 0);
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
                    FrameStore_HandleFailure__FPv(self);
                    return;
                }
            }
            GXInitTexObj(self->auxDepth->object, self->auxDepth->pixels, self->auxWidth, self->auxHeight, 22, 0, 0, 0);
        }
        GXPixModeSync();
        GXInvalidateTexAll();
    }
}

// Name INFERRED (not recovered): describes what the code does.
void FrameStore_AllocateAuxColor__FPv(FrameStore* self) {
    if (!self->auxColor) {
        self->auxColor = new FrameTexture;
        if (!self->auxColor) {
            x_printf__FPCce("FrameStore: -----------------------------\n");
            x_printf__FPCce("FrameStore: Auxiliary Color Buffer Allocation Failed\n");
            x_printf__FPCce("FrameStore: -----------------------------\n");
            FrameStore_HandleFailure__FPv(self);
            return;
        }
        if (self->auxOpaque == 0)
            self->auxColor->capacity = GXGetTexBufferSize(self->auxWidth, self->auxHeight, 4, 0, 0);
        else
            self->auxColor->capacity = GXGetTexBufferSize(self->auxWidth, self->auxHeight, 3, 0, 0);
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
            FrameStore_HandleFailure__FPv(self);
            return;
        }
        if (((self->auxWidth - 1) & self->auxWidth) == 0 && ((self->auxHeight - 1) & self->auxHeight) == 0) {
            if (self->auxOpaque == 0)
                GXInitTexObj(self->auxColor->object, self->auxColor->pixels, self->auxWidth, self->auxHeight, 4, 1, 1, 0);
            else
                GXInitTexObj(self->auxColor->object, self->auxColor->pixels, self->auxWidth, self->auxHeight, 3, 1, 1, 0);
        } else {
            if (self->auxOpaque == 0)
                GXInitTexObj(self->auxColor->object, self->auxColor->pixels, self->auxWidth, self->auxHeight, 4, 0, 0, 0);
            else
                GXInitTexObj(self->auxColor->object, self->auxColor->pixels, self->auxWidth, self->auxHeight, 3, 0, 0, 0);
        }
        GXInitTexObjLOD(self->auxColor->object, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    }
}

// Name INFERRED (not recovered): describes what the code does.
void FrameStore_AllocateAuxDepth__FPv(FrameStore* self) {
    if (!self->auxDepth) {
        self->auxDepth = new FrameTexture;
        if (!self->auxDepth) {
            x_printf__FPCce("FrameStore: -----------------------------\n");
            x_printf__FPCce("FrameStore: Auxiliary Depth Buffer Allocation Failed\n");
            x_printf__FPCce("FrameStore: -----------------------------\n");
            FrameStore_HandleFailure__FPv(self);
            return;
        }
        self->auxDepth->capacity = GXGetTexBufferSize(self->auxWidth, self->auxHeight, 22, 0, 0);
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
            FrameStore_HandleFailure__FPv(self);
            return;
        }
        GXInitTexObj(self->auxDepth->object, self->auxDepth->pixels, self->auxWidth, self->auxHeight, 22, 0, 0, 0);
    }
}

// Name INFERRED (not recovered): describes what the code does.
void FrameStore_CopyScreen__FPvPvPvPviiiiiii(FrameStore* self, void* color, void* depth, void* alphaMask, int useColor, int useDepth, int useAlphaMask, int width, int height, int isCleared, int isHalf) {
    GXSetCopyFilter(0, 0, 0, 0);
    if (useColor == 1) {
        void* auxPixels = 0;
        if (self->auxColor) auxPixels = self->auxColor->pixels;
        if (color == auxPixels) {
            if (self->auxOpaque == 0) {
                int clear = isCleared;
                if (useDepth == 1 || useAlphaMask == 1) clear = 0;
                GXSetTexCopySrc(0, 0, self->width, self->height);
                if (isHalf) GXSetTexCopyDst(width, height, 4, 1);
                else GXSetTexCopyDst(width, height, 4, 0);
                GXCopyTex(color, clear == 1);
            } else {
                int clear = isCleared;
                if (useDepth == 1 || useAlphaMask == 1) clear = 0;
                GXSetTexCopySrc(0, 0, self->width, self->height);
                if (isHalf) GXSetTexCopyDst(width, height, 43, 1);
                else GXSetTexCopyDst(width, height, 43, 0);
                GXCopyTex(color, clear == 1);
            }
        } else {
            int clear = isCleared;
            if (useDepth == 1 || useAlphaMask == 1) clear = 0;
            if (isHalf) {
                GXSetTexCopySrc(0, 0, self->width, self->height);
                GXSetTexCopyDst(width / 2, height / 2, 6, 1);
                GXCopyTex(color, clear == 1);
            } else {
                GXSetTexCopySrc(0, 0, self->width, self->height);
                GXSetTexCopyDst(width, height, 6, 0);
                GXCopyTex(color, clear == 1);
            }
        }
    }
    if (useDepth == 1) {
        int clear = isCleared;
        if (useAlphaMask == 1) clear = 0;
        GXSetTexCopySrc(0, 0, self->width, self->height);
        GXSetTexCopyDst(width, height, 22, 0);
        GXCopyTex(depth, clear == 1);
    }
    if (useAlphaMask == 1) {
        GXSetTexCopySrc(0, 0, self->width, self->height);
        GXSetTexCopyDst(width, height, 32, 0);
        GXCopyTex(alphaMask, isCleared == 1);
    }
    GXPixModeSync();
    GXInvalidateTexAll();
    unsigned char* mode = VIDEO_GetRenderMode();
    GXSetCopyFilter(mode[25], mode + 26, 1, mode + 50);
}

// Name INFERRED (not recovered): describes what the code does.
int FrameStore_Capture__FPviiiii(FrameStore* self, int useColor, int useDepth, int useAlphaMask, int isCleared, int isHalf) {
    if (self->isColorValid) return 0;
    if (useColor == 1 && !GetColorPixels(self)) return 0;
    if (useDepth == 1 && !GetDepthPixels(self)) return 0;
    if (useAlphaMask == 1 && !GetAlphaMaskPixels(self)) return 0;
    void* color = useColor == 1 ? GetColorPixels(self) : 0;
    void* depth = useDepth == 1 ? GetDepthPixels(self) : 0;
    void* alphaMask = useAlphaMask == 1 ? GetAlphaMaskPixels(self) : 0;
    FrameStore_CopyScreen__FPvPvPvPviiiiiii(self, color, depth, alphaMask, useColor, useDepth, useAlphaMask, self->width, self->height, isCleared, isHalf);
    return 1;
}

// Name INFERRED (not recovered): describes what the code does.
int FrameStore_CaptureAux__FPviiii(FrameStore* self, int useColor, int useDepth, int argument3, int argument4) {
    if (self->isAuxBusy) return 0;
    if (useColor == 1 && !GetAuxColorPixels(self)) return 0;
    if (useDepth == 1 && !GetAuxDepthPixels(self)) return 0;
    void* color = useColor == 1 ? GetAuxColorPixels(self) : 0;
    void* depth = useDepth == 1 ? GetAuxDepthPixels(self) : 0;
    FrameStore_CopyScreen__FPvPvPvPviiiiiii(self, color, depth, 0, useColor, useDepth, 0, self->auxWidth, self->auxHeight, argument3, argument4);
    return 1;
}

// Name INFERRED (not recovered): describes what the code does.
void FrameStore_Create__Fv() {
    if (s_pFrameStore == 0) {
        Result___nw__FUi* value24 = static_cast<Result___nw__FUi*>(operator new(60));
        s_pFrameStore = reinterpret_cast<Data_lbl_802A7E40*>(FrameStore_Construct__FPv(value24));
    }
}

// Name INFERRED (not recovered): describes what the code does.
void FrameStore_AddUser__FPv(Argument0_fn_801F6D4C* argument0) {
    argument0->field52 = argument0->field52 + 1;
}

// Name INFERRED (not recovered): describes what the code does.
void FrameStore_AddAuxUser__FPv(Argument0_fn_801F6D5C* argument0) {
    argument0->field56 = argument0->field56 + 1;
}

// Name INFERRED (not recovered): describes what the code does.
void FrameTexture_Destroy__FPvi(Argument0_fn_801F6D6C* argument0, int argument1) {
    argument0->field0 = 0;
    argument0->field4 = 0;
    argument0->field72 = 0;
    if ((argument1 & 1) != 0) {
        operator delete(argument0);
    }
}

// Name INFERRED (not recovered): describes what the code does.
void FrameStore_HandleFailure__FPv(FrameStore*) {
    _s_pPostProcessing__15CPostProcessing->field144 = 0;
    FrameStore* store = GetFrameStore();
    store->users = 1;
    store->auxUsers = 1;
    FrameStore_Release__FPv(store);
    FrameStore_ReleaseAux__FPv(store);
}
}

// No code of the game reads these
extern "C" {
extern const float lbl_8028850C = 0.0f;
extern const float lbl_80288510 = 1.0f;
}
