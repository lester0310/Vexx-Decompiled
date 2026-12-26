struct Vec3 { float x,y,z; Vec3() {} Vec3(float ix,float iy,float iz):x(ix),y(iy),z(iz) {} void Set(float ix,float iy,float iz) { x=ix; y=iy; z=iz; } };
struct CSoundsData;
extern "C" Vec3 GetListenerPosition__7CSoundsFv(CSoundsData*);

struct CSoundModPair {
    signed char a;
    signed char b;
};

struct CSoundDef {
    char unknown0[0x10];
    short id;                 // 0x10
    CSoundModPair mods[4];    // 0x12..0x19
    signed char modCount;     // 0x1A
};

struct CSoundEntry {
    Vec3 offset;              // 0x00
    short unk0C;              // 0x0C
    short dist;               // 0x0E
    signed char slot;         // 0x10
    unsigned char state;      // 0x11
    unsigned char flag12;     // 0x12
    unsigned char unknown19;      // 0x13
    int audioObj;             // 0x14
    int unk18;                // 0x18 (SetPosition__10CSoundInfoFRC7vector3 takes &unk18)
    Vec3 pos;                 // 0x1C
    short defId;              // 0x28
    char unknown42[0x0A];         // 0x2A -> sizeof == 0x34
};

struct CSoundVec {
    void* alloc;
    CSoundEntry* m_begin;
    CSoundEntry* m_end;
    CSoundEntry* cap;
    CSoundEntry* begin() { return m_begin; }
    CSoundEntry* end() { return m_end; }
};

struct CSoundsData {
    int unk00;          // 0x00
    CSoundVec sounds;   // 0x04 (end is at +0x0C)
    int suppress;       // 0x14
};

struct CSoundManagerStub {
    char unknown0[5];
    unsigned char enabled; // 0x05
};

struct CGameSoundStub {
    char unknown0[0xD0];
    CSoundManagerStub* soundMgr; // 0xD0
};

extern "C" {
extern CGameSoundStub* _g_Game;
extern int SubsystemControl__13DebugSettings[];  // options object, 2 fields
extern const char lbl_80262090[];

void fn_802311F8(CSoundVec*, void*);
void fn_80230EA4(CSoundVec*, int);
void fn_80231220(CSoundVec*, int);
CSoundEntry* fn_80231024(CSoundVec*, CSoundEntry*);
void __dl__19CGameClassAllocatorPv(void*);
// Verify exact raw symbol of CSoundManager::StopAudioObject via `nm` first:
void CSoundMgr_StopAudioObject(CSoundManagerStub*, int, float);
void FreeAudioObject__13CSoundManagerFPv(CSoundManagerStub*, int);
int PlayASound__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(CSoundsData*, CSoundEntry**, void*);
int SetMaterialType__7CSoundsFPQ27CSounds10CSoundListUi(CSoundsData*, CSoundEntry*, void*);
int fn_8013B5DC(int, int);
void LogWarning__5CGameFPCce(CGameSoundStub*, const char*, ...);

// Forward decls for intra-TU calls
void fn_80080DC0(CSoundsData* self);
CSoundEntry* FindSound__7CSoundsFPUi(CSoundsData* self, int handle);
CSoundEntry* FindSound__7CSoundsFRC10CSoundInfo(CSoundsData* self, const CSoundDef* def);
CSoundEntry* FindSound__7CSoundsFi(CSoundsData* self, int slot);
CSoundEntry* FindSound__7CSoundsCFi(CSoundsData* self, int slot);
int StopAndFreeSound__7CSoundsFRPQ27CSounds10CSoundListf(CSoundsData* self, CSoundEntry** itPtr, float fade);
}

static inline CSoundEntry* FindSoundByDef(CSoundsData* self, const CSoundDef* def) {
    CSoundVec& v = self->sounds;
    CSoundEntry* it = v.begin();
    for (; it != v.end(); ++it) {
        if (it->defId == def->id)
            return it;
    }
    return self->sounds.m_end;
}

static inline CSoundEntry* FindSoundBySlot(CSoundsData* self, int slot) {
    CSoundVec& v = self->sounds;
    CSoundEntry* it = v.begin();
    for (; it != v.end(); ++it) {
        if (it->slot == slot)
            return it;
    }
    return self->sounds.m_end;
}

struct AAA_Source3DInfo {
    float x, y, z;
    char unknown12[0x5C]; // sizeof == 0x68 (104 bytes -> 120-byte frame in SetOffset/SetPosition)
};

struct AAA_ListenerInfo {
    float x, y, z;
    char unknown12[0x64]; // sizeof == 0x70 (112 bytes -> 144-byte frame in GetListenerPosition)
};

extern "C" {
extern const char lbl_80261F24[];
extern const char lbl_80261F40[];

void PauseAudioObject__13CSoundManagerFPv(CSoundManagerStub*, int);
void ResumeAudioObject__13CSoundManagerFPv(CSoundManagerStub*, int);
int Volume__7CSoundsFPQ27CSounds10CSoundListfif(CSoundsData*, CSoundEntry*, float, float, int);
int Pan__7CSoundsFPQ27CSounds10CSoundListfif(CSoundsData*, CSoundEntry*, float, float, int);

int AAA_GetParameterModulatorValue(int, int, float*);
void SetPosition__10CSoundInfoFRC7vector3(void*, const Vec3*);
int AAA_Get3DParameterModulatorValue(int, int, AAA_Source3DInfo*);
void AAA_Set3DParameterModulatorValue(int, int, AAA_Source3DInfo*);
void AAA_GetAudioObjectStatus(int, int*);
void AAA_Get3dListenerValue(AAA_ListenerInfo*);

// Intra-TU forward decls
int SetHotPoint__7CSoundsFPQ27CSounds10CSoundListi(CSoundsData*, CSoundEntry*, short);
int SetSoundDistance__7CSoundsFPQ27CSounds10CSoundListii(CSoundsData*, CSoundEntry*, short, unsigned char);
void fn_800822C8(CSoundsData*, CSoundEntry*);
int CSounds_SetOffset(CSoundsData*, CSoundEntry*, const Vec3*);
int CSounds_SetPosition(CSoundsData*, CSoundEntry*, const Vec3*);
}

