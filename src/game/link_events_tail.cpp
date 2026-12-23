// Vexx (GJXP51) - link events, last part of scene_particles_link_events_suite: 0x80065FE8 - 0x8006C578.
// The original source file continues into the next suite (its other inline functions are there).

#include "game/particles_tail_types.hpp"

extern "C" {
extern CGame* _g_Game;
extern char* m_EmptyData__Q25x_std6string;
extern int lbl_803078F4[2];

void* __nw__FUi(unsigned int);
void __builtin_delete(void*);
void* __nw__19CGameClassAllocatorUi(unsigned int size);
void __dl__19CGameClassAllocatorPv(void*);
void Delete__Q25x_std6stringFv(LinkString*);
void clear__Q25x_std6stringFv(LinkString*);
void __as__Q25x_std6stringFRCQ25x_std6string(LinkString*, const LinkString*);
int x_stricmp__FPCcT0(const char*, const char*);

void NarrateLink__5CGameFP6CActorPCce(CGame*, CActor*, const char*, ...);
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
int fn_8004671C(void* histories, unsigned int id);                                        // CHistories::Value
void fn_80043B9C(CGame*, unsigned int id, int value, int mode, int, int notify, CLevel*); // CGame::SetHistoryItem
void fn_80043C28(CGame*, unsigned int id, int value, int notify, CLevel*);                // CGame::AddToHistoryItem
CLevel* FindLevelByFileName__5CGameCFPCc(CGame*, const char*);

int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser*, void*, const CProperty*);
int fn_800588B4(void* event, CTextFileParser*); // CLinkEvent::ParseProperty
void fn_80059CCC(void* event);                  // CLinkEvent::CLinkEvent
void fn_80059D54(void* event, int flags);       // CLinkEvent::~CLinkEvent
int fn_80045EFC(void* item, CTextFileParser*, const char* fileKey, const char* itemKey); // CHistoryItem::ParseProperty

void SetActive__6CActorFi(CActor*, int);
void SetRendered__6CActorFi(CActor*, int);
void SetCollides__6CActorFi(CActor*, int);
void SetPosition__6CActorFRC7vector3(CActor*, const LinkVector3*);
void fn_800BC8E4(CActor*, float seconds); // hides the actor
void fn_800D3F98(CActor*, float seconds); // CActor::SetTimer
void fn_800D3EC8(CActor*, CActor*, int, void*, void*);
void fn_800CFCE4(CActor*, int, int, int, int, int, float, float);

void* fn_80052D48(void* fragments, const char* name); // CLevelFragments::FindByNickName
void SetUpdated__14CLevelFragmentFi(void* fragment, int);
void SetRendered__14CLevelFragmentFi(void* fragment, int);
void fn_80052A14(void* fragment);
void fn_80052AB8(void* fragment); // CLevelFragment::Unload
void SetIsAlive__9CParticleFi(void*, int);
void fn_8009D1A0(void*);
extern const CProperty lbl_8025D530, lbl_8025D5FC, lbl_8025D6B4;
extern const char lbl_802A9368[], lbl_802A9998[], lbl_802A99C8[], lbl_802A99F8[], lbl_802A9A28[], lbl_802A9A58[], lbl_802A9A88[],
    lbl_802A9AB8[], lbl_802A9AE8[], lbl_802A9B48[], lbl_802A9B78[], lbl_802A9BA8[], lbl_802A9BD8[], lbl_802A8FD8[];
}

// Allocation and constructor entry points used by the link factories below.
extern "C" {
void* fn_80070698(void* memory);
void* fn_8006C578(void* memory);
void* fn_8006C640(void* memory);
void* fn_8006C758(void* memory);
void* fn_8006C918(void* memory);
void* fn_8006CB84(void* memory, int);
void* fn_8006CD10(void* memory);
void* fn_80070358(void* memory);
void* fn_8006CDF4(void* memory);
void* fn_8006CEAC(void* memory);
void* fn_8006D014(void* memory);
void* fn_8006D140(void* memory);
void* fn_8006D1F8(void* memory);
void* fn_8006D2F8(void* memory);
void* fn_8006D3C0(void* memory);
void* fn_8006D510(void* memory);
void* fn_8006D610(void* memory);
void* fn_8006D7FC(void* memory);
void* fn_8006D978(void* memory);
void* fn_8006DA18(void* memory);
void* fn_8006DAD4(void* memory);
void* fn_8006DCB4(void* memory);
void* fn_8006DE7C(void* memory);
void* fn_8006E01C(void* memory);
void* fn_8006E1DC(void* memory);
void* fn_8006E2D4(void* memory);
void* fn_8006E3B0(void* memory);
void* fn_8006E560(void* memory);
void* fn_8006E6DC(void* memory);
void* fn_8006E8C8(void* memory);
void* fn_8006EA94(void* memory);
void* fn_8006EB84(void* memory);
void* fn_8006ED00(void* memory);
void* fn_8006EE1C(void* memory);
void* fn_8006EF74(void* memory);
void* fn_8006F030(void* memory);
void* fn_8006F0E4(void* memory);
void* fn_8006F36C(void* memory);
void* fn_8006F538(void* memory);
void* fn_8006F698(void* memory);
void* fn_8006F808(void* memory);
void* fn_8006F8C4(void* memory);
void* fn_8006F978(void* memory);
void* fn_8006FA88(void* memory);
void* fn_8006FB34(void* memory);
void* fn_8006FC50(void* memory);
void* fn_8006FD0C(void* memory);
void* fn_8006F210(void* memory);
void* fn_8006FEA8(void* memory);
void* fn_8006FD6C(void* memory);
void* fn_800701EC(void* memory);
void* fn_80070438(void* memory);
void* fn_80070604(void* memory);
void* fn_800707DC(void* memory);
void* fn_8006165C(void* memory);
void* fn_80064774(void* memory);
void* fn_80069C5C(void* memory);
}

