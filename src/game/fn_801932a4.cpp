// Vexx (GJXP51) - Span Area 1: fn_801932a4
// Address: 0x801932A4 - 0x8019331C (size 0x78)
// Symbol: HandleAllResourcesLoaded__13CPlayerObjectFP9CGeometry (HandleAllResourcesLoaded__13CPlayerObjectFP9CGeometry)

extern "C" {
extern void* _g_pMaterialManager;

void HandleAllResourcesLoaded__6CActorFP9CGeometry(void*);
void InitializeBoneOverrides__13CPlayerObjectFv(void*);
void* Mesh__6CActorFv(void*);
void* GetBaseRenderStageFromMaterial__16CMaterialManagerCFii(void*, void*, int);

void HandleAllResourcesLoaded__13CPlayerObjectFP9CGeometry(void* self) {
    HandleAllResourcesLoaded__6CActorFP9CGeometry(self);
    InitializeBoneOverrides__13CPlayerObjectFv(self);
    void* res = Mesh__6CActorFv(self);

    char* vtable = *(char**)((char*)res + 0x58);
    short offset = *(short*)(vtable + 0x40);
    typedef void* (*VFunc)(void*, int);
    VFunc vf = *(VFunc*)(vtable + 0x44);
    void* ret = vf((char*)res + offset, 0);

    void* mat = GetBaseRenderStageFromMaterial__16CMaterialManagerCFii(_g_pMaterialManager, ret, 0);
    short val = *(short*)((char*)mat + 8);
    *(int*)((char*)self + 0x274) = val - 1;
}
}
