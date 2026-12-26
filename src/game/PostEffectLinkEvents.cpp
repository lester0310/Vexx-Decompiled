// Vexx (GJXP51) - post_effect_link_events
// Range: 0x8005A3BC - 0x8005B6F0. Owns .rodata 0x8025C458-0x8025C6A8. The constants after it (0x8025C6A8-0x8025C6C8) belong to
// inline functions, one of them shared (fn_8022B8E0), so this file reads them through their labels.
#include "game/particles_front_types.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8025C3E8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8025C414[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8025C430[] = "Filename not saved in release builds.";
}

class CProperty {
public:
    const char* name;
    int kind;
    int offset;
    const float* scale;
};
struct EffectColor {
    unsigned char bytes[4];
    void Set(unsigned int value) {
        unsigned int d = value >> 24;
        unsigned int c = (value >> 16) & 0xFF;
        unsigned int b = (value >> 8) & 0xFF;
        bytes[3] = d;
        bytes[2] = c;
        bytes[1] = b;
        bytes[0] = value;
    }
};
struct EffectVector {
    float x, y, z;
};
struct EffectWord {
    unsigned int value;
};
struct FullScreenEffect {
    int words00[8];
    void* functions;                // 0x20
    int words24[2];
    float red, green, blue;         // 0x2C
    int words38[11];
    unsigned char warpRed, warpGreen, warpBlue, warpAlpha;  // 0x64
    float warpAmount;               // 0x68
    float warpSpeed;                // 0x6C
    int words70[6];
    int positioned;                 // 0x88
    void SetWarpColor(unsigned char red_, unsigned char green_, unsigned char blue_) {
        warpRed = red_;
        warpGreen = green_;
        warpBlue = blue_;
    }
    void SetTint(float red_, float green_, float blue_) {
        red = red_;
        green = green_;
        blue = blue_;
    }
};
struct BlurEffect {
    int words00[11];
    float amount;                   // 0x2C
};
struct PostEffectLevel {
    int words000[124];
    void* postEffects;              // 0x1F0
};
class CPostEffectParser {
public:
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual int GetNamedColor(const char* name, unsigned int* color);
};

// The link events that start and stop a full screen effect.
class CLinkEventBase {
public:
    int words00[10];
    virtual void Slot01();          // 0x28: table of virtual functions
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual const char* EffectClassName();
};
class CFullScreenPostEffectLinkEvent : public CLinkEventBase {
public:
    unsigned int actions;           // 0x2C
    unsigned char behind;           // 0x30
};
class CColorPostEffectLinkEvent : public CFullScreenPostEffectLinkEvent {
public:
    EffectColor color;              // 0x34
    float amount;                   // 0x38
    float speed;                    // 0x3C
};
class CMotionBlurPostEffectLinkEvent : public CFullScreenPostEffectLinkEvent {
public:
    float amount;                   // 0x34
};
class CSuckHolePostEffectLinkEvent : public CFullScreenPostEffectLinkEvent {
public:
    float x;                        // 0x34
    float y;                        // 0x38
    int inward;                     // 0x3C
    float strength;                 // 0x40
};
class CPostProcessing {
public:
    void AddFullscreenEffect(FullScreenEffect* effect);
};
class CGame {
public:
    int ScreenWidth();
    int ScreenHeight();
};

extern "C" {
FullScreenEffect* Alloc__27CRadialBlurFullscreenEffectFv();
FullScreenEffect* Alloc__31CPrismEdgedBlurFullscreenEffectFv();
FullScreenEffect* Alloc__26CWaterWarpFullscreenEffectFv();
FullScreenEffect* Alloc__27CMotionBlurFullscreenEffectFv();
FullScreenEffect* Alloc__25CSuckHoleFullscreenEffectFff(float, float);
void SetCoordinateTarget__25CSuckHoleFullscreenEffectFffi(FullScreenEffect*, int, float, float);
void AddEffect__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(void*, FullScreenEffect*);
void DeleteAllEffectsExcept__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(void*, FullScreenEffect*);
EffectVector fn_8022B8E0(EffectColor);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
}