struct CLinkEventToActivate;
struct CLinkEventToChangeCollisionData;
struct CLinkEventToChangeVisibilityData;
struct CLinkEventToPlayAnimation;
struct CLinkEventToStartOrStopTimer;
struct CLinkEventToTurnOnOrOff;
struct CTimerLinkEvent;

extern "C" {
CLinkEvent* fn_8006C338(CLinkEvent*);
CLinkEventToPlayAnimation* fn_8006C3D0(CLinkEventToPlayAnimation*, int);
CTimerLinkEvent* fn_8006BE90(CTimerLinkEvent*);
}

struct CLinkEventToChangeCamera : CLinkEvent {
    int field2C;
    int field30;
    float field34;
    float field38;
    float field3C;
    float field40;
    float field44;
    float field48;
    float field4C;
    float field50;
    float field54;
    float field58;
    int field5C;
    float field60;
    float field64;
    int field68;
    float field6C;
    float field70;
    float field74;
    float field78;
    float field7C;
    float field80;
};

extern "C" {
// 0x80066FB8 (196 bytes): CLinkEventToChangeCamera::CLinkEventToChangeCamera
CLinkEventToChangeCamera* fn_80066FB8(CLinkEventToChangeCamera* self) {
    fn_80059CCC(self);
    self->field2C = 0;
    self->field30 = 0;
    self->field34 = 1.0f;
    self->field38 = -1.0f;
    self->field3C = -1.0f;
    self->field40 = -1.0f;
    self->field44 = -1.0f;
    self->field48 = -1.0f;
    self->field4C = -1.0f;
    self->field50 = -1.0f;
    self->field54 = 1.0f;
    self->field58 = 0.0f;
    self->field60 = 0.0f;
    self->field64 = 0.0f;
    self->field6C = 0.0f;
    self->vtable = lbl_802A9368;
    self->field5C = 0;
    self->field68 = 1;
    self->field70 = 0.0f;
    self->field74 = -1.0f;
    self->field78 = 0.1f;
    self->field80 = 1.0f;
    self->field7C = 90.0f;
    return self;
}
}

class CLinkEventToChangeFog : public CLinkEvent {
    unsigned int changes;
    unsigned int flags;
    float thickness;
    float nearDistance;
    float farDistance;
    LinkColor color;

public:
    void Apply(CActor*, CActor*, CActor* target) const;
};

extern "C" {
void SetFlags__4CFogFUi(CFogState*, unsigned int);
void fn_8012626C(CFogState*, float nearDistance, float farDistance); // CFog::SetDesiredDistances
void fn_80126250(CFogState*, float thickness);                       // CFog::SetDesiredThickness
void fn_801262D4(CFogState*, LinkColor color);                       // CFog::SetDesiredColor
}

// 0x80069480 (276 bytes): CLinkEventToChangeFog::Apply
void CLinkEventToChangeFog::Apply(CActor*, CActor*, CActor* target) const {
    CLevel* level = target->level;
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Fog");
    CFogState* fog = &level->fog;
    if (changes & 1) {
        SetFlags__4CFogFUi(fog, flags);
    }
    if (changes & 2) {
        SetFlags__4CFogFUi(fog, fog->flags | flags);
    }
    if (changes & 4) {
        SetFlags__4CFogFUi(fog, fog->flags & ~flags);
    }
    if (changes & 8) {
        fn_8012626C(fog, nearDistance, fog->farDistance);
    }
    if (changes & 0x10) {
        fn_8012626C(fog, fog->nearDistance, farDistance);
    }
    if (changes & 0x20) {
        fn_80126250(fog, thickness);
    }
    if (changes & 0x40) {
        fn_801262D4(fog, color);
    }
}

struct CLinkEventToProcessSound : CLinkEvent {
    unsigned int categories;
    LinkVolume volume;
};

struct SoundCategoryOptions {
    int value;
    SoundCategoryOptions(int v) : value(v) {}
};

extern "C" void fn_80082360(void* sounds, int category, const SoundCategoryOptions&, float); // CSounds::SetCategoryValue