static inline CSoundEntry* FindByDefEnd(CSoundsData* self, const CSoundDef* def) {
    CSoundVec& v = self->sounds;
    for (CSoundEntry* it = v.begin(); it != v.end(); ++it) {
        if (it->defId == def->id)
            return it;
    }
    return self->sounds.end();
}

static inline CSoundEntry* FindBySlotEnd(CSoundsData* self, int slot) {
    CSoundVec& v = self->sounds;
    for (CSoundEntry* it = v.begin(); it != v.end(); ++it) {
        if (it->slot == slot)
            return it;
    }
    return self->sounds.end();
}

static inline CSoundEntry* FindByHandleEnd(CSoundsData* self, int handle) {
    CSoundVec& v = self->sounds;
    for (CSoundEntry* it = v.begin(); it != v.end(); ++it) {
        if (it->audioObj == handle)
            return it;
    }
    return self->sounds.end();
}

static inline void StopAndEraseEntry(CSoundsData* self, CSoundEntry* it, float fade) {
    CSoundVec& v = self->sounds;
    if (it != v.end()) {
        CSoundMgr_StopAudioObject(_g_Game->soundMgr, it->audioObj, fade);
        FreeAudioObject__13CSoundManagerFPv(_g_Game->soundMgr, it->audioObj);
        fn_80231024(&v, it);
    }
}

// Extend CSoundDef to cover offsets 0x10..0x1A:
// Update CSoundEntry to expose Vec3 offset (+0x00) and Vec3 pos (+0x1C):
struct Matrix4Stub {
    float M[4][4];
};

struct CActorStub;
struct CLevelStub;

// GCC 2.95 vtable slot 97 = byte offset 776 (0x308):
struct VTableSlot {
    short delta;
    short pad;
    void (*fn)(void*, void*);
};

struct CMicrophoneStub {
 void TransformToLocal(Vec3& v);
    char unknown0[0x32];
    unsigned char dirty;      // 0x32 (50)
    char unknown51[0x15];
    Vec3 pos;                 // 0x48 (72)
    char unknown84[0x28];
    CActorStub* parent;       // 0x7C (124)
    char unknown128[0x108];
    Matrix4Stub invMat;       // 0x188 (392)
    char unknown456[0x98];
    VTableSlot* vtable;       // 0x260 (608)
};

extern "C" {
extern const float lbl_80262060; // 4800.0f
extern const float lbl_80262064; // -4800.0f
extern const float lbl_802620A8; // 1e9f
extern const char lbl_80262020[];
extern const char lbl_80262040[];
extern const char lbl_80262068[];

int AAA_SetParameterModulatorValue(int, int, float, float);
int AAA_SetInstanceVariance(int, int, int);
int LoadAudioObject__13CSoundManagerFi(CSoundManagerStub*, int, int);
int MicrophoneCount__6CLevelCFv(const CLevelStub*);
CMicrophoneStub* Microphone__6CLevelCFi(const CLevelStub*, int);
void* Refresh__6CActorCFv(const CActorStub*);

}

static inline Vec3 Vec3Sub(const Vec3& a, const Vec3& b) {
    return Vec3(a.x-b.x,a.y-b.y,a.z-b.z);
}

static inline Vec3 Vec3Add(const Vec3& a, const Vec3& b) {
    return Vec3(a.x+b.x,a.y+b.y,a.z+b.z);
}

static inline void TransformVecInPlace(const Matrix4Stub& m, Vec3& v) {
    Vec3 r(
        m.M[0][0] * v.x + m.M[1][0] * v.y + m.M[2][0] * v.z + m.M[3][0],
        m.M[0][1] * v.x + m.M[1][1] * v.y + m.M[2][1] * v.z + m.M[3][1],
        m.M[0][2] * v.x + m.M[1][2] * v.y + m.M[2][2] * v.z + m.M[3][2]);
    v = r;
}

static inline Vec3 Mat4MulVec3(const Matrix4Stub& m, const Vec3& v) {
    return Vec3(m.M[0][0]*v.x+m.M[1][0]*v.y+m.M[2][0]*v.z+m.M[3][0], m.M[0][1]*v.x+m.M[1][1]*v.y+m.M[2][1]*v.z+m.M[3][1], m.M[0][2]*v.x+m.M[1][2]*v.y+m.M[2][2]*v.z+m.M[3][2]);
}

inline void CMicrophoneStub::TransformToLocal(Vec3& v) {
        if (this->dirty != 0) {
            VTableSlot* slot = &this->vtable[97];
            void* adjusted = (char*)this + slot->delta;
            void* arg = this->parent ? Refresh__6CActorCFv(this->parent) : 0;
            slot->fn(adjusted, arg);
            this->dirty = 0;
        }
        TransformVecInPlace(this->invMat, v);

}
// Vexx (GJXP51) - Span 2: Effects, Swoosh System and Runtime Tail
// CSounds: 0x80080610 - 0x80082434 (55 functions).

