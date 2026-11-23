// Vexx (GJXP51) - Span 2: Particle Systems and Link Events
// Range: 0x80052C50 - 0x8006C578 (104744 bytes, 467 functions)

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
    void IsTrue();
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
public:
    void Apply();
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
public:
    void Apply();
};

class CParticleContainer {
public:
    void EnableParticleSystem();
    void Render();
    void Update();
};

// In-progress layouts inferred from retail offsets.
struct FragmentList { void* allocator; void** begin; void** end; void** capacity; };
struct FragmentHierarchyNode { char pad0[0x20]; FragmentHierarchyNode* next; char pad24[0x60]; FragmentHierarchyNode* firstChild; int unknown; int childCount; FragmentHierarchyNode* GetFirstChild() const { FragmentHierarchyNode* res = 0; if (childCount != 0) res = firstChild; return res; } };
extern "C" void fn_80052670(void*);
extern "C" void fn_800D26A0(void*);

extern "C" {
// 0x80052C50 (88 bytes): fn_80052C50
void fn_80052C50(FragmentList* self) {
    void** it = self->begin;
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
void fn_80052D48() {
}
}

extern "C" {
// 0x80052DB0 (132 bytes): FindNumberByNickName__15CLevelFragmentsCFPCc
void FindNumberByNickName__15CLevelFragmentsCFPCc() {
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
void fn_80052E90() {
}
}

extern "C" {
// 0x80052EBC (152 bytes): fn_80052EBC
void fn_80052EBC() {
}
}

extern "C" {
// 0x80052F54 (104 bytes): fn_80052F54
void fn_80052F54() {
}
}

extern "C" {
// 0x80052FBC (44 bytes): fn_80052FBC
void fn_80052FBC() {
}
}

extern "C" {
// 0x80052FE8 (396 bytes): fn_80052FE8
void fn_80052FE8() {
}
}

// 0x80053174 (660 bytes): CParticleContainer::EnableParticleSystem
void CParticleContainer::EnableParticleSystem() {
}

extern "C" {
// 0x80053408 (296 bytes): fn_80053408
void fn_80053408() {
}
}

// 0x80053530 (264 bytes): CParticleContainer::Render
void CParticleContainer::Render() {
}

extern "C" {
// 0x80053638 (980 bytes): SpawnParticle__18CParticleContainerFPCciRC7matrix4PC18CSpawnParticleVars
void SpawnParticle__18CParticleContainerFPCciRC7matrix4PC18CSpawnParticleVars() {
}
}

extern "C" {
// 0x80053A0C (44 bytes): fn_80053A0C
void* fn_80053A0C(void** self, void* level) {
    self[0] = level; self[6] = 0; self[2] = 0; self[3] = 0;
    self[4] = 0; self[5] = 0; self[7] = 0; self[1] = 0;
    return self;
}
}

// 0x80053A38 (148 bytes): CParticleContainer::Update
void CParticleContainer::Update() {
}

extern "C" {
// 0x80053ACC (224 bytes): fn_80053ACC
void fn_80053ACC() {
}
}

extern "C" {
// 0x80053BAC (124 bytes): fn_80053BAC
void fn_80053BAC() {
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
void fn_80055C78() {
}
}

extern "C" {
// 0x80055CD8 (108 bytes): fn_80055CD8
void fn_80055CD8() {
}
}

extern "C" {
// 0x80055D44 (96 bytes): fn_80055D44
void fn_80055D44() {
}
}

extern "C" {
// 0x80055DA4 (96 bytes): fn_80055DA4
void fn_80055DA4() {
}
}

extern "C" {
// 0x80055E04 (144 bytes): fn_80055E04
void fn_80055E04() {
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
void __pp__18CLinkCauseIteratorFv() {
}
}

extern "C" {
// 0x80057148 (48 bytes): fn_80057148
void fn_80057148() {
}
}

extern "C" {
// 0x80057178 (68 bytes): fn_80057178
void fn_80057178() {
}
}

extern "C" {
// 0x800571BC (64 bytes): __ct__6CLinksFv
void __ct__6CLinksFv() {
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
void fn_80057360() {
}
}

extern "C" {
// 0x800573BC (80 bytes): Begin__18CLinkCauseIteratorFPC6CLinkss
void Begin__18CLinkCauseIteratorFPC6CLinkss() {
}
}

extern "C" {
// 0x8005740C (44 bytes): fn_8005740C
void fn_8005740C() {
}
}

extern "C" {
// 0x80057438 (300 bytes): fn_80057438
void fn_80057438() {
}
}

extern "C" {
// 0x80057564 (48 bytes): fn_80057564
void fn_80057564() {
}
}

extern "C" {
// 0x80057594 (96 bytes): fn_80057594
void fn_80057594() {
}
}

extern "C" {
// 0x800575F4 (116 bytes): fn_800575F4
void fn_800575F4() {
}
}

extern "C" {
// 0x80057668 (48 bytes): fn_80057668
void fn_80057668() {
}
}

extern "C" {
// 0x80057698 (272 bytes): fn_80057698
void fn_80057698() {
}
}

extern "C" {
// 0x800577A8 (64 bytes): fn_800577A8
void fn_800577A8() {
}
}

extern "C" {
// 0x800577E8 (8 bytes): fn_800577E8
void fn_800577E8() {
}
}

extern "C" {
// 0x800577F0 (148 bytes): fn_800577F0
void fn_800577F0() {
}
}

extern "C" {
// 0x80057884 (56 bytes): fn_80057884
void fn_80057884() {
}
}

extern "C" {
// 0x800578BC (44 bytes): fn_800578BC
void fn_800578BC() {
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
void fn_80057C00() {
}
}

extern "C" {
// 0x80057E38 (48 bytes): fn_80057E38
void fn_80057E38() {
}
}

extern "C" {
// 0x80057E68 (84 bytes): fn_80057E68
void fn_80057E68() {
}
}

extern "C" {
// 0x80057EBC (116 bytes): fn_80057EBC
void fn_80057EBC() {
}
}

extern "C" {
// 0x80057F30 (80 bytes): fn_80057F30
void fn_80057F30() {
}
}

// 0x80057F80 (8 bytes): CLinkConditional::IsTrue
void CLinkConditional::IsTrue() {
}

extern "C" {
// 0x80057F88 (56 bytes): fn_80057F88
void fn_80057F88() {
}
}

extern "C" {
// 0x80057FC0 (164 bytes): __dt__17CLinkConditionalsFv
void __dt__17CLinkConditionalsFv() {
}
}

extern "C" {
// 0x80058064 (44 bytes): fn_80058064
void fn_80058064() {
}
}

extern "C" {
// 0x80058090 (120 bytes): fn_80058090
void fn_80058090() {
}
}

extern "C" {
// 0x80058108 (44 bytes): fn_80058108
void fn_80058108() {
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
void fn_800588B4() {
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
void fn_80059C9C() {
}
}

extern "C" {
// 0x80059CCC (136 bytes): fn_80059CCC
void fn_80059CCC() {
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
void fn_80059E00() {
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
void __dt__18CPendingLinkEventsFv() {
}
}

extern "C" {
// 0x8005A054 (104 bytes): clear__18CPendingLinkEventsFv
void clear__18CPendingLinkEventsFv() {
}
}

extern "C" {
// 0x8005A0BC (40 bytes): fn_8005A0BC
void fn_8005A0BC() {
}
}

extern "C" {
// 0x8005A0E4 (68 bytes): fn_8005A0E4
void fn_8005A0E4() {
}
}

extern "C" {
// 0x8005A128 (44 bytes): fn_8005A128
void fn_8005A128() {
}
}

extern "C" {
// 0x8005A154 (68 bytes): fn_8005A154
void fn_8005A154() {
}
}

extern "C" {
// 0x8005A198 (68 bytes): fn_8005A198
void fn_8005A198() {
}
}

extern "C" {
// 0x8005A1DC (44 bytes): fn_8005A1DC
void fn_8005A1DC() {
}
}

extern "C" {
// 0x8005A208 (44 bytes): fn_8005A208
void fn_8005A208() {
}
}

extern "C" {
// 0x8005A234 (44 bytes): fn_8005A234
void fn_8005A234() {
}
}

extern "C" {
// 0x8005A260 (44 bytes): fn_8005A260
void fn_8005A260() {
}
}

extern "C" {
// 0x8005A28C (44 bytes): fn_8005A28C
void fn_8005A28C() {
}
}

extern "C" {
// 0x8005A2B8 (44 bytes): fn_8005A2B8
void fn_8005A2B8() {
}
}

extern "C" {
// 0x8005A2E4 (44 bytes): fn_8005A2E4
void fn_8005A2E4() {
}
}

extern "C" {
// 0x8005A310 (44 bytes): fn_8005A310
void fn_8005A310() {
}
}

extern "C" {
// 0x8005A33C (44 bytes): fn_8005A33C
void fn_8005A33C() {
}
}

extern "C" {
// 0x8005A368 (40 bytes): fn_8005A368
void fn_8005A368() {
}
}

extern "C" {
// 0x8005A390 (44 bytes): fn_8005A390
void fn_8005A390() {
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
void fn_8005A81C() {
}
}

extern "C" {
// 0x8005A844 (40 bytes): fn_8005A844
void fn_8005A844() {
}
}

extern "C" {
// 0x8005A86C (40 bytes): fn_8005A86C
void fn_8005A86C() {
}
}

extern "C" {
// 0x8005A894 (40 bytes): fn_8005A894
void fn_8005A894() {
}
}

extern "C" {
// 0x8005A8BC (40 bytes): fn_8005A8BC
void fn_8005A8BC() {
}
}

extern "C" {
// 0x8005A8E4 (40 bytes): fn_8005A8E4
void fn_8005A8E4() {
}
}

extern "C" {
// 0x8005A90C (56 bytes): fn_8005A90C
void fn_8005A90C() {
}
}

extern "C" {
// 0x8005A944 (76 bytes): fn_8005A944
void fn_8005A944() {
}
}

extern "C" {
// 0x8005A990 (92 bytes): fn_8005A990
void fn_8005A990() {
}
}

extern "C" {
// 0x8005A9EC (152 bytes): fn_8005A9EC
void fn_8005A9EC() {
}
}

extern "C" {
// 0x8005AA84 (136 bytes): fn_8005AA84
void fn_8005AA84() {
}
}

extern "C" {
// 0x8005AB0C (120 bytes): fn_8005AB0C
void fn_8005AB0C() {
}
}

extern "C" {
// 0x8005AB84 (120 bytes): fn_8005AB84
void fn_8005AB84() {
}
}

extern "C" {
// 0x8005ABFC (12 bytes): fn_8005ABFC
void fn_8005ABFC() {
}
}

extern "C" {
// 0x8005AC08 (100 bytes): fn_8005AC08
void fn_8005AC08() {
}
}

extern "C" {
// 0x8005AC6C (152 bytes): fn_8005AC6C
void fn_8005AC6C() {
}
}

extern "C" {
// 0x8005AD04 (216 bytes): fn_8005AD04
void fn_8005AD04() {
}
}

extern "C" {
// 0x8005ADDC (12 bytes): fn_8005ADDC
void fn_8005ADDC() {
}
}

extern "C" {
// 0x8005ADE8 (100 bytes): fn_8005ADE8
void fn_8005ADE8() {
}
}

extern "C" {
// 0x8005AE4C (152 bytes): fn_8005AE4C
void fn_8005AE4C() {
}
}

extern "C" {
// 0x8005AEE4 (216 bytes): fn_8005AEE4
void fn_8005AEE4() {
}
}

extern "C" {
// 0x8005AFBC (12 bytes): fn_8005AFBC
void fn_8005AFBC() {
}
}

extern "C" {
// 0x8005AFC8 (88 bytes): fn_8005AFC8
void fn_8005AFC8() {
}
}

extern "C" {
// 0x8005B020 (192 bytes): fn_8005B020
void fn_8005B020() {
}
}

extern "C" {
// 0x8005B0E0 (152 bytes): fn_8005B0E0
void fn_8005B0E0() {
}
}

extern "C" {
// 0x8005B178 (120 bytes): fn_8005B178
void fn_8005B178() {
}
}

extern "C" {
// 0x8005B1F0 (12 bytes): fn_8005B1F0
void fn_8005B1F0() {
}
}

extern "C" {
// 0x8005B1FC (100 bytes): fn_8005B1FC
void fn_8005B1FC() {
}
}

extern "C" {
// 0x8005B260 (4 bytes): fn_8005B260
void fn_8005B260() {
}
}

extern "C" {
// 0x8005B264 (152 bytes): fn_8005B264
void fn_8005B264() {
}
}

extern "C" {
// 0x8005B2FC (120 bytes): fn_8005B2FC
void fn_8005B2FC() {
}
}

extern "C" {
// 0x8005B374 (12 bytes): fn_8005B374
void fn_8005B374() {
}
}

extern "C" {
// 0x8005B380 (116 bytes): fn_8005B380
void fn_8005B380() {
}
}

extern "C" {
// 0x8005B3F4 (152 bytes): fn_8005B3F4
void fn_8005B3F4() {
}
}

extern "C" {
// 0x8005B48C (216 bytes): fn_8005B48C
void fn_8005B48C() {
}
}

extern "C" {
// 0x8005B564 (12 bytes): fn_8005B564
void fn_8005B564() {
}
}

extern "C" {
// 0x8005B570 (112 bytes): fn_8005B570
void fn_8005B570() {
}
}

extern "C" {
// 0x8005B5E0 (152 bytes): fn_8005B5E0
void fn_8005B5E0() {
}
}

extern "C" {
// 0x8005B678 (120 bytes): fn_8005B678
void fn_8005B678() {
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
void fn_8005D5C8() {
}
}

extern "C" {
// 0x8005D5F0 (40 bytes): fn_8005D5F0
void fn_8005D5F0() {
}
}

extern "C" {
// 0x8005D618 (40 bytes): fn_8005D618
void fn_8005D618() {
}
}

extern "C" {
// 0x8005D640 (40 bytes): fn_8005D640
void fn_8005D640() {
}
}

extern "C" {
// 0x8005D668 (40 bytes): fn_8005D668
void fn_8005D668() {
}
}

extern "C" {
// 0x8005D690 (44 bytes): fn_8005D690
void fn_8005D690() {
}
}

extern "C" {
// 0x8005D6BC (44 bytes): fn_8005D6BC
void fn_8005D6BC() {
}
}

extern "C" {
// 0x8005D6E8 (40 bytes): fn_8005D6E8
void fn_8005D6E8() {
}
}

extern "C" {
// 0x8005D710 (40 bytes): fn_8005D710
void fn_8005D710() {
}
}

extern "C" {
// 0x8005D738 (40 bytes): fn_8005D738
void fn_8005D738() {
}
}

extern "C" {
// 0x8005D760 (40 bytes): fn_8005D760
void fn_8005D760() {
}
}

extern "C" {
// 0x8005D788 (40 bytes): fn_8005D788
void fn_8005D788() {
}
}

extern "C" {
// 0x8005D7B0 (40 bytes): fn_8005D7B0
void fn_8005D7B0() {
}
}

extern "C" {
// 0x8005D7D8 (40 bytes): fn_8005D7D8
void fn_8005D7D8() {
}
}

extern "C" {
// 0x8005D800 (40 bytes): fn_8005D800
void fn_8005D800() {
}
}

extern "C" {
// 0x8005D828 (40 bytes): fn_8005D828
void fn_8005D828() {
}
}

extern "C" {
// 0x8005D850 (40 bytes): fn_8005D850
void fn_8005D850() {
}
}

extern "C" {
// 0x8005D878 (40 bytes): fn_8005D878
void fn_8005D878() {
}
}

extern "C" {
// 0x8005D8A0 (40 bytes): fn_8005D8A0
void fn_8005D8A0() {
}
}

extern "C" {
// 0x8005D8C8 (40 bytes): fn_8005D8C8
void fn_8005D8C8() {
}
}

extern "C" {
// 0x8005D8F0 (44 bytes): fn_8005D8F0
void fn_8005D8F0() {
}
}

extern "C" {
// 0x8005D91C (44 bytes): fn_8005D91C
void fn_8005D91C() {
}
}

extern "C" {
// 0x8005D948 (40 bytes): fn_8005D948
void fn_8005D948() {
}
}

extern "C" {
// 0x8005D970 (40 bytes): fn_8005D970
void fn_8005D970() {
}
}

extern "C" {
// 0x8005D998 (40 bytes): fn_8005D998
void fn_8005D998() {
}
}

extern "C" {
// 0x8005D9C0 (40 bytes): fn_8005D9C0
void fn_8005D9C0() {
}
}

extern "C" {
// 0x8005D9E8 (40 bytes): fn_8005D9E8
void fn_8005D9E8() {
}
}

extern "C" {
// 0x8005DA10 (40 bytes): fn_8005DA10
void fn_8005DA10() {
}
}

extern "C" {
// 0x8005DA38 (40 bytes): fn_8005DA38
void fn_8005DA38() {
}
}

extern "C" {
// 0x8005DA60 (80 bytes): fn_8005DA60
void fn_8005DA60() {
}
}

extern "C" {
// 0x8005DAB0 (104 bytes): fn_8005DAB0
void fn_8005DAB0() {
}
}

extern "C" {
// 0x8005DB18 (104 bytes): fn_8005DB18
void fn_8005DB18() {
}
}

extern "C" {
// 0x8005DB80 (64 bytes): fn_8005DB80
void fn_8005DB80() {
}
}

extern "C" {
// 0x8005DBC0 (72 bytes): fn_8005DBC0
void fn_8005DBC0() {
}
}

extern "C" {
// 0x8005DC08 (104 bytes): fn_8005DC08
void fn_8005DC08() {
}
}

extern "C" {
// 0x8005DC70 (188 bytes): fn_8005DC70
void fn_8005DC70() {
}
}

extern "C" {
// 0x8005DD2C (76 bytes): fn_8005DD2C
void fn_8005DD2C() {
}
}

extern "C" {
// 0x8005DD78 (104 bytes): fn_8005DD78
void fn_8005DD78() {
}
}

extern "C" {
// 0x8005DDE0 (100 bytes): fn_8005DDE0
void fn_8005DDE0() {
}
}

extern "C" {
// 0x8005DE44 (96 bytes): fn_8005DE44
void fn_8005DE44() {
}
}

extern "C" {
// 0x8005DEA4 (132 bytes): fn_8005DEA4
void fn_8005DEA4() {
}
}

extern "C" {
// 0x8005DF28 (88 bytes): fn_8005DF28
void fn_8005DF28() {
}
}

extern "C" {
// 0x8005DF80 (140 bytes): fn_8005DF80
void fn_8005DF80() {
}
}

extern "C" {
// 0x8005E00C (88 bytes): fn_8005E00C
void fn_8005E00C() {
}
}

extern "C" {
// 0x8005E064 (104 bytes): fn_8005E064
void fn_8005E064() {
}
}

extern "C" {
// 0x8005E0CC (72 bytes): fn_8005E0CC
void fn_8005E0CC() {
}
}

extern "C" {
// 0x8005E114 (204 bytes): fn_8005E114
void fn_8005E114() {
}
}

extern "C" {
// 0x8005E1E0 (116 bytes): fn_8005E1E0
void fn_8005E1E0() {
}
}

extern "C" {
// 0x8005E254 (92 bytes): fn_8005E254
void fn_8005E254() {
}
}

extern "C" {
// 0x8005E2B0 (84 bytes): fn_8005E2B0
void fn_8005E2B0() {
}
}

extern "C" {
// 0x8005E304 (72 bytes): fn_8005E304
void fn_8005E304() {
}
}

extern "C" {
// 0x8005E34C (104 bytes): fn_8005E34C
void fn_8005E34C() {
}
}

extern "C" {
// 0x8005E3B4 (32 bytes): fn_8005E3B4
void fn_8005E3B4() {
}
}

extern "C" {
// 0x8005E3D4 (16 bytes): fn_8005E3D4
void fn_8005E3D4() {
}
}

extern "C" {
// 0x8005E3E4 (96 bytes): fn_8005E3E4
void fn_8005E3E4() {
}
}

extern "C" {
// 0x8005E444 (72 bytes): fn_8005E444
void fn_8005E444() {
}
}

extern "C" {
// 0x8005E48C (104 bytes): fn_8005E48C
void fn_8005E48C() {
}
}

extern "C" {
// 0x8005E4F4 (92 bytes): fn_8005E4F4
void fn_8005E4F4() {
}
}

extern "C" {
// 0x8005E550 (76 bytes): fn_8005E550
void fn_8005E550() {
}
}

extern "C" {
// 0x8005E59C (104 bytes): fn_8005E59C
void fn_8005E59C() {
}
}

extern "C" {
// 0x8005E604 (144 bytes): fn_8005E604
void fn_8005E604() {
}
}

extern "C" {
// 0x8005E694 (76 bytes): fn_8005E694
void fn_8005E694() {
}
}

extern "C" {
// 0x8005E6E0 (148 bytes): fn_8005E6E0
void fn_8005E6E0() {
}
}

extern "C" {
// 0x8005E774 (72 bytes): fn_8005E774
void fn_8005E774() {
}
}

extern "C" {
// 0x8005E7BC (104 bytes): fn_8005E7BC
void fn_8005E7BC() {
}
}

extern "C" {
// 0x8005E824 (48 bytes): fn_8005E824
void fn_8005E824() {
}
}

extern "C" {
// 0x8005E854 (92 bytes): fn_8005E854
void fn_8005E854() {
}
}

extern "C" {
// 0x8005E8B0 (104 bytes): fn_8005E8B0
void fn_8005E8B0() {
}
}

extern "C" {
// 0x8005E918 (84 bytes): fn_8005E918
void fn_8005E918() {
}
}

extern "C" {
// 0x8005E96C (84 bytes): fn_8005E96C
void fn_8005E96C() {
}
}

extern "C" {
// 0x8005E9C0 (68 bytes): fn_8005E9C0
void fn_8005E9C0() {
}
}

extern "C" {
// 0x8005EA04 (104 bytes): fn_8005EA04
void fn_8005EA04() {
}
}

extern "C" {
// 0x8005EA6C (88 bytes): fn_8005EA6C
void fn_8005EA6C() {
}
}

extern "C" {
// 0x8005EAC4 (84 bytes): fn_8005EAC4
void fn_8005EAC4() {
}
}

extern "C" {
// 0x8005EB18 (92 bytes): fn_8005EB18
void fn_8005EB18() {
}
}

extern "C" {
// 0x8005EB74 (68 bytes): fn_8005EB74
void fn_8005EB74() {
}
}

extern "C" {
// 0x8005EBB8 (128 bytes): fn_8005EBB8
void fn_8005EBB8() {
}
}

extern "C" {
// 0x8005EC38 (8 bytes): fn_8005EC38
void fn_8005EC38() {
}
}

extern "C" {
// 0x8005EC40 (68 bytes): fn_8005EC40
void fn_8005EC40() {
}
}

extern "C" {
// 0x8005EC84 (104 bytes): fn_8005EC84
void fn_8005EC84() {
}
}

extern "C" {
// 0x8005ECEC (32 bytes): fn_8005ECEC
void fn_8005ECEC() {
}
}

extern "C" {
// 0x8005ED0C (80 bytes): fn_8005ED0C
void fn_8005ED0C() {
}
}

extern "C" {
// 0x8005ED5C (164 bytes): fn_8005ED5C
void fn_8005ED5C() {
}
}

extern "C" {
// 0x8005EE00 (72 bytes): fn_8005EE00
void fn_8005EE00() {
}
}

extern "C" {
// 0x8005EE48 (72 bytes): fn_8005EE48
void fn_8005EE48() {
}
}

extern "C" {
// 0x8005EE90 (204 bytes): fn_8005EE90
void fn_8005EE90() {
}
}

extern "C" {
// 0x8005EF5C (96 bytes): fn_8005EF5C
void fn_8005EF5C() {
}
}

extern "C" {
// 0x8005EFBC (72 bytes): fn_8005EFBC
void fn_8005EFBC() {
}
}

extern "C" {
// 0x8005F004 (104 bytes): fn_8005F004
void fn_8005F004() {
}
}

extern "C" {
// 0x8005F06C (92 bytes): fn_8005F06C
void fn_8005F06C() {
}
}

extern "C" {
// 0x8005F0C8 (68 bytes): fn_8005F0C8
void fn_8005F0C8() {
}
}

extern "C" {
// 0x8005F10C (104 bytes): fn_8005F10C
void fn_8005F10C() {
}
}

extern "C" {
// 0x8005F174 (32 bytes): fn_8005F174
void fn_8005F174() {
}
}

extern "C" {
// 0x8005F194 (72 bytes): fn_8005F194
void fn_8005F194() {
}
}

extern "C" {
// 0x8005F1DC (104 bytes): fn_8005F1DC
void fn_8005F1DC() {
}
}

extern "C" {
// 0x8005F244 (92 bytes): fn_8005F244
void fn_8005F244() {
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
void fn_800607CC() {
}
}

extern "C" {
// 0x800607F4 (40 bytes): fn_800607F4
void fn_800607F4() {
}
}

extern "C" {
// 0x8006081C (40 bytes): fn_8006081C
void fn_8006081C() {
}
}

extern "C" {
// 0x80060844 (40 bytes): fn_80060844
void fn_80060844() {
}
}

extern "C" {
// 0x8006086C (40 bytes): fn_8006086C
void fn_8006086C() {
}
}

extern "C" {
// 0x80060894 (40 bytes): fn_80060894
void fn_80060894() {
}
}

extern "C" {
// 0x800608BC (40 bytes): fn_800608BC
void fn_800608BC() {
}
}

extern "C" {
// 0x800608E4 (40 bytes): fn_800608E4
void fn_800608E4() {
}
}

extern "C" {
// 0x8006090C (40 bytes): fn_8006090C
void fn_8006090C() {
}
}

extern "C" {
// 0x80060934 (40 bytes): fn_80060934
void fn_80060934() {
}
}

extern "C" {
// 0x8006095C (40 bytes): fn_8006095C
void fn_8006095C() {
}
}

extern "C" {
// 0x80060984 (40 bytes): fn_80060984
void fn_80060984() {
}
}

extern "C" {
// 0x800609AC (80 bytes): fn_800609AC
void fn_800609AC() {
}
}

extern "C" {
// 0x800609FC (104 bytes): fn_800609FC
void fn_800609FC() {
}
}

extern "C" {
// 0x80060A64 (144 bytes): fn_80060A64
void fn_80060A64() {
}
}

extern "C" {
// 0x80060AF4 (76 bytes): fn_80060AF4
void fn_80060AF4() {
}
}

extern "C" {
// 0x80060B40 (104 bytes): fn_80060B40
void fn_80060B40() {
}
}

extern "C" {
// 0x80060BA8 (240 bytes): fn_80060BA8
void fn_80060BA8() {
}
}

extern "C" {
// 0x80060C98 (88 bytes): fn_80060C98
void fn_80060C98() {
}
}

extern "C" {
// 0x80060CF0 (104 bytes): fn_80060CF0
void fn_80060CF0() {
}
}

extern "C" {
// 0x80060D58 (84 bytes): fn_80060D58
void fn_80060D58() {
}
}

extern "C" {
// 0x80060DAC (104 bytes): fn_80060DAC
void fn_80060DAC() {
}
}

extern "C" {
// 0x80060E14 (88 bytes): fn_80060E14
void fn_80060E14() {
}
}

extern "C" {
// 0x80060E6C (140 bytes): fn_80060E6C
void fn_80060E6C() {
}
}

extern "C" {
// 0x80060EF8 (84 bytes): fn_80060EF8
void fn_80060EF8() {
}
}

extern "C" {
// 0x80060F4C (104 bytes): fn_80060F4C
void fn_80060F4C() {
}
}

extern "C" {
// 0x80060FB4 (88 bytes): fn_80060FB4
void fn_80060FB4() {
}
}

extern "C" {
// 0x8006100C (104 bytes): fn_8006100C
void fn_8006100C() {
}
}

extern "C" {
// 0x80061074 (72 bytes): fn_80061074
void fn_80061074() {
}
}

extern "C" {
// 0x800610BC (104 bytes): fn_800610BC
void fn_800610BC() {
}
}

extern "C" {
// 0x80061124 (76 bytes): fn_80061124
void fn_80061124() {
}
}

extern "C" {
// 0x80061170 (80 bytes): fn_80061170
void fn_80061170() {
}
}

extern "C" {
// 0x800611C0 (104 bytes): fn_800611C0
void fn_800611C0() {
}
}

extern "C" {
// 0x80061228 (228 bytes): fn_80061228
void fn_80061228() {
}
}

extern "C" {
// 0x8006130C (76 bytes): fn_8006130C
void fn_8006130C() {
}
}

extern "C" {
// 0x80061358 (104 bytes): fn_80061358
void fn_80061358() {
}
}

extern "C" {
// 0x800613C0 (80 bytes): fn_800613C0
void fn_800613C0() {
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
void fn_8006165C() {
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
void fn_80064774() {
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
void fn_80066FB8() {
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
void fn_80069C5C() {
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
void fn_8006AFA8() {
}
}

extern "C" {
// 0x8006AFD8 (68 bytes): fn_8006AFD8
void fn_8006AFD8() {
}
}

extern "C" {
// 0x8006B01C (68 bytes): fn_8006B01C
void fn_8006B01C() {
}
}

extern "C" {
// 0x8006B060 (40 bytes): fn_8006B060
void fn_8006B060() {
}
}

extern "C" {
// 0x8006B088 (40 bytes): fn_8006B088
void fn_8006B088() {
}
}

extern "C" {
// 0x8006B0B0 (40 bytes): fn_8006B0B0
void fn_8006B0B0() {
}
}

extern "C" {
// 0x8006B0D8 (44 bytes): fn_8006B0D8
void fn_8006B0D8() {
}
}

extern "C" {
// 0x8006B104 (40 bytes): fn_8006B104
void fn_8006B104() {
}
}

extern "C" {
// 0x8006B12C (40 bytes): fn_8006B12C
void fn_8006B12C() {
}
}

extern "C" {
// 0x8006B154 (40 bytes): fn_8006B154
void fn_8006B154() {
}
}

extern "C" {
// 0x8006B17C (40 bytes): fn_8006B17C
void fn_8006B17C() {
}
}

extern "C" {
// 0x8006B1A4 (40 bytes): fn_8006B1A4
void fn_8006B1A4() {
}
}

extern "C" {
// 0x8006B1CC (44 bytes): fn_8006B1CC
void fn_8006B1CC() {
}
}

extern "C" {
// 0x8006B1F8 (40 bytes): fn_8006B1F8
void fn_8006B1F8() {
}
}

extern "C" {
// 0x8006B220 (40 bytes): fn_8006B220
void fn_8006B220() {
}
}

extern "C" {
// 0x8006B248 (40 bytes): fn_8006B248
void fn_8006B248() {
}
}

extern "C" {
// 0x8006B270 (40 bytes): fn_8006B270
void fn_8006B270() {
}
}

extern "C" {
// 0x8006B298 (40 bytes): fn_8006B298
void fn_8006B298() {
}
}

extern "C" {
// 0x8006B2C0 (40 bytes): fn_8006B2C0
void fn_8006B2C0() {
}
}

extern "C" {
// 0x8006B2E8 (40 bytes): fn_8006B2E8
void fn_8006B2E8() {
}
}

extern "C" {
// 0x8006B310 (40 bytes): fn_8006B310
void fn_8006B310() {
}
}

extern "C" {
// 0x8006B338 (40 bytes): fn_8006B338
void fn_8006B338() {
}
}

extern "C" {
// 0x8006B360 (40 bytes): fn_8006B360
void fn_8006B360() {
}
}

extern "C" {
// 0x8006B388 (40 bytes): fn_8006B388
void fn_8006B388() {
}
}

extern "C" {
// 0x8006B3B0 (40 bytes): fn_8006B3B0
void fn_8006B3B0() {
}
}

extern "C" {
// 0x8006B3D8 (40 bytes): fn_8006B3D8
void fn_8006B3D8() {
}
}

extern "C" {
// 0x8006B400 (40 bytes): fn_8006B400
void fn_8006B400() {
}
}

extern "C" {
// 0x8006B428 (40 bytes): fn_8006B428
void fn_8006B428() {
}
}

extern "C" {
// 0x8006B450 (40 bytes): fn_8006B450
void fn_8006B450() {
}
}

extern "C" {
// 0x8006B478 (40 bytes): fn_8006B478
void fn_8006B478() {
}
}

extern "C" {
// 0x8006B4A0 (40 bytes): fn_8006B4A0
void fn_8006B4A0() {
}
}

extern "C" {
// 0x8006B4C8 (40 bytes): fn_8006B4C8
void fn_8006B4C8() {
}
}

extern "C" {
// 0x8006B4F0 (40 bytes): fn_8006B4F0
void fn_8006B4F0() {
}
}

extern "C" {
// 0x8006B518 (40 bytes): fn_8006B518
void fn_8006B518() {
}
}

extern "C" {
// 0x8006B540 (40 bytes): fn_8006B540
void fn_8006B540() {
}
}

extern "C" {
// 0x8006B568 (40 bytes): fn_8006B568
void fn_8006B568() {
}
}

extern "C" {
// 0x8006B590 (40 bytes): fn_8006B590
void fn_8006B590() {
}
}

extern "C" {
// 0x8006B5B8 (40 bytes): fn_8006B5B8
void fn_8006B5B8() {
}
}

extern "C" {
// 0x8006B5E0 (40 bytes): fn_8006B5E0
void fn_8006B5E0() {
}
}

extern "C" {
// 0x8006B608 (40 bytes): fn_8006B608
void fn_8006B608() {
}
}

extern "C" {
// 0x8006B630 (40 bytes): fn_8006B630
void fn_8006B630() {
}
}

extern "C" {
// 0x8006B658 (40 bytes): fn_8006B658
void fn_8006B658() {
}
}

extern "C" {
// 0x8006B680 (40 bytes): fn_8006B680
void fn_8006B680() {
}
}

extern "C" {
// 0x8006B6A8 (40 bytes): fn_8006B6A8
void fn_8006B6A8() {
}
}

extern "C" {
// 0x8006B6D0 (40 bytes): fn_8006B6D0
void fn_8006B6D0() {
}
}

extern "C" {
// 0x8006B6F8 (40 bytes): fn_8006B6F8
void fn_8006B6F8() {
}
}

extern "C" {
// 0x8006B720 (40 bytes): fn_8006B720
void fn_8006B720() {
}
}

extern "C" {
// 0x8006B748 (40 bytes): fn_8006B748
void fn_8006B748() {
}
}

extern "C" {
// 0x8006B770 (40 bytes): fn_8006B770
void fn_8006B770() {
}
}

extern "C" {
// 0x8006B798 (40 bytes): fn_8006B798
void fn_8006B798() {
}
}

extern "C" {
// 0x8006B7C0 (40 bytes): fn_8006B7C0
void fn_8006B7C0() {
}
}

extern "C" {
// 0x8006B7E8 (40 bytes): fn_8006B7E8
void fn_8006B7E8() {
}
}

extern "C" {
// 0x8006B810 (40 bytes): fn_8006B810
void fn_8006B810() {
}
}

extern "C" {
// 0x8006B838 (40 bytes): fn_8006B838
void fn_8006B838() {
}
}

extern "C" {
// 0x8006B860 (40 bytes): fn_8006B860
void fn_8006B860() {
}
}

extern "C" {
// 0x8006B888 (40 bytes): fn_8006B888
void fn_8006B888() {
}
}

extern "C" {
// 0x8006B8B0 (40 bytes): fn_8006B8B0
void fn_8006B8B0() {
}
}

extern "C" {
// 0x8006B8D8 (40 bytes): fn_8006B8D8
void fn_8006B8D8() {
}
}

extern "C" {
// 0x8006B900 (40 bytes): fn_8006B900
void fn_8006B900() {
}
}

extern "C" {
// 0x8006B928 (40 bytes): fn_8006B928
void fn_8006B928() {
}
}

extern "C" {
// 0x8006B950 (40 bytes): fn_8006B950
void fn_8006B950() {
}
}

extern "C" {
// 0x8006B978 (40 bytes): fn_8006B978
void fn_8006B978() {
}
}

extern "C" {
// 0x8006B9A0 (40 bytes): fn_8006B9A0
void fn_8006B9A0() {
}
}

extern "C" {
// 0x8006B9C8 (40 bytes): fn_8006B9C8
void fn_8006B9C8() {
}
}

extern "C" {
// 0x8006B9F0 (84 bytes): fn_8006B9F0
void fn_8006B9F0() {
}
}

extern "C" {
// 0x8006BA44 (84 bytes): fn_8006BA44
void fn_8006BA44() {
}
}

extern "C" {
// 0x8006BA98 (28 bytes): fn_8006BA98
void fn_8006BA98() {
}
}

extern "C" {
// 0x8006BAB4 (92 bytes): fn_8006BAB4
void fn_8006BAB4() {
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
void fn_8006BC8C() {
}
}

extern "C" {
// 0x8006BCC8 (100 bytes): fn_8006BCC8
void fn_8006BCC8() {
}
}

extern "C" {
// 0x8006BD2C (80 bytes): fn_8006BD2C
void fn_8006BD2C() {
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
void fn_8006BE90() {
}
}

extern "C" {
// 0x8006BEE0 (92 bytes): fn_8006BEE0
void fn_8006BEE0() {
}
}

extern "C" {
// 0x8006BF3C (88 bytes): fn_8006BF3C
void fn_8006BF3C() {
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
void fn_8006C0F4() {
}
}

// 0x8006C138 (108 bytes): CLinkEventToChangeVisibility::Apply
void CLinkEventToChangeVisibility::Apply() {
}

extern "C" {
// 0x8006C1A4 (68 bytes): fn_8006C1A4
void fn_8006C1A4() {
}
}

// 0x8006C1E8 (108 bytes): CLinkEventToChangeCollision::Apply
void CLinkEventToChangeCollision::Apply() {
}

extern "C" {
// 0x8006C254 (68 bytes): fn_8006C254
void fn_8006C254() {
}
}

extern "C" {
// 0x8006C298 (160 bytes): fn_8006C298
void fn_8006C298() {
}
}

extern "C" {
// 0x8006C338 (60 bytes): fn_8006C338
void fn_8006C338() {
}
}

extern "C" {
// 0x8006C374 (92 bytes): fn_8006C374
void fn_8006C374() {
}
}

extern "C" {
// 0x8006C3D0 (68 bytes): fn_8006C3D0
void fn_8006C3D0() {
}
}

extern "C" {
// 0x8006C414 (120 bytes): fn_8006C414
void fn_8006C414() {
}
}

extern "C" {
// 0x8006C48C (108 bytes): fn_8006C48C
void fn_8006C48C() {
}
}

extern "C" {
// 0x8006C4F8 (128 bytes): fn_8006C4F8
void fn_8006C4F8() {
}
}