extern "C" {
// 0x80069594 (372 bytes): CLinkEventToProcessSound::Apply
void fn_80069594(const CLinkEventToProcessSound* self, CActor*, CActor*, CActor* target) {
    if (target == 0 || self->categories == 0) {
        return;
    }
    CLevel* level = target->level;
    if (level == 0) {
        return;
    }
    float value = self->volume.Get(target);
    if (self->categories & 2) {
        fn_80082360(level->sounds, 1, 0, value);
    }
    if (self->categories & 4) {
        fn_80082360(level->sounds, 2, 0, value);
    }
    if (self->categories & 8) {
        fn_80082360(level->sounds, 3, 0, value);
    }
    if (self->categories & 1) {
        fn_80082360(level->sounds, 0, 0, value);
    }
    if (self->categories & 0x10) {
        fn_80082360(level->sounds, 4, 0, value);
    }
    if (self->categories & 0x20) {
        fn_80082360(level->sounds, 5, 0, value);
    }
}
}

struct CLinkEventToChangeKeySequence : CLinkEvent {
    unsigned int changes;
    LinkString sequence;
};

extern "C" {
int fn_800FE838(void* keys, const char*);  // CActorKeySequence::AddToSequence
void fn_800FEA58(void* keys, const char*); // CActorKeySequence::SetSequence
void fn_800FE914(void* keys, const char*); // CActorKeySequence::AddToTriggerSequence
void fn_800FE9C4(void* keys, const char*); // CActorKeySequence::SetTriggerSequence

// 0x80069708 (348 bytes): CLinkEventToChangeKeySequence::Apply
void fn_80069708(const CLinkEventToChangeKeySequence* self, CActor* source, CActor*, CActor* target) {
    if (target->KeySequence() == 0) {
        LogWarning__5CGameFPCce(_g_Game, "Target of 'Key sequence' event was not set up with a key sequence.");
        return;
    }
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Key sequence");
    int completed = 0;
    void* keys = target->KeySequence();
    if (self->changes & 2) {
        fn_800FEA58(keys, 0);
    }
    if (self->changes & 1) {
        completed = fn_800FE838(keys, self->sequence.data);
    }
    if (self->changes & 4) {
        fn_800FEA58(keys, self->sequence.data);
    }
    if (self->changes & 0x10) {
        fn_800FE9C4(keys, 0);
    }
    if (self->changes & 8) {
        fn_800FE914(keys, self->sequence.data);
    }
    if (self->changes & 0x20) {
        fn_800FE9C4(keys, self->sequence.data);
    }
    if (completed) {
        target->SendMessage(27, source, 0);
    }
}
}

struct CVideoStreamLinkEvent : CLinkEvent {
    int action;
    LinkString fileName;
    LinkVolume volume;
};

class CStreamingFiles {
public:
    char unknown00[0x6C];
    virtual void reserved01();
    virtual int OpenStream(int stream, const char* name);
};

struct CStreamingVideoManager {
    char unknown00[0x124];
    int stream;
};

extern "C" {
extern CStreamingVideoManager* lbl_802A4B48;
int fn_80084344(CStreamingVideoManager*, const char* name, float volume); // CStreamingVideoManager::Play
void fn_800843C0(CStreamingVideoManager*);                                // CStreamingVideoManager::Stop
void fn_80084508(CStreamingVideoManager*);
void fn_80084544(CStreamingVideoManager*);
void fn_800520A0(CLevel*); // CLevel::SetHandlerForEndOfVideoStream

// 0x80069864 (360 bytes): CVideoStreamLinkEvent::Apply
void fn_80069864(const CVideoStreamLinkEvent* self, CActor*, CActor*, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Video");
    CStreamingVideoManager* videos = lbl_802A4B48;
    if (videos == 0) {
        return;
    }
    switch (self->action) {
    case 0: {
        float volume = self->volume.Get(target);
        if (self->fileName.IsEmpty()) {
            fn_80084544(videos);
        } else {
            videos->stream = _g_Game->files->OpenStream(_g_Game->videoStream, self->fileName.data);
            if (fn_80084344(videos, self->fileName.data, volume)) {
                fn_800520A0(target->level);
            } else {
                LogWarning__5CGameFPCce(_g_Game, "Could not play video: %s", self->fileName.data);
            }
        }
        break;
    }
    case 1:
        fn_800843C0(videos);
        break;
    case 2:
        fn_80084508(videos);
        break;
    }
}
}

struct CCompiledCalculation {
    char unknown00[8];
};

struct CCalculatorLinkEvent : CLinkEvent {
    CCompiledCalculation calculation;
    int input;
    unsigned int history;
    char unknown3C[4];
    int counter;
    int machineChannel;
};

extern "C" {
void fn_800AF228(CCalculator* calculator, const CCompiledCalculation*, float input); // CCalculator::Calculate
float fn_801045CC(const CActor*, int channel);                                 // CMachinePartFormula::ChannelValue

// 0x800699CC (368 bytes): CCalculatorLinkEvent::Apply
void fn_800699CC(const CCalculatorLinkEvent* self, CActor*, CActor*, CActor* target) {
    CCalculator* calculator = target->level->calculator;
    float input;
    switch (self->input) {
    case 1: {
        unsigned int history = self->history;
        if (history == 0) {
            history = target->HistoryId();
        }
        if (history == 0) {
            input = 0.0f;
        } else {
            input = fn_8004671C(_g_Game->histories, history);
        }
        break;
    }
    case 2: {
        LinkTimerCounters* counters = target->Counters();
        int number = self->counter;
        if (counters == 0 || !counters->Has(number)) {
            LogWarning__5CGameFPCce(_g_Game, "Calculation uses non-existent counter %i", number);
            input = 0.0f;
        } else {
            input = counters->Value(number);
        }
        break;
    }
    case 3:
        input = fn_801045CC(target, self->machineChannel);
        break;
    case 0:
        input = 0.0f;
        break;
    default:
        input = 0.0f;
        break;
    }
    fn_800AF228(calculator, &self->calculation, input);
}
}

