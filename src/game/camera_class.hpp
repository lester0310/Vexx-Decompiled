#ifndef GAME_CAMERA_CLASS_HPP
#define GAME_CAMERA_CLASS_HPP
// CCamera: an actor with a view
// Class and function names are from the PS2 build; the virtual functions stand in the order of the method table. INFERRED: the names of the
// fields; a member called unknownN (N is its byte offset) has no evidence for a name yet.
// Camera.cpp writes the method table.
#pragma interface
#include "game/actor.hpp"

// The view of a camera. The files have their own forms of the class view.
struct CCameraView {
    float words[110];

    CCameraView() __asm__("__ct__4viewFv");
    ~CCameraView();  // __dt__4viewFv
    void SetViewport(int left, int top, int right, int bottom) __asm__("SetViewport__4viewiiii");
    void GetViewport(int& left, int& top, int& right, int& bottom) const __asm__("GetViewport__C4viewRiN31");
    void SetZLimits(float nearZ, float farZ) __asm__("SetZLimits__4viewff");
    void Activate() const __asm__("ENG_SetActiveView__FRC4view");
};

class CCamera : public CActor {
public:
    CCameraView m_view;                 // 616: a view
    vector3 m_shake;                    // 1056
    float m_farDistance;                // 1068
    int m_renderKind;                   // 1072: 1 through a portal, 2 mirror, 3 snapshot
    vector3 m_portalPosition;           // 1076: where the view is when it goes through a portal
    vector3 m_forward;                  // 1088
    int unknown1100;
    matrix4 m_viewToWorld;              // 1104
    matrix4 m_worldToView;              // 1168

    static dynamic_cast_info_type m_dynamic_cast_info;

    CCamera();
    CCamera(const char* name, const char* className, const char* geometryFileName);
    virtual const dynamic_cast_info_type* dynamic_cast_info() const;                    // 1
    virtual void Update(float time);                                                    // 2
    virtual ~CCamera();                                                                 // 91
    virtual void RecomputeMatrices(const matrix4* parent) const;                        // 97
    void Initialize();
    void SetLookAtPoint(const vector3& point);
    void SetLookAtPoint(const vector3& position, const vector3& point);
    void AddCameraShake(float x, float y);
    void GetViewToWorldMatrix(matrix4& matrix) const;
    virtual void HandleLevelPreRender();                                                // 98
    virtual void HandleLevelPostRender();                                               // 99
    virtual void ActorCrossedPortal(CActor* actor, CPortal* portal, CActor* target);    // 100

    // The view, with a current matrix
    CCameraView* View();
};

// Small functions that are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "camera_class_inlines"
inline CCameraView* CCamera::View() {
    if (m_oldParts) {
        RecomputeMatrices(m_parent ? m_parent->Refresh() : 0);
        m_oldParts = 0;
    }
    return &m_view;
}
#pragma interface

#endif
