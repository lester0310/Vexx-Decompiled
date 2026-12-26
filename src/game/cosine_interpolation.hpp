#ifndef COSINE_INTERPOLATION_HPP
#define COSINE_INTERPOLATION_HPP

// Goes from one value to another along a cosine curve.
class CCosineInterpolation {
public:
    float Update(float dt);
    int Setup(float from, float to, float duration);
    bool IsOver() const { return m_time >= m_duration; }
    bool EndsAtZero() const { return m_to == 0.0f; }
    void Reset() {
        m_value = 0.0f;
        m_from = 0.0f;
        m_to = 0.0f;
        m_duration = 0.0f;
        m_time = 0.0f;
    }
    CCosineInterpolation() { Reset(); }

    float m_value;    // 0
    float m_from;     // 4
    float m_to;       // 8
    float m_duration; // 12
    float m_time;     // 16
};

#endif
