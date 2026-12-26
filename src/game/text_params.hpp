#ifndef GAME_TEXT_PARAMS_HPP
#define GAME_TEXT_PARAMS_HPP

// The parameters of CFont::PrintString (CFont::CPrintParameters). A part counts only when its flag is set. font.cpp has the full form.
struct CCamera;

struct Color {
    unsigned char r, g, b, a;
    Color() {}
    void Set(unsigned char newR, unsigned char newG, unsigned char newB, unsigned char newA = 255) { a = newA; r = newR; g = newG; b = newB; }
    Color(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_ = 255) { a = a_; r = r_; g = g_; b = b_; }
};

struct CTextParams {
    int m_flags;       // 0
    float m_x;         // 4
    float m_y;         // 8
    int unknown12;
    Color m_color;     // 16
    float m_scaleX;    // 20
    float m_scaleY;    // 24
    char unknown28[48 - 28];
    const CCamera* m_camera;  // 48
    Color m_edge;      // 52
    int m_hasEdge;     // 56
    int unknown60;

    CTextParams() { m_flags = 37; }
    void SetScale(float x, float y) {
        m_scaleX = x;
        m_scaleY = y;
        m_flags |= 4;
    }
    void SetCamera(const CCamera* camera) {
        m_camera = camera;
        m_flags |= 32;
    }
    void SetColor(const Color& color) {
        m_color = color;
        m_flags |= 1;
    }
    void SetEdge(const Color& color) {
        m_edge = color;
        m_hasEdge = 1;
        m_flags |= 64;
    }
    void ClearEdge() {
        m_hasEdge = 0;
        m_flags &= ~64;
    }
};

#endif
