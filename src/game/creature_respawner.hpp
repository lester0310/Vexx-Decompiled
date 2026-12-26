#ifndef GAME_CREATURE_RESPAWNER_HPP
#define GAME_CREATURE_RESPAWNER_HPP

// The actors around the creatures: the one that brings a creature back, and an actor that hangs on another one.
// Class names: the symbols of the PS2 build. Fields: the functions of the classes.
#include "game/creature_species.hpp"
#include "game/screen_sprite.hpp"

// An object that owns nothing: several files of actors have one. INFERRED: the name and the type
struct __attribute__((aligned(8))) CEmptyOwner {
    CEmptyOwner() : m_object(0) {}

    void* m_object;
};

// Brings a creature back when the camera does not see its place any more.
class CCreatureRespawner : public CActor {
public:
    CCreatureRespawner(CActor* subject, float delay);
    virtual ~CCreatureRespawner();
    virtual void Update(float time);

    CActor* m_subject;  // 616
    float m_delay;      // 620
};

// Makes creatures now and then.
class CGenerator : public CActor {
public:
    struct CSpawnedSet {
        CSpawnedSet();

        const char* m_className;  // 0: property "g_A1"; an x_std::string
        float m_probability;      // 4: property "g_P1"; 0 for always
        int m_maximumAlive;       // 8: property "g_N1"; 0 for no limit
        int m_maximumMade;        // 12: property "g_M1"; the same
        int m_actors[5];          // 16: a list of ActorRef
        int m_madeCount;          // 36
    };

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    virtual void Update(float time);
    virtual void Setup();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual ~CGenerator();  // the compiler made it; it is in another file
    int Generate();
    void StartCountdown(int hasGenerated);
    vector3 RelativeSpawnPoint() const;  // a random place in the box
    int ActorIsInView__FRC6CActorRC4view(void* view) const;   // is the box in the view?
    void Initialize();
    void ReplaceRecords(CActor* from, CActor* to);  // the second one takes the place of the first in the set

    CSpawnedSet m_set;              // 616
    float m_time;                   // 656: property "g_T"
    float m_timeVariation;          // 660: property "g_TV"
    vector3 m_range;                // 664: properties "g_X", "g_Y", "g_Z"; 0 for the scale, negative for none
    float m_timeLeft;               // 676
    float m_minimumCameraDistance;  // 680: property "g_D"
    float unknown684;               // property "g_SD"
    int m_flags;                    // 688: property "g_F"; 1 only out of the view, 2 only in the view
};

// Waits while a sound of another actor plays. The PS2 build does not have this class.
class CSynchronized : public CActor {
public:
    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    virtual ~CSynchronized();
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int SetMode(int id, int option);
    void Initialize();  // INFERRED: the name

    static const CProperty m_MemberProperties[];

    CLinkedRef m_source;  // 616
    int m_isPlaying;      // 628
};

// Waits while its own sound plays. The PS2 build does not have this class.
class CCinemaDarby : public CActor {
public:
    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    virtual ~CCinemaDarby();
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int SetMode(int id, int option);
    virtual void HandlePlayedSound(const CSoundInfo& sound, int kind, int count, int isEnabled);
    void Initialize();

    static const CProperty m_MemberProperties[];

    int m_isPlaying;  // 616
};

class CAutoAdmin : public CActor {
public:
    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    virtual ~CAutoAdmin();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void HandlePlayedSound(const CSoundInfo& sound, int kind, int count, int isEnabled);
    void Initialize();

    static const CProperty m_MemberProperties[];
};

// Flies in waves to the actor that made it.
class CTracker : public CActor {
public:
    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    virtual ~CTracker();
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    void Initialize();

    float m_angle;  // 616: of the wave
};

class CWings : public CActor {
public:
    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    virtual void Render();
    virtual ~CWings();  // the compiler made it; it is in another file
};

// The picture behind the text of a dialog. It moves in and out.
class CDialogBackground : public CActor {
public:
    enum Phase { kIdle, kRising, kHolding, kFalling };

    CDialogBackground(const char* name, const char* className, const char* geometryFileName);
    virtual ~CDialogBackground();
    virtual const dynamic_cast_info_type* dynamic_cast_info() const;
    virtual void Update(float time);
    static CDialogBackground* DialogBackground(CLevel& level);          // finds it, or makes it
    static CDialogBackground* ExistingDialogBackground(CLevel& level);  // or 0

    void SlideIn();
    void SlideOut();
    virtual void Render();

    float m_startX;           // 616
    float m_startY;           // 620
    float m_endX;             // 624
    float m_endY;             // 628
    float m_riseTime;         // 632
    float m_fallTime;         // 636
    float m_holdTime;         // 640
    float m_elapsed;          // 644
    int m_phase;              // 648
    float m_blend;            // 652
    OwnedPtr<CScreenSprite> m_sprite;  // 656
    int m_isRequested;        // 660
};

class CAttachment : public CActor {
public:
    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    virtual void Render();
    virtual ~CAttachment();  // the compiler made it; it is in another file
};

// The part of a camera that knows what it sees. INFERRED: the names.
struct CameraView { int unknown0[60]; };
class CViewingActor : public CActor {
public:
    CameraView& View() {
        if (m_oldParts) {
            RecomputeMatrices(m_parent ? m_parent->Refresh() : 0);
            m_oldParts = 0;
        }
        return m_view;
    }

    CameraView m_view;  // 616
};

extern "C" {
int SphereInView__4viewFQ24view6systemRC7vector3f(CameraView&, int system, const vector3& center, float radius);
int BBoxInView__4viewFRC7vector3RC7vector3(CameraView&, const vector3& low, const vector3& high);
}

#endif