static inline FullScreenEffect* SuckHoleEffect(const float& strength) {
    float least = 0.01f;
    return Alloc__25CSuckHoleFullscreenEffectFff(max__H1Zf_5x_stdRCX01T1_RCX01(strength, least), 5.0f);
}
static inline CPostProcessing* PostProcessing() {
    return static_cast<CPostProcessing*>(_s_pPostProcessing__15CPostProcessing);
}
static inline FullScreenEffect* Apply__30CLinkEventToGotoAnimationFrameCFP6CActorP6CActorP6CActor(const char* name) {
    return reinterpret_cast<FullScreenEffect*>(
        GetFullscreenEffect__15CPostProcessingFPCci(_s_pPostProcessing__15CPostProcessing, reinterpret_cast<int>(name), -1));
}

extern "C" {
// Constants stand in the order of the retail file: the text file properties of the event classes, each one before the functions that follow it there.
extern const char lbl_8025C458[] = "";   // INFERRED: from a header; not used here
extern const CProperty MemberProperties__30CFullScreenPostEffectLinkEvent[3] = {
    {"A", 4, 44, 0},
    {"gF", 5, 48, 0},
    {0, 0, 0, 0},
};
extern const CProperty MemberProperties__30CRadialBlurPostEffectLinkEvent[1] = {
    {0, 0, 0, 0},
};
}

extern "C" {
// 0x8005A3BC (228 bytes): Start__30CRadialBlurPostEffectLinkEventCFR6CLevel
void Start__30CRadialBlurPostEffectLinkEventCFR6CLevel(CColorPostEffectLinkEvent* self, PostEffectLevel* level) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, "Post effect: start radial blur");
    FullScreenEffect* effect = Apply__30CLinkEventToGotoAnimationFrameCFP6CActorP6CActorP6CActor(self->EffectClassName());
    if (!effect) {
        effect = Alloc__27CRadialBlurFullscreenEffectFv();
        PostProcessing()->AddFullscreenEffect(effect);
    }
    EffectVector tint = fn_8022B8E0(self->color);
    effect->SetTint(tint.x, tint.y, tint.z);
    if (self->behind & 1)
        AddEffect__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(level->postEffects, effect);
    else
        DeleteAllEffectsExcept__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(level->postEffects, effect);
}
}

extern "C" {
static inline const char* ColorKey() { return "C"; }
extern const CProperty MemberProperties__34CPrismEdgedBlurPostEffectLinkEvent[1] = {
    {0, 0, 0, 0},
};
}

extern "C" {
// 0x8005A4A0 (228 bytes): Start__34CPrismEdgedBlurPostEffectLinkEventCFR6CLevel
void Start__34CPrismEdgedBlurPostEffectLinkEventCFR6CLevel(CColorPostEffectLinkEvent* self, PostEffectLevel* level) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, "Post effect: start prism edged blur");
    FullScreenEffect* effect = Apply__30CLinkEventToGotoAnimationFrameCFP6CActorP6CActorP6CActor(self->EffectClassName());
    if (!effect) {
        effect = Alloc__31CPrismEdgedBlurFullscreenEffectFv();
        PostProcessing()->AddFullscreenEffect(effect);
    }
    EffectVector tint = fn_8022B8E0(self->color);
    effect->SetTint(tint.x, tint.y, tint.z);
    if (self->behind & 1)
        AddEffect__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(level->postEffects, effect);
    else
        DeleteAllEffectsExcept__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(level->postEffects, effect);
}
}

extern "C" {
extern const CProperty MemberProperties__30CMotionBlurPostEffectLinkEvent[2] = {
    {"al", 13, 52, 0},
    {0, 0, 0, 0},
};
extern const char lbl_8025C520[] = "Post effect: start motion blur";
extern const char lbl_8025C540[] = "Fred";
extern const CProperty MemberProperties__34CGaussianFilterPostEffectLinkEvent[4] = {
    {"al", 13, 52, 0},
    {"wd", 1, 56, 0},
    {"ht", 1, 60, 0},
    {0, 0, 0, 0},
};
extern const CProperty MemberProperties__29CWaterWarpPostEffectLinkEvent[3] = {
    {"rs", 13, 56, 0},
    {"ws", 13, 60, 0},
    {0, 0, 0, 0},
};
}

