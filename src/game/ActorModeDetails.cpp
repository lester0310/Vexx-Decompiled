// Actor modes, 0x800D9174 - 0x800D94D0.
// INFERRED: the file name, from the class.
typedef __SIZE_TYPE__ Size;
struct GameAllocator {
    virtual void* allocate(Size size);
    virtual void* allocateDebug(Size size, const char* tag, int detail);
    virtual void release(void* pointer);
};
struct Parser {
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual const char* value();
    virtual int is(const char* name);
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual int number(const char* name, int* value);
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
};
struct CProperty { const char* name; int type; int offset; const float* scale; };
struct ActorModeDetails { int animation; int filter; int share; };
extern "C" const char __vt__17CActorModeDetails[];
inline void* operator new(Size, void* place) { return place; }
struct ActorModeType {
    int field0, field4, field8, fieldC;
    const void* methods;
    ActorModeType() : methods(__vt__17CActorModeDetails) { field0 = 0; field4 = 0; field8 = 0; fieldC = 4; }
};
struct ActorMode {
    int field0, field4, field8, fieldC;
    float field10;
    int field14, field18, field1C, field20, field24;
};
extern "C" {
// Strings of the inline functions in x_debug.hpp.
extern const char lbl_80267F60[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80267F8C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80267FA8[] = "";

void* __nwa__FUiPCci(Size);
void __builtin_vec_delete(void*);
int GetProperty__15CTextFileParserFPvPC9CProperty(Parser*, void*, const CProperty*);
extern GameAllocator* _g_GameAllocator;

extern const char lbl_80267FAC[] = "Mf";
extern const CProperty MemberProperties__17CActorModeDetails[] = {
    {lbl_80267FAC, 4, 12, 0},
    {0, 0, 0, 0},
};

static const int modeFlags[] = {0, 8, 2, 1, 4, 0x400, 0x800, 0x1000, 0x2000, 0x10, 0x40, 0x80};
int ParseProperty__17CActorModeDetailsFR15CTextFileParser(ActorModeDetails* self, Parser* parser) {
    int found = 0;
    int value = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__17CActorModeDetails)) found = 1;
    else if (parser->number("PfCo", &value)) {
        self->animation = value ? value - 1 : 8;
        found = 1;
    } else if (parser->number("pfBu", &value)) {
        self->filter = modeFlags[value];
        found = 1;
    } else if (parser->number("PfSh", &value)) {
        self->share = modeFlags[value];
        found = 1;
    }
    return found;
}

ActorModeType* __ct__17CActorModeDetailsFv(ActorModeType* self) {
    return new (self) ActorModeType;
}

void __dl__17CActorModeDetailsFPv(void* pointer);
void __dt__17CActorModeDetailsFv(ActorModeType* self, int flags) {
    self->methods = __vt__17CActorModeDetails;
    if (flags & 1) __dl__17CActorModeDetailsFPv(self);
}

void* __nw__17CActorModeDetailsFUi(Size size) {
    if (!_g_GameAllocator) return __nwa__FUiPCci(size);
    return _g_GameAllocator->allocate(size);
}

void __dl__17CActorModeDetailsFPv(void* pointer) {
    if (!_g_GameAllocator) {
        if (pointer) __builtin_vec_delete(pointer);
    } else {
        _g_GameAllocator->release(pointer);
    }
}

void Reset__10CActorModeFv(ActorMode* self);
ActorMode* __ct__10CActorModeFv(ActorMode* self) {
    self->field1C = 1;
    self->field20 = 1;
    Reset__10CActorModeFv(self);
    return self;
}

void Reset__10CActorModeFv(ActorMode* self) {
    self->field10 = 0.0f;
    self->field0 = 0;
    self->field8 = 0;
    self->fieldC = 0;
    self->field4 = 0;
    self->field14 = 0;
    self->field18 = 0;
    self->field24 = 0;
}

void* __nw__10CActorModeFUi(Size size) {
    if (!_g_GameAllocator) return __nwa__FUiPCci(size);
    return _g_GameAllocator->allocate(size);
}

void __dl__10CActorModeFPv(void* pointer) {
    if (!_g_GameAllocator) {
        if (pointer) __builtin_vec_delete(pointer);
    } else {
        _g_GameAllocator->release(pointer);
    }
}
}
