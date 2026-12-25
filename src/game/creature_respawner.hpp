#ifndef GAME_CREATURE_RESPAWNER_HPP
#define GAME_CREATURE_RESPAWNER_HPP

// The actors around the creatures: the one that brings a creature back, and an actor that hangs on another one.
// Class names: the symbols of the PS2 build. Fields: the functions of the classes.
#include "game/creature_species.hpp"

// Brings a creature back when the camera does not see its place any more.
class CCreatureRespawner : public CActor {
public:
    CCreatureRespawner(void* subject, float delay);  // a CActor; the type here is the one that the symbol table is paired with
    virtual ~CCreatureRespawner();

    void fn_801E427C(float time);  // slot 2, PS2: Update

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

    CGenerator(const char* name, const char* className, const char* geometryFileName);
    virtual ~CGenerator();
    virtual void Update(float time);
    virtual void Setup();

    int fn_801E4AC4(CTextFileParser& parser);  // slot 46, ParseProperty
    int Generate();
    void StartCountdown(int hasGenerated);
    vector3 fn_801E4518() const;        // a random place in the box
    int fn_801E461C(void* view) const;  // is the box in the view?
    void fn_801E4A8C();                 // INFERRED: Init
    void fn_801E4D70(CCreature* from, CCreature* to);  // the second one takes the place of the first in the set

    CSpawnedSet m_set;              // 616
    float m_time;                   // 656: property "g_T"
    float m_timeVariation;          // 660: property "g_TV"
    vector3 m_range;                // 664: properties "g_X", "g_Y", "g_Z"; 0 for the scale, negative for none
    float m_timeLeft;               // 676
    float m_minimumCameraDistance;  // 680: property "g_D"
    float unknown684;               // property "g_SD"
    int m_flags;                    // 688: property "g_F"; 1 only out of the view, 2 only in the view
};

// Tells a listener how far the player is along a line. INFERRED: the names of the fields
class CPlayerLineMonitor : public CActor {
public:
    CPlayerLineMonitor(const char* name, const char* className, const char* geometryFileName);
    virtual ~CPlayerLineMonitor();
    virtual void Update(float time);
    virtual void HandleTriggeredLinkEvent(unsigned char event, CActor* other);
    virtual void TurnOn();
    virtual void TurnOff();

    void ComputeScale();
    void fn_801E52D8();  // INFERRED: Init

    CActor* m_listener;  // 616
    float m_fraction;    // 620: 0 at the start, 1 at the end
    vector3 m_start;     // 624
    vector3 m_end;       // 636
};

// Tells a listener how near the player is.
class CPlayerProximityMonitor : public CActor {
public:
    CPlayerProximityMonitor(const char* name, const char* className, const char* geometryFileName);
    virtual ~CPlayerProximityMonitor();
    virtual void Update(float time);
    virtual void HandleTriggeredLinkEvent(unsigned char event, CActor* other);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual float Strength() const;
    virtual void TurnOn();
    virtual void TurnOff();

    void ComputeScale();
    void Init();

    CActor* m_listener;       // 616
    float m_minimumRadius;    // 620: property "MinRadius"
    float m_nearness;         // 624: 1 inside the minimum radius, 0 outside the scale
    int m_ignoresHeight;      // 628: property "IgnoreHeightDelta"
    int m_isInverted;         // 632: property "Invert"
};

// Waits while a sound of another actor plays (table lbl_802CF898). INFERRED: the name; the PS2 build has no name for it.
class CSoundFollower : public CActor {
public:
    CSoundFollower(const char* name, const char* className, const char* geometryFileName);
    virtual ~CSoundFollower();

    void fn_801E5C70(float time);              // slot 2, Update
    int fn_801E5C08(CTextFileParser& parser);  // slot 46, ParseProperty
    void fn_801E5BDC();                        // INFERRED: Init

    ActorRef m_source;  // 616
    int m_isPlaying;    // 628
};

// Waits while its own sound plays.
class CTracker : public CActor {
public:
    CTracker(const char* name, const char* className, const char* geometryFileName);
    virtual ~CTracker();
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);

    void Initialize();
    void fn_801E5F44(const CSoundInfo& sound, int kind, int count, int isEnabled);  // slot 83, HandlePlayedSound

    int m_isPlaying;  // 616
};

class CPlayerProxy : public CActor {
public:
    CPlayerProxy(const char* name, const char* className, const char* geometryFileName);
    virtual ~CPlayerProxy();

    void Initialize();
    int fn_801E600C(CTextFileParser& parser);                                       // slot 46, ParseProperty
    void fn_801E6074(const CSoundInfo& sound, int kind, int count, int isEnabled);  // slot 83, HandlePlayedSound
};

// Flies in waves to the actor that made it (table lbl_802CFBB0). INFERRED: the name; the PS2 build has no name for it.
class CWavingProjectile : public CActor {
public:
    CWavingProjectile(const char* name, const char* className, const char* geometryFileName);
    virtual ~CWavingProjectile();

    void fn_801E610C(float time);              // slot 2, Update
    int fn_801E6570(CTextFileParser& parser);  // slot 46, ParseProperty
    void fn_801E6560();                        // INFERRED: Init

    float m_angle;  // 616: of the wave
};

class CWindShip : public CActor {
public:
    CWindShip(const char* name, const char* className, const char* geometryFileName);
    virtual ~CWindShip();
    virtual void Update(float time);
};

class CScreenSprite {
public:
    char unknown0[16];
    int unknown16;
    int unknown20;
    char unknown24[52];
    // 76: table of virtual functions. INFERRED: the names
    virtual ~CScreenSprite();                               // 1
    virtual void unknown2();
    virtual void unknown3();
    virtual void SetTexture(int stage, const char* name);   // 4
    virtual void SetPosition(float x, float y);             // 5
    virtual void SetSize(float width, float height);        // 6
};

// The picture behind the text of a dialog. It moves in and out.
class CDialogBackground : public CActor {
public:
    enum Phase { kIdle, kRising, kHolding, kFalling };

    CDialogBackground(const char* name, const char* className, const char* geometryFileName);
    virtual ~CDialogBackground();

    void fn_801E69A0(float time);  // slot 2, Update
    void fn_801E6B1C();            // slot 5, Render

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
    CScreenSprite* m_sprite;  // 656
    int m_isRequested;        // 660
};

class CWings : public CActor {
public:
    virtual ~CWings();
    virtual void Render();
};

class CAttachment : public CActor {
public:
    virtual ~CAttachment();
    virtual void Render();
};

// The place of one actor on another. INFERRED: the name.
class CPlacedConnection : public CMachineConnection {
public:
    char unknown220[12];
    int m_hotPoint;  // 232
    int m_bone;      // 236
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