extern "C" {
// 0x8005A584 (304 bytes): Start__29CWaterWarpPostEffectLinkEventCFR6CLevel
void Start__29CWaterWarpPostEffectLinkEventCFR6CLevel(CColorPostEffectLinkEvent* self, PostEffectLevel* level) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, "Post effect: start water warp");
    FullScreenEffect* effect = Apply__30CLinkEventToGotoAnimationFrameCFP6CActorP6CActorP6CActor(self->EffectClassName());
    if (!effect) {
        effect = Alloc__26CWaterWarpFullscreenEffectFv();
        PostProcessing()->AddFullscreenEffect(effect);
    }
    EffectVector tint = fn_8022B8E0(self->color);
    effect->SetWarpColor(static_cast<unsigned char>(tint.x * 255.0f),
                              static_cast<unsigned char>(tint.y * 255.0f),
                              static_cast<unsigned char>(tint.z * 255.0f));
    effect->warpAmount = self->amount;
    effect->warpSpeed = self->speed;
    if (self->behind & 1)
        AddEffect__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(level->postEffects, effect);
    else
        DeleteAllEffectsExcept__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(level->postEffects, effect);
}
}

extern "C" {
extern const CProperty MemberProperties__28CSuckHolePostEffectLinkEvent[5] = {
    {"hx", 13, 52, 0},
    {"hy", 13, 56, 0},
    {"di", 14, 60, 0},
    {"T", 13, 64, 0},
    {0, 0, 0, 0},
};
}

extern "C" {
// 0x8005A6B4 (360 bytes): Start__28CSuckHolePostEffectLinkEventCFR6CLevel
void Start__28CSuckHolePostEffectLinkEventCFR6CLevel(CSuckHolePostEffectLinkEvent* self, PostEffectLevel* level) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, "Post effect: start suck-hole");
    FullScreenEffect* effect = Apply__30CLinkEventToGotoAnimationFrameCFP6CActorP6CActorP6CActor(self->EffectClassName());
    if (!effect) {
        effect = SuckHoleEffect(self->strength);
        PostProcessing()->AddFullscreenEffect(effect);
    }
    float x = self->x * _g_Game->ScreenWidth();
    float y = self->y * _g_Game->ScreenHeight();
    SetCoordinateTarget__25CSuckHoleFullscreenEffectFffi(effect, self->inward == 0, x, y);
    effect->positioned = 1;
    if (self->behind & 1)
        AddEffect__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(level->postEffects, effect);
    else
        DeleteAllEffectsExcept__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(level->postEffects, effect);
}
}

extern "C" {
// INFERRED: a debug string of a shared header. The code that used it is gone, but retail keeps one copy for each source file.
extern const char lbl_8025C680[] = "Blocking on an async load for CRC=%x.\n";
}

