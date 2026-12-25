extern "C" {
extern void* _g_pMaterialManager;
extern const float lbl_80280AA8;

void Setup__6CActorFv(void* self);
void* Mesh__6CActorFv(void* self);
void SetScale__6CActorFfff(void* self, float a, float b, float c);
}

struct Vector16 {
    void* alloc;
    char* begin;
    char* end;
};

struct MaterialContainer {
    char pad[16];
    Vector16 materials;
};

struct CMesh {
    char pad[92];
    MaterialContainer* container;
    void SetShadowType(int);
};

struct CSkyColorSphere {
    void Setup();
    void SetScale(float s) {
        SetScale__6CActorFfff(this, s, s, s);
    }
};

void CSkyColorSphere::Setup() {
    Setup__6CActorFv(this);

    CMesh* mesh = (CMesh*)Mesh__6CActorFv(this);
    if (mesh != 0) {
        mesh->SetShadowType(0);

        MaterialContainer* container = mesh->container;
        if (container != 0) {
            Vector16* mat = &container->materials;
            char* begin = mat->begin;
            char* end = mat->end;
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

    SetScale__6CActorFfff(this, 195.0f, 195.0f, 195.0f);
}
