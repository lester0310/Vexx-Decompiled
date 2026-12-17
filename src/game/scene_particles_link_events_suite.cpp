// Vexx (GJXP51) - Span 2: Particle Systems and Link Events
// Range: 0x80052C50 - 0x8006C578 (104744 bytes, 467 functions)

struct SceneVirtualEntryArg {
    short adjustment;
    short unused;
    void (*call)(char*, void*);
};

struct SceneVirtualEntry {
    short adjustment;
    short unused;
    void (*call)(char*);
};

struct ParticleLevelTime {
    char unknown[0x18C];
    float deltaTime;
};

struct ParticleLoopState {
    int unknown00;
    float scaledTime;
    float deltaTime;
    float previousDeltaTime;
    float timeScale;
    char unknown14[0xC];
    int particleCount;
    char unknown24[0x44];
    void* swooshSystem;
};

struct SceneNameCheckEntry {
    short adjustment;
    short unused;
    int (*hasProperty)(char*, const char*);
};

struct SceneString {
    char* data;
};

struct SceneLinkCause {
    char unknown[0xC];
    short type;
};

struct SceneLink {
    char unknown[8];
    SceneLinkCause* cause;
};

struct SceneLinkVector {
    void* allocator;
    SceneLink** begin;
    SceneLink** end;
};

struct SceneLinks {
    char unknown[8];
    SceneLinkVector entries;
};

struct SceneLinkCauseIterator {
    const SceneLinks* links;
    short type;
    int index;
    SceneLink* current;
};

struct SceneParticleSlot {
    char* target;

    bool IsPresent() const {
        return target != 0;
    }
};

struct SceneParticleResources {
    void* level;
    SceneParticleSlot particleSystem;
    void* effectSystem;
    void* particleLoader;
    void* particleTable;
    char* renderPoints;
    SceneParticleSlot swooshSystem;
    char* shimmer;
};

struct SceneIntVirtualCall {
    short adjustment;
    short unused;
    void (*call)(char*, int);
};

struct SceneWordPair {
    unsigned int first;
    unsigned int second;
};

struct SceneEffectIdEntry {
    short adjustment;
    short unused;
    int (*call)(char*);
};

class CActor;
class CGame;
class CProperty;

extern "C" {
extern const char lbl_802A8918[];
extern const char lbl_802A8978[];
extern const char lbl_802A89A8[];
void* __ct__12CHistoryItemFv(void*);
extern const char lbl_802A8BB8[];
extern const char lbl_802A8DC8[];
extern const char lbl_8025D5C0[];
extern const char lbl_8025D788[];
extern const char lbl_8025D790[];
extern const float lbl_802606AC;
extern const float lbl_802606B0;
extern char* lbl_802A4B48;
extern const char lbl_8025C738[];
extern const char lbl_802A9BD8[];
void fn_800D3EC8(CActor*, CActor*, int, void*, void*);
void fn_800CFCE4(CActor*, int, int, int, int, int, float, float);
int x_strnicmp__FPCcT0i(const char*, const char*, int);
void fn_8006BA98(char*);
char* fn_8007C430(void*, int, int);
char* fn_8007C340(void*, int, int);
void fn_8007B6E4(void*, void*);
extern const SceneWordPair lbl_8025B9D8;
extern const SceneWordPair lbl_8025B9E0;
extern const SceneWordPair lbl_8025B9E8;
char* fn_8006B9F0(char*, const SceneWordPair*);
char* fn_8006BA44(char*, const SceneWordPair*);
void* __nw__FUi(unsigned int);
void* Alloc__14CShimmerEffectFP6CLevelP8x_bitmap(void* level, void* texture);
extern void* _s_pPostProcessing__15CPostProcessing;
void AddEffect__15CPostProcessingFPQ215CPostProcessing7CEffect(void*, void*);
void fn_80086E88(void*, int);
void fn_8008E0C0(void*, int);
void* CEffectSys_Create(void*);
void __builtin_delete(void*);
void fn_800A3280(void*);
void fn_8007C018(void*, void*);
void fn_800A5F94(void*, int);
void fn_800A9880(void*, int);
void fn_80226A3C(void*, int);
void fn_800A5584(void*, int);
void* fn_800A5F54(void*);
void fn_800A60F4(void*, const char*);
void* fn_800941D0(void*);
void GetDataFileName__5CGameCFPCcPc(CGame*, const char*, char*);
extern void* lbl_802A4A70;
extern int lbl_802A4A74;
extern const char lbl_8025A77C[];
extern const char lbl_8025A798[];
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
extern const CProperty lbl_8025BA5C;
extern const char lbl_8025BA2C[];
extern const char lbl_8025BA30[];
extern const char lbl_8025BAEC[];
extern const char lbl_8025BAF0[];
extern const char lbl_8025BB28[];
extern const char lbl_8025BB2C[];
extern const char lbl_8025BB68[];
extern const char lbl_8025BB6C[];
extern const char lbl_8025BB70[];
extern const char lbl_8025BB74[];
extern const float lbl_8025BB80;
extern const float lbl_8025BB84;
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
extern const CProperty lbl_8025BA5C;
extern const char lbl_8025BA2C[];
extern const char lbl_8025BA30[];
extern const char lbl_8025BAEC[];
extern const char lbl_8025BAF0[];
extern const char lbl_8025BB28[];
extern const char lbl_8025BB2C[];
extern const char lbl_8025BB68[];
extern const char lbl_8025BB6C[];
extern const char lbl_8025BB70[];
extern const char lbl_8025BB74[];
extern const float lbl_8025BB80;
extern const float lbl_8025BB84;
int fn_800588B4(void*, void*);
extern const CProperty lbl_8025C464;
extern const CProperty lbl_8025C500;
extern const CProperty lbl_8025C550;
extern const CProperty lbl_8025C5FC;
const char* DataFileName__5CGameCFPCc(CGame*, const char*);
void __as__Q25x_std6stringFPCc(SceneString*, const char*);
void NormalizePath__5CGameFRQ25x_std6string(SceneString*);
int fn_80045EFC(void*, void*, const char*, const char*);
extern const CProperty lbl_8025C858;
extern const CProperty lbl_8025C928;
extern const CProperty lbl_8025C9B8;
extern const CProperty lbl_8025CD34;
extern const CProperty lbl_8025CD80;
extern const CProperty lbl_8025CDC4;
extern const CProperty lbl_8025D0DC;
extern const char lbl_8025C968[];
extern const char lbl_8025C970[];
extern const char lbl_8025C9B0[];
extern const char lbl_8025CD78[];
extern const char lbl_8025CDC0[];
extern const char lbl_8025D044[];
extern const char lbl_8025D12C[];
extern int lbl_803078F4[2];
void fn_8022B794(void*, const void*);
void fn_8022B364(void*, const void*);
void fn_0x8022AFA4(void*, const void*);
void* fn_80057F88(char*);
const char* fn_800D4518(void*);
void fn_8009D1A0(void*);
void SetIsAlive__9CParticleFi(void*, int);
void __dl__19CGameClassAllocatorPv(void*);
void fn_0x8022B4A8(void*, int);
void clear__18CPendingLinkEventsFv(void*);
extern const char lbl_802A9BA8[];
extern const char lbl_802A9B78[];
extern const char lbl_802A85B8[];
extern const char lbl_802A87F8[];
extern const char lbl_802A8858[];
extern const char lbl_802A89D8[];
extern const char lbl_802A8A98[];
extern const char lbl_802A8AF8[];
extern const char lbl_802A8B28[];
extern const char lbl_802A8BE8[];
extern const char lbl_802A8C18[];
extern const char lbl_802A8CA8[];
extern const char lbl_802A8D00[];
extern const char lbl_802A8D28[];
extern const char lbl_802A8D50[];
extern const char lbl_802A8D78[];
extern const char lbl_802A8DA0[];
extern const char lbl_802A8DF0[];
extern const char lbl_802A8E18[];
extern const char lbl_802A8E40[];
extern const char lbl_802A8E68[];
extern const char lbl_802A9368[];
extern const float lbl_8025C6B8;
extern const float lbl_8025CE84;
extern const float lbl_8025D45C;
extern const float lbl_8025D460;
extern const float lbl_8025EF58;
extern const float lbl_8025EF5C;
extern const float lbl_8025EF60;
extern const float lbl_8025EF64;
extern const float lbl_8025EF68;
extern CGame* _g_Game;
void Advance__13CSwooshSystem(void*, float);
extern const CProperty lbl_8025A5D4;
extern char* m_EmptyData__Q25x_std6string;
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const CProperty*);
void NarrateLink__5CGameFP6CActorPCce(CGame*, CActor*, const char*, ...);
void SetRendered__6CActorFi(CActor*, int);
void SetCollides__6CActorFi(CActor*, int);
void fn_80057594(char* object);
void fn_80057E68(char* object);
void fn_80059CCC(char* object);
int fn_80057698(void*, void*);
int fn_80057F30(void*, void*);
extern const CProperty lbl_8025B7B0;
extern const CProperty lbl_8025C750;
extern const CProperty lbl_8025C7B8;
extern const CProperty lbl_8025C7E0;
extern const CProperty lbl_8025C80C;
extern const CProperty lbl_8025C980;
extern const CProperty lbl_8025CA3C;
extern const CProperty lbl_8025CB00;
extern const CProperty lbl_8025CB38;
extern const CProperty lbl_8025CB68;
extern const CProperty lbl_8025CBAC;
extern const CProperty lbl_8025CC90;
extern const CProperty lbl_8025CD54;
extern const CProperty lbl_8025CDE4;
extern const CProperty lbl_8025CE14;
extern const CProperty lbl_8025CE38;
extern const CProperty lbl_8025CF6C;
extern const CProperty lbl_8025CFA8;
extern const CProperty lbl_8025CFF4;
extern const CProperty lbl_8025D048;
extern const CProperty lbl_8025D1BC;
extern const CProperty lbl_8025D210;
extern const CProperty lbl_8025D270;
extern const CProperty lbl_8025D338;
extern const CProperty lbl_8025D378;
extern const char lbl_8025D748[];
extern const char lbl_8025D754[];
extern const char lbl_8025D760[];
extern const char lbl_8025D770[];
extern const char lbl_802A8470[];
extern const char lbl_802A84A0[];
extern const char lbl_802A84C8[];
extern const char lbl_802A8618[];
extern const char lbl_802A8798[];
extern const char lbl_802A87C8[];
extern const char lbl_802A8828[];
extern const char lbl_802A8888[];
extern const char lbl_802A88B8[];
extern const char lbl_802A8948[];
extern const char lbl_802A8A08[];
extern const char lbl_802A8B58[];
extern const char lbl_802A8B88[];
extern const char lbl_802A8C48[];
extern const char lbl_802A8CD8[];
extern const char lbl_802A8E90[];
extern const char lbl_802A99C8[];
extern const char lbl_802A99F8[];
extern const char lbl_802A9A28[];
extern const char lbl_802A9A58[];
extern const char lbl_802A9A88[];
extern const char lbl_802A9AB8[];
extern const char lbl_802A9AE8[];
extern const char lbl_802A9B48[];
extern const float lbl_8025B340;
extern const float lbl_8025BCB8;
extern const float lbl_8025C6B4;
extern const float lbl_8025CE80;
extern const float lbl_8026068C;
extern const float lbl_8026069C;
extern const float lbl_802606A0;
}

// Allocation and constructor entry points used by the link factories below.
extern "C" {
void* __nw__19CGameClassAllocatorUi(unsigned int size);
void* fn_8006E108(void* memory);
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
void* fn_8006BF3C(void* memory, int);
void* fn_8006BD2C(void* memory, int);
void* fn_8006C0F4(void* memory, int);
void* fn_8006C1A4(void* memory, int);
void* fn_8006C254(void* memory, int);
void* fn_8005AC08(void* memory);
void* fn_8005ADE8(void* memory);
void* fn_8005AFC8(void* memory);
void* fn_8005B1FC(void* memory);
void* fn_8005B380(void* memory);
void* fn_8005B570(void* memory);
void* fn_8005DA60(void* memory);
void* fn_8005DBC0(void* memory);
void* fn_8005DD2C(void* memory);
void* fn_8005DE44(void* memory);
void* fn_8005DF28(void* memory);
void* fn_8005E00C(void* memory, int);
void* fn_8005E0CC(void* memory);
void* fn_8005E2B0(void* memory);
void* fn_8005E304(void* memory);
void* fn_8005E3E4(void* memory);
void* fn_8005E444(void* memory);
void* fn_8005E550(void* memory);
void* fn_8005E694(void* memory);
void* fn_8005E774(void* memory);
void* fn_8005E854(void* memory);
void* fn_8005E918(void* memory);
void* fn_8005E96C(void* memory);
void* fn_8005E9C0(void* memory);
void* fn_8005EAC4(void* memory);
void* fn_8005EB18(void* memory, int);
void* fn_8005EB74(void* memory);
void* fn_8005EC40(void* memory);
void* fn_8005ED0C(void* memory);
void* fn_8005EE48(void* memory);
void* fn_8005EFBC(void* memory);
void* fn_8005F0C8(void* memory);
void* fn_8005F194(void* memory);
void* fn_800609AC(void* memory);
void* fn_80060AF4(void* memory);
void* fn_80060C98(void* memory);
void* fn_80060D58(void* memory);
void* fn_8006130C(void* memory);
void* fn_80060E14(void* memory);
void* fn_80060EF8(void* memory);
void* fn_80060FB4(void* memory);
void* fn_80061074(void* memory);
void* fn_80061124(void* memory);
void* fn_80061170(void* memory);
void* fn_800613C0(void* memory);
void* fn_8006BE90(void* memory);
void* fn_8006C338(void* memory);
void* fn_8006C3D0(void* memory, int);
void* fn_8006165C(void* memory);
void* fn_80064774(void* memory);
void* fn_80066FB8(void* memory);
void* fn_80069C5C(void* memory);
}

class CControllerLinkCause {
public:
    void ConditionIsTrue();
};

class CInstanceValueLinkEvent {
public:
    void Apply();
};

class CLinkConditional {
public:
    int IsTrue();
};

class CLinkEventToActivateRumbles {
public:
    void Apply();
};

class CLinkEventToAttach {
public:
    void Apply();
};

class CLinkEventToChangeCollision {
    char base[0x2C];
    int enabled;

public:
    void Apply(void*, void*, CActor*);
};

class CLinkEventToChangeFog {
public:
    void Apply();
};

class CLinkEventToChangeTimeOfDay {
public:
    void Apply();
};

class CLinkEventToChangeVisibility {
    char base[0x2C];
    int enabled;

public:
    void Apply(void*, void*, CActor*);
};

struct ParticleLoopLink {
    ParticleLoopState* target;

    bool IsPresent() const {
        return target != 0;
    }
};

class CParticleContainer {
    ParticleLevelTime* level;
    ParticleLoopLink loop;
    char unknown08[0x10];
    const char* swooshPoints;

public:
    void EnableParticleSystem();
    void Render(int stage);
    void Update();
};

// In-progress layouts inferred from retail offsets.
struct LevelFragment {
    void* field00;
    char* name;
    char* nickname;
    void* field0C;
    void* field10;
    void* field14;
    void* field18;
};

struct FragmentList {
    void* allocator;
    LevelFragment** begin;
    LevelFragment** end;
    LevelFragment** capacity;