class CActorModeDetails {
public:
    void __dt();
};

class CEffectSys {
public:
    void __ct();
};

class CEmit {
public:
    void TellActorWeDied();
};

class CGeometryResourceManager {
public:
    void AsyncCallback();
};

class CInputManager {
public:
    void HandleDeviceConnection();
    void ProcessInputEvents();
    void Reset();
};

class CLoadParticle {
public:
    void FindTexSet();
    void FindTexSetNumList();
};

class CMemoryUnitManager {
public:
    void BeginCommand();
    void Initialize();
};

class CPartDef {
public:
    void LinkAllFormulae();
    void StreamlineData();
};

class CParticle {
public:
    void AddVelocity();
    void ClipToCollisionSurface();
    void Level();
    void RemoveParticleReferences();
    void SetTrackingId();
};

class CParticleSystem {
public:
    void ParticlesIn2ndRenderStage();
    void RemoveListOne();
    void Render();
    void RenderOneTable();
    void SetCullingMode();
    void SortParticleRenderTable();
};

class CRenderParticleTable {
public:
    void AttachEntry();
    void HashSort();
    void __ct();
};

class CRenderSwooshTable {
public:
    void Clear();
};

class CSounds {
public:
    void SetOffset();
    void SetPosition();
    void UnSuppressSound();
};

class CStreamingVideoManager {
public:
    void SetPresentMode();
};

class CSwooshManager {
public:
    void LoadSwooshDefinitions();
};

class CSwooshSystem {
public:
    void Advance();
    void Initialise();
};

class CTextGroup {
public:
    void Unload();
};

class CVisibility {
public:
    void DrawPVSStats();
};

extern "C" {
// 0x80080610 (324 bytes): Pitch__7CSoundsFPQ27CSounds10CSoundListfif
static inline void ClampRange(float& v, const float& lo, const float& hi) {
    if (v > hi)
        v = hi;
    else if (v < lo)
        v = lo;
}

int Pitch__7CSoundsFPQ27CSounds10CSoundListfif(CSoundsData* self, CSoundEntry* it, int relative, float pitch, float time) {
    struct { float target; } frame;
    if (relative == 1) {
        if (AAA_GetParameterModulatorValue(it->audioObj, 3, &frame.target) == 0) {
            frame.target += pitch;
            ClampRange(frame.target, lbl_80262064, lbl_80262060);
            if (AAA_SetParameterModulatorValue(it->audioObj, 3, frame.target, time) != 0)
                LogWarning__5CGameFPCce(_g_Game, lbl_80262020);
        } else {
            LogWarning__5CGameFPCce(_g_Game, lbl_80262040);
        }
    } else {
        frame.target = pitch;
        ClampRange(frame.target, lbl_80262064, lbl_80262060);
        if (AAA_SetParameterModulatorValue(it->audioObj, 3, frame.target, time) != 0)
            LogWarning__5CGameFPCce(_g_Game, lbl_80262020);
    }
    return 1;
}
}

extern "C" {
// 0x80080754 (200 bytes): SetModulatorValues__7CSoundsFRC10CSoundInfoPUi
int SetModulatorValues__7CSoundsFRC10CSoundInfoPUi(CSoundsData* self, const CSoundDef* def) {
    int audioObj = 0;
    if (_g_Game->soundMgr->enabled == 1)
        audioObj = LoadAudioObject__13CSoundManagerFi(_g_Game->soundMgr, def->id, 0);
    if (audioObj != 0) {
        for (int i = 0; i < def->modCount; ++i) {
            if (AAA_SetInstanceVariance(audioObj, def->mods[i].a, def->mods[i].b) != 0)
                LogWarning__5CGameFPCce(_g_Game, lbl_80262068);
        }
    }
    return audioObj;
}
}

extern "C" {
// 0x8008081C (492 bytes): FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO
static inline float MicDist(const Vec3& a,const Vec3& b) { Vec3 diff=Vec3Sub(a,b); return diff.x*diff.x+diff.y*diff.y+diff.z*diff.z; }
void FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO(
    CSoundsData* self, const CLevelStub* level, AAA_Source3DInfo* info) {
    if (MicrophoneCount__6CLevelCFv(level) <= 1)
        return;

    Vec3 pos;
    pos.Set(info->x, info->y, info->z);
    float bestDistSq = lbl_802620A8;
    CMicrophoneStub* bestMic = 0;

    for (int i = 1; i < MicrophoneCount__6CLevelCFv(level); ++i) {
        CMicrophoneStub* mic = Microphone__6CLevelCFi(level, i);
        float distSq=MicDist(mic->pos,pos);
        if (distSq < bestDistSq) {
            bestDistSq = distSq;
            bestMic = mic;
        }
    }

    if (bestMic != 0) {
bestMic->TransformToLocal(pos);
        info->x = pos.x;
        info->y = pos.y;
        info->z = pos.z;
    }
}
}

