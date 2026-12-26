#ifndef FOLLOW_CAMERA_PARAMETERS_HPP
#define FOLLOW_CAMERA_PARAMETERS_HPP

// Distances of a camera that follows an actor
class CFollowCameraParameters {
public:
    CFollowCameraParameters() {
        m_radius1 = 3.2f;
        m_radius2 = 4.0f;
        m_radius3 = 4.0f;
        m_radius4 = 6.0f;
        m_value16 = 0.5f;
        m_value28 = 0.003f;
        m_distanceBelow = 0.0f;
        m_distanceAbove = 2.0f;
        m_value32 = 0.0f;
        m_value36 = 4.0f;
        m_value40 = 0.05f;
        m_value44 = -2.0f;
        m_value48 = -3.0f;
        m_value52 = 0.8f;
    }
    ~CFollowCameraParameters() {}

    float m_radius1;       // 0
    float m_radius2;       // 4
    float m_radius3;       // 8
    float m_radius4;       // 12
    float m_value16;       // 16
    float m_distanceBelow; // 20
    float m_distanceAbove; // 24
    float m_value28;       // 28
    float m_value32;       // 32
    float m_value36;       // 36
    float m_value40;       // 40
    float m_value44;       // 44
    float m_value48;       // 48
    float m_value52;       // 52
};

extern CFollowCameraParameters FreeFollowCamBehParameters; // the default distances

#endif