    int size() const { return end - begin; }
    LevelFragment* const& at(unsigned int index) const { return begin[index]; }
    LevelFragment* GetByNumber(int number) const {
        if (number <= size()) {
            return at(number - 1);
        }
        return 0;
    }
};
struct FragmentHierarchyNode { char pad0[0x20]; FragmentHierarchyNode* next; char pad24[0x60]; FragmentHierarchyNode* firstChild; int unknown; int childCount; FragmentHierarchyNode* GetFirstChild() const { FragmentHierarchyNode* res = 0; if (childCount != 0) res = firstChild; return res; } };
extern "C" {
void fn_80052670(LevelFragment*);
int x_stricmp__FPCcT0(const char*, const char*);
int FindNumberByNickName__15CLevelFragmentsCFPCc(const FragmentList*, const char*);
extern const float lbl_8025A6E4;
extern float lbl_803078D0;
}
extern "C" void fn_800D26A0(void*);

extern "C" {
// 0x80052C50 (88 bytes): fn_80052C50
void fn_80052C50(FragmentList* self) {
    LevelFragment** it = self->begin;
    while (it != self->end) {
        if (*it != 0) fn_80052670(*it);
        ++it;
    }
}
}

extern "C" {
// 0x80052CA8 (160 bytes): Add__15CLevelFragmentsFi
void Add__15CLevelFragmentsFi() {
}
}

extern "C" {
// 0x80052D48 (104 bytes): fn_80052D48
LevelFragment* fn_80052D48(const FragmentList* self, const char* name) {
    int number = FindNumberByNickName__15CLevelFragmentsCFPCc(self, name);
    if (number != 0) {
        return self->GetByNumber(number);
    }
    return 0;
}
}

extern "C" {
// 0x80052DB0 (132 bytes): FindNumberByNickName__15CLevelFragmentsCFPCc
int FindNumberByNickName__15CLevelFragmentsCFPCc(const FragmentList* self, const char* name) {
    LevelFragment** entry = self->begin;
    int index = 0;
    goto checkEnd;
    for (;;) {
        {
            LevelFragment* fragment = *entry;
            if (fragment != 0 && x_stricmp__FPCcT0(fragment->nickname, name) == 0) {
                index = (entry - self->begin) + 1;
            }
        }
        ++entry;
        if (index != 0) {
            break;
        }
checkEnd:
        if (entry == self->end) {
            break;
        }
    }
    return index;
}
}

extern "C" {
// 0x80052E34 (92 bytes): fn_80052E34
void fn_80052E34(FragmentHierarchyNode* node) {
    fn_800D26A0(node);
    node = node->GetFirstChild();
    if (node != 0) do { fn_80052E34(node); node = node->next; } while (node != 0);
}
}

extern "C" {
// 0x80052E90 (44 bytes): fn_80052E90
void fn_80052E90(int initialize, int priority) {
    if (priority != 0xFFFF) {
        return;
    }
    if (initialize != 0) {
        lbl_803078D0 = lbl_8025A6E4;
    }
}
}

extern "C" {
// 0x80052EBC (152 bytes): fn_80052EBC
void fn_80052EBC() {
}
}