extern "C" {
// 0x80080A08 (440 bytes): IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel
int IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(
    CSoundsData* self, CSoundEntry** itPtr, const CLevelStub* level) {
    int ret=0;
    if (*itPtr != self->sounds.m_end) {
        if ((*itPtr)->dist <= 0)
            return 1;
        if (level == 0)
            return 1;
        int micCount = MicrophoneCount__6CLevelCFv(level);
        if (micCount > 1)
            return 1;
        if (micCount <= 0)
            return 0;

        Vec3 listenerPos;
        Vec3 soundPos;
        listenerPos = GetListenerPosition__7CSoundsFv(self);

        AAA_Source3DInfo info;
        if (AAA_Get3DParameterModulatorValue((*itPtr)->audioObj, 0, &info) != -320) {
            soundPos.x = info.x;
            soundPos.y = info.y;
            soundPos.z = info.z;
        } else {
            soundPos = Vec3Add((*itPtr)->pos, (*itPtr)->offset);
        }

        const Vec3& lp=listenerPos;
        float maxDist = (float)(*itPtr)->dist;
        float maxDistSq = maxDist * maxDist;
        float dx = lp.x - soundPos.x;
        float distSq = dx * dx;
        if (distSq > maxDistSq)
            return 0;
        float dz = lp.z - soundPos.z;
        distSq += dz * dz;
        if (distSq > maxDistSq)
            return 0;
        float dy = lp.y - soundPos.y;
        distSq += dy * dy;
        ret = (distSq <= maxDistSq);
    }
    return ret;
}

}

extern "C" {
// 0x80080BC0 (356 bytes): SuppressSound__7CSoundsFQ27CSounds19eSoundSuppressState
static inline int IsSoundSuppressedInline(CSoundsData* self) { int ret=1; if (self->suppress==0) ret=0; return ret; }
static inline void StopAndEraseIter(CSoundsData* self, CSoundEntry*& it, float fade) { if (it != self->sounds.end()) { CSoundMgr_StopAudioObject(_g_Game->soundMgr,it->audioObj,fade); FreeAudioObject__13CSoundManagerFPv(_g_Game->soundMgr,it->audioObj); it=fn_80231024(&self->sounds,it); } }

void SuppressSound__7CSoundsFQ27CSounds19eSoundSuppressState(CSoundsData* self, int suppressMode) {
    if (IsSoundSuppressedInline(self) == 1)
        return;
    self->suppress = suppressMode;
    if ((self->sounds.end() - self->sounds.begin()) == 0)
        return;
    if (_g_Game->soundMgr->enabled != 1)
        return;

    CSoundEntry* it = self->sounds.begin();
    while (it != self->sounds.end()) {
        if (it->state == 1 &&
            (self->suppress == 1 || (self->suppress == 2 && it->dist > 0))) {
            int status[4];
            AAA_GetAudioObjectStatus(it->audioObj, status);
            if (status[1] & 2) {
                StopAndEraseIter(self, it, -1.0f);
            } else {
                CSoundMgr_StopAudioObject(_g_Game->soundMgr, it->audioObj, -1.0f);
                if (it->flag12 == 1) it->state = 3; else it->state = 2;
                ++it;
            }
        } else {
            ++it;
        }
    }
}
}

extern "C" {
// 0x80080D24 (80 bytes): __ct__7CSoundsFv
CSoundsData* __ct__7CSoundsFv(CSoundsData* self) {
    unsigned char alloc;
    fn_802311F8(&self->sounds, &alloc);
    self->suppress = 0;
    fn_80230EA4(&self->sounds, 32);
    return self;
}
}

extern "C" {
// 0x80080D74 (76 bytes): __dt__7CSoundsFv
void __dt__7CSoundsFv(CSoundsData* self, int flags) {
    fn_80080DC0(self);
    fn_80231220(&self->sounds, 2);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}
}

extern "C" {
// No code of the game reads these
extern "C" {
extern const float lbl_802620BC = -1.0f;
extern const char lbl_802620C0[] = "Blocking on an async load for CRC=%x.\n";
}

// 0x80080DC0 (104 bytes): fn_80080DC0
void fn_80080DC0(CSoundsData* self) {
    CSoundEntry* it = self->sounds.begin();
    while (it != self->sounds.end())
        StopAndFreeSound__7CSoundsFRPQ27CSounds10CSoundListf(self, &it, 0.25f);
}
}

extern "C" {
// 0x80080E28 (140 bytes): PlayASound__7CSoundsFRC10CSoundInfoP6CLevel
int PlayASound__7CSoundsFRC10CSoundInfoP6CLevel(CSoundsData* self, const CSoundDef* def, void* level) {
    int ret = 0;
    if (SubsystemControl__13DebugSettings[1] == 0) {
        if (_g_Game->soundMgr->enabled == 0)
            return 0;
        CSoundEntry* it = FindSound__7CSoundsFRC10CSoundInfo(self, def);
        if (it != self->sounds.m_end)
            ret = PlayASound__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, &it, level);
    }
    return ret;
}
}

extern "C" {
// 0x80080EB4 (140 bytes): PlayASound__7CSoundsFiP6CLevel
int PlayASound__7CSoundsFiP6CLevel(CSoundsData* self, int slot, void* level) {
    int ret = 0;
    if (SubsystemControl__13DebugSettings[1] == 0) {
        if (_g_Game->soundMgr->enabled == 0)
            return 0;
        CSoundEntry* it = FindSound__7CSoundsFi(self, slot);
        if (it != self->sounds.m_end)
            ret = PlayASound__7CSoundsFRPQ27CSounds10CSoundListP6CLevel(self, &it, level);
    }
    return ret;
}
}

extern "C" {
// 0x80080F40 (88 bytes): SetMaterialType__7CSoundsFPUiUi
int SetMaterialType__7CSoundsFPUiUi(CSoundsData* self, int handle, void* level) {
    int ret = 0;
    CSoundEntry* it = FindSound__7CSoundsFPUi(self, handle);
    if (it != self->sounds.m_end)
        ret = SetMaterialType__7CSoundsFPQ27CSounds10CSoundListUi(self, it, level);
    return ret;
}
}

