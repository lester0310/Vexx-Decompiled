// Vexx (GJXP51) - CDialogBackground: the box behind the texts; and CWings
// INFERRED: the file name, from the class.
// Range: 0x801E6718 - 0x801E6E58 (1856 bytes, 11 functions).
// Built with -mps-float. Owns .rodata 0x80287194-0x80287298, so these constants must stay literals.
#include "game/creature_helper_types.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80287194[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802871C0[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802871DC[] = "Filename not saved in release builds.";

extern "C" {
void GetHotPoint__6CActorCFiR7matrix4(CActor*, int, matrix4&);
void SetObjectToWorld__6CActorFRC7matrix4(CActor*, const matrix4&);
// The method tables that the compiler makes in this file. The makers have the constructors written out: a constructor in the class leaves a copy of
// itself here, which the original linker removed.
extern const void* const kTable[] __asm__("_vt.17CDialogBackground");
extern const void* const kWingsTable[] __asm__("_vt.6CWings");
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__6CActor;
CActor::dynamic_cast_info_type m_dynamic_cast_info__17CDialogBackground __attribute__((aligned(8))) = {&m_dynamic_cast_info__6CActor};
extern const char lbl_80287224[];  // "[DialogBackground]"
extern const char DialogBox__13ResourceNames[];

extern float lbl_80287204, lbl_80287208;
extern float lbl_8028720C, lbl_80287210;
extern float lbl_80287214, lbl_80287218, lbl_8028721C, lbl_80287220;
extern const float lbl_80287238, lbl_8028723C, lbl_80287240, lbl_80287244, lbl_80287248;
int PauseScreenActive__11CJinxedGameFv(CGame*);
void VRAM_SetWrapMode__Fii(int, int);
void DrawTexture__13CScreenSpriteFf(CScreenSprite*, float);
}

extern "C" {
// The constructor, written out: as a real one it stores the method table later than retail (81 of 105). The third name is a texture here.
CDialogBackground* __ct__17CDialogBackgroundFPCcPCcPCc(CDialogBackground* self, const char* name, const char* className, const char* texture) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, 0);
    SetMethodTable(self, kTable);
    Assign<CScreenSprite*>(reinterpret_cast<CScreenSprite*&>(self->m_sprite), 0);
    float initialX = lbl_80287204;
    float initialY = lbl_80287208;
    Assign(self->m_startX, initialX);
    Assign(self->m_startY, initialY);
    float endY = lbl_8028720C;
    Assign(self->m_endX, initialX);
    Assign(self->m_endY, endY);
    Assign(self->m_riseTime, lbl_80287210);
    Assign(self->m_fallTime, lbl_80287214);
    Assign(self->m_holdTime, lbl_80287218);
    self->m_blend = self->m_elapsed = lbl_8028721C;
    self->m_phase = CDialogBackground::kRising;
    self->m_isRequested = 0;
    self->SetRenderOrder(114);
    self->unknown115 = 2;
    self->AddPublicSetting(kAlwaysUpdates);
    CScreenSprite* sprite = new CScreenSprite(1);
    self->m_sprite.Set(sprite);
    if (texture) {
        sprite->Load(0, texture);
        self->m_sprite->SetScale(initialY, lbl_80287220);
        self->m_sprite->m_alignment = 4;
        self->m_sprite->m_index = 0;
        self->m_sprite->SetPosition(self->m_endX, self->m_endY);
    }
    return self;
}
}

static inline CDialogBackground* AsDialogBackground(CActor* actor) {
    if (actor) {
        if (IsKindOf<&m_dynamic_cast_info__17CDialogBackground>(actor))
            return static_cast<CDialogBackground*>(actor);
    }
    return 0;
}

// Finds the background of the level, or makes it.
CDialogBackground* CDialogBackground::DialogBackground(CLevel& level) {
    CActor* found;
    const char* name = lbl_80287224;
    FirstActorByName__10CActorTreeCFPCc(&found, ActorTreeOf(&level), name);
    CActor* actor = found;
    if (!actor) {
        actor = __ct__17CDialogBackgroundFPCcPCcPCc(static_cast<CDialogBackground*>(operator new(sizeof(CDialogBackground))), name, 0,
                                                    DialogBox__13ResourceNames);
        level.SpawnActor(actor, 0);
    }
    return AsDialogBackground(actor);
}