extern "C" {
// 0x80052F54 (104 bytes): fn_80052F54
int fn_80125C18(void*, void*);

int fn_80052F54(char* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025A5D4) != 0) {
        result = 1;
    } else if (fn_80125C18(self + 0x30, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80052FBC (44 bytes): fn_80052FBC
void fn_80052FBC() {
    fn_80052E90(1, 0xFFFF);
}
}

extern "C" {
// 0x80052FE8 (396 bytes): fn_80052FE8
void fn_80052FE8(SceneParticleResources* self, unsigned int flags) {
    if (self->particleSystem.IsPresent()) {
        fn_800A3280(self->particleSystem.target);
    }

    if (self->shimmer != 0) {
        fn_8007C018(_s_pPostProcessing__15CPostProcessing, self->shimmer);
        char* shimmer = self->shimmer;
        if (shimmer != 0) {
            const SceneIntVirtualCall& entry = (*reinterpret_cast<const SceneIntVirtualCall**>(shimmer + 0x20))[1];
            entry.call(shimmer + entry.adjustment, 3);
        }
        self->shimmer = 0;
    }

    if (self->swooshSystem.IsPresent()) {
        int activeSwooshSystems = --lbl_802A4A74;
        if (activeSwooshSystems == 0) {
            if (lbl_802A4A70 != 0) {
                fn_800A5F94(lbl_802A4A70, 3);
            }
            lbl_802A4A70 = 0;
        }
    }
    if (self->swooshSystem.target != 0) {
        fn_800A9880(self->swooshSystem.target, 3);
    }

    char* renderPoints = self->renderPoints;
    if (renderPoints != 0) {
        fn_80226A3C(renderPoints + 4, 2);
        __builtin_delete(renderPoints);
    }
    if (self->particleTable != 0) {
        fn_800A5584(self->particleTable, 3);
    }
    if (self->particleLoader != 0) {
        fn_8008E0C0(self->particleLoader, 3);
    }
    if (self->effectSystem != 0) {
        fn_80086E88(self->effectSystem, 3);
    }
    char* system = self->particleSystem.target;
    if (system != 0) {
        const SceneIntVirtualCall& entry = (*reinterpret_cast<const SceneIntVirtualCall**>(system + 0x4450))[1];
        entry.call(system + entry.adjustment, 3);
    }
    if (flags & 1) {
        __builtin_delete(self);
    }
}
}

// 0x80053174 (660 bytes): CParticleContainer::EnableParticleSystem
void CParticleContainer::EnableParticleSystem() {
}

extern "C" {
// 0x80053408 (296 bytes): fn_80053408
void fn_80053408(char* self) {
    void*& effectSystem = *reinterpret_cast<void**>(self + 8);
    if (effectSystem != 0) {
        fn_80086E88(effectSystem, 3);
    }
    effectSystem = 0;
    void* effects = CEffectSys_Create(__nw__FUi(0x1B4));
    if (effectSystem != 0) {
        fn_80086E88(effectSystem, 3);
    }
    struct EffectsPrefix {
        char unknown[8];
        void* effects;
    };
    reinterpret_cast<EffectsPrefix*>(self)->effects = effects;

    if (lbl_802A4A70 == 0) {
        lbl_802A4A70 = fn_800A5F54(__nw__FUi(0x18));
        char swooshPath[264];
        GetDataFileName__5CGameCFPCcPc(_g_Game, lbl_8025A77C, swooshPath);
        fn_800A60F4(lbl_802A4A70, swooshPath);
    }
    char*& particleLoader = *reinterpret_cast<char**>(self + 0xC);
    char* previousLoader = particleLoader;
    ++lbl_802A4A74;
    if (previousLoader != 0) {
        fn_8008E0C0(previousLoader, 3);
    }
    particleLoader = 0;
    char* loader = static_cast<char*>(fn_800941D0(__nw__FUi(0xE4)));
    if (particleLoader != 0) {
        fn_8008E0C0(particleLoader, 3);
    }
    particleLoader = loader;
    __as__Q25x_std6stringFPCc(reinterpret_cast<SceneString*>(loader + 8), lbl_8025A798);
    *reinterpret_cast<void**>(particleLoader) = lbl_802A4A70;
    *reinterpret_cast<void**>(particleLoader + 0xE0) = *reinterpret_cast<void**>(self);
}
}

struct ParticleCameraMatrix {
    float elements[16];
};

extern "C" {
extern int lbl_8030A8BC[6];
extern const float lbl_8025A7C4;
extern const float lbl_8025A7C8;
extern const float lbl_8025A7CC;
extern const char lbl_8025A79C[];
extern const char lbl_8025A7B0[];
extern char lbl_80309C09[];
int CLevel_GetCurrentCameraMatrix(ParticleLevelTime*, ParticleCameraMatrix*);
void CParticleSystem_Render(ParticleLoopState*, const ParticleCameraMatrix*, int);
void fn_800A9A88(void*, const ParticleCameraMatrix*);
void CDebugI_PrintToScreen_802269B0(void*, const char*, float, float, ...);
}

// 0x80053530 (264 bytes): CParticleContainer::Render
void CParticleContainer::Render(int stage) {
    if (!loop.IsPresent() || lbl_8030A8BC[0] == 0 || lbl_8030A8BC[3] == 0) {
        return;
    }

    ParticleCameraMatrix camera;
    if (!CLevel_GetCurrentCameraMatrix(level, &camera)) {
        return;
    }

    if (stage == 1) {
        fn_800A9A88(loop.target->swooshSystem, &camera);
    }
    if (loop.target->particleCount != 0) {
        CParticleSystem_Render(loop.target, &camera, stage);

        const float* debugX = &lbl_8025A7C4;
        CDebugI_PrintToScreen_802269B0(lbl_80309C09, lbl_8025A79C, *debugX, lbl_8025A7C8,
                                     loop.target->particleCount);
        CDebugI_PrintToScreen_802269B0(lbl_80309C09, lbl_8025A7B0, *debugX, lbl_8025A7CC,
                                     *reinterpret_cast<const int*>(swooshPoints + 8));
    }
}

extern "C" {
// 0x80053638 (980 bytes): SpawnParticle__18CParticleContainerFPCciRC7matrix4PC18CSpawnParticleVars
void SpawnParticle__18CParticleContainerFPCciRC7matrix4PC18CSpawnParticleVars() {
}
}

extern "C" {
// 0x80053A0C (44 bytes): fn_80053A0C
struct ParticleContainerStorage {
    void* level;
    void* field04;
    void* field08;
    void* field0C;
    void* field10;
    void* field14;
    void* field18;
    void* field1C;
};

ParticleContainerStorage* fn_80053A0C(ParticleContainerStorage* self, void* level) {
    self->level = level;
    self->field08 = 0;
    self->field0C = 0;
    self->field10 = 0;
    self->field14 = 0;
    self->field1C = 0;
    self->field04 = 0;
    self->field18 = 0;
    return self;
}
}

// 0x80053A38 (148 bytes): CParticleContainer::Update
void CParticleContainer::Update() {
    ParticleLoopState* state = loop.target;
    if (loop.IsPresent()) {
        float scale = state->timeScale;
        float deltaTime = level->deltaTime;
        float previousDeltaTime = state->deltaTime;
        state->deltaTime = deltaTime;
        state->previousDeltaTime = previousDeltaTime;
        state->scaledTime = deltaTime * scale;

        char* object = reinterpret_cast<char*>(loop.target);
        SceneVirtualEntry* table = *reinterpret_cast<SceneVirtualEntry**>(object + 0x4450);
        table[2].call(object + table[2].adjustment);
        Advance__13CSwooshSystem(*reinterpret_cast<void**>(reinterpret_cast<char*>(loop.target) + 0x68),
                                level->deltaTime);
    }
}

extern "C" {
// 0x80053ACC (224 bytes): fn_80053ACC
void fn_80053ACC() {
}
}

extern "C" {
// 0x80053BAC (124 bytes): fn_80053BAC
void* fn_80053BAC(char* self) {
    char*& shimmerEffect = *reinterpret_cast<char**>(self + 0x1C);
    if (shimmerEffect == 0) {
        char* effect = static_cast<char*>(Alloc__14CShimmerEffectFP6CLevelP8x_bitmap(
            *reinterpret_cast<void**>(self), 0));
        void* processing = _s_pPostProcessing__15CPostProcessing;
        shimmerEffect = effect;
        AddEffect__15CPostProcessingFPQ215CPostProcessing7CEffect(processing, effect);

        char* current = shimmerEffect;
        const SceneIntVirtualCall& entry = (*reinterpret_cast<const SceneIntVirtualCall**>(current + 0x20))[5];
        entry.call(current + entry.adjustment, 1);
    }
    return shimmerEffect;
}
}

extern "C" {
// 0x80053C28 (380 bytes): __dt__16CPreCacheManagerFv
void __dt__16CPreCacheManagerFv() {
}
}

extern "C" {
// 0x80053DA4 (3176 bytes): LoadPreCacheFiles__16CPreCacheManagerFRCQ25x_std7strings
void LoadPreCacheFiles__16CPreCacheManagerFRCQ25x_std7strings() {
}
}

extern "C" {
// 0x80054A0C (308 bytes): LoadSoundResource__16CPreCacheManagerFRCQ25x_std6string
void LoadSoundResource__16CPreCacheManagerFRCQ25x_std6string() {
}
}

extern "C" {
// 0x80054B40 (180 bytes): fn_80054B40
void fn_80054B40() {
}
}

extern "C" {
// 0x80054BF4 (180 bytes): fn_80054BF4
void fn_80054BF4() {
}
}

extern "C" {
// 0x80054CA8 (180 bytes): fn_80054CA8
void fn_80054CA8() {
}
}

extern "C" {
// 0x80054D5C (864 bytes): fn_80054D5C
void fn_80054D5C() {
}
}

extern "C" {
// 0x800550BC (472 bytes): GetResourceTypeFromFileName__16CPreCacheManagerFRCQ25x_std6string
void GetResourceTypeFromFileName__16CPreCacheManagerFRCQ25x_std6string() {
}
}

extern "C" {
// 0x80055294 (224 bytes): ParseInputPCL__16CPreCacheManagerFRCQ25x_std6string
void ParseInputPCL__16CPreCacheManagerFRCQ25x_std6string() {
}
}

extern "C" {
// 0x80055374 (1516 bytes): ParseInputPCL__16CPreCacheManagerFR20CPlainTextFileParser
void ParseInputPCL__16CPreCacheManagerFR20CPlainTextFileParser() {
}
}

extern "C" {
// 0x80055960 (264 bytes): fn_80055960
void fn_80055960() {
}
}

extern "C" {
// 0x80055A68 (140 bytes): __ct__16CPreCacheManagerFP6CLevel
void __ct__16CPreCacheManagerFP6CLevel() {
}
}

extern "C" {
// 0x80055AF4 (220 bytes): ReleasePreCacheHandles__16CPreCacheManagerFv
void ReleasePreCacheHandles__16CPreCacheManagerFv() {
}
}

extern "C" {
// 0x80055BD0 (168 bytes): FreeSoundResources__16CPreCacheManagerFv
void FreeSoundResources__16CPreCacheManagerFv() {
}
}

extern "C" {
// 0x80055C78 (96 bytes): fn_80055C78
void fn_0x80229BAC(void*, void*);
extern void* _gTextureResourceManager;
struct SceneTextureHandle {
    void* resource;
    void* owner;
    ~SceneTextureHandle() { fn_0x80229BAC(owner, resource); }
};
void fn_80228A98(SceneTextureHandle*, void*, const char*);
void fn_8022A604(char*, const SceneTextureHandle*);
void fn_80055C78(char* self, const char* const* name) {
    SceneTextureHandle handle;
    fn_80228A98(&handle, _gTextureResourceManager, *name);
    fn_8022A604(self, &handle);
    *reinterpret_cast<int*>(self + 0xA0) += 1;
}
}

extern "C" {
// 0x80055CD8 (108 bytes): fn_80055CD8
void fn_0x80229CF8(void*, void*);
extern void* lbl_802A6280;
struct SceneModelHandle {
    void* resource;
    void* owner;
    ~SceneModelHandle() { fn_0x80229CF8(owner, resource); }
};
void fn_800AAA80(SceneModelHandle*, void*, const char*, int, int, int);
void fn_8022A68C(char*, const SceneModelHandle*);
void fn_80055CD8(char* self, const char* const* name) {
    SceneModelHandle handle;
    fn_800AAA80(&handle, lbl_802A6280, *name, 0, 0, 0);
    fn_8022A68C(self + 0x10, &handle);
    *reinterpret_cast<int*>(self + 0xA4) += 1;
}
}

extern "C" {
// 0x80055D44 (96 bytes): fn_80055D44
void fn_0x80229E44(void*, void*);
extern void* _gAnimResourceManager;
struct SceneAnimHandle {
    void* resource;
    void* owner;
    ~SceneAnimHandle() { fn_0x80229E44(owner, resource); }
};
void fn_802290EC(SceneAnimHandle*, void*, const char*);
void fn_8022A714(char*, const SceneAnimHandle*);
void fn_80055D44(char* self, const char* const* name) {
    SceneAnimHandle handle;
    fn_802290EC(&handle, _gAnimResourceManager, *name);
    fn_8022A714(self + 0x20, &handle);
    *reinterpret_cast<int*>(self + 0xA8) += 1;
}
}

extern "C" {
// 0x80055DA4 (96 bytes): fn_80055DA4
void fn_0x80229F90(void*, void*);
extern void* lbl_802A6288;
struct SceneSoundHandle {
    void* resource;
    void* owner;
    ~SceneSoundHandle() { fn_0x80229F90(owner, resource); }
};
void fn_80229600(SceneSoundHandle*, void*, const char*);
void fn_8022A79C(char*, const SceneSoundHandle*);
void fn_80055DA4(char* self, const char* const* name) {
    SceneSoundHandle handle;
    fn_80229600(&handle, lbl_802A6288, *name);
    fn_8022A79C(self + 0x30, &handle);
    *reinterpret_cast<int*>(self + 0xC0) += 1;
}
}

extern "C" {
// 0x80055E04 (144 bytes): fn_80055E04
struct SceneActorTypeInfo;
SceneActorTypeInfo* FindType__14CActorTypeListCFPCc(void*, const char*);
SceneActorTypeInfo* AddTypeInfoFromFile__14CActorTypeListFPCc(void*, const char*);
void AddReference__14CActorTypeInfoCFPC6CLevel(SceneActorTypeInfo*, void*);
extern const char lbl_8025AFB4[];

void fn_80055E04(char* self, const char* const* name) {
    if (FindType__14CActorTypeListCFPCc(*reinterpret_cast<void**>(reinterpret_cast<char*>(_g_Game) + 0xDC), *name) == 0) {
        SceneActorTypeInfo* info =
            AddTypeInfoFromFile__14CActorTypeListFPCc(*reinterpret_cast<void**>(reinterpret_cast<char*>(_g_Game) + 0xDC), *name);
        if (info == 0) {
            LogWarning__5CGameFPCce(_g_Game, lbl_8025AFB4, *name);
        } else {
            AddReference__14CActorTypeInfoCFPC6CLevel(info, *reinterpret_cast<void**>(self + 0x70));
        }
    }
    *reinterpret_cast<int*>(self + 0xB8) += 1;
}
}

extern "C" {
// 0x80055E94 (176 bytes): GetParticleName__16CPreCacheManagerFRQ25x_std6string
void GetParticleName__16CPreCacheManagerFRQ25x_std6string() {
}
}

extern "C" {
// 0x80055F44 (280 bytes): DoesFileExistInAPreCacheList__16CPreCacheManagerFUi
void DoesFileExistInAPreCacheList__16CPreCacheManagerFUi() {
}
}

extern "C" {
// 0x8005605C (296 bytes): fn_8005605C
void fn_8005605C() {
}
}

extern "C" {
// 0x80056184 (2764 bytes): fn_80056184
void fn_80056184() {
}
}

extern "C" {
// 0x80056C50 (356 bytes): ParseAndAddLinks__6CLinksFR15CTextFileParserQ25CLink18ParsingContextType
void ParseAndAddLinks__6CLinksFR15CTextFileParserQ25CLink18ParsingContextType() {
}
}

extern "C" {
// 0x80056DB4 (252 bytes): __dt__6CLinksFv
void __dt__6CLinksFv() {
}
}

extern "C" {
// 0x80056EB0 (504 bytes): fn_80056EB0
void fn_80056EB0() {
}
}

extern "C" {
// 0x800570A8 (160 bytes): __pp__18CLinkCauseIteratorFv
void __pp__18CLinkCauseIteratorFv(SceneLinkCauseIterator* self) {
    const SceneLinks* links = self->links;
    if (links == 0) {
        return;
    }

    const SceneLinkVector* entries = &links->entries;
    int count = entries->end - entries->begin;
    ++self->index;
    int found = 0;
    while (self->index < count) {
        SceneLink* link = entries->begin[self->index];
        if (self->type == 0 || link->cause->type == self->type) {
            self->current = link;
            found = 1;
        } else {
            ++self->index;
        }
        if (found != 0) {
            break;
        }
    }
    if (found == 0) {
        self->current = 0;
    }
}
}

extern "C" {
// 0x80057148 (48 bytes): fn_80057148
extern int _m_TotalCount__5CLink[2];

void fn_80057148(int initialize, int priority) {
    if (priority != 0xFFFF) {
        return;
    }
    if (initialize != 0) {
        _m_TotalCount__5CLink[0] = 0;
        _m_TotalCount__5CLink[1] = 0;
    }
}
}

extern "C" {
// 0x80057178 (68 bytes): fn_80057178
void fn_80057178(char* self) {
    void*& conditions = *reinterpret_cast<void**>(self + 0x20);
    if (conditions == 0) {
        conditions = fn_80057F88(static_cast<char*>(__nw__19CGameClassAllocatorUi(0x14)));
    }
}
}

extern "C" {
// 0x800571BC (64 bytes): __ct__6CLinksFv
void* __ct__6CLinksFv(char* self) {
    struct Allocator {};
    Allocator allocator;
    fn_0x8022AFA4(self + 8, &allocator);
    *reinterpret_cast<void**>(self + 4) = 0;
    return self;
}
}

extern "C" {
// 0x800571FC (172 bytes): Trigger__6CLinksFsR6CLevelP9CParticlePCv
void Trigger__6CLinksFsR6CLevelP9CParticlePCv() {
}
}

extern "C" {
// 0x800572A8 (184 bytes): Add__6CLinksFP5CLink
void Add__6CLinksFP5CLink() {
}
}

extern "C" {
// 0x80057360 (92 bytes): fn_80057360
bool fn_80057360(const SceneLinks* self, short type) {
    const SceneLinkVector* entries = &self->entries;
    SceneLink** begin = entries->begin;
    int count = entries->end - begin;
    bool found = false;
    int index = 0;
    SceneLink** entry = begin;
    while (index < count) {
        SceneLink* link = *entry;
        ++index;
        ++entry;
        found = link->cause->type == type;
        if (found) {
            break;
        }
    }
    return found;
}
}

extern "C" {
// 0x800573BC (80 bytes): Begin__18CLinkCauseIteratorFPC6CLinkss
bool Begin__18CLinkCauseIteratorFPC6CLinkss(SceneLinkCauseIterator* self, const SceneLinks* links, short type) {
    self->index = -1;
    self->links = links;
    self->type = type;
    __pp__18CLinkCauseIteratorFv(self);
    return self->current != 0;
}
}

extern "C" {
// 0x8005740C (44 bytes): fn_8005740C
void fn_8005740C() {
    fn_80057148(1, 0xFFFF);
}
}

extern "C" {
// 0x80057438 (300 bytes): fn_80057438
void fn_80057438() {
}
}

extern "C" {
// 0x80057564 (48 bytes): fn_80057564
extern int lbl_803078DC[2];

void fn_80057564(int initialize, int priority) {
    if (priority != 0xFFFF) {
        return;
    }
    if (initialize != 0) {
        lbl_803078DC[0] = 0;
        lbl_803078DC[1] = 0;
    }
}
}

extern "C" {
// 0x80057594 (96 bytes): fn_80057594
void fn_80057594(char* object) {
    char* emptyName = m_EmptyData__Q25x_std6string;
    float defaultTime = lbl_8025B340;
    const void* vtable = lbl_802A8470;
    *reinterpret_cast<char**>(object + 4) = emptyName;
    *reinterpret_cast<const void**>(object + 0x10) = vtable;
    object[0xE] = 0;
    *reinterpret_cast<float*>(object + 8) = defaultTime;
    object[0xF] = 0;
    *reinterpret_cast<short*>(object + 0xC) = 0;
    int activeCount = lbl_803078DC[0] + 1;
    lbl_803078DC[0] = activeCount;
    if (activeCount > lbl_803078DC[1]) {
        lbl_803078DC[1] = activeCount;
    }
}
}

extern "C" {
// 0x800575F4 (116 bytes): fn_800575F4
void fn_800575F4() {
}
}

extern "C" {
// 0x80057668 (48 bytes): fn_80057668
struct SceneGameFlags {
    char unknown[4];
    unsigned char flags;
};

struct SceneGameView {
    char unknown[0x98];
    SceneGameFlags* flags;
};

int fn_80057668(const char* self) {
    int mask = static_cast<unsigned char>(self[0xE]);
    return mask == 0 || (mask & reinterpret_cast<SceneGameView*>(_g_Game)->flags->flags) != 0;
}
}

extern "C" {
// 0x80057698 (272 bytes): fn_80057698
struct SceneParseEntry {
    short adjustment;
    short unused;
    int (*read)(char*, const char*, void*);
};

extern const char lbl_8025B304[];
extern const char lbl_8025B308[];
extern const char lbl_8025B30C[];
extern const char lbl_8025B310[];

int fn_80057698(void* object, void* parserObject) {
    char* self = static_cast<char*>(object);
    char* parser = static_cast<char*>(parserObject);
    int result = 0;
    int value = result;
    SceneParseEntry* table = *reinterpret_cast<SceneParseEntry**>(parser);
    if (table[0x198 / 8].read(parser + table[0x198 / 8].adjustment, lbl_8025B304, self + 4) ||
        ((table = *reinterpret_cast<SceneParseEntry**>(parser)),
         table[0x168 / 8].read(parser + table[0x168 / 8].adjustment, lbl_8025B308, self + 8))) {
        result = 1;
    } else {
        table = *reinterpret_cast<SceneParseEntry**>(parser);
        if (table[0x170 / 8].read(parser + table[0x170 / 8].adjustment, lbl_8025B30C, &value)) {
            result = 1;
            self[0xE] = static_cast<char>(value);
        } else {
            table = *reinterpret_cast<SceneParseEntry**>(parser);
            if (table[0x170 / 8].read(parser + table[0x170 / 8].adjustment, lbl_8025B310, &value)) {
                result = 1;
                self[0xF] = static_cast<char>(value);
            }
        }
    }
    return result;
}
}

extern "C" {
// 0x800577A8 (64 bytes): fn_800577A8
int fn_800577A8(const char* self, void* actor) {
    const char* name = fn_800D4518(actor);
    return x_stricmp__FPCcT0(name, *reinterpret_cast<const char* const*>(self + 4)) == 0;
}
}

extern "C" {
// 0x800577E8 (8 bytes): fn_800577E8
int fn_800577E8() {
    return 1;
}
}

extern "C" {
// 0x800577F0 (148 bytes): fn_800577F0
void fn_800577F0() {
}
}

extern "C" {
// 0x80057884 (56 bytes): fn_80057884
struct ScenePairEntry {
    int key;
    int value;
};

struct ScenePairList {
    char unknown[4];
    ScenePairEntry* begin;
    ScenePairEntry* end;
};

int fn_80057884(const ScenePairList* self, int value) {
    const ScenePairEntry* entry = self->begin;
    int found = 0;
    goto checkEnd;
    for (;;) {
        found = entry->value == value;
        ++entry;
        if (found) {
            break;
        }
checkEnd:
        if (entry == self->end) {
            break;
        }
    }
    return found;
}
}

extern "C" {
// 0x800578BC (44 bytes): fn_800578BC
void fn_800578BC() {
    fn_80057564(1, 0xFFFF);
}
}

extern "C" {
// 0x800578E8 (272 bytes): fn_800578E8
void fn_800578E8() {
}
}

extern "C" {
// 0x800579F8 (520 bytes): fn_800579F8
void fn_800579F8() {
}
}

extern "C" {
// 0x80057C00 (568 bytes): fn_80057C00
int fn_80057C00(void*, void*, int, int, int, int) {
    return 0;
}
}

extern "C" {
// 0x80057E38 (48 bytes): fn_80057E38
extern int lbl_803078E4[2];

void fn_80057E38(int initialize, int priority) {
    if (priority != 0xFFFF) {
        return;
    }
    if (initialize != 0) {
        lbl_803078E4[0] = 0;
        lbl_803078E4[1] = 0;
    }
}
}

extern "C" {
// 0x80057E68 (84 bytes): fn_80057E68
void fn_80057E68(char* object) {
    char* emptyName = m_EmptyData__Q25x_std6string;
    const void* vtable = lbl_802A84A0;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<char**>(object + 4) = emptyName;
    *reinterpret_cast<const void**>(object + 0x18) = vtable;
    *reinterpret_cast<int*>(object + 8) = 0;
    *reinterpret_cast<int*>(object + 0xC) = 0;
    *reinterpret_cast<int*>(object + 0x10) = 0;
    int activeCount = lbl_803078E4[0] + 1;
    lbl_803078E4[0] = activeCount;
    if (activeCount > lbl_803078E4[1]) {
        lbl_803078E4[1] = activeCount;
    }
}
}

extern "C" {
// 0x80057EBC (116 bytes): fn_80057EBC
void fn_80057EBC() {
}
}

extern "C" {
// 0x80057F30 (80 bytes): fn_80057F30
int fn_80057F30(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025B7B0) != 0) {
        result = 1;
    }
    return result;
}
}

// 0x80057F80 (8 bytes): CLinkConditional::IsTrue
int CLinkConditional::IsTrue() {
    return 1;
}

extern "C" {
// 0x80057F88 (56 bytes): fn_80057F88
void* fn_80057F88(char* self) {
    struct Allocator {};
    Allocator allocator;
    fn_8022B364(self + 4, &allocator);
    return self;
}
}

extern "C" {
// 0x80057FC0 (164 bytes): __dt__17CLinkConditionalsFv
void __dt__17CLinkConditionalsFv() {
}
}

extern "C" {
// 0x80058064 (44 bytes): fn_80058064
void fn_8022B39C(void*, void* const*);

void fn_80058064(char* self, void* value) {
    fn_8022B39C(self + 4, &value);
}
}

extern "C" {
// 0x80058090 (120 bytes): fn_80058090
int fn_80058090(void* self, void* parser, int mode, int value, int extra) {
    int result = 1;
    switch (mode) {
    case 0:
        result = fn_80057C00(self, parser, 0, 0, value, extra);
        break;
    case 1:
        result = fn_80057C00(self, parser, 1, 0, value, extra);
        break;
    case 2:
        result = fn_80057C00(self, parser, 2, 0, value, extra);
        break;
    }
    return result;
}
}

extern "C" {
// 0x80058108 (44 bytes): fn_80058108
void fn_80058108() {
    fn_80057E38(1, 0xFFFF);
}
}

extern "C" {
// 0x80058134 (284 bytes): fn_80058134
void fn_80058134() {
}
}

extern "C" {
// 0x80058250 (544 bytes): fn_80058250
void fn_80058250() {
}
}

extern "C" {
// 0x80058470 (1092 bytes): fn_80058470
void fn_80058470() {
}
}