extern "C" {
// 0x80080F98 (120 bytes): SetMaterialType__7CSoundsFRC10CSoundInfoUi
int SetMaterialType__7CSoundsFRC10CSoundInfoUi(CSoundsData* self, const CSoundDef* def, void* level) {
    int ret = 0;
    if (_g_Game->soundMgr->enabled == 0)
        return 0;
    CSoundEntry* it = FindSound__7CSoundsFRC10CSoundInfo(self, def);
    if (it != self->sounds.m_end)
        ret = SetMaterialType__7CSoundsFPQ27CSounds10CSoundListUi(self, it, level);
    return ret;
}
}

extern "C" {
// 0x80081010 (120 bytes): SetMaterialType__7CSoundsFiUi
int SetMaterialType__7CSoundsFiUi(CSoundsData* self, int slot, void* level) {
    int ret = 0;
    if (_g_Game->soundMgr->enabled == 0)
        return 0;
    CSoundEntry* it = FindSound__7CSoundsFi(self, slot);
    if (it != self->sounds.m_end)
        ret = SetMaterialType__7CSoundsFPQ27CSounds10CSoundListUi(self, it, level);
    return ret;
}
}

extern "C" {
// 0x80081088 (124 bytes): GetCollisionMaterialTypeAndModifierSoundIndex__7CSoundsFUiRiRi
static inline void CountBits(unsigned int bits, int* out) {
    *out = 0;
    if (bits != 0) {
        int n = 0;
        do { n++; bits >>= 1; } while (bits != 0);
        *out = n;
    }
    (*out)++;
}

void GetCollisionMaterialTypeAndModifierSoundIndex__7CSoundsFUiRiRi(CSoundsData* self, unsigned int val, int* outLow, int* outHigh) {
    unsigned int low = 0;
    unsigned int high = 0;
    if (val != 0) {
        high = val >> 16;
        low = val & 0xFFFF;
    }
    unsigned int bits = low;
    *outLow = 0;
    while (bits != 0) {
        (*outLow)++;
        bits >>= 1;
    }
    (*outLow)++;
    bits = high;
    *outHigh = 0;
    while (bits != 0) {
        (*outHigh)++;
        bits >>= 1;
    }
    (*outHigh)++;
}

}

extern "C" {
// 0x80081104 (68 bytes): fn_80081104
CSoundEntry* fn_80081104(CSoundsData* self, int slot) {
    CSoundEntry* ret = 0;
    CSoundEntry* it = FindSound__7CSoundsCFi(self, slot);
    if (it != self->sounds.m_end)
        ret = it;
    return ret;
}
}

extern "C" {
// 0x80081148 (60 bytes): FindSound__7CSoundsFPUi
CSoundEntry* FindSound__7CSoundsFPUi(CSoundsData* self, int handle) {
    CSoundVec& v = self->sounds;
    CSoundEntry* it = v.begin();
    for (; it != v.end(); ++it) {
        if (it->audioObj == handle)
            return it;
    }
    return self->sounds.m_end;
}
}

extern "C" {
// 0x80081184 (64 bytes): FindSound__7CSoundsFRC10CSoundInfo
CSoundEntry* FindSound__7CSoundsFRC10CSoundInfo(CSoundsData* self, const CSoundDef* def) {
    return FindSoundByDef(self, def);
}
}

extern "C" {
// 0x800811C4 (64 bytes): FindSound__7CSoundsFi
CSoundEntry* FindSound__7CSoundsFi(CSoundsData* self, int slot) {
    return FindSoundBySlot(self, slot);
}
}

extern "C" {
// 0x80081204 (64 bytes): FindSound__7CSoundsCFi
CSoundEntry* FindSound__7CSoundsCFi(CSoundsData* self, int slot) {
    return FindSoundBySlot(self, slot);
}
}

extern "C" {
// 0x80081244 (108 bytes): RemoveSound__7CSoundsFRC10CSoundInfof
int RemoveSound__7CSoundsFRC10CSoundInfof(CSoundsData* self, const CSoundDef* def, float fade) {
    CSoundEntry* it = FindSoundByDef(self, def);
    return StopAndFreeSound__7CSoundsFRPQ27CSounds10CSoundListf(self, &it, fade);
}
}

extern "C" {
// 0x800812B0 (108 bytes): RemoveSound__7CSoundsFif
int RemoveSound__7CSoundsFif(CSoundsData* self, int slot, float fade) {
    CSoundEntry* it = FindSoundBySlot(self, slot);
    return StopAndFreeSound__7CSoundsFRPQ27CSounds10CSoundListf(self, &it, fade);
}
}

extern "C" {
// 0x8008131C (124 bytes): StopAndFreeSound__7CSoundsFRPQ27CSounds10CSoundListf
int StopAndFreeSound__7CSoundsFRPQ27CSounds10CSoundListf(CSoundsData* self, CSoundEntry** itPtr, float fade) {
    CSoundVec& v = self->sounds;
    CSoundEntry* it = *itPtr;
    int ret = 0;
    if (it != v.end()) {
        CSoundMgr_StopAudioObject(_g_Game->soundMgr, it->audioObj, fade);
        FreeAudioObject__13CSoundManagerFPv(_g_Game->soundMgr, (*itPtr)->audioObj);
        *itPtr = fn_80231024(&v, *itPtr);
        ret = 1;
    }
    return ret;
}
}

