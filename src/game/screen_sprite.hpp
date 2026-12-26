#ifndef GAME_SCREEN_SPRITE_HPP
#define GAME_SCREEN_SPRITE_HPP

// CScreenSprite: a picture at a place of the screen. Class and function names are from the PS2 build; the order of the virtual functions is from
// the method table (0x802B16E8). Member names are descriptive; a member unknownN (N is its byte offset) has no evidence for a name yet.
#pragma interface

struct Color;

struct vector2 {
    float x, y;

    vector2() {}
    void Set(float newX, float newY) {
        x = newX;
        y = newY;
    }
    void SetBoth(float value) { y = x = value; }
};

class CScreenSprite {
public:
    struct CTexture {
        int m_material;       // -1 for none
        int m_width;
        int m_height;
    };

    CScreenSprite(int count);
    virtual ~CScreenSprite();                                                    // 1
    virtual void Update(float time);                                             // 2
    virtual void Render();                                                       // 3
    virtual int Load(int index, const char* fileName);                           // 4
    virtual void SetPosition(float x, float y);                                  // 5: in parts of the screen
    virtual void SetScale(float x, float y);                                     // 6
    virtual void SetRectangle(float left, float top, float right, float bottom); // 7

    void SetAlpha(float alpha);
    void SetColor(Color color);  // fn_80130310. INFERRED: the name
    void DrawTexture(float alpha);

    // The size of the picture, or 1 by 1 without one
    void GetSize(int& width, int& height) const {
        bool isLoaded = false;
        if (m_textures[0].m_material != -1) isLoaded = true;
        width = 1;
        height = 1;
        if (isLoaded) {
            width = m_textures[0].m_width;
            height = m_textures[0].m_height;
        }
    }

    // The same, for the texture that is shown
    const CTexture& Current() const { return m_textures[m_index]; }
    bool IsLoaded() const {
        bool isLoaded = false;
        if (m_index >= 0 && Current().m_material != -1) isLoaded = true;
        return isLoaded;
    }
    void GetCurrentSize(int& width, int& height) const {
        bool isLoaded = IsLoaded();
        width = 1;
        height = 1;
        if (isLoaded) {
            width = Current().m_width;
            height = Current().m_height;
        }
    }

    int m_allocator;
    CTexture* m_textures;     // 4
    CTexture* m_lastTexture;  // 8
    CTexture* m_endTexture;   // 12
    int m_index;              // 16: of the texture
    int m_alignment;          // 20. INFERRED
    char unknown24[16];
    int m_isVisible;          // 40: Render draws only when it is set
    char unknown44[20];
    int unknown64;
    char unknown68[8];
    // 76: the method table
};

#endif