extern "C" {
// 0x8005A81C (40 bytes): Make__30CRadialBlurPostEffectLinkEventFv
void* Make__30CRadialBlurPostEffectLinkEventFv() {
    return __ct__30CRadialBlurPostEffectLinkEventFv(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8005A844 (40 bytes): Make__34CPrismEdgedBlurPostEffectLinkEventFv
void* Make__34CPrismEdgedBlurPostEffectLinkEventFv() {
    return __ct__34CPrismEdgedBlurPostEffectLinkEventFv(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8005A86C (40 bytes): Make__30CMotionBlurPostEffectLinkEventFv
void* Make__30CMotionBlurPostEffectLinkEventFv() {
    return __ct__30CMotionBlurPostEffectLinkEventFv(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8005A894 (40 bytes): Make__34CGaussianFilterPostEffectLinkEventFv
void* Make__34CGaussianFilterPostEffectLinkEventFv() {
    return __ct__34CGaussianFilterPostEffectLinkEventFv(__nw__19CGameClassAllocatorUi(0x40));
}
}

extern "C" {
// 0x8005A8BC (40 bytes): Make__29CWaterWarpPostEffectLinkEventFv
void* Make__29CWaterWarpPostEffectLinkEventFv() {
    return __ct__29CWaterWarpPostEffectLinkEventFv(__nw__19CGameClassAllocatorUi(0x40));
}
}

extern "C" {
// 0x8005A8E4 (40 bytes): Make__28CSuckHolePostEffectLinkEventFv
void* Make__28CSuckHolePostEffectLinkEventFv() {
    return __ct__28CSuckHolePostEffectLinkEventFv(__nw__19CGameClassAllocatorUi(0x44));
}
}

extern "C" {
// 0x8005A90C (56 bytes): Apply__30CFullScreenPostEffectLinkEventCFP6CActorP6CActorP6CActor
void Apply__30CFullScreenPostEffectLinkEventCFP6CActorP6CActorP6CActor(char* self, void*, void*, const char* particle) {
    const SceneVirtualEntryArg& entry =
        (*reinterpret_cast<const SceneVirtualEntryArg**>(self + 0x28))[5];
    entry.call(self + entry.adjustment, *reinterpret_cast<void* const*>(particle + 0x58));
}
}

extern "C" {
// 0x8005A944 (76 bytes): Apply__30CFullScreenPostEffectLinkEventCFP9CParticle
void* Level__9CParticle(void* particle);

void Apply__30CFullScreenPostEffectLinkEventCFP9CParticle(char* self, void* particle) {
    void* level = Level__9CParticle(particle);
    const SceneVirtualEntryArg& entry =
        (*reinterpret_cast<const SceneVirtualEntryArg**>(self + 0x28))[5];
    entry.call(self + entry.adjustment, level);
}
}

extern "C" {
// 0x8005A990 (92 bytes): ParseProperty__30CFullScreenPostEffectLinkEventFR15CTextFileParser
int ParseProperty__30CFullScreenPostEffectLinkEventFR15CTextFileParser(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__30CFullScreenPostEffectLinkEvent) != 0) {
        result = 1;
    } else {
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return result;
}
}

extern "C" {
// 0x8005A9EC (152 bytes): Apply__30CFullScreenPostEffectLinkEventCFR6CLevel
void Apply__30CFullScreenPostEffectLinkEventCFR6CLevel(char* self) {
    const unsigned int mask = *reinterpret_cast<const unsigned int*>(self + 0x2C);
    if (mask & 1) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[6];
        entry.call(self + entry.adjustment);
    } else if (mask & 2) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[7];
        entry.call(self + entry.adjustment);
    } else if (mask & 4) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[8];
        entry.call(self + entry.adjustment);
    } else if (mask & 8) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[9];
        entry.call(self + entry.adjustment);
    }
}
}

extern "C" {
// 0x8005AA84 (136 bytes): Stop__30CFullScreenPostEffectLinkEventCFR6CLevel
void Stop__30CFullScreenPostEffectLinkEventCFR6CLevel(char* self, char* level) {
    void* processing = _s_pPostProcessing__15CPostProcessing;
    const SceneEffectIdEntry& getId = (*reinterpret_cast<const SceneEffectIdEntry**>(self + 0x28))[10];
    int effectId = getId.call(self + getId.adjustment);
    char* effect = GetFullscreenEffect__15CPostProcessingFPCci(processing, effectId, -1);
    if (effect != 0) {
        const SceneIntVirtualCall& entry = (*reinterpret_cast<const SceneIntVirtualCall**>(effect + 0x20))[5];
        entry.call(effect + entry.adjustment, 0);
        DeleteEffect__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(*reinterpret_cast<void**>(level + 0x1F0), effect);
    }
}
}

extern "C" {
// 0x8005AB0C (120 bytes): Pause__30CFullScreenPostEffectLinkEventCFR6CLevel
void Pause__30CFullScreenPostEffectLinkEventCFR6CLevel(char* self) {
    void* processing = _s_pPostProcessing__15CPostProcessing;
    const SceneEffectIdEntry& getId = (*reinterpret_cast<const SceneEffectIdEntry**>(self + 0x28))[10];
    int effectId = getId.call(self + getId.adjustment);
    char* effect = GetEffect__15CPostProcessingFPCci(processing, effectId, -1);
    if (effect != 0) {
        const SceneIntVirtualCall& entry = (*reinterpret_cast<const SceneIntVirtualCall**>(effect + 0x20))[5];
        entry.call(effect + entry.adjustment, 2);
    }
}
}

extern "C" {
// 0x8005AB84 (120 bytes): Unpause__30CFullScreenPostEffectLinkEventCFR6CLevel
void Unpause__30CFullScreenPostEffectLinkEventCFR6CLevel(char* self) {
    void* processing = _s_pPostProcessing__15CPostProcessing;
    const SceneEffectIdEntry& getId = (*reinterpret_cast<const SceneEffectIdEntry**>(self + 0x28))[10];
    int effectId = getId.call(self + getId.adjustment);
    char* effect = GetEffect__15CPostProcessingFPCci(processing, effectId, -1);
    if (effect != 0) {
        const SceneIntVirtualCall& entry = (*reinterpret_cast<const SceneIntVirtualCall**>(effect + 0x20))[5];
        entry.call(effect + entry.adjustment, 1);
    }
}
}

extern "C" {
// 0x8005ABFC (12 bytes): EffectClassName__30CRadialBlurPostEffectLinkEventCFv
extern int s_pClassname__27CRadialBlurFullscreenEffect[2];
int EffectClassName__30CRadialBlurPostEffectLinkEventCFv() {
    return s_pClassname__27CRadialBlurFullscreenEffect[0];
}
}

extern "C" {
// 0x8005AC08 (100 bytes): __ct__30CRadialBlurPostEffectLinkEventFv
extern const char __vt__30CRadialBlurPostEffectLinkEvent[];

static inline void SceneClearFlagBytes(char* flags, char value) {
    flags[3] = value;
    flags[2] = value;
    flags[1] = value;
    flags[0] = value;
}

void* __ct__30CRadialBlurPostEffectLinkEventFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkEventFv(object);
    *reinterpret_cast<int*>(object + 0x2C) = 1;
    object[0x30] = 0;
    *reinterpret_cast<const void**>(object + 0x28) = __vt__30CRadialBlurPostEffectLinkEvent;
    SceneClearFlagBytes(object + 0x34, 0);
    return memory;
}
}

