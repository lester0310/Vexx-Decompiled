#ifndef GAME_X_TEXT_HPP
#define GAME_X_TEXT_HPP

// Release of an x_std::string held at a byte offset of a larger object.

extern void* m_EmptyData __asm__("m_EmptyData__Q25x_std6string");
extern "C" void Delete__Q25x_std6stringFv(void*);

struct Text {
    void* data;
    inline void Free() {
        if (data != m_EmptyData)
            Delete__Q25x_std6stringFv(this);
    }
};
inline Text& textAt(void* object, int offset) {
    return *reinterpret_cast<Text*>(static_cast<char*>(object) + offset);
}

#endif