extern "C" {
// 0x80081398 (168 bytes): StopSound__7CSoundsFRC10CSoundInfof
int StopSound__7CSoundsFRC10CSoundInfof(CSoundsData* self, const CSoundDef* def, float fade) {
    int ret = 0;
    CSoundEntry* it = FindByDefEnd(self, def);
    if (it != self->sounds.end()) {
        CSoundMgr_StopAudioObject(_g_Game->soundMgr, it->audioObj, fade);
        fn_800822C8(self, it);
        ret = 1;
    }
    return ret;
}
}

extern "C" {
// 0x80081440 (168 bytes): StopSound__7CSoundsFif
int StopSound__7CSoundsFif(CSoundsData* self, int slot, float fade) {
    int ret = 0;
    CSoundEntry* it = FindBySlotEnd(self, slot);
    if (it != self->sounds.end()) {
        CSoundMgr_StopAudioObject(_g_Game->soundMgr, it->audioObj, fade);
        fn_800822C8(self, it);
        ret = 1;
    }
    return ret;
}
}

extern "C" {
// 0x800814E8 (144 bytes): PauseSound__7CSoundsFRC10CSoundInfo
int PauseSound__7CSoundsFRC10CSoundInfo(CSoundsData* self, const CSoundDef* def) {
    int ret = 0;
    CSoundEntry* it = FindByDefEnd(self, def);
    if (it != self->sounds.end()) {
        PauseAudioObject__13CSoundManagerFPv(_g_Game->soundMgr, it->audioObj);
        ret = 1;
    }
    return ret;
}
}

extern "C" {
// 0x80081578 (144 bytes): PauseSound__7CSoundsFi
int PauseSound__7CSoundsFi(CSoundsData* self, int slot) {
    int ret = 0;
    CSoundEntry* it = FindBySlotEnd(self, slot);
    if (it != self->sounds.end()) {
        PauseAudioObject__13CSoundManagerFPv(_g_Game->soundMgr, it->audioObj);
        ret = 1;
    }
    return ret;
}
}

extern "C" {
// 0x80081608 (144 bytes): ResumeSound__7CSoundsFRC10CSoundInfo
int ResumeSound__7CSoundsFRC10CSoundInfo(CSoundsData* self, const CSoundDef* def) {
    int ret = 0;
    CSoundEntry* it = FindByDefEnd(self, def);
    if (it != self->sounds.end()) {
        ResumeAudioObject__13CSoundManagerFPv(_g_Game->soundMgr, it->audioObj);
        ret = 1;
    }
    return ret;
}
}

extern "C" {
// 0x80081698 (144 bytes): ResumeSound__7CSoundsFi
int ResumeSound__7CSoundsFi(CSoundsData* self, int slot) {
    int ret = 0;
    CSoundEntry* it = FindBySlotEnd(self, slot);
    if (it != self->sounds.end()) {
        ResumeAudioObject__13CSoundManagerFPv(_g_Game->soundMgr, it->audioObj);
        ret = 1;
    }
    return ret;
}
}

extern "C" {
// 0x80081728 (152 bytes): ChangeVolume__7CSoundsFRC10CSoundInfofif
int ChangeVolume__7CSoundsFRC10CSoundInfofif(CSoundsData* self, const CSoundDef* def, float a, float b, int c) {
    int ret = 0;
    if (_g_Game->soundMgr->enabled == 0)
        return 0;
    CSoundEntry* it = FindByDefEnd(self, def);
    if (it != self->sounds.end())
        ret = Volume__7CSoundsFPQ27CSounds10CSoundListfif(self, it, a, b, c);
    return ret;
}
}

extern "C" {
// 0x800817C0 (152 bytes): ChangeVolume__7CSoundsFifif
int ChangeVolume__7CSoundsFifif(CSoundsData* self, int slot, float a, float b, int c) {
    int ret = 0;
    if (_g_Game->soundMgr->enabled == 0)
        return 0;
    CSoundEntry* it = FindBySlotEnd(self, slot);
    if (it != self->sounds.end())
        ret = Volume__7CSoundsFPQ27CSounds10CSoundListfif(self, it, a, b, c);
    return ret;
}
}

extern "C" {
// 0x80081858 (152 bytes): ChangePan__7CSoundsFRC10CSoundInfofif
int ChangePan__7CSoundsFRC10CSoundInfofif(CSoundsData* self, const CSoundDef* def, float a, float b, int c) {
    int ret = 0;
    if (_g_Game->soundMgr->enabled == 0)
        return 0;
    CSoundEntry* it = FindByDefEnd(self, def);
    if (it != self->sounds.end())
        ret = Pan__7CSoundsFPQ27CSounds10CSoundListfif(self, it, a, b, c);
    return ret;
}
}

extern "C" {
// 0x800818F0 (152 bytes): ChangePan__7CSoundsFifif
int ChangePan__7CSoundsFifif(CSoundsData* self, int slot, float a, float b, int c) {
    int ret = 0;
    if (_g_Game->soundMgr->enabled == 0)
        return 0;
    CSoundEntry* it = FindBySlotEnd(self, slot);
    if (it != self->sounds.end())
        ret = Pan__7CSoundsFPQ27CSounds10CSoundListfif(self, it, a, b, c);
    return ret;
}
}

