#ifndef GAME_MINI_GAME_CAMERA_HPP
#define GAME_MINI_GAME_CAMERA_HPP
// CMiniGameCameraBehavior: keeps all players of a mini game in view (792 bytes)
// Class and function names are from the PS2 build. INFERRED: the names of the fields.

#include "game/camera.hpp"

// The helper types come first. Their small functions are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "mini_game_camera_lists"

// Where an actor is on the screen: 0 in the middle, 1 at the border
struct ActorToFollowInfo {
    float x, y;
};

// The x_std::list of the actors, and CActorInfoList<CActor, CMiniGameCameraBehavior::ActorToFollowInfo>, which derives from it.
// Their functions are in minigame_camera_list_copies.
class CActorsToFollowList {
public:
    struct Allocator {
        Allocator() {}
    };
    struct iterator {
        void* m_node;
        bool operator!=(const iterator& other) const { return m_node != other.m_node; }
        void operator++() { m_node = *static_cast<void**>(m_node); }
    };

    CActorsToFollowList(const Allocator& allocator = Allocator());
    ~CActorsToFollowList();
    int size() const;
    iterator begin();
    iterator end();
    void clear();

    void operator delete(void* memory) { CGameClassAllocator::operator delete(memory); }

    int words[5];
};
class CActorsToFollow : public CActorsToFollowList {
public:
    ~CActorsToFollow() {}

    void Reduce();                                  // forgets the actors that are gone
    int Has(const CActor* actor);
    void Add(CActor* actor);
    void Erase(const CActor* actor);
    static CActor* Actor(const iterator& it);
    static ActorToFollowInfo& Info(const iterator& it);
};

// MiniGameCameraBehavior.cpp writes the method table.
#pragma interface
class CMiniGameCameraBehavior : public CCameraBehavior {
public:
    // The horizontal direction from the actors to the camera
    enum LineOfSightMode {
        LINE_OF_SIGHT_OF_START = 1,     // the one that the camera had when it was turned on
        LINE_OF_SIGHT_FIXED = 2         // always along -Z
    };

    float m_maxScreenCoord;             // 720: farther out than this the camera moves back
    float m_minScreenCoord;             // 724: nearer than this it moves in
    vector3 m_lineOfSight;              // 728: from the actors to the camera, without the height
    vector3 unknown740;
    int m_lineOfSightMode;              // 752: 0 does not adjust it
    int m_hasLineOfSight;               // 756
    CActorsToFollow m_actors;           // 760
    vector3 m_averagePosition;          // 780

    static dynamic_cast_info_type m_dynamic_cast_info;

    CMiniGameCameraBehavior(const char* name, const char* className, const char* geometryFileName);
    virtual const dynamic_cast_info_type* dynamic_cast_info() const;    // 1
    virtual void Update(float time);                                    // 2
    virtual void Setup();                                               // 49
    virtual void TurnOn();                                              // 65
    virtual ~CMiniGameCameraBehavior();                                 // 91

    void Initialize();
    int AddActorToKeepInView(CActor* actor);
    int RemoveActorToKeepInView(CActor* actor);
    void RemoveAllActorsToKeepInView();
    void AABBAroundActorsToKeepInView(vector3& low, vector3& high);
    void CalculateActorsToKeepInViewAvePosition();
    void UpdateActorsToKeepInViewScreenCoords();
    float MaxActorScreenCoord();
    void UpdateVelocity(float time);
    void CalculateLineOfSight();
    void AdjustLineOfSight();
    void AdjustYCoordinate();
};

extern "C" void SetMass__13CBasicPhysicsFf(CBasicPhysics* self, float mass);

#endif
