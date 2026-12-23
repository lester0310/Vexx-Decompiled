#ifndef GAME_MATERIALS_LINKS_TYPES_HPP
#define GAME_MATERIALS_LINKS_TYPES_HPP
// Types of the link events: actions that run on an actor when a level link fires.
// The class names come from the PS2 build. The field names follow the property tables in .rodata.

struct CGame;
struct CLevel;
struct CParticle;
struct CBehaviour;
struct CProperty;

struct LinkVector3 {
    float x;
    float y;
    float z;

    void Set(float value) { x = y = z = value; }
    void Zero() { x = y = z = 0.0f; }
    void ZeroRotation() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
};

// Entry of a compiler-generated virtual table: the adjustment of `this`, and the function.
template <class Function> struct VirtualEntry {
    short adjustment;
    short unused;
    Function call;
};

// x_std::string: a pointer to the characters. Empty texts share m_EmptyData.
extern "C" {
extern char* m_EmptyData__Q25x_std6string;
void Delete__Q25x_std6stringFv(void* string);
}
struct LinkString {
    char* data;

    LinkString() {}
    LinkString(const LinkString& other) __asm__("__ct__Q25x_std6stringFRCQ25x_std6string");
    int Length() const { return reinterpret_cast<const int*>(data)[-2]; }
    void Construct() { data = m_EmptyData__Q25x_std6string; }
    void Destroy() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete__Q25x_std6stringFv(this);
    }
};

struct CHistoryItem {
    int fields[2];
};

struct CTextId {
    int text;                            // 0x00
    short group;                         // 0x04
};

struct CActor {
    char unknown00[0x34];
    unsigned int flags;                  // 0x34
    char unknown38[8];
    unsigned int settings;               // 0x40
    char unknown44[4];
    LinkVector3 position;                // 0x48
    char unknown54[4];
    CLevel* level;                       // 0x58
    char unknown5C[0x18];
    const char* name;                    // 0x74
    char unknown78[0xCC];
    struct ModeInfo {
        char unknown00[0x24];
        int locked;                      // 0x24
    }* mode;                             // 0x144
    char unknown148[0xC0];
    char* link;                          // 0x208
    char unknown20C[0x54];
    char* virtualTable;                  // 0x260
};

struct CParticle {
    char unknown00[0x10];
    LinkVector3 position;                // 0x10

    LinkVector3 Position() const { return position; }
};

struct CTextFileParser {
    char* virtualTable;
};

struct CLinkEvent {
    char unknown00[0x28];
    const void* virtualTable;            // 0x28
};

struct CLinkEventToChangeMode : CLinkEvent {
    int specialTarget;                   // 0x2C
    LinkString oldMode;                  // 0x30
    LinkString newMode;                  // 0x34
    int useParameter;                    // 0x38
    LinkString defaultMode;              // 0x3C
};

struct CLinkEventToTriggerName : CLinkEvent {
    LinkString name;                     // 0x2C
};

struct CLinkEventToSetShadowParameters : CLinkEvent {
    int action;                          // 0x2C
    float upperLimit;                    // 0x30
    float lowerLimit;                    // 0x34
};

struct CLinkEventToDisplayMessage : CLinkEvent {
    LinkString text;                     // 0x2C
    float time;                          // 0x30
    float scale;                         // 0x34
    int font;                            // 0x38
    float screenX;                       // 0x3C
    float screenY;                       // 0x40
    int horizontal;                      // 0x44
    int vertical;                        // 0x48

    void Apply(CParticle* particle) const;
};

struct CLinkEventToChangeMesh : CLinkEvent {
    LinkString fileName;                 // 0x2C
};

struct CLinkEventToChangeCounter : CLinkEvent {
    int action;                          // 0x2C
    int counter;                         // 0x30
    int value;                           // 0x34
};

struct CLinkEventToChangeTimeOfDay : CLinkEvent {
    int action;                          // 0x2C
    int day;                             // 0x30
    int hour;                            // 0x34
    int minute;                          // 0x38
    float second;                        // 0x3C
};

struct CLinkEventToMerge : CLinkEvent {
    int type;                            // 0x2C
};

struct CMachinePartFormula {
    char unknown00[4];
};