extern "C" {
// 0x800588B4 (736 bytes): fn_800588B4
int fn_800588B4(void* object, void* parserObject) {
    char* self = static_cast<char*>(object);
    char* parser = static_cast<char*>(parserObject);
    int result = 0;
    int value = result;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025BA5C) != 0) {
        result = 1;
        const SceneNameCheckEntry& delay = (*reinterpret_cast<const SceneNameCheckEntry**>(parser))[11];
        if (delay.hasProperty(parser + delay.adjustment, lbl_8025BA2C) != 0) {
            float& time = *reinterpret_cast<float*>(self + 4);
            if (time < lbl_8025BB80) {
                time *= lbl_8025BB84;
            }
        } else {
            const SceneNameCheckEntry& duration = (*reinterpret_cast<const SceneNameCheckEntry**>(parser))[11];
            if (duration.hasProperty(parser + duration.adjustment, lbl_8025BA30) != 0) {
                float& time = *reinterpret_cast<float*>(self + 8);
                if (time < lbl_8025BB80) {
                    time *= lbl_8025BB84;
                }
            }
        }
    } else {
        const SceneParseEntry& repeat = (*reinterpret_cast<const SceneParseEntry**>(parser))[0x170 / 8];
        if (repeat.read(parser + repeat.adjustment, lbl_8025BAEC, &value)) {
            result = 1;
            if (value > 127) {
                LogWarning__5CGameFPCce(_g_Game, lbl_8025BAF0, value);
            }
            int repeatCount;
            if (value >= 0) {
                if (value > 1) {
                    repeatCount = static_cast<unsigned char>(value) - 1;
                } else {
                    repeatCount = 0;
                }
            } else {
                repeatCount = -1;
            }
            self[0x23] = static_cast<char>(repeatCount);
        } else {
            const SceneParseEntry& loop = (*reinterpret_cast<const SceneParseEntry**>(parser))[0x170 / 8];
            if (loop.read(parser + loop.adjustment, lbl_8025BB28, &value)) {
                result = 1;
                bool inRange = false;
                if (value >= -128) {
                    inRange = value <= 127;
                }
                if (!inRange) {
                    LogWarning__5CGameFPCce(_g_Game, lbl_8025BB2C, value);
                }
                self[0x24] = static_cast<char>(value);
            } else {
                const SceneParseEntry& settingS = (*reinterpret_cast<const SceneParseEntry**>(parser))[0x170 / 8];
                if (settingS.read(parser + settingS.adjustment, lbl_8025BB68, &value)) {
                    result = 1;
                    self[0x25] = static_cast<char>(value);
                } else {
                    const SceneParseEntry& settingE = (*reinterpret_cast<const SceneParseEntry**>(parser))[0x170 / 8];
                    if (settingE.read(parser + settingE.adjustment, lbl_8025BB6C, &value)) {
                        result = 1;
                        self[0x27] = static_cast<char>(value);
                    } else {
                        const SceneParseEntry& settingF = (*reinterpret_cast<const SceneParseEntry**>(parser))[0x170 / 8];
                        if (settingF.read(parser + settingF.adjustment, lbl_8025BB70, &value)) {
                            result = 1;
                            self[0x26] = static_cast<char>(value);
                        } else {
                            const SceneNameCheckEntry& target = (*reinterpret_cast<const SceneNameCheckEntry**>(parser))[11];
                            if (target.hasProperty(parser + target.adjustment, lbl_8025BB74) != 0) {
                                result = 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}
}

extern "C" {
// 0x80058B94 (1180 bytes): fn_80058B94
void fn_80058B94() {
}
}

extern "C" {
// 0x80059030 (320 bytes): fn_80059030
void fn_80059030() {
}
}

extern "C" {
// 0x80059170 (1100 bytes): fn_80059170
void fn_80059170() {
}
}

extern "C" {
// 0x800595BC (1556 bytes): fn_800595BC
void fn_800595BC() {
}
}

extern "C" {
// 0x80059BD0 (204 bytes): RemoveUnsedEvents__11CLinkEventsFv
void RemoveUnsedEvents__11CLinkEventsFv() {
}
}

extern "C" {
// 0x80059C9C (48 bytes): fn_80059C9C
extern int lbl_803078EC[2];

void fn_80059C9C(int initialize, int priority) {
    if (priority != 0xFFFF) {
        return;
    }
    if (initialize != 0) {
        lbl_803078EC[0] = 0;
        lbl_803078EC[1] = 0;
    }
}
}

extern "C" {
// 0x80059CCC (136 bytes): fn_80059CCC
void fn_80059CCC(char* object) {
    char* emptyName = m_EmptyData__Q25x_std6string;
    float defaultTime = lbl_8025BCB8;
    const void* vtable = lbl_802A84C8;
    *reinterpret_cast<const void**>(object + 0x28) = vtable;
    *reinterpret_cast<char**>(object + 0x1C) = emptyName;
    object[0x24] = 0;
    *reinterpret_cast<short*>(object + 0x20) = -1;
    *reinterpret_cast<float*>(object + 0x18) = defaultTime;
    object[0x27] = 0;
    *reinterpret_cast<char**>(object + 0x10) = emptyName;
    *reinterpret_cast<char**>(object + 0x14) = emptyName;
    object[0x25] = 0;
    *reinterpret_cast<float*>(object + 4) = defaultTime;
    *reinterpret_cast<float*>(object + 8) = defaultTime;
    object[0x23] = 0;
    *reinterpret_cast<int*>(object + 0xC) = 0;
    object[0x22] = 0;
    object[0x26] = 0;

    int activeCount = lbl_803078EC[0] + 1;
    lbl_803078EC[0] = activeCount;
    if (activeCount > lbl_803078EC[1]) {
        lbl_803078EC[1] = activeCount;
    }
}
}

extern "C" {
// 0x80059D54 (164 bytes): fn_80059D54
void fn_80059D54() {
}
}

extern "C" {
// 0x80059DF8 (4 bytes): fn_80059DF8
void fn_80059DF8() {
}
}

extern "C" {
// 0x80059DFC (4 bytes): fn_80059DFC
void fn_80059DFC() {
}
}

extern "C" {
// 0x80059E00 (52 bytes): fn_80059E00
void* fn_80059E00(void* self) {
    struct Allocator {};
    Allocator allocator;
    fn_8022B794(self, &allocator);
    return self;
}
}

extern "C" {
// 0x80059E34 (144 bytes): __dt__11CLinkEventsFv
void __dt__11CLinkEventsFv() {
}
}

extern "C" {
// 0x80059EC4 (140 bytes): Trigger__5CLinkFR6CLevelP9CParticle
void Trigger__5CLinkFR6CLevelP9CParticle() {
}
}

extern "C" {
// 0x80059F50 (184 bytes): fn_80059F50
void fn_80059F50() {
}
}

extern "C" {
// 0x8005A008 (76 bytes): __dt__18CPendingLinkEventsFv
void __dt__18CPendingLinkEventsFv(void* self, unsigned int flags) {
    clear__18CPendingLinkEventsFv(self);
    fn_0x8022B4A8(self, 0);
    if (flags & 1) {
        __dl__19CGameClassAllocatorPv(self);
    }
}
}

extern "C" {
// 0x8005A054 (104 bytes): clear__18CPendingLinkEventsFv
void clear__18CPendingLinkEventsFv(void*) {
}
}

extern "C" {
// 0x8005A0BC (40 bytes): fn_8005A0BC
void fn_8022B870(void*, void* const*);

void fn_8005A0BC(void* self, void* event) {
    fn_8022B870(self, &event);
}
}

extern "C" {
// 0x8005A0E4 (68 bytes): fn_8005A0E4
char* fn_8005A0E4() {
    SceneWordPair descriptor = lbl_8025B9D8;
    return fn_8006B9F0(static_cast<char*>(__nw__19CGameClassAllocatorUi(0x40)), &descriptor);
}
}

extern "C" {
// 0x8005A128 (44 bytes): fn_8005A128
void* fn_8005A128() {
    return fn_8006BF3C(__nw__19CGameClassAllocatorUi(0x38), 0);
}
}

extern "C" {
// 0x8005A154 (68 bytes): fn_8005A154
char* fn_8005A154() {
    SceneWordPair descriptor = lbl_8025B9E0;
    return fn_8006BA44(static_cast<char*>(__nw__19CGameClassAllocatorUi(0x40)), &descriptor);
}
}

extern "C" {
// 0x8005A198 (68 bytes): fn_8005A198
char* fn_8005A198() {
    SceneWordPair descriptor = lbl_8025B9E8;
    return fn_8006B9F0(static_cast<char*>(__nw__19CGameClassAllocatorUi(0x40)), &descriptor);
}
}

extern "C" {
// 0x8005A1DC (44 bytes): fn_8005A1DC
void* fn_8005A1DC() {
    return fn_8006BD2C(__nw__19CGameClassAllocatorUi(0x34), 1);
}
}

extern "C" {
// 0x8005A208 (44 bytes): fn_8005A208
void* fn_8005A208() {
    return fn_8006BD2C(__nw__19CGameClassAllocatorUi(0x34), 0);
}
}

extern "C" {
// 0x8005A234 (44 bytes): fn_8005A234
void* fn_8005A234() {
    return fn_8006C0F4(__nw__19CGameClassAllocatorUi(0x30), 0);
}
}

extern "C" {
// 0x8005A260 (44 bytes): fn_8005A260
void* fn_8005A260() {
    return fn_8006C1A4(__nw__19CGameClassAllocatorUi(0x30), 0);
}
}

extern "C" {
// 0x8005A28C (44 bytes): fn_8005A28C
void* fn_8005A28C() {
    return fn_8006C254(__nw__19CGameClassAllocatorUi(0x30), 0);
}
}

extern "C" {
// 0x8005A2B8 (44 bytes): fn_8005A2B8
void* fn_8005A2B8() {
    return fn_8006C1A4(__nw__19CGameClassAllocatorUi(0x30), 1);
}
}

extern "C" {
// 0x8005A2E4 (44 bytes): fn_8005A2E4
void* fn_8005A2E4() {
    return fn_8006C254(__nw__19CGameClassAllocatorUi(0x30), 1);
}
}

extern "C" {
// 0x8005A310 (44 bytes): fn_8005A310
void* fn_8005A310() {
    return fn_8006C0F4(__nw__19CGameClassAllocatorUi(0x30), 1);
}
}

extern "C" {
// 0x8005A33C (44 bytes): fn_8005A33C
void* fn_8005A33C() {
    return fn_8006BF3C(__nw__19CGameClassAllocatorUi(0x38), 1);
}
}

extern "C" {
// 0x8005A368 (40 bytes): fn_8005A368
void* fn_8005A368() {
    return fn_8006E108(__nw__19CGameClassAllocatorUi(0x40));
}
}

extern "C" {
// 0x8005A390 (44 bytes): fn_8005A390
void fn_8005A390() {
    fn_80059C9C(1, 0xFFFF);
}
}

extern "C" {
// 0x8005A3BC (228 bytes): fn_8005A3BC
void fn_8005A3BC() {
}
}

extern "C" {
// 0x8005A4A0 (228 bytes): fn_8005A4A0
void fn_8005A4A0() {
}
}

extern "C" {
// 0x8005A584 (304 bytes): fn_8005A584
void fn_8005A584() {
}
}

extern "C" {
// 0x8005A6B4 (360 bytes): fn_8005A6B4
void fn_8005A6B4() {
}
}

extern "C" {
// 0x8005A81C (40 bytes): fn_8005A81C
void* fn_8005A81C() {
    return fn_8005AC08(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8005A844 (40 bytes): fn_8005A844
void* fn_8005A844() {
    return fn_8005ADE8(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8005A86C (40 bytes): fn_8005A86C
void* fn_8005A86C() {
    return fn_8005AFC8(__nw__19CGameClassAllocatorUi(0x38));
}
}

extern "C" {
// 0x8005A894 (40 bytes): fn_8005A894
void* fn_8005A894() {
    return fn_8005B1FC(__nw__19CGameClassAllocatorUi(0x40));
}
}

extern "C" {
// 0x8005A8BC (40 bytes): fn_8005A8BC
void* fn_8005A8BC() {
    return fn_8005B380(__nw__19CGameClassAllocatorUi(0x40));
}
}

extern "C" {
// 0x8005A8E4 (40 bytes): fn_8005A8E4
void* fn_8005A8E4() {
    return fn_8005B570(__nw__19CGameClassAllocatorUi(0x44));
}
}

extern "C" {
// 0x8005A90C (56 bytes): fn_8005A90C
void fn_8005A90C(char* self, void*, void*, const char* particle) {
    const SceneVirtualEntryArg& entry =
        (*reinterpret_cast<const SceneVirtualEntryArg**>(self + 0x28))[5];
    entry.call(self + entry.adjustment, *reinterpret_cast<void* const*>(particle + 0x58));
}
}

extern "C" {
// 0x8005A944 (76 bytes): fn_8005A944
void* Level__9CParticle(void* particle);

void fn_8005A944(char* self, void* particle) {
    void* level = Level__9CParticle(particle);
    const SceneVirtualEntryArg& entry =
        (*reinterpret_cast<const SceneVirtualEntryArg**>(self + 0x28))[5];
    entry.call(self + entry.adjustment, level);
}
}

extern "C" {
// 0x8005A990 (92 bytes): fn_8005A990
int fn_8005A990(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C464) != 0) {
        result = 1;
    } else {
        result = fn_800588B4(self, parser);
    }
    return result;
}
}

extern "C" {
// 0x8005A9EC (152 bytes): fn_8005A9EC
void fn_8005A9EC(char* self) {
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
// 0x8005AA84 (136 bytes): fn_8005AA84
void fn_8005AA84(char* self, char* level) {
    void* processing = _s_pPostProcessing__15CPostProcessing;
    const SceneEffectIdEntry& getId = (*reinterpret_cast<const SceneEffectIdEntry**>(self + 0x28))[10];
    int effectId = getId.call(self + getId.adjustment);
    char* effect = fn_8007C340(processing, effectId, -1);
    if (effect != 0) {
        const SceneIntVirtualCall& entry = (*reinterpret_cast<const SceneIntVirtualCall**>(effect + 0x20))[5];
        entry.call(effect + entry.adjustment, 0);
        fn_8007B6E4(*reinterpret_cast<void**>(level + 0x1F0), effect);
    }
}
}

extern "C" {
// 0x8005AB0C (120 bytes): fn_8005AB0C
void fn_8005AB0C(char* self) {
    void* processing = _s_pPostProcessing__15CPostProcessing;
    const SceneEffectIdEntry& getId = (*reinterpret_cast<const SceneEffectIdEntry**>(self + 0x28))[10];
    int effectId = getId.call(self + getId.adjustment);
    char* effect = fn_8007C430(processing, effectId, -1);
    if (effect != 0) {
        const SceneIntVirtualCall& entry = (*reinterpret_cast<const SceneIntVirtualCall**>(effect + 0x20))[5];
        entry.call(effect + entry.adjustment, 2);
    }
}
}

extern "C" {
// 0x8005AB84 (120 bytes): fn_8005AB84
void fn_8005AB84(char* self) {
    void* processing = _s_pPostProcessing__15CPostProcessing;
    const SceneEffectIdEntry& getId = (*reinterpret_cast<const SceneEffectIdEntry**>(self + 0x28))[10];
    int effectId = getId.call(self + getId.adjustment);
    char* effect = fn_8007C430(processing, effectId, -1);
    if (effect != 0) {
        const SceneIntVirtualCall& entry = (*reinterpret_cast<const SceneIntVirtualCall**>(effect + 0x20))[5];
        entry.call(effect + entry.adjustment, 1);
    }
}
}

extern "C" {
// 0x8005ABFC (12 bytes): fn_8005ABFC
extern int lbl_802A4B10[2];
int fn_8005ABFC() {
    return lbl_802A4B10[0];
}
}

extern "C" {
// 0x8005AC08 (100 bytes): fn_8005AC08
extern const char lbl_802A86D8[];

static inline void SceneClearFlagBytes(char* flags, char value) {
    flags[3] = value;
    flags[2] = value;
    flags[1] = value;
    flags[0] = value;
}

void* fn_8005AC08(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80059CCC(object);
    *reinterpret_cast<int*>(object + 0x2C) = 1;
    object[0x30] = 0;
    *reinterpret_cast<const void**>(object + 0x28) = lbl_802A86D8;
    SceneClearFlagBytes(object + 0x34, 0);
    return memory;
}
}

extern "C" {
// 0x8005AC6C (152 bytes): fn_8005AC6C
void fn_8005AC6C(char* self) {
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
// 0x8005AD04 (216 bytes): fn_8005AD04
void fn_8005AD04() {
}
}

extern "C" {
// 0x8005ADDC (12 bytes): fn_8005ADDC
extern const char* lbl_802A4B00;
const char* fn_8005ADDC() {
    return lbl_802A4B00;
}
}

extern "C" {
// 0x8005ADE8 (100 bytes): fn_8005ADE8
extern const char lbl_802A8678[];

void* fn_8005ADE8(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80059CCC(object);
    *reinterpret_cast<int*>(object + 0x2C) = 1;
    object[0x30] = 0;
    *reinterpret_cast<const void**>(object + 0x28) = lbl_802A8678;
    SceneClearFlagBytes(object + 0x34, 0);
    return memory;
}
}

extern "C" {
// 0x8005AE4C (152 bytes): fn_8005AE4C
void fn_8005AE4C(char* self) {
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
// 0x8005AEE4 (216 bytes): fn_8005AEE4
void fn_8005AEE4() {
}
}

extern "C" {
// 0x8005AFBC (12 bytes): fn_8005AFBC
extern int lbl_802A4AE8[2];
int fn_8005AFBC() {
    return lbl_802A4AE8[0];
}
}

extern "C" {
// 0x8005AFC8 (88 bytes): fn_8005AFC8
void* fn_8005AFC8(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80059CCC(object);
    float defaultValue1 = lbl_8025C6B4;
    *reinterpret_cast<int*>(object + 0x2C) = 1;
    *reinterpret_cast<unsigned char*>(object + 0x30) = 0;
    *reinterpret_cast<const void**>(object + 0x28) = lbl_802A8618;
    *reinterpret_cast<float*>(object + 0x34) = defaultValue1;
    return memory;
}
}

extern "C" {
// 0x8005B020 (192 bytes): fn_8005B020
void fn_8005B020() {
}
}

extern "C" {
// 0x8005B0E0 (152 bytes): fn_8005B0E0
void fn_8005B0E0(char* self) {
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
// 0x8005B178 (120 bytes): fn_8005B178
int fn_8005B178(void* self, void* parser) {
    int result;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C500) != 0 ||
        GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C464) != 0) {
        result = 1;
    } else {
        result = fn_800588B4(self, parser);
    }
    return result;
}
}

extern "C" {
// 0x8005B1F0 (12 bytes): fn_8005B1F0
extern const char lbl_8025C540[];
const char* fn_8005B1F0() {
    return lbl_8025C540;
}
}

extern "C" {
// 0x8005B1FC (100 bytes): fn_8005B1FC
void* fn_8005B1FC(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80059CCC(object);
    float defaultValue1 = lbl_8025C6B8;
    *reinterpret_cast<int*>(object + 0x38) = 0x40;
    *reinterpret_cast<int*>(object + 0x2C) = 1;
    *reinterpret_cast<unsigned char*>(object + 0x30) = 0;
    *reinterpret_cast<const void**>(object + 0x28) = lbl_802A85B8;
    *reinterpret_cast<float*>(object + 0x34) = defaultValue1;
    *reinterpret_cast<int*>(object + 0x3C) = 0x40;
    return memory;
}
}

extern "C" {
// 0x8005B260 (4 bytes): fn_8005B260
void fn_8005B260() {
}
}

extern "C" {
// 0x8005B264 (152 bytes): fn_8005B264
void fn_8005B264(char* self) {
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
// 0x8005B2FC (120 bytes): fn_8005B2FC
int fn_8005B2FC(void* self, void* parser) {
    int result;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C550) != 0 ||
        GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C464) != 0) {
        result = 1;
    } else {
        result = fn_800588B4(self, parser);
    }
    return result;
}
}

extern "C" {
// 0x8005B374 (12 bytes): fn_8005B374
extern int lbl_802A4B20[2];
int fn_8005B374() {
    return lbl_802A4B20[0];
}
}

extern "C" {
// 0x8005B380 (116 bytes): fn_8005B380
extern const char lbl_802A8558[];
extern const float lbl_8025C6BC;

void* fn_8005B380(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80059CCC(object);
    *reinterpret_cast<int*>(object + 0x2C) = 1;
    object[0x30] = 0;
    *reinterpret_cast<const void**>(object + 0x28) = lbl_802A8558;
    SceneClearFlagBytes(object + 0x34, 0);
    *reinterpret_cast<float*>(object + 0x38) = lbl_8025C6BC;
    *reinterpret_cast<float*>(object + 0x3C) = lbl_8025C6BC;
    return memory;
}
}

extern "C" {
// 0x8005B3F4 (152 bytes): fn_8005B3F4
void fn_8005B3F4(char* self) {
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
// 0x8005B48C (216 bytes): fn_8005B48C
void fn_8005B48C() {
}
}

extern "C" {
// 0x8005B564 (12 bytes): fn_8005B564
extern int lbl_802A4B18[2];
int fn_8005B564() {
    return lbl_802A4B18[0];
}
}

extern "C" {
// 0x8005B570 (112 bytes): fn_8005B570
extern const char lbl_802A84F8[];
extern const float lbl_8025C6C0;
extern const float lbl_8025C6C4;

void* fn_8005B570(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80059CCC(object);
    *reinterpret_cast<int*>(object + 0x2C) = 1;
    object[0x30] = 0;
    *reinterpret_cast<const void**>(object + 0x28) = lbl_802A84F8;
    *reinterpret_cast<int*>(object + 0x3C) = 0;
    *reinterpret_cast<float*>(object + 0x40) = lbl_8025C6C0;
    *reinterpret_cast<float*>(object + 0x34) = lbl_8025C6C4;
    *reinterpret_cast<float*>(object + 0x38) = lbl_8025C6C4;
    return memory;
}
}

extern "C" {
// 0x8005B5E0 (152 bytes): fn_8005B5E0
void fn_8005B5E0(char* self) {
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
// 0x8005B678 (120 bytes): fn_8005B678
int fn_8005B678(void* self, void* parser) {
    int result;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C5FC) != 0 ||
        GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C464) != 0) {
        result = 1;
    } else {
        result = fn_800588B4(self, parser);
    }
    return result;
}
}

extern "C" {
// 0x8005B6F0 (424 bytes): fn_8005B6F0
void fn_8005B6F0() {
}
}

extern "C" {
// 0x8005B898 (712 bytes): fn_8005B898
void fn_8005B898() {
}
}

extern "C" {
// 0x8005BB60 (304 bytes): fn_8005BB60
void fn_8005BB60() {
}
}

extern "C" {
// 0x8005BC90 (240 bytes): fn_8005BC90
void fn_8005BC90() {
}
}

extern "C" {
// 0x8005BD80 (892 bytes): fn_8005BD80
void fn_8005BD80() {
}
}

extern "C" {
// 0x8005C0FC (332 bytes): fn_8005C0FC
void fn_8005C0FC() {
}
}

extern "C" {
// 0x8005C248 (512 bytes): fn_8005C248
void fn_8005C248() {
}
}

// 0x8005C448 (1276 bytes): CControllerLinkCause::ConditionIsTrue
void CControllerLinkCause::ConditionIsTrue() {
}

extern "C" {
// 0x8005C944 (228 bytes): fn_8005C944
void fn_8005C944() {
}
}

extern "C" {
// 0x8005CA28 (380 bytes): fn_8005CA28
void fn_8005CA28() {
}
}

extern "C" {
// 0x8005CBA4 (388 bytes): fn_8005CBA4
void fn_8005CBA4() {
}
}

extern "C" {
// 0x8005CD28 (404 bytes): fn_8005CD28
void fn_8005CD28() {
}
}

extern "C" {
// 0x8005CEBC (228 bytes): fn_8005CEBC
void fn_8005CEBC() {
}
}

extern "C" {
// 0x8005CFA0 (220 bytes): fn_8005CFA0
void fn_8005CFA0() {
}
}

extern "C" {
// 0x8005D07C (228 bytes): fn_8005D07C
void fn_8005D07C() {
}
}

extern "C" {
// 0x8005D160 (220 bytes): fn_8005D160
void fn_8005D160() {
}
}

extern "C" {
// 0x8005D23C (228 bytes): fn_8005D23C
void fn_8005D23C() {
}
}

extern "C" {
// 0x8005D320 (240 bytes): fn_8005D320
void fn_8005D320() {
}
}

extern "C" {
// 0x8005D410 (228 bytes): fn_8005D410
void fn_8005D410() {
}
}

extern "C" {
// 0x8005D4F4 (212 bytes): fn_8005D4F4
void fn_8005D4F4() {
}
}

extern "C" {
// 0x8005D5C8 (40 bytes): fn_8005D5C8
void* fn_8005D5C8() {
    return fn_8005DA60(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x8005D5F0 (40 bytes): fn_8005D5F0
void* fn_8005D5F0() {
    return fn_8005DBC0(__nw__19CGameClassAllocatorUi(0x18));
}
}

extern "C" {
// 0x8005D618 (40 bytes): fn_8005D618
void* fn_8005D618() {
    return fn_8005DD2C(__nw__19CGameClassAllocatorUi(0x20));
}
}

extern "C" {
// 0x8005D640 (40 bytes): fn_8005D640
void* fn_8005D640() {
    return fn_8005DE44(__nw__19CGameClassAllocatorUi(0x30));
}
}

extern "C" {
// 0x8005D668 (40 bytes): fn_8005D668
void* fn_8005D668() {
    return fn_8005DF28(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x8005D690 (44 bytes): fn_8005D690
void* fn_8005D690() {
    return fn_8005E00C(__nw__19CGameClassAllocatorUi(0x20), 1);
}
}

extern "C" {
// 0x8005D6BC (44 bytes): fn_8005D6BC
void* fn_8005D6BC() {
    return fn_8005E00C(__nw__19CGameClassAllocatorUi(0x20), 0);
}
}

extern "C" {
// 0x8005D6E8 (40 bytes): fn_8005D6E8
void* fn_8005D6E8() {
    return fn_8005E0CC(__nw__19CGameClassAllocatorUi(0x18));
}
}

extern "C" {
// 0x8005D710 (40 bytes): fn_8005D710
void* fn_8005D710() {
    return fn_8005E2B0(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x8005D738 (40 bytes): fn_8005D738
void* fn_8005D738() {
    return fn_8005E304(__nw__19CGameClassAllocatorUi(0x1C));
}
}

extern "C" {
// 0x8005D760 (40 bytes): fn_8005D760
void* fn_8005D760() {
    return fn_8005E3E4(__nw__19CGameClassAllocatorUi(0x2C));
}
}

extern "C" {
// 0x8005D788 (40 bytes): fn_8005D788
void* fn_8005D788() {
    return fn_8005E444(__nw__19CGameClassAllocatorUi(0x1C));
}
}

extern "C" {
// 0x8005D7B0 (40 bytes): fn_8005D7B0
void* fn_8005D7B0() {
    return fn_8005E550(__nw__19CGameClassAllocatorUi(0x1C));
}
}

extern "C" {
// 0x8005D7D8 (40 bytes): fn_8005D7D8
void* fn_8005D7D8() {
    return fn_8005E694(__nw__19CGameClassAllocatorUi(0x1C));
}
}

extern "C" {
// 0x8005D800 (40 bytes): fn_8005D800
void* fn_8005D800() {
    return fn_8005E774(__nw__19CGameClassAllocatorUi(0x18));
}
}

extern "C" {
// 0x8005D828 (40 bytes): fn_8005D828
void* fn_8005D828() {
    return fn_8005E854(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x8005D850 (40 bytes): fn_8005D850
void* fn_8005D850() {
    return fn_8005E918(__nw__19CGameClassAllocatorUi(0x20));
}
}

extern "C" {
// 0x8005D878 (40 bytes): fn_8005D878
void* fn_8005D878() {
    return fn_8005E96C(__nw__19CGameClassAllocatorUi(0x20));
}
}

extern "C" {
// 0x8005D8A0 (40 bytes): fn_8005D8A0
void* fn_8005D8A0() {
    return fn_8005E9C0(__nw__19CGameClassAllocatorUi(0x18));
}
}

extern "C" {
// 0x8005D8C8 (40 bytes): fn_8005D8C8
void* fn_8005D8C8() {
    return fn_8005EAC4(__nw__19CGameClassAllocatorUi(0x20));
}
}

extern "C" {
// 0x8005D8F0 (44 bytes): fn_8005D8F0
void* fn_8005D8F0() {
    return fn_8005EB18(__nw__19CGameClassAllocatorUi(0x24), 1);
}
}

extern "C" {
// 0x8005D91C (44 bytes): fn_8005D91C
void* fn_8005D91C() {
    return fn_8005EB18(__nw__19CGameClassAllocatorUi(0x24), 0);
}
}

extern "C" {
// 0x8005D948 (40 bytes): fn_8005D948
void* fn_8005D948() {
    return fn_8005EB74(__nw__19CGameClassAllocatorUi(0x18));
}
}

extern "C" {
// 0x8005D970 (40 bytes): fn_8005D970
void* fn_8005D970() {
    return fn_8005EC40(__nw__19CGameClassAllocatorUi(0x18));
}
}

extern "C" {
// 0x8005D998 (40 bytes): fn_8005D998
void* fn_8005D998() {
    return fn_8005ED0C(__nw__19CGameClassAllocatorUi(0x20));
}
}

extern "C" {
// 0x8005D9C0 (40 bytes): fn_8005D9C0
void* fn_8005D9C0() {
    return fn_8005EE48(__nw__19CGameClassAllocatorUi(0x18));
}
}

extern "C" {
// 0x8005D9E8 (40 bytes): fn_8005D9E8
void* fn_8005D9E8() {
    return fn_8005EFBC(__nw__19CGameClassAllocatorUi(0x1C));
}
}

extern "C" {
// 0x8005DA10 (40 bytes): fn_8005DA10
void* fn_8005DA10() {
    return fn_8005F0C8(__nw__19CGameClassAllocatorUi(0x18));
}
}

extern "C" {
// 0x8005DA38 (40 bytes): fn_8005DA38
void* fn_8005DA38() {
    return fn_8005F194(__nw__19CGameClassAllocatorUi(0x18));
}
}

extern "C" {
// 0x8005DA60 (80 bytes): fn_8005DA60
void* fn_8005DA60(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8CA8;
    *reinterpret_cast<int*>(object + 0x18) = 5;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    return memory;
}
}

extern "C" {
// 0x8005DAB0 (104 bytes): fn_8005DAB0
int fn_8005DAB0(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C750) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005DB18 (104 bytes): fn_8005DB18
int fn_8005DB18(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C7B8) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005DB80 (64 bytes): fn_8005DB80
static inline bool SceneHasMask(const char* object, int mask) {
    return (*reinterpret_cast<const int*>(object + 0x34) & mask) != 0;
}

int fn_8005DB80(const char* self, const char* object) {
    int result = 0;
    if (object != 0) {
        int mask = *reinterpret_cast<const int*>(self + 0x14);
        if (mask == 0 || SceneHasMask(object, mask)) {
            result = 1;
        }
    }
    return result;
}
}

extern "C" {
// 0x8005DBC0 (72 bytes): fn_8005DBC0
void* fn_8005DBC0(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    float defaultValue1 = lbl_8025CE80;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8C48;
    *reinterpret_cast<float*>(object + 0x14) = defaultValue1;
    return memory;
}
}

extern "C" {
// 0x8005DC08 (104 bytes): fn_8005DC08
int fn_8005DC08(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C7E0) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005DC70 (188 bytes): fn_8005DC70
void fn_8005DC70() {
}
}

extern "C" {
// 0x8005DD2C (76 bytes): fn_8005DD2C
void* fn_8005DD2C(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8C18;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x18) = 0;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    return memory;
}
}

extern "C" {
// 0x8005DD78 (104 bytes): fn_8005DD78
int fn_8005DD78(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C80C) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005DDE0 (100 bytes): fn_8005DDE0
int fn_8005DDE0(const char* self, void*, const char* context) {
    const int* time = reinterpret_cast<const int*>(
        *reinterpret_cast<char* const*>(*reinterpret_cast<char* const*>(context + 0x58) + 0x1A4) + 0x10);
    int result = 0;
    int hour = *reinterpret_cast<const int*>(self + 0x14);
    if (hour < 0 || hour == time[3]) {
        int minute = *reinterpret_cast<const int*>(self + 0x18);
        if (minute < 0 || minute == time[2]) {
            int second = *reinterpret_cast<const int*>(self + 0x1C);
            if (second < 0 || second == time[1]) {
                result = 1;
            }
        }
    }
    return result;
}
}

extern "C" {
// 0x8005DE44 (96 bytes): fn_8005DE44
void* fn_8005DE44(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<int*>(object + 0x18) = 0;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    *reinterpret_cast<int*>(object + 0x28) = 0;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8BE8;
    *reinterpret_cast<int*>(object + 0x14) = 4;
    *reinterpret_cast<int*>(object + 0x2C) = 0;
    return memory;
}
}

extern "C" {
// 0x8005DEA4 (132 bytes): fn_8005DEA4
int fn_8005DEA4(char* self, char* parser) {
    int found = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C858);
    int result = 0;
    if (found != 0) {
        result = 1;
        int& count = *reinterpret_cast<int*>(self + 0x14);
        if (count == 0) {
            count = 20;
        }
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005DF28 (88 bytes): fn_8005DF28
void* fn_8005DF28(void* memory) {
    char* self = static_cast<char*>(memory);
    fn_80057594(self);
    *reinterpret_cast<const void**>(self + 0x10) = lbl_802A8BB8;
    __ct__12CHistoryItemFv(self + 0x14);
    *reinterpret_cast<int*>(self + 0x1C) = 0;
    *reinterpret_cast<int*>(self + 0x20) = 0;
    *reinterpret_cast<int*>(self + 0x24) = 1;
    return self;
}
}

extern "C" {
// 0x8005DF80 (140 bytes): fn_8005DF80
int fn_8005DF80(char* self, char* parser) {
    int found = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C928);
    int result = 0;
    if (found != 0 || fn_80045EFC(self + 0x14, parser, lbl_8025C968, lbl_8025C970) != 0 ||
        fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E00C (88 bytes): fn_8005E00C
void* fn_8005E00C(void* memory, int option) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8B88;
    *reinterpret_cast<char**>(object + 0x1C) = emptyName1;
    *reinterpret_cast<int*>(object + 0x14) = option;
    *reinterpret_cast<int*>(object + 0x18) = 0;
    return memory;
}
}

extern "C" {
// 0x8005E064 (104 bytes): fn_8005E064
int fn_8005E064(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C980) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E0CC (72 bytes): fn_8005E0CC
void* fn_8005E0CC(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8B58;
    *reinterpret_cast<char**>(object + 0x14) = emptyName1;
    return memory;
}
}

extern "C" {
// 0x8005E114 (204 bytes): fn_8005E114
int fn_8005E114(char* self, char* parser) {
    int found = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025C9B8);
    int result = 0;
    if (found != 0) {
        result = 1;
        const SceneNameCheckEntry& entry = (*reinterpret_cast<const SceneNameCheckEntry**>(parser))[11];
        if (entry.hasProperty(parser + entry.adjustment, lbl_8025C9B0) != 0) {
            SceneString& path = *reinterpret_cast<SceneString*>(self + 0x14);
            const char* name = path.data;
            if (*reinterpret_cast<const int*>(name - 8) != 0) {
                __as__Q25x_std6stringFPCc(&path, DataFileName__5CGameCFPCc(_g_Game, name));
                NormalizePath__5CGameFRQ25x_std6string(&path);
            }
        }
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E1E0 (116 bytes): fn_8005E1E0
extern void* lbl_802A4AB0;

int fn_8005E1E0(const char* self) {
    const char* text = *reinterpret_cast<char* const*>(self + 0x14);
    int result = 0;
    if (*reinterpret_cast<const int*>(text - 8) == 0) {
        result = 1;
    } else {
        const char* game = reinterpret_cast<const char*>(lbl_802A4AB0);
        if (game != 0) {
            const char* name = *reinterpret_cast<char* const*>(game + 0x24);
            if (x_stricmp__FPCcT0(text, *name != 0 ? name : 0) == 0) {
                result = 1;
            }
        }
    }
    return result;
}
}

extern "C" {
// 0x8005E254 (92 bytes): fn_8005E254
struct SceneVirtualEntry3 {
    short adjustment;
    short unused;
    void (*call)(char*, int, int, int);
};

extern void* lbl_802A4AB0;

void fn_8005E254(void* value, char* object) {
    const SceneVirtualEntry3& entry =
        (*reinterpret_cast<const SceneVirtualEntry3**>(object + 0x260))[13];
    lbl_802A4AB0 = value;
    entry.call(object + entry.adjustment, 32, 0, 0);
    lbl_802A4AB0 = 0;
}
}

extern "C" {
// 0x8005E2B0 (84 bytes): fn_8005E2B0
void* fn_8005E2B0(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8B28;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x18) = 0;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    return memory;
}
}

extern "C" {
// 0x8005E304 (72 bytes): fn_8005E304
void* fn_8005E304(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8AF8;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x18) = 0;
    return memory;
}
}

extern "C" {
// 0x8005E34C (104 bytes): fn_8005E34C
int fn_8005E34C(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CA3C) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E3B4 (32 bytes): fn_8005E3B4
void fn_8005E3B4(int* state, int enabled) {
    if (enabled != 0) {
        *state = 1;
    } else {
        *state = 2;
    }
}
}

extern "C" {
// 0x8005E3D4 (16 bytes): fn_8005E3D4
struct LinkEventPair {
    void* first;
    void* second;
};

void fn_8005E3D4(LinkEventPair* self, void* value) {
    self->second = value;
    self->first = 0;
}
}

extern "C" {
// 0x8005E3E4 (96 bytes): fn_8005E3E4
extern const char lbl_802A8AC8[];

void* fn_8005E3E4(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    char* emptyName = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8AC8;
    *reinterpret_cast<char**>(object + 0x18) = emptyName;
    *reinterpret_cast<char**>(object + 0x1C) = emptyName;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    *reinterpret_cast<int*>(object + 0x28) = 0;
    return memory;
}
}

extern "C" {
// 0x8005E444 (72 bytes): fn_8005E444
void* fn_8005E444(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8A98;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x18) = 0;
    return memory;
}
}

extern "C" {
// 0x8005E48C (104 bytes): fn_8005E48C
int fn_8005E48C(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CB00) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E4F4 (92 bytes): fn_8005E4F4
int fn_8005E4F4(const char* self, void*, void*, const int* valuePtr) {
    int value = *valuePtr;
    int result = 1;
    int mask = *reinterpret_cast<const int*>(self + 0x14);
    if (mask != 0) {
        int hit = 0;
        if (value & mask) {
            hit = 1;
        }
        result = hit;
    }
    int required = *reinterpret_cast<const int*>(self + 0x18);
    if (required != 0) {
        result = result && (value & required) == required;
    }
    return result;
}
}

extern "C" {
// 0x8005E550 (76 bytes): fn_8005E550
extern const char lbl_802A8A68[];

void* fn_8005E550(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    char* emptyName = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8A68;
    *reinterpret_cast<char**>(object + 0x14) = emptyName;
    *reinterpret_cast<char**>(object + 0x18) = emptyName;
    return memory;
}
}

extern "C" {
// 0x8005E59C (104 bytes): fn_8005E59C
int fn_8005E59C(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CB38) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E604 (144 bytes): fn_8005E604
int fn_8005E604(const char* self, void*, void* actor, const char* name) {
    if (name == 0) {
        name = lbl_8025C738;
    }
    const char* actorName = fn_800D4518(actor);
    int result = 0;
    const char* first = *reinterpret_cast<char* const*>(self + 0x14);
    if (*reinterpret_cast<const int*>(first - 8) == 0 || x_stricmp__FPCcT0(first, name) == 0) {
        const char* second = *reinterpret_cast<char* const*>(self + 0x18);
        if (*reinterpret_cast<const int*>(second - 8) == 0 || x_stricmp__FPCcT0(second, actorName) == 0) {
            result = 1;
        }
    }
    return result;
}
}

extern "C" {
// 0x8005E694 (76 bytes): fn_8005E694
void* fn_8005E694(void* memory) {
    // Constructor body still unrecovered.
    return memory;
}
}

extern "C" {
// 0x8005E6E0 (148 bytes): fn_8005E6E0
void fn_8005E6E0() {
}
}

extern "C" {
// 0x8005E774 (72 bytes): fn_8005E774
void* fn_8005E774(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8A08;
    *reinterpret_cast<char**>(object + 0x14) = emptyName1;
    return memory;
}
}

extern "C" {
// 0x8005E7BC (104 bytes): fn_8005E7BC
int fn_8005E7BC(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CB68) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E824 (48 bytes): fn_8005E824
int fn_8005E824(const char* self, void*, void*, const char* name) {
    return x_stricmp__FPCcT0(name, *reinterpret_cast<const char* const*>(self + 0x14)) == 0;
}
}

extern "C" {
// 0x8005E854 (92 bytes): fn_8005E854
void* fn_8005E854(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    float defaultValue1 = lbl_8025CE84;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A89D8;
    *reinterpret_cast<float*>(object + 0x18) = defaultValue1;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    return memory;
}
}

extern "C" {
// 0x8005E8B0 (104 bytes): fn_8005E8B0
int fn_8005E8B0(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CBAC) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005E918 (84 bytes): fn_8005E918
void* fn_8005E918(void* memory) {
    char* self = static_cast<char*>(memory);
    fn_80057594(self);
    char* empty = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(self + 0x10) = lbl_802A89A8;
    *reinterpret_cast<char**>(self + 0x18) = empty;
    *reinterpret_cast<char**>(self + 0x1C) = empty;
    *reinterpret_cast<int*>(self + 0x14) = 0;
    return self;
}
}

extern "C" {
// 0x8005E96C (84 bytes): fn_8005E96C
void* fn_8005E96C(void* memory) {
    char* self = static_cast<char*>(memory);
    fn_80057594(self);
    char* empty = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(self + 0x10) = lbl_802A8978;
    *reinterpret_cast<char**>(self + 0x18) = empty;
    *reinterpret_cast<char**>(self + 0x1C) = empty;
    *reinterpret_cast<int*>(self + 0x14) = 0;
    return self;
}
}

extern "C" {
// 0x8005E9C0 (68 bytes): fn_8005E9C0
void* fn_8005E9C0(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8948;
    return memory;
}
}

extern "C" {
// 0x8005EA04 (104 bytes): fn_8005EA04
int fn_8005EA04(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CC90) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005EA6C (88 bytes): fn_8005EA6C
int fn_8005EA6C(const char* self, void*, void*, const int* valuePtr) {
    int result = 1;
    if (*reinterpret_cast<const int*>(self + 0x14) != 0) {
        int value = *valuePtr;
        result = 0;
        if ((*reinterpret_cast<const int*>(self + 0x14) & 1) && value != 0) {
            result = 1;
        }
        if (*reinterpret_cast<const int*>(self + 0x14) & 2) {
            result = result || value == 0;
        }
    }
    return result;
}
}

extern "C" {
// 0x8005EAC4 (84 bytes): fn_8005EAC4
void* fn_8005EAC4(void* memory) {
    char* self = static_cast<char*>(memory);
    fn_80057594(self);
    char* empty = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(self + 0x10) = lbl_802A8918;
    *reinterpret_cast<char**>(self + 0x18) = empty;
    *reinterpret_cast<char**>(self + 0x1C) = empty;
    *reinterpret_cast<int*>(self + 0x14) = 0;
    return self;
}
}

extern "C" {
// 0x8005EB18 (92 bytes): fn_8005EB18
extern const char lbl_802A88E8[];

void* fn_8005EB18(void* memory, int option) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    char* emptyName = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A88E8;
    *reinterpret_cast<char**>(object + 0x1C) = emptyName;
    *reinterpret_cast<char**>(object + 0x20) = emptyName;
    *reinterpret_cast<int*>(object + 0x18) = 0;
    *reinterpret_cast<int*>(object + 0x14) = option;
    return memory;
}
}

extern "C" {
// 0x8005EB74 (68 bytes): fn_8005EB74
void* fn_8005EB74(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A88B8;
    return memory;
}
}

extern "C" {
// 0x8005EBB8 (128 bytes): fn_8005EBB8
int fn_8005EBB8(char* self, char* parser) {
    int found = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CD34);
    int result = 0;
    if (found != 0) {
        result = 1;
        int& count = *reinterpret_cast<int*>(self + 0x14);
        if (count == 0) {
            count = 1;
        }
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005EC38 (8 bytes): fn_8005EC38
int fn_8005EC38() {
    return 1;
}
}

extern "C" {
// 0x8005EC40 (68 bytes): fn_8005EC40
void* fn_8005EC40(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8888;
    return memory;
}
}

extern "C" {
// 0x8005EC84 (104 bytes): fn_8005EC84
int fn_8005EC84(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CD54) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005ECEC (32 bytes): fn_8005ECEC
int fn_8005ECEC(const char* self, void*, void*, const unsigned int* input) {
    unsigned int mask = *input;
    int result = 1;
    unsigned int storedMask = *reinterpret_cast<const unsigned int*>(self + 0x14);
    if ((storedMask & mask) == 0) {
        result = 0;
    }
    return result;
}
}

extern "C" {
// 0x8005ED0C (80 bytes): fn_8005ED0C
void* fn_8005ED0C(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8858;
    *reinterpret_cast<int*>(object + 0x18) = 1;
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    return memory;
}
}

extern "C" {
// 0x8005ED5C (164 bytes): fn_8005ED5C
int fn_8005ED5C(char* self, char* parser) {
    int found = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CD80);
    int result = 0;
    if (found != 0) {
        result = 1;
        const SceneNameCheckEntry& entry = (*reinterpret_cast<const SceneNameCheckEntry**>(parser))[11];
        if (entry.hasProperty(parser + entry.adjustment, lbl_8025CD78) != 0) {
            ++*reinterpret_cast<int*>(self + 0x18);
        }
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005EE00 (72 bytes): fn_8005EE00
bool fn_8005EE00(const int* self, void*, void*, const int* values) {
    bool matches = false;
    if (values != 0 && values[1] == self[6] && values[0] == self[5]) {
        matches = values[2] == self[7];
    }
    return matches;
}
}

extern "C" {
// 0x8005EE48 (72 bytes): fn_8005EE48
void* fn_8005EE48(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8828;
    *reinterpret_cast<char**>(object + 0x14) = emptyName1;
    return memory;
}
}

extern "C" {
// 0x8005EE90 (204 bytes): fn_8005EE90
int fn_8005EE90(char* self, char* parser) {
    int found = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CDC4);
    int result = 0;
    if (found != 0) {
        result = 1;
        const SceneNameCheckEntry& entry = (*reinterpret_cast<const SceneNameCheckEntry**>(parser))[11];
        if (entry.hasProperty(parser + entry.adjustment, lbl_8025CDC0) != 0) {
            SceneString& path = *reinterpret_cast<SceneString*>(self + 0x14);
            const char* name = path.data;
            if (*reinterpret_cast<const int*>(name - 8) != 0) {
                __as__Q25x_std6stringFPCc(&path, DataFileName__5CGameCFPCc(_g_Game, name));
                NormalizePath__5CGameFRQ25x_std6string(&path);
            }
        }
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005EF5C (96 bytes): fn_8005EF5C
bool fn_8005EF5C(const char* self) {
    bool result = false;
    const char* name = *reinterpret_cast<const char* const*>(self + 0x14);
    int length = *reinterpret_cast<const int*>(name - 8);
    if (length == 0) {
        result = true;
    } else if (lbl_802A4B48 != 0) {
        result = x_strnicmp__FPCcT0i(name, lbl_802A4B48 + 0x1C, length - 4) == 0;
    }
    return result;
}
}

extern "C" {
// 0x8005EFBC (72 bytes): fn_8005EFBC
void* fn_8005EFBC(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A87F8;
    *reinterpret_cast<int*>(object + 0x14) = 1;
    *reinterpret_cast<int*>(object + 0x18) = 1;
    return memory;
}
}

extern "C" {
// 0x8005F004 (104 bytes): fn_8005F004
int fn_8005F004(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CDE4) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005F06C (92 bytes): fn_8005F06C
void fn_8005F06C() {
}
}

extern "C" {
// 0x8005F0C8 (68 bytes): fn_8005F0C8
void* fn_8005F0C8(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    *reinterpret_cast<int*>(object + 0x14) = 0;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A87C8;
    return memory;
}
}

extern "C" {
// 0x8005F10C (104 bytes): fn_8005F10C
int fn_8005F10C(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CE14) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005F174 (32 bytes): fn_8005F174
int fn_8005F174(const char* self, void*, void*, const unsigned int* input) {
    unsigned int mask = *input;
    int result = 1;
    unsigned int storedMask = *reinterpret_cast<const unsigned int*>(self + 0x14);
    if ((mask & storedMask) == 0) {
        result = 0;
    }
    return result;
}
}

extern "C" {
// 0x8005F194 (72 bytes): fn_8005F194
void* fn_8005F194(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057594(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x10) = lbl_802A8798;
    *reinterpret_cast<char**>(object + 0x14) = emptyName1;
    return memory;
}
}

extern "C" {
// 0x8005F1DC (104 bytes): fn_8005F1DC
int fn_8005F1DC(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CE38) != 0) {
        result = 1;
    } else if (fn_80057698(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005F244 (92 bytes): fn_8005F244
int fn_8005F244(const char* self, void*, void*, const char* target) {
    if (target == 0) {
        target = lbl_8025C738;
    }
    int result = 0;
    const char* name = *reinterpret_cast<const char* const*>(self + 0x14);
    if (*reinterpret_cast<const int*>(name - 8) == 0 || x_stricmp__FPCcT0(name, target) == 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x8005F2A0 (368 bytes): fn_8005F2A0
void fn_8005F2A0() {
}
}

extern "C" {
// 0x8005F410 (612 bytes): fn_8005F410
void fn_8005F410() {
}
}

extern "C" {
// 0x8005F674 (964 bytes): fn_8005F674
void fn_8005F674() {
}
}

extern "C" {
// 0x8005FA38 (612 bytes): fn_8005FA38
void fn_8005FA38() {
}
}

extern "C" {
// 0x8005FC9C (428 bytes): fn_8005FC9C
void fn_8005FC9C() {
}
}

extern "C" {
// 0x8005FE48 (220 bytes): fn_8005FE48
void fn_8005FE48() {
}
}

extern "C" {
// 0x8005FF24 (252 bytes): fn_8005FF24
void fn_8005FF24() {
}
}

extern "C" {
// 0x80060020 (440 bytes): fn_80060020
void fn_80060020() {
}
}

extern "C" {
// 0x800601D8 (492 bytes): fn_800601D8
void fn_800601D8() {
}
}

extern "C" {
// 0x800603C4 (476 bytes): fn_800603C4
void fn_800603C4() {
}
}

extern "C" {
// 0x800605A0 (556 bytes): fn_800605A0
void fn_800605A0() {
}
}

extern "C" {
// 0x800607CC (40 bytes): fn_800607CC
void* fn_800607CC() {
    return fn_800609AC(__nw__19CGameClassAllocatorUi(0x24));
}
}

extern "C" {
// 0x800607F4 (40 bytes): fn_800607F4
void* fn_800607F4() {
    return fn_80060AF4(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x8006081C (40 bytes): fn_8006081C
void* fn_8006081C() {
    return fn_80060C98(__nw__19CGameClassAllocatorUi(0x2C));
}
}

extern "C" {
// 0x80060844 (40 bytes): fn_80060844
void* fn_80060844() {
    return fn_80060D58(__nw__19CGameClassAllocatorUi(0x2C));
}
}

extern "C" {
// 0x8006086C (40 bytes): fn_8006086C
void* fn_8006086C() {
    return fn_8006130C(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x80060894 (40 bytes): fn_80060894
void* fn_80060894() {
    return fn_80060E14(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x800608BC (40 bytes): fn_800608BC
void* fn_800608BC() {
    return fn_80060EF8(__nw__19CGameClassAllocatorUi(0x2C));
}
}

extern "C" {
// 0x800608E4 (40 bytes): fn_800608E4
void* fn_800608E4() {
    return fn_80060FB4(__nw__19CGameClassAllocatorUi(0x2C));
}
}

extern "C" {
// 0x8006090C (40 bytes): fn_8006090C
void* fn_8006090C() {
    return fn_80061074(__nw__19CGameClassAllocatorUi(0x20));
}
}

extern "C" {
// 0x80060934 (40 bytes): fn_80060934
void* fn_80060934() {
    return fn_80061124(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x8006095C (40 bytes): fn_8006095C
void* fn_8006095C() {
    return fn_80061170(__nw__19CGameClassAllocatorUi(0x28));
}
}

extern "C" {
// 0x80060984 (40 bytes): fn_80060984
void* fn_80060984() {
    return fn_800613C0(__nw__19CGameClassAllocatorUi(0x24));
}
}

extern "C" {
// 0x800609AC (80 bytes): fn_800609AC
void* fn_800609AC(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8E90;
    *reinterpret_cast<char**>(object + 0x20) = emptyName1;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    return memory;
}
}

extern "C" {
// 0x800609FC (104 bytes): fn_800609FC
int fn_800609FC(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CF6C) != 0) {
        result = 1;
    } else if (fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80060A64 (144 bytes): fn_80060A64
void fn_80060A64() {
}
}

extern "C" {
// 0x80060AF4 (76 bytes): fn_80060AF4
void* fn_80060AF4(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8E68;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    return memory;
}
}

extern "C" {
// 0x80060B40 (104 bytes): fn_80060B40
int fn_80060B40(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CFA8) != 0) {
        result = 1;
    } else if (fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80060BA8 (240 bytes): fn_80060BA8
void fn_80060BA8() {
}
}

extern "C" {
// 0x80060C98 (88 bytes): fn_80060C98
void* fn_80060C98(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    float defaultValue1 = lbl_8025D45C;
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8E40;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<float*>(object + 0x20) = defaultValue1;
    *reinterpret_cast<float*>(object + 0x24) = defaultValue1;
    *reinterpret_cast<int*>(object + 0x28) = 0;
    return memory;
}
}

extern "C" {
// 0x80060CF0 (104 bytes): fn_80060CF0
int fn_80060CF0(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025CFF4) != 0) {
        result = 1;
    } else if (fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80060D58 (84 bytes): fn_80060D58
void* fn_80060D58(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8E18;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    *reinterpret_cast<int*>(object + 0x28) = 1;
    return memory;
}
}

extern "C" {
// 0x80060DAC (104 bytes): fn_80060DAC
int fn_80060DAC(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D048) != 0) {
        result = 1;
    } else if (fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80060E14 (88 bytes): fn_80060E14
void* fn_80060E14(void* memory) {
    char* self = static_cast<char*>(memory);
    fn_80057E68(self);
    *reinterpret_cast<const void**>(self + 0x18) = lbl_802A8DC8;
    __ct__12CHistoryItemFv(self + 0x2C);
    *reinterpret_cast<int*>(self + 0x1C) = 0;
    *reinterpret_cast<int*>(self + 0x20) = 0;
    *reinterpret_cast<int*>(self + 0x24) = 0;
    self[0x28] = 0;
    return self;
}
}

extern "C" {
// 0x80060E6C (140 bytes): fn_80060E6C
int fn_80060E6C(char* self, char* parser) {
    int found = GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D0DC);
    int result = 0;
    if (found != 0 || fn_80045EFC(self + 0x2C, parser, lbl_8025D12C, lbl_8025D044) != 0 ||
        fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80060EF8 (84 bytes): fn_80060EF8
void* fn_80060EF8(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8DA0;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    *reinterpret_cast<int*>(object + 0x28) = 1;
    return memory;
}
}

extern "C" {
// 0x80060F4C (104 bytes): fn_80060F4C
int fn_80060F4C(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D1BC) != 0) {
        result = 1;
    } else if (fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80060FB4 (88 bytes): fn_80060FB4
void* fn_80060FB4(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    float defaultValue1 = lbl_8025D460;
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8D78;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<float*>(object + 0x20) = defaultValue1;
    *reinterpret_cast<float*>(object + 0x24) = defaultValue1;
    *reinterpret_cast<int*>(object + 0x28) = 0;
    return memory;
}
}

extern "C" {
// 0x8006100C (104 bytes): fn_8006100C
int fn_8006100C(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D210) != 0) {
        result = 1;
    } else if (fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80061074 (72 bytes): fn_80061074
void* fn_80061074(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8D50;
    *reinterpret_cast<unsigned char*>(object + 0x1C) = 0;
    *reinterpret_cast<unsigned char*>(object + 0x1D) = 0;
    return memory;
}
}

extern "C" {
// 0x800610BC (104 bytes): fn_800610BC
int fn_800610BC(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D270) != 0) {
        result = 1;
    } else if (fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80061124 (76 bytes): fn_80061124
void* fn_80061124(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8D28;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    return memory;
}
}

extern "C" {
// 0x80061170 (80 bytes): fn_80061170
void* fn_80061170(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8D00;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<unsigned char*>(object + 0x24) = 1;
    return memory;
}
}

extern "C" {
// 0x800611C0 (104 bytes): fn_800611C0
int fn_800611C0(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D338) != 0) {
        result = 1;
    } else if (fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x80061228 (228 bytes): fn_80061228
void fn_80061228() {
}
}

extern "C" {
// 0x8006130C (76 bytes): fn_8006130C
void* fn_8006130C(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8DF0;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    *reinterpret_cast<int*>(object + 0x20) = 0;
    *reinterpret_cast<int*>(object + 0x24) = 0;
    return memory;
}
}

extern "C" {
// 0x80061358 (104 bytes): fn_80061358
int fn_80061358(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D378) != 0) {
        result = 1;
    } else if (fn_80057F30(self, parser) != 0) {
        result = 1;
    }
    return result;
}
}

extern "C" {
// 0x800613C0 (80 bytes): fn_800613C0
void* fn_800613C0(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80057E68(object);
    char* emptyName1 = m_EmptyData__Q25x_std6string;
    *reinterpret_cast<const void**>(object + 0x18) = lbl_802A8CD8;
    *reinterpret_cast<char**>(object + 0x20) = emptyName1;
    *reinterpret_cast<int*>(object + 0x1C) = 0;
    return memory;
}
}

extern "C" {
// 0x80061410 (168 bytes): fn_80061410
void fn_80061410() {
}
}

extern "C" {
// 0x800614B8 (420 bytes): fn_800614B8
void fn_800614B8() {
}
}

extern "C" {
// 0x8006165C (212 bytes): fn_8006165C
void* fn_8006165C(void* memory) {
    // Constructor body still unrecovered.
    return memory;
}
}

extern "C" {
// 0x80061730 (2832 bytes): fn_80061730
void fn_80061730() {
}
}

extern "C" {
// 0x80062240 (1824 bytes): fn_80062240
void fn_80062240() {
}
}

extern "C" {
// 0x80062960 (932 bytes): fn_80062960
void fn_80062960() {
}
}

extern "C" {
// 0x80062D04 (380 bytes): fn_80062D04
void fn_80062D04() {
}
}

extern "C" {
// 0x80062E80 (568 bytes): fn_80062E80
void fn_80062E80() {
}
}

extern "C" {
// 0x800630B8 (772 bytes): fn_800630B8
void fn_800630B8() {
}
}

// 0x800633BC (372 bytes): CLinkEventToChangeTimeOfDay::Apply
void CLinkEventToChangeTimeOfDay::Apply() {
}

extern "C" {
// 0x80063530 (608 bytes): RemoveChannelConnections__FR6CActorP6CActorQ219CMachinePartFormula17OutputChannelType
void RemoveChannelConnections__FR6CActorP6CActorQ219CMachinePartFormula17OutputChannelType() {
}
}

// 0x80063790 (632 bytes): CLinkEventToAttach::Apply
void CLinkEventToAttach::Apply() {
}

extern "C" {
// 0x80063A08 (552 bytes): fn_80063A08
void fn_80063A08() {
}
}

extern "C" {
// 0x80063C30 (304 bytes): fn_80063C30
void fn_80063C30() {
}
}

extern "C" {
// 0x80063D60 (600 bytes): fn_80063D60
void fn_80063D60() {
}
}

extern "C" {
// 0x80063FB8 (460 bytes): fn_80063FB8
void fn_80063FB8() {
}
}

extern "C" {
// 0x80064184 (844 bytes): fn_80064184
void fn_80064184() {
}
}

extern "C" {
// 0x800644D0 (676 bytes): fn_800644D0
void fn_800644D0() {
}
}

extern "C" {
// 0x80064774 (172 bytes): fn_80064774
void* fn_80064774(void* memory) {
    // Constructor body still unrecovered.
    return memory;
}
}

extern "C" {
// 0x80064820 (724 bytes): fn_80064820
void fn_80064820() {
}
}

extern "C" {
// 0x80064AF4 (2932 bytes): fn_80064AF4
void fn_80064AF4() {
}
}

extern "C" {
// 0x80065668 (256 bytes): fn_80065668
void fn_80065668() {
}
}

// 0x80065768 (292 bytes): CLinkEventToActivateRumbles::Apply
void CLinkEventToActivateRumbles::Apply() {
}

extern "C" {
// 0x8006588C (960 bytes): fn_8006588C
void fn_8006588C() {
}
}

extern "C" {
// 0x80065C4C (924 bytes): fn_80065C4C
void fn_80065C4C() {
}
}

extern "C" {
// 0x80065FE8 (1448 bytes): fn_80065FE8
void fn_80065FE8() {
}
}

extern "C" {
// 0x80066590 (1004 bytes): fn_80066590
void fn_80066590() {
}
}

extern "C" {
// 0x8006697C (388 bytes): fn_8006697C
void fn_8006697C() {
}
}

extern "C" {
// 0x80066B00 (244 bytes): fn_80066B00
void fn_80066B00() {
}
}

extern "C" {
// 0x80066BF4 (496 bytes): fn_80066BF4
void fn_80066BF4() {
}
}

extern "C" {
// 0x80066DE4 (468 bytes): fn_80066DE4
void fn_80066DE4() {
}
}

extern "C" {
// 0x80066FB8 (196 bytes): fn_80066FB8
void* fn_80066FB8(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80059CCC(object);
    *reinterpret_cast<int*>(object + 0x2C) = 0;
    *reinterpret_cast<int*>(object + 0x30) = 0;
    float defaultValue9 = lbl_8025EF58;
    *reinterpret_cast<float*>(object + 0x34) = defaultValue9;
    float defaultValue7 = lbl_8025EF5C;
    *reinterpret_cast<float*>(object + 0x38) = defaultValue7;
    *reinterpret_cast<float*>(object + 0x3C) = defaultValue7;
    *reinterpret_cast<float*>(object + 0x40) = defaultValue7;
    *reinterpret_cast<float*>(object + 0x44) = defaultValue7;
    *reinterpret_cast<float*>(object + 0x48) = defaultValue7;
    *reinterpret_cast<float*>(object + 0x4C) = defaultValue7;
    *reinterpret_cast<float*>(object + 0x50) = defaultValue7;
    *reinterpret_cast<float*>(object + 0x54) = defaultValue9;
    float defaultValue5 = lbl_8025EF60;
    *reinterpret_cast<float*>(object + 0x58) = defaultValue5;
    *reinterpret_cast<float*>(object + 0x60) = defaultValue5;
    *reinterpret_cast<float*>(object + 0x64) = defaultValue5;
    *reinterpret_cast<float*>(object + 0x6C) = defaultValue5;
    *reinterpret_cast<const void**>(object + 0x28) = lbl_802A9368;
    *reinterpret_cast<int*>(object + 0x5C) = 0;
    *reinterpret_cast<int*>(object + 0x68) = 1;
    *reinterpret_cast<float*>(object + 0x70) = defaultValue5;
    *reinterpret_cast<float*>(object + 0x74) = defaultValue7;
    float defaultValue3 = lbl_8025EF64;
    *reinterpret_cast<float*>(object + 0x78) = defaultValue3;
    *reinterpret_cast<float*>(object + 0x80) = defaultValue9;
    float defaultValue1 = lbl_8025EF68;
    *reinterpret_cast<float*>(object + 0x7C) = defaultValue1;
    return memory;
}
}

extern "C" {
// 0x8006707C (1112 bytes): fn_8006707C
void fn_8006707C() {
}
}

extern "C" {
// 0x800674D4 (396 bytes): fn_800674D4
void fn_800674D4() {
}
}

extern "C" {
// 0x80067660 (3100 bytes): fn_80067660
void fn_80067660() {
}
}

extern "C" {
// 0x8006827C (292 bytes): fn_8006827C
void fn_8006827C() {
}
}

extern "C" {
// 0x800683A0 (1008 bytes): fn_800683A0
void fn_800683A0() {
}
}

extern "C" {
// 0x80068790 (1360 bytes): fn_80068790
void fn_80068790() {
}
}

extern "C" {
// 0x80068CE0 (316 bytes): fn_80068CE0
void fn_80068CE0() {
}
}

extern "C" {
// 0x80068E1C (1636 bytes): fn_80068E1C
void fn_80068E1C() {
}
}

// 0x80069480 (276 bytes): CLinkEventToChangeFog::Apply
void CLinkEventToChangeFog::Apply() {
}

extern "C" {
// 0x80069594 (372 bytes): fn_80069594
void fn_80069594() {
}
}

extern "C" {
// 0x80069708 (348 bytes): fn_80069708
void fn_80069708() {
}
}

extern "C" {
// 0x80069864 (360 bytes): fn_80069864
void fn_80069864() {
}
}

extern "C" {
// 0x800699CC (368 bytes): fn_800699CC
void fn_800699CC() {
}
}

extern "C" {
// 0x80069B3C (288 bytes): fn_80069B3C
void fn_80069B3C() {
}
}

extern "C" {
// 0x80069C5C (176 bytes): fn_80069C5C
void* fn_80069C5C(void* memory) {
    // Constructor body still unrecovered.
    return memory;
}
}

extern "C" {
// 0x80069D0C (704 bytes): fn_80069D0C
void fn_80069D0C() {
}
}

extern "C" {
// 0x80069FCC (820 bytes): fn_80069FCC
void fn_80069FCC() {
}
}

extern "C" {
// 0x8006A300 (892 bytes): fn_8006A300
void fn_8006A300() {
}
}

extern "C" {
// 0x8006A67C (520 bytes): fn_8006A67C
void fn_8006A67C() {
}
}

extern "C" {
// 0x8006A884 (524 bytes): fn_8006A884
void fn_8006A884() {
}
}

// 0x8006AA90 (312 bytes): CInstanceValueLinkEvent::Apply
void CInstanceValueLinkEvent::Apply() {
}

extern "C" {
// 0x8006ABC8 (508 bytes): fn_8006ABC8
void fn_8006ABC8() {
}
}

extern "C" {
// 0x8006ADC4 (484 bytes): fn_8006ADC4
void fn_8006ADC4() {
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
    return fn_8006BE90(__nw__19CGameClassAllocatorUi(0x34));
}
}

extern "C" {
// 0x8006B0B0 (40 bytes): fn_8006B0B0
void* fn_8006B0B0() {
    return fn_8006C338(__nw__19CGameClassAllocatorUi(0x2C));
}
}

extern "C" {
// 0x8006B0D8 (44 bytes): fn_8006B0D8
void* fn_8006B0D8() {
    return fn_8006C3D0(__nw__19CGameClassAllocatorUi(0x30), -1);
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
    return fn_80066FB8(__nw__19CGameClassAllocatorUi(0x84));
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

extern "C" {
// 0x8006B9F0 (84 bytes): fn_8006B9F0
char* fn_8006B9F0(char* self, const SceneWordPair* prototype) {
    SceneWordPair descriptor = *prototype;
    fn_80059CCC(self);
    *reinterpret_cast<const void**>(self + 0x28) = lbl_802A9BD8;
    fn_8006BA98(self);
    *reinterpret_cast<SceneWordPair*>(self + 0x2C) = descriptor;
    return self;
}
}

extern "C" {
// 0x8006BA44 (84 bytes): fn_8006BA44
char* fn_8006BA44(char* self, const SceneWordPair* prototype) {
    SceneWordPair descriptor = *prototype;
    fn_80059CCC(self);
    *reinterpret_cast<const void**>(self + 0x28) = lbl_802A9BD8;
    fn_8006BA98(self);
    *reinterpret_cast<SceneWordPair*>(self + 0x34) = descriptor;
    return self;
}
}

extern "C" {
// 0x8006BA98 (28 bytes): fn_8006BA98
void fn_8006BA98(char* self) {
    SceneWordPair zero = { 0, 0 };
    *reinterpret_cast<SceneWordPair*>(self + 0x2C) = zero;
    *reinterpret_cast<SceneWordPair*>(self + 0x34) = zero;
}
}

extern "C" {
// 0x8006BAB4 (92 bytes): fn_8006BAB4
extern const CProperty lbl_8025D530;

int fn_8006BAB4(void* self, void* parser) {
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
// 0x8006BB10 (232 bytes): fn_8006BB10
void fn_8006BB10() {
}
}

extern "C" {
// 0x8006BBF8 (148 bytes): fn_8006BBF8
void fn_8006BBF8() {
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
// 0x8006BCC8 (100 bytes): fn_8006BCC8
void fn_8006BCC8(void*, void*, CActor* source, CActor* target) {
    const char* name = *reinterpret_cast<const char**>(reinterpret_cast<char*>(source) + 0x74);
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025D5C0, name);
    fn_800D3EC8(source, target, 2, 0, 0);
}
}

extern "C" {
// 0x8006BD2C (80 bytes): fn_8006BD2C
void* fn_8006BD2C(void* memory, int option) {
    char* object = static_cast<char*>(memory);
    fn_80059CCC(object);
    float defaultValue1 = lbl_8026068C;
    *reinterpret_cast<const void**>(object + 0x28) = lbl_802A9B48;
    *reinterpret_cast<int*>(object + 0x2C) = option;
    *reinterpret_cast<float*>(object + 0x30) = defaultValue1;
    return memory;
}
}

extern "C" {
// 0x8006BD7C (184 bytes): fn_8006BD7C
void fn_8006BD7C() {
}
}

extern "C" {
// 0x8006BE34 (92 bytes): fn_8006BE34
void fn_8006BE34() {
}
}

extern "C" {
// 0x8006BE90 (80 bytes): fn_8006BE90
void* fn_8006BE90(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80059CCC(object);
    float defaultValue1 = lbl_8026069C;
    *reinterpret_cast<const void**>(object + 0x28) = lbl_802A9AE8;
    *reinterpret_cast<int*>(object + 0x2C) = 0;
    *reinterpret_cast<float*>(object + 0x30) = defaultValue1;
    return memory;
}
}

extern "C" {
// 0x8006BEE0 (92 bytes): fn_8006BEE0
extern const CProperty lbl_8025D5FC;

int fn_8006BEE0(void* self, void* parser) {
    int result = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8025D5FC) != 0) {
        result = 1;
    } else {
        result = fn_800588B4(self, parser);
    }
    return result;
}
}

extern "C" {
// 0x8006BF3C (88 bytes): fn_8006BF3C
void* fn_8006BF3C(void* memory, int option) {
    char* object = static_cast<char*>(memory);
    fn_80059CCC(object);
    float defaultValue1 = lbl_802606A0;
    *reinterpret_cast<const void**>(object + 0x28) = lbl_802A9AB8;
    *reinterpret_cast<int*>(object + 0x2C) = option;
    *reinterpret_cast<float*>(object + 0x30) = defaultValue1;
    *reinterpret_cast<int*>(object + 0x34) = 0;
    return memory;
}
}

extern "C" {
// 0x8006BF94 (176 bytes): fn_8006BF94
void fn_8006BF94() {
}
}

extern "C" {
// 0x8006C044 (176 bytes): fn_8006C044
void fn_8006C044() {
}
}

extern "C" {
// 0x8006C0F4 (68 bytes): fn_8006C0F4
void* fn_8006C0F4(void* memory, int option) {
    char* object = static_cast<char*>(memory);
    fn_80059CCC(object);
    *reinterpret_cast<int*>(object + 0x2C) = option;
    *reinterpret_cast<const void**>(object + 0x28) = lbl_802A9A88;
    return memory;
}
}

// 0x8006C138 (108 bytes): CLinkEventToChangeVisibility::Apply
void CLinkEventToChangeVisibility::Apply(void*, void*, CActor* actor) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, actor, enabled ? lbl_8025D748 : lbl_8025D754);
    SetRendered__6CActorFi(actor, enabled);
}

extern "C" {
// 0x8006C1A4 (68 bytes): fn_8006C1A4
void* fn_8006C1A4(void* memory, int option) {
    char* object = static_cast<char*>(memory);
    fn_80059CCC(object);
    *reinterpret_cast<int*>(object + 0x2C) = option;
    *reinterpret_cast<const void**>(object + 0x28) = lbl_802A9A58;
    return memory;
}
}

// 0x8006C1E8 (108 bytes): CLinkEventToChangeCollision::Apply
void CLinkEventToChangeCollision::Apply(void*, void*, CActor* actor) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, actor, enabled ? lbl_8025D760 : lbl_8025D770);
    SetCollides__6CActorFi(actor, enabled);
}

extern "C" {
// 0x8006C254 (68 bytes): fn_8006C254
void* fn_8006C254(void* memory, int option) {
    char* object = static_cast<char*>(memory);
    fn_80059CCC(object);
    *reinterpret_cast<int*>(object + 0x2C) = option;
    *reinterpret_cast<const void**>(object + 0x28) = lbl_802A9A28;
    return memory;
}
}

extern "C" {
// 0x8006C298 (160 bytes): fn_8006C298
void fn_8006C298() {
}
}

extern "C" {
// 0x8006C338 (60 bytes): fn_8006C338
void* fn_8006C338(void* memory) {
    char* object = static_cast<char*>(memory);
    fn_80059CCC(object);
    *reinterpret_cast<const void**>(object + 0x28) = lbl_802A99F8;
    return memory;
}
}

extern "C" {
// 0x8006C374 (92 bytes): fn_8006C374
void fn_8006C374(void*, void*, void*, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025D788);
    char* actor = reinterpret_cast<char*>(target);
    const SceneVirtualEntry& entry = (*reinterpret_cast<const SceneVirtualEntry**>(actor + 0x260))[0x42];
    entry.call(actor + entry.adjustment);
}
}

extern "C" {
// 0x8006C3D0 (68 bytes): fn_8006C3D0
void* fn_8006C3D0(void* memory, int option) {
    char* object = static_cast<char*>(memory);
    fn_80059CCC(object);
    *reinterpret_cast<int*>(object + 0x2C) = option;
    *reinterpret_cast<const void**>(object + 0x28) = lbl_802A99C8;
    return memory;
}
}

extern "C" {
// 0x8006C414 (120 bytes): fn_8006C414
void fn_8006C414(char* self, void*, void*, CActor* target) {
    NarrateLink__5CGameFP6CActorPCce(_g_Game, target, lbl_8025D790, *reinterpret_cast<int*>(self + 0x2C));
    fn_800CFCE4(target, *reinterpret_cast<int*>(self + 0x2C), 0, 0, 0, 0, lbl_802606AC, lbl_802606B0);
}
}

extern "C" {
// 0x8006C48C (108 bytes): fn_8006C48C
extern const char lbl_8025D7A4[];

int fn_8006C48C(char* self, char* parser) {
    int result = 0;
    SceneParseEntry* table = *reinterpret_cast<SceneParseEntry**>(parser);
    if (table[0x170 / 8].read(parser + table[0x170 / 8].adjustment, lbl_8025D7A4, self + 0x2C) != 0) {
        result = 1;
    } else {
        result = fn_800588B4(self, parser);
    }
    return result;
}
}

extern "C" {
// 0x8006C4F8 (128 bytes): fn_8006C4F8
void fn_8006C4F8() {
}
}