extern "C" {
// 0x8005AC6C (152 bytes): Apply__30CRadialBlurPostEffectLinkEventCFR6CLevel
void Apply__30CRadialBlurPostEffectLinkEventCFR6CLevel(char* self) {
    const unsigned int mask = *reinterpret_cast<const unsigned int*>(self + 0x2C);
    if (mask & 1) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[6];
        entry.call(self + entry.adjustment);
    } else if (mask & 2) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[7];
        entry.call(self + entry.adjustment);
    } else if (mask & 4) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[8];
        entry.call(self + entry.adjustment);
    } else if (mask & 8) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[9];
        entry.call(self + entry.adjustment);
    }
}
}

extern "C" {
// 0x8005AD04 (216 bytes): ParseProperty__30CRadialBlurPostEffectLinkEventFR15CTextFileParser
int ParseProperty__30CRadialBlurPostEffectLinkEventFR15CTextFileParser(CColorPostEffectLinkEvent* self, CPostEffectParser* parser) {
    int result = 0;
    unsigned int color = result;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__30CRadialBlurPostEffectLinkEvent)) {
        result = 1;
    } else if (parser->GetNamedColor(ColorKey(), &color)) {
        self->color.Set(color);
        result = 1;
    } else if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__30CFullScreenPostEffectLinkEvent)) {
        result = 1;
    } else {
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return result;
}
}

extern "C" {
// 0x8005ADDC (12 bytes): EffectClassName__34CPrismEdgedBlurPostEffectLinkEventCFv
extern const char* s_pClassname__31CPrismEdgedBlurFullscreenEffect;
const char* EffectClassName__34CPrismEdgedBlurPostEffectLinkEventCFv() {
    return s_pClassname__31CPrismEdgedBlurFullscreenEffect;
}
}

extern "C" {
// 0x8005ADE8 (100 bytes): __ct__34CPrismEdgedBlurPostEffectLinkEventFv
extern const char __vt__34CPrismEdgedBlurPostEffectLinkEvent[];

void* __ct__34CPrismEdgedBlurPostEffectLinkEventFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkEventFv(object);
    *reinterpret_cast<int*>(object + 0x2C) = 1;
    object[0x30] = 0;
    *reinterpret_cast<const void**>(object + 0x28) = __vt__34CPrismEdgedBlurPostEffectLinkEvent;
    SceneClearFlagBytes(object + 0x34, 0);
    return memory;
}
}