struct CLinkEventToConnectChannels : CLinkEvent {
    CMachinePartFormula formula;         // 0x2C
};

struct CLinkEventToDisconnectChannels : CLinkEvent {
    int count;                           // 0x2C
    int channel;                         // 0x30
};

struct CLinkEventToAttach : CLinkEvent {
    int type;                            // 0x2C
    LinkString sourceHotPoint;           // 0x30
    LinkString targetHotPoint;           // 0x34
    int option;                          // 0x38
    int action;                          // 0x3C
};

struct CLinkEventToChangeChannel : CLinkEvent {
    char channel[0x2C];                  // 0x2C
    float value;                         // 0x58
    int mode;                            // 0x5C
};

struct CLinkEventToSpawnActor : CLinkEvent {
    int positionKind;                    // 0x2C
    LinkVector3 offset;                  // 0x30
    int rotationKind;                    // 0x3C
    LinkVector3 rotation;                // 0x40
    int velocityKind;                    // 0x4C
    LinkVector3 velocity;                // 0x50
    LinkString name;                     // 0x5C
    LinkString actor;                    // 0x60
    int option;                          // 0x64
};

struct CLinkEventToSpawnParticle : CLinkEvent {
};

struct CLinkEventToBounceParticle : CLinkEvent {
    float normalMultiplier;              // 0x2C
    float tangentMultiplier;             // 0x30
};

struct CLinkEventToShakeScreen : CLinkEvent {
    float time;                          // 0x2C
    float inTime;                        // 0x30
    float outTime;                       // 0x34
    unsigned int shakeType;              // 0x38
    unsigned int shakeDirections;        // 0x3C
    float magnitude;                     // 0x40
    float radius;                        // 0x44
    float edgeMagnitude;                 // 0x48
    unsigned int affect;                 // 0x4C
    float frequency;                     // 0x50
};

struct CLinkEventToRumble : CLinkEvent {
    float time;                          // 0x2C
    float intensity;                     // 0x30
    float radius;                        // 0x34
    float edgeMultiplier;                // 0x38
    int who;                             // 0x3C
};

struct CLinkEventToActivateRumbles : CLinkEvent {
    int action;                          // 0x2C
};

struct CLinkEventToDamage : CLinkEvent {
    float damage;                        // 0x2C
    unsigned int types;                  // 0x30
    float radius;                        // 0x34
    float edgeDamage;                    // 0x38
    int who;                             // 0x3C
    int kind;                            // 0x40
    LinkString hotPointName;             // 0x44
};

struct CLinkEventToFlashScreen : CLinkEvent {
    float time;                          // 0x2C
    float fadeInTime;                    // 0x30
    float fadeOutTime;                   // 0x34
    float red;                           // 0x38
    float green;                         // 0x3C
    float blue;                          // 0x40
    float alpha;                         // 0x44
    float radius;                        // 0x48
    unsigned int affect;                 // 0x4C
};

struct CLinkEventToForceImpulse : CLinkEvent {
    LinkVector3 force;                   // 0x2C
    unsigned int types;                  // 0x38
    float radius;                        // 0x3C
    int kind;                            // 0x40
    float centerScale;                   // 0x44
    float edgeScale;                     // 0x48
    int verticalDirection;               // 0x4C
    int nudgeKind;                       // 0x50
    float nudgePower;                    // 0x54

    void Apply(CActor* sender, CActor* source, CActor* target) const;
};

struct CLinkEventToSetHotPoint : CLinkEvent {
    int state;                           // 0x2C
    LinkString name;                     // 0x30
};

struct CLinkEventToChangeTexture : CLinkEvent {
};

struct CLinkEventToChangeHistoryItem : CLinkEvent {
    int function;                        // 0x2C
    CHistoryItem item;                   // 0x30
    int value;                           // 0x38
    unsigned char option;                // 0x3C
};

struct CCopyHistoryLinkEvent : CLinkEvent {
    CHistoryItem source;                 // 0x2C
    int secondSource;                    // 0x34
    CHistoryItem target;                 // 0x38
};

struct CLinkEventToGotoAnimationFrame : CLinkEvent {
    float time;                          // 0x2C
};

