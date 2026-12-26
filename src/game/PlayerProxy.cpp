// Vexx (GJXP51) - CPlayerProxy: an actor that plays the animations of the player, for scenes
// Range: 0x8019A1C0 - 0x8019A480 (704 bytes, 10 functions). The file name is from the PS2 build.
// Owns .rodata 0x8027D340-0x8027D3D8. Class and function names are from the PS2 build.
#include "game/actor.hpp"
#include "game/level.hpp"

class CPlayerObject {
public:
    static const CActorModeInfo* PrivateModeTable();
};

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8027D340[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8027D36C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8027D388[] = "Filename not saved in release builds.";
// String of the inline functions that wait for a resource, not used in this build
extern const char lbl_8027D3B0[] = "Blocking on an async load for CRC=%x.\n";

void* __nw__FUi(unsigned int size);
const CAnimationVariation* fn_800D00AC(const CActor* actor, int mode);  // the animation of a mode
void SetAnimation__6CActorFRC19CAnimationVariationQ25CMesh10eBlendTypefii(CActor*, const CAnimationVariation&, CMesh::eBlendType, float duration, int, int);
}

class CPlayerProxy : public CActor {
public:
    CPlayerProxy(const char* name, const char* className, const char* geometryFileName);
    virtual void Update(float time);
    virtual void Setup();
    virtual void Begin();
    virtual const CActorModeInfo* ModeTable() const;
    virtual int PlayAnyModeAnimation();
    virtual ~CPlayerProxy();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
};

static inline int ModeOf(const CActor* actor) { return actor->m_mode.IsNull() ? 0 : actor->m_mode->m_current; }
static inline int PreviousModeOf(const CActor* actor) { return actor->m_mode.IsNull() ? 0 : actor->m_mode->m_previous; }

// 0x8019A1C0 (224 bytes): plays the animation that the player has for the mode of this actor
int CPlayerProxy::PlayAnyModeAnimation() {
    int isPlayed = 0;
    CActor* player = m_level->Player(0);
    if (player != 0) {
        const CAnimationVariation* animation = fn_800D00AC(player, ModeOf(this));
        if (animation != 0) {
            CMesh::eBlendType blend;
            float duration;
            int first, second;
            player->GetAnimationTransitionInfo(PreviousModeOf(this), ModeOf(this), blend, duration, first, second);
            SetAnimation__6CActorFRC19CAnimationVariationQ25CMesh10eBlendTypefii(this, *animation, blend, duration, first, second);
            isPlayed = 1;
        }
    }
    return isPlayed;
}

// An object with a constructor that many files have. INFERRED: everything but the 0 in its second word.
struct StaticObject {
    StaticObject() : m_value(0) {}

    int unknown0;
    int m_value;
};
static StaticObject staticObject;  // its constructor call is 0x8019A2A0, and 0x8019A454 at the end of the file

// 0x8019A2C8 - 0x8019A454: small functions. Retail has them behind the static initializer, as inline functions.
inline CActor* CPlayerProxy::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CPlayerProxy(name, className, geometryFileName);
}

inline CPlayerProxy::CPlayerProxy(const char* name, const char* className, const char* geometryFileName) : CActor(name, className, geometryFileName) {
    AddPublicSetting(static_cast<PublicSettingType>(0x20000));
}

inline CPlayerProxy::~CPlayerProxy() {}

inline void CPlayerProxy::Setup() {
    CActor* player = m_level->Player(0);
    CActor::Setup();
    if (player != 0) m_kinds &= ~kCanPickUp;
    SetModeIsManaged(0);
    SetModeUpdated(0);
}

inline void CPlayerProxy::Begin() { CActor::Begin(); }

inline const CActorModeInfo* CPlayerProxy::ModeTable() const { return CPlayerObject::PrivateModeTable(); }

inline void CPlayerProxy::Update(float time) { CActor::Update(time); }
