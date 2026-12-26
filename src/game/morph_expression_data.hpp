#ifndef GAME_MORPH_EXPRESSION_DATA_HPP
#define GAME_MORPH_EXPRESSION_DATA_HPP

// How a face changes. INFERRED: the names of the members
class CMorphExpressionData {
public:
    void Clear() {
        m_morph = -1;
        m_mode = 0;
        m_strength = 0.0f;
        m_times[0] = 0.0f;
        m_times[1] = 0.0f;
        m_times[2] = 0.0f;
    }

    int m_morph;         // 0
    int m_mode;          // 4
    float m_strength;    // 8
    float m_times[3];    // 12: in frames, later in seconds
};

#endif
