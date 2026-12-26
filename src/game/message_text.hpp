#ifndef GAME_MESSAGE_TEXT_HPP
#define GAME_MESSAGE_TEXT_HPP
// Library classes that the text messages use. In a header of its own, because GCC would write out the inline functions with a class that has
// #pragma implementation.
#pragma interface

// x_std::string with the functions that the messages need
class MessageText {
public:
    MessageText() : m_data(m_EmptyData) {}
    ~MessageText() {
        if (m_data != m_EmptyData) Delete();
    }
    MessageText& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");
    unsigned int find(const char* text, unsigned int start) const __asm__("find__Q25x_std6stringCFPCcUi");
    MessageText& replace(unsigned int start, unsigned int length, unsigned int count, char value) __asm__("replace__Q25x_std6stringFUiUiUic");
    MessageText& erase(unsigned int start, unsigned int length) __asm__("erase__Q25x_std6stringFUiUi");
    MessageText& insert(unsigned int start, unsigned int count, char value) __asm__("insert__Q25x_std6stringFUiUic");
    unsigned int length() const { return reinterpret_cast<const unsigned int*>(m_data)[-2]; }
    char& operator[](unsigned int i) { return m_data[i]; }

private:
    void Delete() __asm__("Delete__Q25x_std6stringFv");
    char* m_data;
    static char* m_EmptyData __asm__("m_EmptyData__Q25x_std6string");
};
extern "C" const unsigned int npos__Q25x_std6string;

class CVexxTextMessage;
namespace x_std {
template <class T> class allocator {
public:
    allocator() {}
};
template <class T, class A> class vector {
public:
    vector(const A& a = A());
    void push_back(const T& value);
    void pop_back();
    void reserve(unsigned int count);
    void erase(T* position) __asm__("erase__Q25x_std68vector_P16CVexxTextMessage_Q25x_std30allocator_P16CVexxTextMessage__FPP16CVexxTextMessage");
    T* begin() const { return m_first; }
    T* end() const { return m_last; }
    unsigned int size() const { return m_last - m_first; }
    bool empty() const { return !(m_last > m_first); }
    T& operator[](unsigned int i) const { return m_first[i]; }
    T& front() const { return *m_first; }
    T& back() const { return m_last[-1]; }

private:
    int m_allocator;
    T* m_first;
    T* m_last;
    T* m_capacity;
};
}
typedef x_std::vector<CVexxTextMessage*, x_std::allocator<CVexxTextMessage*> > Messages;

#endif
