#ifndef GAME_OWNED_STRING_HPP
#define GAME_OWNED_STRING_HPP

// An x_std::string that starts empty and frees its text. In a header of its own, because GCC would write out its inline functions with a class that has
// #pragma implementation.
#pragma interface

class OwnedString {
public:
    OwnedString() : m_text(m_EmptyData) {}
    ~OwnedString() {
        if (m_text != m_EmptyData) Delete();
    }
    operator const char*() const { return m_text; }
    const char* c_str() const { return m_text; }
    OwnedString(const OwnedString& other) __asm__("__ct__Q25x_std6stringFRCQ25x_std6string");
    OwnedString(const char* text) __asm__("__ct__Q25x_std6stringFPCc");
    OwnedString& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");
    OwnedString& operator=(const OwnedString& other) __asm__("__as__Q25x_std6stringFRCQ25x_std6string");
    void clear() __asm__("clear__Q25x_std6stringFv");
    void reserve(unsigned int size) __asm__("reserve__Q25x_std6stringFUi");

private:
    void Delete() __asm__("Delete__Q25x_std6stringFv");
    const char* m_text;
    static const char* m_EmptyData __asm__("m_EmptyData__Q25x_std6string");
};

#endif