extern "C" {
// 0x80081988 (128 bytes): ChangePitch__7CSoundsFRC10CSoundInfofif
int ChangePitch__7CSoundsFRC10CSoundInfofif(CSoundsData* self, const CSoundDef* def, int mode, float val, float time) {
    int ret = 0;
    CSoundEntry* it = FindByDefEnd(self, def);
    if (it != self->sounds.end())
        ret = Pitch__7CSoundsFPQ27CSounds10CSoundListfif(self, it, mode, val, time);
    return ret;
}
}

extern "C" {
// 0x80081A08 (128 bytes): ChangePitch__7CSoundsFifif
int ChangePitch__7CSoundsFifif(CSoundsData* self, int slot, int mode, float val, float time) {
    int ret = 0;
    CSoundEntry* it = FindBySlotEnd(self, slot);
    if (it != self->sounds.end())
        ret = Pitch__7CSoundsFPQ27CSounds10CSoundListfif(self, it, mode, val, time);
    return ret;
}
}

extern "C" {
// 0x80081A88 (188 bytes): GetVolume__7CSoundsCFi
float GetVolume__7CSoundsCFi(CSoundsData* self, int slot) {
    float val = 0.0f;
    CSoundEntry* it = FindBySlotEnd(self, slot);
    if (it != self->sounds.end()) {
        int err = AAA_GetParameterModulatorValue(it->audioObj, 0, &val);
        if (err != 0) {
            LogWarning__5CGameFPCce(_g_Game, lbl_80261F24, err);
            val = 0.0f;
        }
    }
    return val;
}
}

extern "C" {
// 0x80081B44 (188 bytes): GetPitch__7CSoundsCFi
float GetPitch__7CSoundsCFi(CSoundsData* self, int slot) {
    float val = 0.0f;
    CSoundEntry* it = FindBySlotEnd(self, slot);
    if (it != self->sounds.end()) {
        int err = AAA_GetParameterModulatorValue(it->audioObj, 3, &val);
        if (err != 0) {
            LogWarning__5CGameFPCce(_g_Game, lbl_80261F40, err);
            val = 0.0f;
        }
    }
    return val;
}
}

extern "C" {
// 0x80081C00 (128 bytes): SetHotPoint__7CSoundsFRC10CSoundInfoi
int SetHotPoint__7CSoundsFRC10CSoundInfoi(CSoundsData* self, const CSoundDef* def, short val) {
    int ret = 0;
    CSoundEntry* it = FindByDefEnd(self, def);
    if (it != self->sounds.end())
        ret = SetHotPoint__7CSoundsFPQ27CSounds10CSoundListi(self, it, val);
    return ret;
}
}

extern "C" {
// 0x80081C80 (128 bytes): SetHotPoint__7CSoundsFii
int SetHotPoint__7CSoundsFii(CSoundsData* self, int slot, short val) {
    int ret = 0;
    CSoundEntry* it = FindBySlotEnd(self, slot);
    if (it != self->sounds.end())
        ret = SetHotPoint__7CSoundsFPQ27CSounds10CSoundListi(self, it, val);
    return ret;
}
}

extern "C" {
// 0x80081D00 (28 bytes): SetHotPoint__7CSoundsFPQ27CSounds10CSoundListi
int SetHotPoint__7CSoundsFPQ27CSounds10CSoundListi(CSoundsData* self, CSoundEntry* it, short val) {
    int ret = 0;
    if (it != self->sounds.m_end) {
        it->unk0C = val;
        ret = 1;
    }
    return ret;
}
}

extern "C" {
// 0x80081D1C (148 bytes): SetOffset__7CSoundsFPUiRC7vector3
int SetOffset__7CSoundsFPUiRC7vector3(CSoundsData* self, int handle, const Vec3* off) {
    int ret = 0;
    if (_g_Game->soundMgr->enabled == 0)
        return 0;
    CSoundEntry* it = FindByHandleEnd(self, handle);
    if (it != self->sounds.end())
        ret = CSounds_SetOffset(self, it, off);
    return ret;
}
}

extern "C" {
// 0x80081DB0 (152 bytes): SetOffset__7CSoundsFRC10CSoundInfoRC7vector3
int SetOffset__7CSoundsFRC10CSoundInfoRC7vector3(CSoundsData* self, const CSoundDef* def, const Vec3* off) {
    int ret = 0;
    if (_g_Game->soundMgr->enabled == 0)
        return 0;
    CSoundEntry* it = FindByDefEnd(self, def);
    if (it != self->sounds.end())
        ret = CSounds_SetOffset(self, it, off);
    return ret;
}
}

extern "C" {
// 0x80081E48 (128 bytes): SetOffset__7CSoundsFiRC7vector3
int SetOffset__7CSoundsFiRC7vector3(CSoundsData* self, int slot, const Vec3* off) {
    int ret = 0;
    CSoundEntry* it = FindBySlotEnd(self, slot);
    if (it != self->sounds.end())
        ret = CSounds_SetOffset(self, it, off);
    return ret;
}
}

// 0x80081EC8 (168 bytes): CSounds::SetOffset
extern "C" {
int CSounds_SetOffset(CSoundsData* self, CSoundEntry* it, const Vec3* off) {
    int ret = 0;
    if (it != self->sounds.m_end) {
        AAA_Source3DInfo info;
        it->offset = *off;
        AAA_Get3DParameterModulatorValue(it->audioObj, 0, &info);
        info.x += off->x;
        info.y += off->y;
        info.z += off->z;
        AAA_Set3DParameterModulatorValue(it->audioObj, 0, &info);
        ret = 1;
    }
    return ret;
}
}