struct CPerformanceGroupLinkEvent : CLinkEvent {
    LinkString name;                     // 0x2C
    int action;                          // 0x30
};

struct CLinkEventToFinger : CLinkEvent {
    int kind;                            // 0x2C
    int option;                          // 0x30
    LinkString name;                     // 0x34
    LinkString level;                    // 0x38
};

struct CLinkEventToNotify : CLinkEvent {
    int kind;                            // 0x2C
    float value;                         // 0x30
    LinkString message;                  // 0x34
};

struct CLinkEventToChangePath : CLinkEvent {
    int action;                          // 0x2C
    int node;                            // 0x30
    LinkString newPath;                  // 0x34
};

struct CLinkEventToChangeCamera : CLinkEvent {
    int action;                          // 0x2C
};

struct CPortalLinkEvent : CLinkEvent {
    int action;                          // 0x2C
};

struct CLinkEventToChangeLevel : CLinkEvent {
    int action;                          // 0x2C
    LinkString levelName;                // 0x30
    LinkString entryName;                // 0x34
    int option;                          // 0x38
    int type;                            // 0x3C
    int success;                         // 0x40
};

struct CActorGroupLinkEvent : CLinkEvent {
    int action;                          // 0x2C
    LinkString group;                    // 0x30
};

struct CTimeWarpLinkEvent : CLinkEvent {
    float duration;                      // 0x2C
    float change;                        // 0x30
    float offset;                        // 0x34
};

struct CLinkEventToChangeController : CLinkEvent {
    int targetAction;                    // 0x2C
    int playerAction;                    // 0x30
    int controller;                      // 0x34
};

struct CFocusLinkEvent : CLinkEvent {
    int action;                          // 0x2C
    int option;                          // 0x30
    float time;                          // 0x34
    int controller;                      // 0x38
};

struct CLinkEventToMove : CLinkEvent {
    char move[0x2C];                     // 0x2C
    LinkString hotPoint;                 // 0x58
};

struct CVelocityLinkEvent : CLinkEvent {
    int action;                          // 0x2C
    int to;                              // 0x30
    int parameter;                       // 0x34
    float time;                          // 0x38
    float speed;                         // 0x3C
    int ok;                              // 0x40
    LinkVector3 velocity;                // 0x44
    int option;                          // 0x50
};

struct CTurnInfo {
    char unknown00[0xC];
    float time;                          // 0x0C
};

struct CLinkEventToTurn : CLinkEvent {
    CTurnInfo turn;                      // 0x2C
};

struct CPublicSettingsLinkEvent : CLinkEvent {
    unsigned int on;                     // 0x2C
    unsigned int off;                    // 0x30

    void Apply(CActor* sender, CActor* source, CActor* target) const;
};

struct CMaterialLinkEvent : CLinkEvent {
    LinkString materialName;             // 0x2C
    unsigned int actions;                // 0x30
    float alpha;                         // 0x34
    int frame;                           // 0x38
};

struct CLinkEventToChangeFog : CLinkEvent {
    int action;                          // 0x2C
    char fog[4];                         // 0x30
};

struct CLinkEventToProcessSound : CLinkEvent {
    int channel;                         // 0x2C
    float volume;                        // 0x30
    int function;                        // 0x34
};

struct CLinkEventToChangeSoundProperties : CLinkEvent {
    int soundId;                         // 0x2C
    int variable;                        // 0x30
    int value;                           // 0x34
};

struct CLinkEventToChangeKeySequence : CLinkEvent {
    int action;                          // 0x2C
    LinkString sequence;                 // 0x30
};

struct CLinkEventRegisterToSpringManager : CLinkEvent {
    int springId;                        // 0x2C
    float mass;                          // 0x30
    float damping;                       // 0x34
};

struct CVideoStreamLinkEvent : CLinkEvent {
    int action;                          // 0x2C
    LinkString videoName;                // 0x30
    float volume;                        // 0x34
    int function;                        // 0x38
};

struct CCalculatorLinkEvent : CLinkEvent {
    LinkString expression;               // 0x2C
    int unknown30;                       // 0x30
    int unknown34;                       // 0x34
    CHistoryItem item;                   // 0x38
    int unknown40;                       // 0x40
    int unknown44;                       // 0x44
};

