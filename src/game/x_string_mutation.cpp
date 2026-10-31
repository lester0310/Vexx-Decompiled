#include "x_string_lifecycle.hpp"

extern "C" {
const int &fn_802214BC(const int &a, const int &b);
char *fn_80014AE8(void *object, unsigned int pos, unsigned int n0, const char *source, unsigned int n);
}

static inline void Append(void *object, const char *source, unsigned int length)
{
    if (length > 0) {
        char *data = *static_cast<char **>(object);
        unsigned int old_length = *reinterpret_cast<unsigned int *>(data - 8);
        unsigned int new_length = old_length + length;

        reserve__Q25x_std6stringFUi(object, new_length);
        x_memcpy_pointer(*static_cast<char **>(object) + old_length, source, length);
        (*static_cast<char **>(object))[new_length] = 0;
        *reinterpret_cast<unsigned int *>(*static_cast<char **>(object) - 8) = new_length;
    }
}

static inline void Insert(void *object, unsigned int pos, const char *source, unsigned int length)
{
    char *data = *static_cast<char **>(object);
    unsigned int old_length = *reinterpret_cast<unsigned int *>(data - 8);
    int move_length = static_cast<int>(old_length) - static_cast<int>(pos);
    if (move_length < 0) {
        return;
    }
    if (length > 0) {
        unsigned int new_length = old_length + length;
        reserve__Q25x_std6stringFUi(object, new_length);
        char *cur_data = *static_cast<char **>(object);
        x_memcpy(cur_data + (pos + length), cur_data + pos, move_length);
        if (source != 0) {
            x_memcpy_pointer(*static_cast<char **>(object) + pos, source, length);
        }
        (*static_cast<char **>(object))[new_length] = 0;
        *reinterpret_cast<unsigned int *>(*static_cast<char **>(object) - 8) = new_length;
    }
}

// 0x800160B8
extern "C" void *__apl__Q25x_std6stringFRCQ25x_std6string(void *object, const void *rhs)
{
    const char *source = *static_cast<char * const *>(rhs);
    unsigned int length = *reinterpret_cast<const unsigned int *>(source - 8);
    Append(object, source, length);
    return object;
}

// 0x80016130
extern "C" void *__apl__Q25x_std6stringFPCc(void *object, const char *s)
{
    const int length = (s == 0) ? 0 : x_strlen(s);
    Append(object, s, length);
    return object;
}

// 0x800161C0
extern "C" void *__apl__Q25x_std6stringFc(void *object, char c)
{
    Append(object, &c, 1);
    return object;
}

// 0x80016230
extern "C" void *append__Q25x_std6stringFRCQ25x_std6stringUiUi(void *object, const void *str, unsigned int pos, unsigned int n)
{
    if (n > 0) {
        const char *data = *static_cast<char * const *>(str);
        unsigned int str_len = *reinterpret_cast<const unsigned int *>(data - 8);
        if (pos + n >= str_len) {
            n = str_len - pos;
        }
        if (n > 0) {
            Append(object, data + pos, n);
        }
    }
    return object;
}

// 0x800162C8
extern "C" void *append__Q25x_std6stringFPCcUi(void *object, const char *s, unsigned int n)
{
    if (n > 0) {
        Append(object, s, n);
    }
    return object;
}

// 0x8001633C
extern "C" void *append__Q25x_std6stringFUic(void *object, unsigned int n, char c)
{
    if (n > 0) {
        char *data = *static_cast<char **>(object);
        unsigned int old_length = *reinterpret_cast<unsigned int *>(data - 8);
        unsigned int new_length = old_length + n;

        reserve__Q25x_std6stringFUi(object, new_length);
        x_memset(*static_cast<char **>(object) + old_length, c, n);
        (*static_cast<char **>(object))[new_length] = 0;
        *reinterpret_cast<unsigned int *>(*static_cast<char **>(object) - 8) = new_length;
    }
    return object;
}

// 0x800163B0
extern "C" void *insert__Q25x_std6stringFUiRCQ25x_std6stringUiUi(void *object, unsigned int p0, const void *str, unsigned int pos, unsigned int n)
{
    register unsigned int p0_reg __asm__("r29") = p0;
    if (n > 0) {
        const char *data = *static_cast<char * const *>(str);
        unsigned int str_len = *reinterpret_cast<const unsigned int *>(data - 8);
        if (pos + n >= str_len) {
            n = str_len - pos;
        }
        Insert(object, p0_reg, data + pos, n);
    }
    return object;
}

// 0x80016474
extern "C" void *insert__Q25x_std6stringFUiPCc(void *object, unsigned int p0, const char *s)
{
    unsigned int length = x_strlen(s);
    Insert(object, p0, s, length);
    return object;
}

// 0x80016524
extern "C" void *insert__Q25x_std6stringFUiUic(void *object, unsigned int p0, unsigned int n, int c)
{
    if (n > 0) {
        Insert(object, p0, 0, n);
        x_memset(*static_cast<char **>(object) + p0, c, n);
    }
    return object;
}

static inline void Erase(void *object, unsigned int pos, unsigned int n)
{
    int OldLength = *reinterpret_cast<int *>(*static_cast<char **>(object) - 8);
    const int MaxDeleteLength = OldLength - static_cast<int>(pos);
    if (n > 0) {
        const int DeleteLength = fn_802214BC(MaxDeleteLength, static_cast<const int &>(n));
        if (DeleteLength > 0) {
            const int NewLength = OldLength - DeleteLength;
            const int MoveLength = MaxDeleteLength - DeleteLength;
            char *data = *static_cast<char **>(object);
            x_memcpy(data + pos, data + (pos + DeleteLength), MoveLength);
            (*static_cast<char **>(object))[NewLength] = 0;
            *reinterpret_cast<int *>(*static_cast<char **>(object) - 8) = NewLength;
        }
    }
}

// 0x800165BC
extern "C" void *erase__Q25x_std6stringFUiUi(void *object, unsigned int p0, unsigned int n)
{
    register unsigned int actual_n __asm__("r11");
    if (n == 0xFFFFFFFF) {
        actual_n = 1000000000;
    } else {
        actual_n = n;
    }
    Erase(object, p0, actual_n);
    return object;
}

// 0x80016668
extern "C" void *replace__Q25x_std6stringFUiUiUic(void *object, unsigned int p0, unsigned int n0, unsigned int n, char c)
{
    char *replace_here = fn_80014AE8(object, p0, n0, 0, n);
    if (replace_here != 0) {
        x_memset(replace_here, c, n);
    }
    return object;
}
