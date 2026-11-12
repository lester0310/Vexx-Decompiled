// NONMATCHING: 164/168 instructions (+16 bytes)
// BLOCKER: codegen
// NOTES: ### cskycolorsphere_setup — 41/42 (size 164/168) — symbol name

extern "C" {
extern void* _g_pMaterialManager;
extern const float lbl_80280AA8;

void Setup__6CActorFv(void* self);
void* fn_800D2ACC(void* self);
void mesh_set_shadow_type(void* mesh, int type) __asm__("CMesh_SetShadowType");
void fn_800D2FEC(void* self, float a, float b, float c);

void CSkyColorSphere_Setup(void* self)
{
    Setup__6CActorFv(self);

    void* mesh = fn_800D2ACC(self);
    if (mesh != 0) {
        mesh_set_shadow_type(mesh, 0);

        char* list = *(char**)((char*)mesh + 92);
        if (list != 0) {
            char* begin = *(char**)(list + 20);
            char* end = *(char**)(list + 24);
            if (((unsigned int)(end - begin) >> 4) != 0) {
                void* manager = _g_pMaterialManager;
                char* descriptor = *(char**)((char*)manager + 12620);
                short thisOffset = *(short*)(descriptor + 64);
                typedef void (*Callback)(void*, void*);
                Callback callback = *(Callback*)(descriptor + 68);
                callback((char*)manager + thisOffset, *(void**)(begin + 4));
            }
        }
    }

    fn_800D2FEC(self, lbl_80280AA8, lbl_80280AA8, lbl_80280AA8);
}
}
