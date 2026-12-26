// Actor modes, 0x800D9174 - 0x800D94D0.
// INFERRED: the file name, from the class.
#pragma implementation "actor_mode_details_class"
#include "game/actor_mode_details.hpp"

typedef __SIZE_TYPE__ Size;
struct GameAllocator {
    virtual void* allocate(Size size);
    virtual void* allocateDebug(Size size, const char* tag, int detail);
    virtual void release(void* pointer);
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

void* __nwa__FUi(Size);
void __builtin_vec_delete(void*);
extern GameAllocator* _g_GameAllocator;

extern const char lbl_80267FAC[] = "Mf";
extern const CProperty MemberProperties__17CActorModeDetails[] = {
    {lbl_80267FAC, 4, 12, 0},
    {0, 0, 0, 0},
};

static const int modeFlags[] = {0, 8, 2, 1, 4, 0x400, 0x800, 0x1000, 0x2000, 0x10, 0x40, 0x80};
}

int CActorModeDetails::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    int value = 0;
    if (parser.GetProperty(this, MemberProperties__17CActorModeDetails)) found = 1;
    else if (parser.Get("PfCo", &value)) {
        m_animation = value ? value - 1 : 8;
        found = 1;
    } else if (parser.Get("pfBu", &value)) {
        m_filter = modeFlags[value];
        found = 1;
    } else if (parser.Get("PfSh", &value)) {
        m_share = modeFlags[value];
        found = 1;
    }
    return found;
}

CActorModeDetails::CActorModeDetails() {
    m_animation = 0;
    m_filter = 0;
    m_share = 0;
    m_flags = 4;
}

CActorModeDetails::~CActorModeDetails() {}

void* CActorModeDetails::operator new(Size size) {
    if (!_g_GameAllocator) return __nwa__FUi(size);
    return _g_GameAllocator->allocate(size);
}

void CActorModeDetails::operator delete(void* pointer) {
    if (!_g_GameAllocator) {
        if (pointer) __builtin_vec_delete(pointer);
    } else {
        _g_GameAllocator->release(pointer);
    }
}

extern "C" {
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
    if (!_g_GameAllocator) return __nwa__FUi(size);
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