void CDialogBackground::Update(float time) {
    CActor::Update(time);
    m_elapsed += time;
    // Idle, rising, holding, then falling. A request can reverse the fall.
    switch (m_phase) {
    case kIdle:
        if (m_isRequested) {
            m_phase = kRising;
            m_elapsed = m_blend = lbl_80287238;
        }
        break;
    case kRising:
        if (m_elapsed >= m_riseTime) {
            m_phase = kHolding;
            m_blend = lbl_8028723C;
            m_elapsed = lbl_80287238;
        } else {
            m_blend = m_elapsed / m_riseTime;
        }
        break;
    case kHolding:
        if (m_isRequested) {
            m_elapsed = lbl_80287238;
        } else if (m_elapsed >= m_holdTime) {
            m_phase = kFalling;
            m_blend = lbl_8028723C;
            m_elapsed = lbl_80287238;
        }
        break;
    case kFalling:
        if (m_isRequested) {
            m_phase = kRising;
            m_elapsed = m_blend * m_riseTime;
        } else if (m_elapsed >= m_fallTime) {
            m_phase = kIdle;
            m_elapsed = m_blend = lbl_80287238;
        } else {
            m_blend = lbl_8028723C - m_elapsed / m_fallTime;
        }
        break;
    }
    m_isRequested = 0;
}

// 0x801E6B1C
void CDialogBackground::Render() {
    if (!PauseScreenActive__11CJinxedGameFv(_g_JinxedGame)) {
        CActor::Render();
        float x0 = m_startX, x1 = m_endX;
        float x = x0 + (lbl_80287244 - x_cos__Ff(m_blend * lbl_80287240)) * lbl_80287248 * (x1 - x0);
        float y0 = m_startY, y1 = m_endY;
        float y = y0 + (lbl_80287244 - x_cos__Ff(m_blend * lbl_80287240)) * lbl_80287248 * (y1 - y0);
        m_sprite->SetPosition(x, y);
        VRAM_SetWrapMode__Fii(0, 0);
        DrawTexture__13CScreenSpriteFf(m_sprite.Get(), lbl_80287244);
    }
}

// The constants of the functions above. The compiler must not see their values before: with the numbers themselves seven functions differ.
// Nothing reads the last seven, which repeat those of the constructor, and the debug message.
extern "C" {
extern const float s_startX __asm__("lbl_80287204") = 0.4f;
extern const float s_startY __asm__("lbl_80287208") = 1.3f;
extern const float s_endY __asm__("lbl_8028720C") = 0.863f;
extern const float s_riseTime __asm__("lbl_80287210") = 0.5f;
extern const float s_fallTime __asm__("lbl_80287214") = 1.0f;
extern const float s_holdTime __asm__("lbl_80287218") = 3.0f;
extern const float s_zero __asm__("lbl_8028721C") = 0.0f;
extern const float s_height __asm__("lbl_80287220") = 0.8f;
extern const char lbl_80287224[] = "[DialogBackground]";
extern const float lbl_80287238 = 0.0f;
extern const float lbl_8028723C = 1.0f;
extern const float lbl_80287240 = 3.1415927f;
extern const float lbl_80287244 = 1.0f;
extern const float lbl_80287248 = 0.5f;
extern const char lbl_8028724C[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_80287274 = 0.4f;
extern const float lbl_80287278 = 1.3f;
extern const float lbl_8028727C = 0.863f;
extern const float lbl_80287280 = 0.5f;
extern const float lbl_80287284 = 1.0f;
extern const float lbl_80287288 = 3.0f;
extern const float lbl_8028728C = 0.0f;
}

// Name INFERRED (not recovered): describes what the code does.
const CActor::dynamic_cast_info_type* CDialogBackground::dynamic_cast_info() const { return &m_dynamic_cast_info__17CDialogBackground; }

void CWings::Render() {
    CActor* owner = DrivingMachinePart();
    if (owner) {
        CMachineConnection* connection = owner->FindMachineConnection(this);
        if (connection && connection->m_bone >= 0 && connection->m_hotPoint >= 0) {
            matrix4 place;
            GetHotPoint__6CActorCFiR7matrix4(owner, connection->m_hotPoint, place);
            SetObjectToWorld__6CActorFRC7matrix4(this, place);
        }
    }
    CActor::Render();
}

// Port: use `return new CWings(name, className, geometryFileName);` with the constructor : CActor(name, className, geometryFileName) {}
CActor* CWings::Make(const char* name, const char* className, const char* geometryFileName) {
    CWings* self = static_cast<CWings*>(operator new(sizeof(CWings)));
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, kWingsTable);
    return self;
}

CDialogBackground::~CDialogBackground() {}

// Finds the background of the level.
CDialogBackground* CDialogBackground::ExistingDialogBackground(CLevel& level) {
    CActor* actor;
    FirstActorByName__10CActorTreeCFPCc(&actor, ActorTreeOf(&level), lbl_80287224);
    return AsDialogBackground(actor);
}

// 0x801E6E30
void CDialogBackground::SlideIn() {
    m_isRequested = 1;
    m_holdTime = 1e+30f;
}

// 0x801E6E48
void CDialogBackground::SlideOut() { m_holdTime = 0.0f; }
