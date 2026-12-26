#ifndef GAME_SCREEN_SPRITE_HPP
#define GAME_SCREEN_SPRITE_HPP

// CScreenSprite: a picture at a place of the screen. Class and function names are from the PS2 build; the order of the virtual functions is from
// the method table (0x802B16E8). Member names are descriptive; a member unknownN (N is its byte offset) has no evidence for a name yet.
// The helper types come first. Their small functions are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "screen_sprite_helpers"

struct Color;
struct CCameraView;

struct vector2 {
    float x, y;

    vector2() {}
    void Set(float newX, float newY) {
        x = newX;
        y = newY;
    }
    void SetBoth(float value) { y = x = value; }
};

// ScreenSprite.cpp writes the method table.
#pragma interface
class CScreenSprite {
public:
    struct CTexture {
        // INFERRED: that the two sizes are an array of objects. Retail has the loop that makes such an array.
        struct CSide {
            CSide();
            int m_pixels;
        };
        CTexture();

        int m_material;       // 0: -1 for none
        CSide m_sides[2];     // 4: width and height
        int Width() const;
        int Height() const;
    };

    // x_std::vector<CTexture>. The library has its functions.
    struct CTextures {
        struct Allocator {
            Allocator();
        };
        CTextures(const Allocator& allocator = Allocator()) __asm__(
            "__ct__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__FRCQ25x_std36allocator_Q213CScreenSprite7Texture_");
        ~CTextures();
        void clear() __asm__("clear__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__Fv");
        void resize(unsigned int count, const CTexture& value) __asm__(
            "resize__Q25x_std80vector_Q213CScreenSprite7Texture_Q25x_std36allocator_Q213CScreenSprite7Texture__FUiQ213CScreenSprite7Texture");
        int size() const;
        CTexture& operator[](int index);
        const CTexture& operator[](int index) const;

        int m_allocator;
        CTexture* m_first;    // 4
        CTexture* m_last;     // 8
        CTexture* m_end;      // 12
    };
    struct CColor {
        unsigned char r, g, b, a;
        void Fill(int value);
    };

    CScreenSprite(int count);
    virtual ~CScreenSprite();                                                    // 1
    virtual void Update(float time);                                             // 2
    virtual void Render();                                                       // 3
    virtual int Load(int index, const char* fileName);                           // 4
    virtual void SetPosition(float x, float y);                                  // 5: in parts of the screen
    virtual void SetScale(float x, float y);                                     // 6
    virtual void SetRectangle(float left, float top, float right, float bottom); // 7

    enum HotPoint {
        kTopLeft, kTop, kTopRight, kLeft, kCentre, kRight, kBottomLeft, kBottom, kBottomRight  // INFERRED: the names
    };

    // How far the picture moves so that this point of it stands at its position, in parts of its size
    void ComputeHotPointOffset(HotPoint point, vector2* offset);
    // INFERRED: the name
    void Draw(HotPoint point, float x, float y, int index, float alpha, float scaleX, float scaleY, int usesActiveView);
    void Initialize();
    void SetUV(float left, float top, float right, float bottom);
    void SetAlpha(float alpha);
    void SetColor(Color color);  // SetColor__13CScreenSpriteF5color. INFERRED: the name
    void DrawTexture(float alpha);

    // The size of the picture, or 1 by 1 without one
    void GetSize(int& width, int& height) const;

    // The same, for the texture that is shown
    const CTexture& Current() const;
    bool IsLoaded() const;
    void GetCurrentSize(int& width, int& height) const;

    CTextures m_textures;     // 0
    int m_index;              // 16: of the texture
    int m_alignment;          // 20. INFERRED
    vector2 m_position;       // 24: in parts of the screen
    vector2 m_scale;          // 32
    int m_isVisible;          // 40: Render draws only when it is set
    float m_left, m_top, m_right, m_bottom;  // 44: the part of the texture that is drawn (SetUV)
    float m_alpha;            // 60
    int m_isInCamera;         // 64: the screen is that of the active camera. If not, it is the whole screen. INFERRED: the name
    CColor m_color;           // 68
    int m_isClamped;          // 72: the texture is not repeated. INFERRED: the name
    // 76: the method table
};

// Small functions that are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "screen_sprite_inlines"
inline CScreenSprite::CTexture::CSide::CSide() {}
inline CScreenSprite::CTexture::CTexture() {}
inline int CScreenSprite::CTexture::Width() const { return m_sides[0].m_pixels; }
inline int CScreenSprite::CTexture::Height() const { return m_sides[1].m_pixels; }
inline CScreenSprite::CTextures::Allocator::Allocator() {}
inline int CScreenSprite::CTextures::size() const { return m_last - m_first; }
inline CScreenSprite::CTexture& CScreenSprite::CTextures::operator[](int index) { return m_first[index]; }
inline const CScreenSprite::CTexture& CScreenSprite::CTextures::operator[](int index) const { return m_first[index]; }
inline void CScreenSprite::CColor::Fill(int value) {
    a = value;
    r = value;
    g = value;
    b = value;
}
inline void CScreenSprite::GetSize(int& width, int& height) const {
    bool isLoaded = false;
    if (m_textures[0].m_material != -1) isLoaded = true;
    width = 1;
    height = 1;
    if (isLoaded) {
        width = m_textures[0].Width();
        height = m_textures[0].Height();
    }
}
inline const CScreenSprite::CTexture& CScreenSprite::Current() const { return m_textures[m_index]; }
inline bool CScreenSprite::IsLoaded() const {
    bool isLoaded = false;
    if (m_index >= 0 && Current().m_material != -1) isLoaded = true;
    return isLoaded;
}
inline void CScreenSprite::GetCurrentSize(int& width, int& height) const {
    bool isLoaded = IsLoaded();
    width = 1;
    height = 1;
    if (isLoaded) {
        width = Current().Width();
        height = Current().Height();
    }
}
#pragma interface

#endif