extern "C" {
// 0x80081F70 (124 bytes): SetPosition__7CSoundsFPUiRC7vector3
int SetPosition__7CSoundsFPUiRC7vector3(CSoundsData* self, int handle, const Vec3* pos) {
    int ret = 0;
    CSoundEntry* it = FindByHandleEnd(self, handle);
    if (it != self->sounds.end())
        ret = CSounds_SetPosition(self, it, pos);
    return ret;
}
}

extern "C" {
// 0x80081FEC (152 bytes): SetPosition__7CSoundsFRC10CSoundInfoRC7vector3
int SetPosition__7CSoundsFRC10CSoundInfoRC7vector3(CSoundsData* self, const CSoundDef* def, const Vec3* pos) {
    int ret = 0;
    if (_g_Game->soundMgr->enabled == 0)
        return 0;
    CSoundEntry* it = FindByDefEnd(self, def);
    if (it != self->sounds.end())
        ret = CSounds_SetPosition(self, it, pos);
    return ret;
}
}

extern "C" {
// 0x80082084 (152 bytes): SetPosition__7CSoundsFiRC7vector3
int SetPosition__7CSoundsFiRC7vector3(CSoundsData* self, int slot, const Vec3* pos) {
    int ret = 0;
    if (_g_Game->soundMgr->enabled == 0)
        return 0;
    CSoundEntry* it = FindBySlotEnd(self, slot);
    if (it != self->sounds.end())
        ret = CSounds_SetPosition(self, it, pos);
    return ret;
}
}

// 0x8008211C (116 bytes): CSounds::SetPosition
extern "C" {
int CSounds_SetPosition(CSoundsData* self, CSoundEntry* it, const Vec3* pos) {
    int ret = 0;
    if (it != self->sounds.m_end) {
        AAA_Source3DInfo info;
        SetPosition__10CSoundInfoFRC7vector3(&it->unk18, pos);
        info.x = pos->x;
        info.y = pos->y;
        info.z = pos->z;
        AAA_Set3DParameterModulatorValue(it->audioObj, 0, &info);
        ret = 1;
    }
    return ret;
}
}

extern "C" {
// 0x80082190 (152 bytes): SetSoundDistance__7CSoundsFRC10CSoundInfoii
int SetSoundDistance__7CSoundsFRC10CSoundInfoii(CSoundsData* self, const CSoundDef* def, short dist, unsigned char flag) {
    int ret = 0;
    if (_g_Game->soundMgr->enabled == 0)
        return 0;
    CSoundEntry* it = FindByDefEnd(self, def);
    if (it != self->sounds.end())
        ret = SetSoundDistance__7CSoundsFPQ27CSounds10CSoundListii(self, it, dist, flag);
    return ret;
}
}

extern "C" {
// 0x80082228 (128 bytes): SetSoundDistance__7CSoundsFiii
int SetSoundDistance__7CSoundsFiii(CSoundsData* self, int slot, short dist, unsigned char flag) {
    int ret = 0;
    CSoundEntry* it = FindBySlotEnd(self, slot);
    if (it != self->sounds.end())
        ret = SetSoundDistance__7CSoundsFPQ27CSounds10CSoundListii(self, it, dist, flag);
    return ret;
}
}

extern "C" {
// 0x800822A8 (32 bytes): SetSoundDistance__7CSoundsFPQ27CSounds10CSoundListii
int SetSoundDistance__7CSoundsFPQ27CSounds10CSoundListii(CSoundsData* self, CSoundEntry* it, short dist, unsigned char flag) {
    int ret = 0;
    if (it != self->sounds.m_end) {
        it->dist = dist;
        it->flag12 = flag;
        ret = 1;
    }
    return ret;
}
}

extern "C" {
// No code of the game reads these
extern "C" {
extern const float lbl_802620F4 = 0.0f;
}

// 0x800822C8 (152 bytes): fn_800822C8
void fn_800822C8(CSoundsData* self, CSoundEntry* it) {
    int status[4];
    AAA_GetAudioObjectStatus(it->audioObj, status);
    if (status[1] & 2) {
        StopAndEraseEntry(self, it, -1.0f);
    } else {
        it->state = 2;
    }
}
}

extern "C" {
// 0x80082360 (72 bytes): SetCategoryValue__7CSoundsFQ27CSounds14eCategoryIndexRC13AAA_PARM_NAMEf
void SetCategoryValue__7CSoundsFQ27CSounds14eCategoryIndexRC13AAA_PARM_NAMEf(CSoundsData* self, int arg1, const int* arg2) {
    if (fn_8013B5DC(arg1, *arg2) != 0)
        LogWarning__5CGameFPCce(_g_Game, lbl_80262090);
}
}

extern "C" {
// 0x800823A8 (104 bytes): GetListenerPosition__7CSoundsFv
Vec3 GetListenerPosition__7CSoundsFv(CSoundsData* self) {
    Vec3 pos;
    AAA_ListenerInfo info;
    AAA_Get3dListenerValue(&info);
    pos.Set(info.x, info.y, info.z);
    return pos;
}
}

extern "C" {
// 0x80082410 (24 bytes): IsSoundSuppressed__7CSoundsFv
int IsSoundSuppressed__7CSoundsFv(CSoundsData* self) {
    int ret = 0;
    if (self->suppress != 0)
        ret = 1;
    return ret;
}
}

// 0x80082428 (12 bytes): CSounds::UnSuppressSound
void CSounds::UnSuppressSound() {
    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x14) = 0;
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const float lbl_802620FC = 0.0f;
extern const char lbl_80262100[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026212C[] = "OS HALTED in DebugHalt()\n";
}