struct CMemoryUnitLinkEvent : CLinkEvent {
    int unit;                            // 0x2C
    int action;                          // 0x30
    int value;                           // 0x34
    CHistoryItem item;                   // 0x38
    LinkString fileName;                 // 0x40

    void SetActions(int action, const char* fileName);
};

struct CTextSubstitution {
    int kind;                            // 0x00
    LinkString from;                     // 0x04
    LinkString to;                       // 0x08
    int value;                           // 0x0C

    CTextSubstitution() {}
    CTextSubstitution(const CTextSubstitution& other)
        : kind(other.kind), from(other.from), to(other.to), value(other.value) {}
};

struct CWidget {
    void AddTextSubstitution(CTextSubstitution* substitution);
};

struct CWidgetSubstitutionLinkEvent : CLinkEvent {
    unsigned int actions;                // 0x2C
    CTextSubstitution substitution;      // 0x30

    void Apply(CActor* sender, CActor* source, CActor* target) const;
};

struct CLinkEventLightningStrike : CLinkEvent {
    LinkString shapeName;                // 0x2C
    LinkString texturePath;              // 0x30
    LinkString particleName;             // 0x34
    float swayScale;                     // 0x38
    float swayVariance;                  // 0x3C
    float segmentLength;                 // 0x40
    float segmentLengthVariance;         // 0x44
    int maximumBranchFactor;             // 0x48
    int lifeTime;                        // 0x4C
    int minimumSegmentsPerBolt;          // 0x50
    int maximumSegmentsPerBolt;          // 0x54
    int minimumSubBoltSegments;          // 0x58
    int maximumSubBoltSegments;          // 0x5C
    int singleBolt;                      // 0x60
    int turnOn;                          // 0x64
};

struct LanguageInfo {
    int type;
    const char* name;
};

struct CLanguageLinkEvent : CLinkEvent {
    unsigned int actions;                // 0x2C
    int language;                        // 0x30

    void Apply(CActor* sender, CActor* source, CActor* target) const;
};

struct CInstanceValueLinkEvent : CLinkEvent {
    int action;                          // 0x2C
    int value;                           // 0x30
};

struct CLinkEventToSetSoundMode : CLinkEvent {
    int mode;                            // 0x2C
    int function;                        // 0x30
    int headphonesActive;                // 0x34
};

struct MorphExpression {
    int target;                          // 0x00
    int source;                          // 0x04
    float weights[4];                    // 0x08

    void Clear() {
        target = -1;
        source = 0;
        weights[0] = 0.0f;
        weights[1] = 0.0f;
        weights[2] = 0.0f;
        weights[3] = 0.0f;
    }
};

struct CLinkEventMorphExpression : CLinkEvent {
    int action;                          // 0x2C
    LinkString name;                     // 0x30
    MorphExpression expression;          // 0x34
};

struct CTextGroup {
    void Unload();
};

struct CTextLinkEvent : CLinkEvent {
    unsigned int actions;                // 0x2C
    CTextId text;                        // 0x30
};

// GameCube only: the PS2 build has no class with this one property.
struct CFollowingParticlesLinkEvent : CLinkEvent {
    int action;                          // 0x2C
};

struct CGame {
    char unknown00[0xA4];
    void* fonts;                         // 0xA4
    char unknownA8[0x1C];
    void* textGroups;                    // 0xC4
    char unknownC8[4];
    struct MemoryUnitState {
        char unknown00[0x104];
        int pending;                     // 0x104
        CLinkEvent** current;            // 0x108
    }* memoryUnit;                       // 0xCC

    void SetLanguage(int language);
};

struct CLevel {
    char unknown00[0x1A8];
    float* instanceValues;               // 0x1A8
    char unknown1AC[8];
    void* collision;                     // 0x1B4
};

struct CMaterialManager {
    char unknown00[4];
    struct ShadowState {
        char unknown00[0x42C];
        float upperLimit;                // 0x42C
        float lowerLimit;                // 0x430

        void ResetLimits() {
            upperLimit = 100000000.0f;
            lowerLimit = -100000000.0f;
        }
    }* shadows;                          // 0x04
};

#endif