extern "C" {
extern const CProperty lbl_8025FEB4;
int AddOpcodesAndConstants(CCompiledCalculation*, const char* text);

// 0x80069B3C (288 bytes): CCalculatorLinkEvent::ParseProperty
int fn_80069B3C(CCalculatorLinkEvent* self, CTextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025FEB4)) {
        parsed = 1;
    } else if (parser->IsProperty("F")) {
        if (!AddOpcodesAndConstants(&self->calculation, parser->Value())) {
            LogWarning__5CGameFPCce(_g_Game, "Cannot compile calculation: %s", parser->Value());
        }
    } else if (fn_80045EFC(&self->history, parser, "hf", "hi")) {
        parsed = 1;
    } else {
        parsed = fn_800588B4(self, parser);
    }
    return parsed;
}
}

extern "C" {
// 0x8006AFA8 (48 bytes): fn_8006AFA8
void fn_8006AFA8(int initialize, int priority) {
    if (priority != 0xFFFF) {
        return;
    }
    if (initialize != 0) {
        lbl_803078F4[0] = 0;
        lbl_803078F4[1] = 0;
    }
}
}

extern "C" {
// 0x8006AFD8 (68 bytes): fn_8006AFD8
void* fn_8006AFD8() {
    char* event = static_cast<char*>(__nw__19CGameClassAllocatorUi(0x30));
    fn_80059CCC(event);
    *reinterpret_cast<const void**>(event + 0x28) = lbl_802A9BA8;
    return event;
}
}

extern "C" {
// 0x8006B01C (68 bytes): fn_8006B01C
void* fn_8006B01C() {
    char* event = static_cast<char*>(__nw__19CGameClassAllocatorUi(0x2C));
    fn_80059CCC(event);
    *reinterpret_cast<const void**>(event + 0x28) = lbl_802A9B78;
    return event;
}
}

