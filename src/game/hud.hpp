#ifndef GAME_HUD_HPP
#define GAME_HUD_HPP

// CHUD: an actor that draws a list of pictures over the scene. The functions are in HUD.cpp. Class and function names are from
// the PS2 build. Member names are descriptive.
// Without #pragma interface: so the compiler makes the method table in HUD.cpp.

#include "game/actor.hpp"
#include "game/screen_sprite.hpp"

class CCamera;

// An x_std::list of pictures. The library has its functions.
class CSpriteList {
public:
    CScreenSprite*& front() __asm__("front__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv");
    void pop_front() __asm__("pop_front__Q25x_std60list_P13CScreenSprite_Q25x_std27allocator_P13CScreenSprite__Fv");
    int empty() const __asm__("empty__CQ25x_stdt4list2ZP13CScreenSpriteZQ25x_std9allocator");

    // Two of the functions tell a link from a node: retail compares links and reads nodes.
    struct link {
        link* m_next;
        link* m_previous;
    };
    struct node : link {
        CScreenSprite* m_value;
    };
    struct iterator {
        CScreenSprite*& operator*() const { return static_cast<node*>(m_link)->m_value; }
        iterator& operator++() {
            m_link = m_link->m_next;
            return *this;
        }
        bool operator!=(const iterator& other) const { return m_link != other.m_link; }

        link* m_link;
    };
    struct Allocator {
        Allocator() {}
    };
    CSpriteList(const Allocator& allocator = Allocator());
    ~CSpriteList();
    iterator begin();
    iterator end();
    iterator erase(iterator position);
    void push_back(CScreenSprite* const& sprite);

private:
    int m_words[5];
};

class CHUD : public CActor {
public:
    CHUD(const CCamera* camera);
    virtual void Update(float time);  // 2
    virtual void Render();            // 5
    virtual ~CHUD();                  // 91

    void Initialize();
    void AddSprite(CScreenSprite* sprite);
    int RemoveSprite(const CScreenSprite* sprite);

    CSpriteList m_sprites;    // 616
    const CCamera* m_camera;  // 636: the only camera that shows it, or 0
};

#endif