extern "C" {
// 0x8005AE4C (152 bytes): Apply__34CPrismEdgedBlurPostEffectLinkEventCFR6CLevel
void Apply__34CPrismEdgedBlurPostEffectLinkEventCFR6CLevel(char* self) {
    const unsigned int mask = *reinterpret_cast<const unsigned int*>(self + 0x2C);
    if (mask & 1) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[6];
        entry.call(self + entry.adjustment);
    } else if (mask & 2) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[7];
        entry.call(self + entry.adjustment);
    } else if (mask & 4) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[8];
        entry.call(self + entry.adjustment);
    } else if (mask & 8) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[9];
        entry.call(self + entry.adjustment);
    }
}
}

extern "C" {
// 0x8005AEE4 (216 bytes): ParseProperty__34CPrismEdgedBlurPostEffectLinkEventFR15CTextFileParser
int ParseProperty__34CPrismEdgedBlurPostEffectLinkEventFR15CTextFileParser(CColorPostEffectLinkEvent* self, CPostEffectParser* parser) {
    int result = 0;
    unsigned int color = result;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__34CPrismEdgedBlurPostEffectLinkEvent)) {
        result = 1;
    } else if (parser->GetNamedColor(ColorKey(), &color)) {
        self->color.Set(color);
        result = 1;
    } else if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__30CFullScreenPostEffectLinkEvent)) {
        result = 1;
    } else {
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return result;
}
}

extern "C" {
// 0x8005AFBC (12 bytes): EffectClassName__30CMotionBlurPostEffectLinkEventCFv
extern int s_pClassname__27CMotionBlurFullscreenEffect[2];
int EffectClassName__30CMotionBlurPostEffectLinkEventCFv() {
    return s_pClassname__27CMotionBlurFullscreenEffect[0];
}
}

extern "C" {
// No code of the game reads these
extern "C" {
extern const float lbl_8025C6A8 = 176.0f;
extern const float lbl_8025C6AC = 0.0f;
extern const float lbl_8025C6B0 = 255.0f;
}

// 0x8005AFC8 (88 bytes): __ct__30CMotionBlurPostEffectLinkEventFv
void* __ct__30CMotionBlurPostEffectLinkEventFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkEventFv(object);
    float defaultValue1 = 1.0f;
    *reinterpret_cast<int*>(object + 0x2C) = 1;
    *reinterpret_cast<unsigned char*>(object + 0x30) = 0;
    *reinterpret_cast<const void**>(object + 0x28) = __vt__30CMotionBlurPostEffectLinkEvent;
    *reinterpret_cast<float*>(object + 0x34) = defaultValue1;
    return memory;
}
}

extern "C" {
// 0x8005B020 (192 bytes): Start__30CMotionBlurPostEffectLinkEventCFR6CLevel
void Start__30CMotionBlurPostEffectLinkEventCFR6CLevel(CMotionBlurPostEffectLinkEvent* self, PostEffectLevel* level) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, 0, lbl_8025C520);
    FullScreenEffect* effect = Apply__30CLinkEventToGotoAnimationFrameCFP6CActorP6CActorP6CActor(self->EffectClassName());
    if (!effect) {
        effect = Alloc__27CMotionBlurFullscreenEffectFv();
        PostProcessing()->AddFullscreenEffect(effect);
    }
    reinterpret_cast<BlurEffect*>(effect)->amount = self->amount;
    if (self->behind & 1)
        AddEffect__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(level->postEffects, effect);
    else
        DeleteAllEffectsExcept__12CPostEffectsFPQ215CPostProcessing17CFullscreenEffect(level->postEffects, effect);
}
}

extern "C" {
// 0x8005B0E0 (152 bytes): Apply__30CMotionBlurPostEffectLinkEventCFR6CLevel
void Apply__30CMotionBlurPostEffectLinkEventCFR6CLevel(char* self) {
    const unsigned int mask = *reinterpret_cast<const unsigned int*>(self + 0x2C);
    if (mask & 1) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[6];
        entry.call(self + entry.adjustment);
    } else if (mask & 2) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[7];
        entry.call(self + entry.adjustment);
    } else if (mask & 4) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[8];
        entry.call(self + entry.adjustment);
    } else if (mask & 8) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[9];
        entry.call(self + entry.adjustment);
    }
}
}