extern "C" {
// 0x8006B060 (40 bytes): fn_8006B060
void* fn_8006B060() {
    return fn_80070698(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B088 (40 bytes): fn_8006B088
void* fn_8006B088() {
    return fn_8006BE90(static_cast<CTimerLinkEvent*>(__nw__19CGameClassAllocatorUi(0x34)));
}
}

extern "C" {
// 0x8006B0B0 (40 bytes): fn_8006B0B0
void* fn_8006B0B0() {
    return fn_8006C338(static_cast<CLinkEvent*>(__nw__19CGameClassAllocatorUi(0x2C)));
}
}

extern "C" {
// 0x8006B0D8 (44 bytes): fn_8006B0D8
void* fn_8006B0D8() {
    return fn_8006C3D0(static_cast<CLinkEventToPlayAnimation*>(__nw__19CGameClassAllocatorUi(0x30)), -1);
}
}

extern "C" {
// 0x8006B104 (40 bytes): fn_8006B104
void* fn_8006B104() {
    return fn_8006165C(__nw__19CGameClassAllocatorUi(0x8C));
}
}

extern "C" {
// 0x8006B12C (40 bytes): fn_8006B12C
void* fn_8006B12C() {
    return fn_8006C578(__nw__19CGameClassAllocatorUi(0x40));
}
}

extern "C" {
// 0x8006B154 (40 bytes): fn_8006B154
void* fn_8006B154() {
    return fn_8006C640(__nw__19CGameClassAllocatorUi(0x30));
}
}

extern "C" {
// 0x8006B17C (40 bytes): fn_8006B17C
void* fn_8006B17C() {
    return fn_8006C758(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B1A4 (40 bytes): fn_8006B1A4
void* fn_8006B1A4() {
    return fn_8006C918(__nw__19CGameClassAllocatorUi(0x4C));
}
}

extern "C" {
// 0x8006B1CC (44 bytes): fn_8006B1CC
void* fn_8006B1CC() {
    return fn_8006CB84(__nw__19CGameClassAllocatorUi(0x30), 0);
}
}

extern "C" {
// 0x8006B1F8 (40 bytes): fn_8006B1F8
void* fn_8006B1F8() {
    return fn_8006CD10(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B220 (40 bytes): fn_8006B220
void* fn_8006B220() {
    return fn_80070358(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x8006B248 (40 bytes): fn_8006B248
void* fn_8006B248() {
    return fn_8006CDF4(__nw__19CGameClassAllocatorUi(0x40));
}
}

extern "C" {
// 0x8006B270 (40 bytes): fn_8006B270
void* fn_8006B270() {
    return fn_8006CEAC(__nw__19CGameClassAllocatorUi(0x30));
}
}

extern "C" {
// 0x8006B298 (40 bytes): fn_8006B298
void* fn_8006B298() {
    return fn_8006D014(__nw__19CGameClassAllocatorUi(0xB8));
}
}

extern "C" {
// 0x8006B2C0 (40 bytes): fn_8006B2C0
void* fn_8006B2C0() {
    return fn_8006D140(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x8006B2E8 (40 bytes): fn_8006B2E8
void* fn_8006B2E8() {
    return fn_8006D1F8(__nw__19CGameClassAllocatorUi(0x40));
}
}

extern "C" {
// 0x8006B310 (40 bytes): fn_8006B310
void* fn_8006B310() {
    return fn_8006D2F8(__nw__19CGameClassAllocatorUi(0x60));
}
}

extern "C" {
// 0x8006B338 (40 bytes): fn_8006B338
void* fn_8006B338() {
    return fn_8006D3C0(__nw__19CGameClassAllocatorUi(0x68));
}
}

extern "C" {
// 0x8006B360 (40 bytes): fn_8006B360
void* fn_8006B360() {
    return fn_80064774(__nw__19CGameClassAllocatorUi(0x74));
}
}

extern "C" {
// 0x8006B388 (40 bytes): fn_8006B388
void* fn_8006B388() {
    return fn_8006D510(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x8006B3B0 (40 bytes): fn_8006B3B0
void* fn_8006B3B0() {
    return fn_8006D610(__nw__19CGameClassAllocatorUi(0x54));
}
}

extern "C" {
// 0x8006B3D8 (40 bytes): fn_8006B3D8
void* fn_8006B3D8() {
    return fn_8006D7FC(__nw__19CGameClassAllocatorUi(0x40));
}
}

extern "C" {
// 0x8006B400 (40 bytes): fn_8006B400
void* fn_8006B400() {
    return fn_8006D978(__nw__19CGameClassAllocatorUi(0x30));
}
}

extern "C" {
// 0x8006B428 (40 bytes): fn_8006B428
void* fn_8006B428() {
    return fn_8006DA18(__nw__19CGameClassAllocatorUi(0x48));
}
}

extern "C" {
// 0x8006B450 (40 bytes): fn_8006B450
void* fn_8006B450() {
    return fn_8006DAD4(__nw__19CGameClassAllocatorUi(0x50));
}
}

extern "C" {
// 0x8006B478 (40 bytes): fn_8006B478
void* fn_8006B478() {
    return fn_8006DCB4(__nw__19CGameClassAllocatorUi(0x58));
}
}

extern "C" {
// 0x8006B4A0 (40 bytes): fn_8006B4A0
void* fn_8006B4A0() {
    return fn_8006DE7C(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x8006B4C8 (40 bytes): fn_8006B4C8
void* fn_8006B4C8() {
    return fn_8006E01C(__nw__19CGameClassAllocatorUi(0x2C));
}
}

extern "C" {
// 0x8006B4F0 (40 bytes): fn_8006B4F0
void* fn_8006B4F0() {
    return fn_8006E1DC(__nw__19CGameClassAllocatorUi(0x40));
}
}

extern "C" {
// 0x8006B518 (40 bytes): fn_8006B518
void* fn_8006B518() {
    return fn_8006E2D4(__nw__19CGameClassAllocatorUi(0x30));
}
}

extern "C" {
// 0x8006B540 (40 bytes): fn_8006B540
void* fn_8006B540() {
    return fn_8006E3B0(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x8006B568 (40 bytes): fn_8006B568
void* fn_8006B568() {
    return fn_8006E560(__nw__19CGameClassAllocatorUi(0x3C));
}
}

extern "C" {
// 0x8006B590 (40 bytes): fn_8006B590
void* fn_8006B590() {
    return fn_8006E6DC(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B5B8 (40 bytes): fn_8006B5B8
void* fn_8006B5B8() {
    return fn_8006E8C8(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B5E0 (40 bytes): fn_8006B5E0
void* fn_8006B5E0() {
    return fn_80066FB8(static_cast<CLinkEventToChangeCamera*>(__nw__19CGameClassAllocatorUi(0x84)));
}
}

extern "C" {
// 0x8006B608 (40 bytes): fn_8006B608
void* fn_8006B608() {
    return fn_8006EA94(__nw__19CGameClassAllocatorUi(0x30));
}
}

extern "C" {
// 0x8006B630 (40 bytes): fn_8006B630
void* fn_8006B630() {
    return fn_8006EB84(__nw__19CGameClassAllocatorUi(0x44));
}
}

extern "C" {
// 0x8006B658 (40 bytes): fn_8006B658
void* fn_8006B658() {
    return fn_8006ED00(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x8006B680 (40 bytes): fn_8006B680
void* fn_8006B680() {
    return fn_8006EE1C(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B6A8 (40 bytes): fn_8006B6A8
void* fn_8006B6A8() {
    return fn_8006EF74(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B6D0 (40 bytes): fn_8006B6D0
void* fn_8006B6D0() {
    return fn_8006F030(__nw__19CGameClassAllocatorUi(0x3C));
}
}

extern "C" {
// 0x8006B6F8 (40 bytes): fn_8006B6F8
void* fn_8006B6F8() {
    return fn_8006F0E4(__nw__19CGameClassAllocatorUi(0x5C));
}
}

extern "C" {
// 0x8006B720 (40 bytes): fn_8006B720
void* fn_8006B720() {
    return fn_8006F36C(__nw__19CGameClassAllocatorUi(0x58));
}
}

extern "C" {
// 0x8006B748 (40 bytes): fn_8006B748
void* fn_8006B748() {
    return fn_8006F538(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x8006B770 (40 bytes): fn_8006B770
void* fn_8006B770() {
    return fn_8006F698(__nw__19CGameClassAllocatorUi(0x3C));
}
}

extern "C" {
// 0x8006B798 (40 bytes): fn_8006B798
void* fn_8006B798() {
    return fn_8006F808(__nw__19CGameClassAllocatorUi(0x64));
}
}

extern "C" {
// 0x8006B7C0 (40 bytes): fn_8006B7C0
void* fn_8006B7C0() {
    return fn_8006F8C4(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B7E8 (40 bytes): fn_8006B7E8
void* fn_8006B7E8() {
    return fn_8006F978(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B810 (40 bytes): fn_8006B810
void* fn_8006B810() {
    return fn_8006FA88(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x8006B838 (40 bytes): fn_8006B838
void* fn_8006B838() {
    return fn_8006FB34(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B860 (40 bytes): fn_8006B860
void* fn_8006B860() {
    return fn_8006FC50(__nw__19CGameClassAllocatorUi(0x3C));
}
}

extern "C" {
// 0x8006B888 (40 bytes): fn_8006B888
void* fn_8006B888() {
    return fn_8006FD0C(__nw__19CGameClassAllocatorUi(0x48));
}
}

extern "C" {
// 0x8006B8B0 (40 bytes): fn_8006B8B0
void* fn_8006B8B0() {
    return fn_8006F210(__nw__19CGameClassAllocatorUi(0x54));
}
}

extern "C" {
// 0x8006B8D8 (40 bytes): fn_8006B8D8
void* fn_8006B8D8() {
    return fn_80069C5C(__nw__19CGameClassAllocatorUi(0x58));
}
}

extern "C" {
// 0x8006B900 (40 bytes): fn_8006B900
void* fn_8006B900() {
    return fn_8006FEA8(__nw__19CGameClassAllocatorUi(0x40));
}
}

extern "C" {
// 0x8006B928 (40 bytes): fn_8006B928
void* fn_8006B928() {
    return fn_8006FD6C(__nw__19CGameClassAllocatorUi(0x44));
}
}

extern "C" {
// 0x8006B950 (40 bytes): fn_8006B950
void* fn_8006B950() {
    return fn_800701EC(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x8006B978 (40 bytes): fn_8006B978
void* fn_8006B978() {
    return fn_80070438(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8006B9A0 (40 bytes): fn_8006B9A0
void* fn_8006B9A0() {
    return fn_80070604(__nw__19CGameClassAllocatorUi(0x4C));
}
}

extern "C" {
// 0x8006B9C8 (40 bytes): fn_8006B9C8
void* fn_8006B9C8() {
    return fn_800707DC(__nw__19CGameClassAllocatorUi(0x30));
}
}

typedef void (CActor::*ActorCall)();
typedef void (CActor::*ActorCallWithValue)(float);

struct CLinkEventToCallFunction : CLinkEvent {
    ActorCall call;
    ActorCallWithValue callWithValue;
    float value;
};

extern "C" {
void fn_8006BA98(CLinkEventToCallFunction* self);

// 0x8006B9F0 (84 bytes): CLinkEventToCallFunction::CLinkEventToCallFunction(call)
CLinkEventToCallFunction* fn_8006B9F0(CLinkEventToCallFunction* self, ActorCall call) {
    fn_80059CCC(self);
    self->vtable = lbl_802A9BD8;
    fn_8006BA98(self);
    self->call = call;
    return self;
}
}

extern "C" {
// 0x8006BA44 (84 bytes): CLinkEventToCallFunction::CLinkEventToCallFunction(callWithValue)
CLinkEventToCallFunction* fn_8006BA44(CLinkEventToCallFunction* self, ActorCallWithValue call) {
    fn_80059CCC(self);
    self->vtable = lbl_802A9BD8;
    fn_8006BA98(self);
    self->callWithValue = call;
    return self;
}
}

extern "C" {
// 0x8006BA98 (28 bytes): CLinkEventToCallFunction clears both calls
void fn_8006BA98(CLinkEventToCallFunction* self) {
    self->call = 0;
    self->callWithValue = 0;
}
}

extern "C" {
// 0x8006BAB4 (92 bytes): fn_8006BAB4

int fn_8006BAB4(void* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D530) != 0) {
        result = 1;
    } else {
        result = fn_800588B4(self, parser);
    }
    return result;
}
}

extern "C" {
// 0x8006BB10 (232 bytes): CLinkEventToCallFunction::Apply
void fn_8006BB10(const CLinkEventToCallFunction* self, CActor*, CActor*, CActor* target) {
    if (self->call != 0) {
        (target->*self->call)();
    }
    if (self->callWithValue != 0) {
        (target->*self->callWithValue)(self->value);
    }
}
}

extern "C" {
// 0x8006BBF8 (148 bytes): CLinkEventToDestroy::Apply
void fn_8006BBF8(const CLinkEvent*, CActor*, CActor*, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Remove");
    if (target->Has(0x4000)) {
        LogWarning__5CGameFPCce(_g_Game, "You must not remove a portal from a level: %s", target->name);
    } else {
        target->Remove();
    }
}
}

extern "C" {
// 0x8006BC8C (60 bytes): fn_8006BC8C
void fn_8006BC8C(const char* self, void* particle) {
    if (*reinterpret_cast<const unsigned int*>(self + 0x2C) & 1) {
        SetIsAlive__9CParticleFi(particle, 0);
    } else {
        fn_8009D1A0(particle);
    }
}
}

extern "C" {
// 0x8006BCC8 (100 bytes): CLinkEventToIntroduce::Apply
void fn_8006BCC8(const CLinkEvent*, CActor*, CActor* source, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Introduce from %s", source->name);
    fn_800D3EC8(source, target, 2, 0, 0);
}
}

struct CLinkEventToStartOrStopTimer : CLinkEvent {
    int start;
    float seconds;
};

extern "C" {
// 0x8006BD2C (80 bytes): CLinkEventToStartOrStopTimer::CLinkEventToStartOrStopTimer
CLinkEventToStartOrStopTimer* fn_8006BD2C(CLinkEventToStartOrStopTimer* self, int start) {
    fn_80059CCC(self);
    self->vtable = lbl_802A9B48;
    self->start = start;
    self->seconds = 0.0f;
    return self;
}
}

inline float LargerOf(const float& a, const float& b) { return a >= b ? a : b; }

extern "C" {
// 0x8006BD7C (184 bytes): CLinkEventToStartOrStopTimer::Apply
void fn_8006BD7C(const CLinkEventToStartOrStopTimer* self, CActor*, CActor*, CActor* target) {
    float seconds = 0.0f;
    if (self->start) {
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Start timer: %6.3fS", self->seconds);
        seconds = LargerOf(self->seconds, 0.0001f);
    } else {
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Stop timer");
    }
    fn_800D3F98(target, seconds);
}
}

extern "C" {
// 0x8006BE34 (92 bytes): CLinkEventToStartOrStopTimer::ParseProperty
int fn_8006BE34(CLinkEventToStartOrStopTimer* self, CTextFileParser* parser) {
    int parsed = 0;
    if (fn_800588B4(self, parser)) {
        parsed = 1;
        // The base class reads the time as the delay of the event.
        if (self->delay != 0.0f) {
            self->seconds = self->delay;
            self->delay = 0.0f;
        }
    }
    return parsed;
}
}

struct CTimerLinkEvent : CLinkEvent {
    int action;
    float seconds;
};

extern "C" {
// 0x8006BE90 (80 bytes): CTimerLinkEvent::CTimerLinkEvent
CTimerLinkEvent* fn_8006BE90(CTimerLinkEvent* self) {
    fn_80059CCC(self);
    self->vtable = lbl_802A9AE8;
    self->action = 0;
    self->seconds = 0.0f;
    return self;
}
}

extern "C" {
// 0x8006BEE0 (92 bytes): fn_8006BEE0

int fn_8006BEE0(void* self, CTextFileParser* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D5FC) != 0) {
        result = 1;
    } else {
        result = fn_800588B4(self, parser);
    }
    return result;
}
}

struct CLinkEventToActivate : CLinkEvent {
    int activate;
    float seconds;
    int continuePending;
};

extern "C" {
// 0x8006BF3C (88 bytes): CLinkEventToActivate::CLinkEventToActivate
CLinkEventToActivate* fn_8006BF3C(CLinkEventToActivate* self, int activate) {
    fn_80059CCC(self);
    self->vtable = lbl_802A9AB8;
    self->activate = activate;
    self->seconds = 0.0f;
    self->continuePending = 0;
    return self;
}
}

extern "C" {
// 0x8006BF94 (176 bytes): CLinkEventToActivate::ParseProperty
int fn_8006BF94(CLinkEventToActivate* self, CTextFileParser* parser) {
    int parsed;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D6B4)) {
        parsed = 1;
        if (parser->IsProperty("F") && self->continuePending) {
            LogWarning__5CGameFPCce(_g_Game,
                "Hide event has 'continue with pending events' flag - this is no longer supported.");
        }
    } else {
        parsed = fn_800588B4(self, parser);
    }
    return parsed;
}
}

extern "C" {
// 0x8006C044 (176 bytes): CLinkEventToActivate::Apply
void fn_8006C044(const CLinkEventToActivate* self, CActor*, CActor*, CActor* target) {
    if (self->activate) {
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Unhide");
        SetActive__6CActorFi(target, 1);
    } else {
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Hide");
        if (self->seconds > 0.0f) {
            fn_800BC8E4(target, self->seconds);
        } else {
            fn_800BC8E4(target, -1.0f);
        }
    }
}
}

struct CLinkEventToChangeVisibilityData : CLinkEvent {
    int visible;
};

extern "C" {
// 0x8006C0F4 (68 bytes): CLinkEventToChangeVisibilityData::CLinkEventToChangeVisibilityData
CLinkEventToChangeVisibilityData* fn_8006C0F4(CLinkEventToChangeVisibilityData* self, int visible) {
    fn_80059CCC(self);
    self->vtable = lbl_802A9A88;
    self->visible = visible;
    return self;
}
}

class CLinkEventToChangeVisibility : public CLinkEvent {
    int visible;

public:
    void Apply(void*, void*, CActor*);
};

// 0x8006C138 (108 bytes): CLinkEventToChangeVisibility::Apply
void CLinkEventToChangeVisibility::Apply(void*, void*, CActor* actor) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, actor, visible ? "Visible on" : "Visible off");
    SetRendered__6CActorFi(actor, visible);
}

struct CLinkEventToChangeCollisionData : CLinkEvent {
    int collides;
};

extern "C" {
// 0x8006C1A4 (68 bytes): CLinkEventToChangeCollisionData::CLinkEventToChangeCollisionData
CLinkEventToChangeCollisionData* fn_8006C1A4(CLinkEventToChangeCollisionData* self, int collides) {
    fn_80059CCC(self);
    self->vtable = lbl_802A9A58;
    self->collides = collides;
    return self;
}
}

class CLinkEventToChangeCollision : public CLinkEvent {
    int collides;

public:
    void Apply(void*, void*, CActor*);
};

// 0x8006C1E8 (108 bytes): CLinkEventToChangeCollision::Apply
void CLinkEventToChangeCollision::Apply(void*, void*, CActor* actor) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, actor, collides ? "Collision on" : "Collision off");
    SetCollides__6CActorFi(actor, collides);
}

struct CLinkEventToTurnOnOrOff : CLinkEvent {
    int on;
};

extern "C" {
// 0x8006C254 (68 bytes): CLinkEventToTurnOnOrOff::CLinkEventToTurnOnOrOff
CLinkEventToTurnOnOrOff* fn_8006C254(CLinkEventToTurnOnOrOff* self, int on) {
    fn_80059CCC(self);
    self->vtable = lbl_802A9A28;
    self->on = on;
    return self;
}
}

extern "C" {
// 0x8006C298 (160 bytes): CLinkEventToTurnOnOrOff::Apply
void fn_8006C298(const CLinkEventToTurnOnOrOff* self, CActor*, CActor*, CActor* target) {
    if (self->on) {
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "On");
        target->TurnOn();
    } else {
        NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Off");
        target->TurnOff();
    }
}
}

extern "C" {
// 0x8006C338 (60 bytes): CLinkEventToReset::CLinkEventToReset
CLinkEvent* fn_8006C338(CLinkEvent* self) {
    fn_80059CCC(self);
    self->vtable = lbl_802A99F8;
    return self;
}
}

extern "C" {
// 0x8006C374 (92 bytes): CLinkEventToReset::Apply
void fn_8006C374(const CLinkEvent*, CActor*, CActor*, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Reset");
    target->Reset();
}
}

struct CLinkEventToPlayAnimation : CLinkEvent {
    int animation;
};

extern "C" {
// 0x8006C3D0 (68 bytes): CLinkEventToPlayAnimation::CLinkEventToPlayAnimation
CLinkEventToPlayAnimation* fn_8006C3D0(CLinkEventToPlayAnimation* self, int animation) {
    fn_80059CCC(self);
    self->vtable = lbl_802A99C8;
    self->animation = animation;
    return self;
}
}

extern "C" {
// 0x8006C414 (120 bytes): CLinkEventToPlayAnimation::Apply
void fn_8006C414(const CLinkEventToPlayAnimation* self, CActor*, CActor*, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, "Play animation %i", self->animation);
    fn_800CFCE4(target, self->animation, 0, 0, 0, 0, 1.0f, 0.0f);
}
}

extern "C" {
// 0x8006C48C (108 bytes): CLinkEventToPlayAnimation::ParseProperty
int fn_8006C48C(CLinkEventToPlayAnimation* self, CTextFileParser* parser) {
    int parsed = 0;
    if (parser->GetInteger("Animation", &self->animation)) {
        parsed = 1;
    } else {
        parsed = fn_800588B4(self, parser);
    }
    return parsed;
}
}

struct CLinkEventToPlaySound : CLinkEvent {
    char unknown2C[0x30];
    LinkString soundName;
};

inline void DestroyString(LinkString* text) {
    if (text->data != m_EmptyData__Q25x_std6string) {
        Delete__Q25x_std6stringFv(text);
    }
}

extern "C" {
// 0x8006C4F8 (128 bytes): CLinkEventToPlaySound::~CLinkEventToPlaySound
void fn_8006C4F8(CLinkEventToPlaySound* self, int flags) {
    self->vtable = lbl_802A9998;
    --lbl_803078F4[0];
    DestroyString(&self->soundName);
    fn_80059D54(self, 0);
    if (flags & 1) {
        __dl__19CGameClassAllocatorPv(self);
    }
}
}
