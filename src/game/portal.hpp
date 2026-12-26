#ifndef GAME_PORTAL_HPP
#define GAME_PORTAL_HPP
// CPortal and CPortalManagerHelper. Only portal_types.hpp includes this file; it has the types that the two classes use.

// The original linker removed the separate copy of ActorIsNear, but kept its constant 0 (0x8026924C). With MATCHING_BUILD our copy goes
// into .stripped, and symfix.py removes it. A port leaves MATCHING_BUILD undefined and keeps the function.
#ifdef MATCHING_BUILD
#define STRIPPED_BY_LINKER __attribute__((section(".stripped")))
#else
#define STRIPPED_BY_LINKER
#endif

#pragma interface  // Portal.cpp writes the two method tables

class CPortalManagerHelper {
public:
    CPortalManagerHelper(CPortalManager* manager, CLevel* level);
    void operator delete(void* memory);

    int word0;
    CLevel* level;                                              // 4
    Vector<CPortal*>* portals;                                  // 8
    CPortalManager* manager;                                    // 12

    virtual ~CPortalManagerHelper();                            // 1
    virtual int PreRender(CCamera& camera);
    virtual int PreRenderEnd(CCamera& camera);                  // 3
    virtual int Render(CCamera& camera);                        // 4
    virtual int PostPostRender(CCamera& camera);                // 5
    virtual CPortal* CreatePortalActor(const char* type, const char* name, const char* values);   // 6
};

class CPortal : public CActor {
public:
    virtual const dynamic_cast_info_type* dynamic_cast_info() const;        // 1
    virtual void Update(float time);                                        // 2
    virtual void HandleFingeredActor(CActor* other);                        // 15
    virtual int ParseProperty(::CTextFileParser& parser);                   // 46
    virtual void Setup();                                                   // 49
    virtual void TurnOff();                                                 // 67
    virtual void V98(matrix4* matrix, unsigned char pass);                  // 98
    virtual void PreProcess(matrix4* matrix, unsigned char pass);           // 99
    virtual void V100(CCamera& camera, unsigned char pass);                 // 100
    virtual void Render(CCamera& camera, unsigned char pass);               // 101
    virtual void PostProcess(unsigned char pass);               // 102
    virtual void V103(unsigned char pass);                      // 103
    virtual void Render(CCamera& camera);                       // 104
    virtual void RigForCrossPortalActors();                     // 105
    virtual void UnRigForCrossPortalActors();                   // 106

    CPortal(const char* type, const char* name, const char* values, CPortalManager* manager);
    virtual ~CPortal();

    int Status;                                                 // 616
    int Mirror;                                                 // 620
    int Snapshot;                                               // 624
    float float628;
    Vector<ActorPtr> targets;                                   // 632
    CSnapshotEffect* snapshot;                                  // 648
    CSnapshotTexture* snapshotTexture;                          // 652
    int word656;
    float XFOV, YFOV;                                           // 660
    CPortalManager* manager;                                    // 668
    int XResolution, YResolution;                               // 672
    float automaticDistance;                                    // 680, property po_t
    float automaticLow, automaticHigh;                          // 684
    String targetName;                                          // 692, property po_n
    String targetLevel;                                         // 696, property po_l
    int automaticFlags;                                         // 700, property po_f
    CAutomaticPortalState automaticState;                       // 704
    CNearbyActors nearbyActors;                                 // 712
    matrix4 through;                                            // 736
    matrix4 throughBack;                                        // 800
    float rotationThroughPortal;                                // 864
    int word868;

    CActor* Target() const;
    STRIPPED_BY_LINKER int ActorIsNear(const CActor* actor, float factor) const;  // INFERRED: the name
    void OpenAutomaticPortal(CActor* actor);
    void CloseAutomaticPortal();
    void CalculateRotationThroughPortal();
    int IsAutomatic() const;   // INFERRED
    // Leaves one target, the given actor.
    void SetTarget(CActor* actor);

    static dynamic_cast_info_type m_dynamic_cast_info;
    static const CProperty m_MemberProperties[];
};

// Only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "portal_inlines"
inline void CPortalManagerHelper::operator delete(void* memory) { CGameClassAllocator::operator delete(memory); }
inline CActor* CPortal::Target() const { return targets.front(); }
inline int CPortal::IsAutomatic() const { return !(automaticFlags & 1); }
inline void CPortal::SetTarget(CActor* actor) {
    clearTargets(&targets);
    addTarget(&targets, ActorPtr());
    targets.back().link(actor);
}
#pragma interface

#endif