extern "C" {
// 0x8005B178 (120 bytes): ParseProperty__30CMotionBlurPostEffectLinkEventFR15CTextFileParser
int ParseProperty__30CMotionBlurPostEffectLinkEventFR15CTextFileParser(void* self, void* parser) {
    int result;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__30CMotionBlurPostEffectLinkEvent) != 0 ||
        GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__30CFullScreenPostEffectLinkEvent) != 0) {
        result = 1;
    } else {
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return result;
}
}

extern "C" {
// 0x8005B1F0 (12 bytes): EffectClassName__34CGaussianFilterPostEffectLinkEventCFv
const char* EffectClassName__34CGaussianFilterPostEffectLinkEventCFv() {
    return lbl_8025C540;
}
}

extern "C" {
// 0x8005B1FC (100 bytes): __ct__34CGaussianFilterPostEffectLinkEventFv
void* __ct__34CGaussianFilterPostEffectLinkEventFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkEventFv(object);
    float defaultValue1 = 1.0f;
    *reinterpret_cast<int*>(object + 0x38) = 0x40;
    *reinterpret_cast<int*>(object + 0x2C) = 1;
    *reinterpret_cast<unsigned char*>(object + 0x30) = 0;
    *reinterpret_cast<const void**>(object + 0x28) = __vt__34CGaussianFilterPostEffectLinkEvent;
    *reinterpret_cast<float*>(object + 0x34) = defaultValue1;
    *reinterpret_cast<int*>(object + 0x3C) = 0x40;
    return memory;
}
}

extern "C" {
// 0x8005B260 (4 bytes): Start__34CGaussianFilterPostEffectLinkEventCFR6CLevel
void Start__34CGaussianFilterPostEffectLinkEventCFR6CLevel() {
}
}

extern "C" {
// 0x8005B264 (152 bytes): Apply__34CGaussianFilterPostEffectLinkEventCFR6CLevel
void Apply__34CGaussianFilterPostEffectLinkEventCFR6CLevel(char* self) {
    const unsigned int mask = *reinterpret_cast<const unsigned int*>(self + 0x2C);
    if (mask & 1) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[6];
        entry.call(self + entry.adjustment);
    } else if (mask & 2) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[7];
        entry.call(self + entry.adjustment);
    } else if (mask & 4) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[8];
        entry.call(self + entry.adjustment);
    } else if (mask & 8) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[9];
        entry.call(self + entry.adjustment);
    }
}
}

extern "C" {
// 0x8005B2FC (120 bytes): ParseProperty__34CGaussianFilterPostEffectLinkEventFR15CTextFileParser
int ParseProperty__34CGaussianFilterPostEffectLinkEventFR15CTextFileParser(void* self, void* parser) {
    int result;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__34CGaussianFilterPostEffectLinkEvent) != 0 ||
        GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__30CFullScreenPostEffectLinkEvent) != 0) {
        result = 1;
    } else {
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return result;
}
}

extern "C" {
// 0x8005B374 (12 bytes): EffectClassName__29CWaterWarpPostEffectLinkEventCFv
extern int s_pClassname__26CWaterWarpFullscreenEffect[2];
int EffectClassName__29CWaterWarpPostEffectLinkEventCFv() {
    return s_pClassname__26CWaterWarpFullscreenEffect[0];
}
}

extern "C" {
// 0x8005B380 (116 bytes): __ct__29CWaterWarpPostEffectLinkEventFv
extern const char __vt__29CWaterWarpPostEffectLinkEvent[];

void* __ct__29CWaterWarpPostEffectLinkEventFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkEventFv(object);
    *reinterpret_cast<int*>(object + 0x2C) = 1;
    object[0x30] = 0;
    *reinterpret_cast<const void**>(object + 0x28) = __vt__29CWaterWarpPostEffectLinkEvent;
    SceneClearFlagBytes(object + 0x34, 0);
    *reinterpret_cast<float*>(object + 0x38) = 0.0f;
    *reinterpret_cast<float*>(object + 0x3C) = 0.0f;
    return memory;
}
}

extern "C" {
// 0x8005B3F4 (152 bytes): Apply__29CWaterWarpPostEffectLinkEventCFR6CLevel
void Apply__29CWaterWarpPostEffectLinkEventCFR6CLevel(char* self) {
    const unsigned int mask = *reinterpret_cast<const unsigned int*>(self + 0x2C);
    if (mask & 1) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[6];
        entry.call(self + entry.adjustment);
    } else if (mask & 2) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[7];
        entry.call(self + entry.adjustment);
    } else if (mask & 4) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[8];
        entry.call(self + entry.adjustment);
    } else if (mask & 8) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[9];
        entry.call(self + entry.adjustment);
    }
}
}

extern "C" {
// 0x8005B48C (216 bytes): ParseProperty__29CWaterWarpPostEffectLinkEventFR15CTextFileParser
int ParseProperty__29CWaterWarpPostEffectLinkEventFR15CTextFileParser(CColorPostEffectLinkEvent* self, CPostEffectParser* parser) {
    int result = 0;
    unsigned int color = result;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__29CWaterWarpPostEffectLinkEvent)) {
        result = 1;
    } else if (parser->GetNamedColor(ColorKey(), &color)) {
        self->color.Set(color);
        result = 1;
    } else if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__30CFullScreenPostEffectLinkEvent)) {
        result = 1;
    } else {
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return result;
}
}

extern "C" {
// 0x8005B564 (12 bytes): EffectClassName__28CSuckHolePostEffectLinkEventCFv
extern int s_pClassname__25CSuckHoleFullscreenEffect[2];
int EffectClassName__28CSuckHolePostEffectLinkEventCFv() {
    return s_pClassname__25CSuckHoleFullscreenEffect[0];
}
}

extern "C" {
// 0x8005B570 (112 bytes): __ct__28CSuckHolePostEffectLinkEventFv
extern const char __vt__28CSuckHolePostEffectLinkEvent[];

void* __ct__28CSuckHolePostEffectLinkEventFv(void* memory) {
    char* object = static_cast<char*>(memory);
    __ct__10CLinkEventFv(object);
    *reinterpret_cast<int*>(object + 0x2C) = 1;
    object[0x30] = 0;
    *reinterpret_cast<const void**>(object + 0x28) = __vt__28CSuckHolePostEffectLinkEvent;
    *reinterpret_cast<int*>(object + 0x3C) = 0;
    *reinterpret_cast<float*>(object + 0x40) = 0.0f;
    *reinterpret_cast<float*>(object + 0x34) = 0.5f;
    *reinterpret_cast<float*>(object + 0x38) = 0.5f;
    return memory;
}
}

extern "C" {
// 0x8005B5E0 (152 bytes): Apply__28CSuckHolePostEffectLinkEventCFR6CLevel
void Apply__28CSuckHolePostEffectLinkEventCFR6CLevel(char* self) {
    const unsigned int mask = *reinterpret_cast<const unsigned int*>(self + 0x2C);
    if (mask & 1) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[6];
        entry.call(self + entry.adjustment);
    } else if (mask & 2) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[7];
        entry.call(self + entry.adjustment);
    } else if (mask & 4) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[8];
        entry.call(self + entry.adjustment);
    } else if (mask & 8) {
        const SceneVirtualEntry& entry = (*reinterpret_cast<SceneVirtualEntry**>(self + 0x28))[9];
        entry.call(self + entry.adjustment);
    }
}
}

extern "C" {
// 0x8005B678 (120 bytes): ParseProperty__28CSuckHolePostEffectLinkEventFR15CTextFileParser
int ParseProperty__28CSuckHolePostEffectLinkEventFR15CTextFileParser(void* self, void* parser) {
    int result;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__28CSuckHolePostEffectLinkEvent) != 0 ||
        GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, MemberProperties__30CFullScreenPostEffectLinkEvent) != 0) {
        result = 1;
    } else {
        result = ParseProperty__10CLinkEventFR15CTextFileParser(self, parser);
    }
    return result;
}
}
