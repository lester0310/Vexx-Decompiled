#include "x_memory.hpp"
#include "x_string.hpp"

static const unsigned int npos = 0xFFFFFFFF;

// 0x800166D0
extern "C" int compare__Q25x_std6stringCFRCQ25x_std6string(const void *object, const void *other)
{
    const char *lhs = *static_cast<const char * const *>(object);
    const char *rhs = *static_cast<const char * const *>(other);
    unsigned int lhsLength = *reinterpret_cast<const unsigned int *>(lhs - 8);
    unsigned int rhsLength = *reinterpret_cast<const unsigned int *>(rhs - 8);
    int compare;

    if (lhsLength == 0) {
        compare = (rhsLength == 0) ? 0 : -1;
    } else if (rhsLength == 0) {
        compare = 1;
    } else if (lhsLength > rhsLength) {
        compare = x_memcmp(lhs, rhs, rhsLength);
        if (compare == 0) {
            compare = 1;
        }
    } else if (rhsLength > lhsLength) {
        compare = x_memcmp(lhs, rhs, lhsLength);
        if (compare == 0) {
            compare = -1;
        }
    } else {
        compare = x_memcmp(lhs, rhs, lhsLength);
    }
    return compare;
}

// 0x80016764
extern "C" int compare__Q25x_std6stringCFPCc(const void *object, const char *s)
{
    const char *data = *static_cast<const char * const *>(object);
    int compare;

    if (*reinterpret_cast<const int *>(data - 8) == 0) {
        compare = (s == 0 || s[0] == 0) ? 0 : -1;
    } else if (s == 0) {
        compare = 1;
    } else {
        compare = x_strcmp(data, s);
    }
    return compare;
}

// 0x800167C4
extern "C" unsigned int find__Q25x_std6stringCFPCcUi(const void *object, const char *s, unsigned int pos)
{
    const char * const *p_data = static_cast<const char * const *>(object);
    const char *data = *p_data;
    unsigned int length = *reinterpret_cast<const unsigned int *>(data - 8);

    if (length == 0 || pos >= length || s == 0 || s[0] == 0) {
        // No need to search
    } else {
        const char * const Find = s;
        const char * Search = &data[pos];
        const char * const SearchEnd = &data[length];
        for (; Search <= SearchEnd; Search++) {
            if (Search[0] == Find[0]) {
                const char * Check = Search;
                const char * Compare = Find;
                do {
                    Check++;
                    Compare++;
                    if (Compare[0] == 0) {
                        return Search - *p_data;
                    }
                } while (Check[0] == Compare[0]);
            }
        }
    }
    return npos;
}

// 0x80016868
extern "C" unsigned int rfind__Q25x_std6stringCFcUi(const void *object, char c, unsigned int pos)
{
    const char * const *p_data = static_cast<const char * const *>(object);
    unsigned int length = *reinterpret_cast<const unsigned int *>(*p_data - 8);

    if (length > 0) {
        if (pos == npos || pos >= length) {
            pos = length - 1;
        }

        const char * pD = &(*p_data)[pos];
        const char * FirstD = *p_data;
        while (pD >= FirstD) {
            if (pD[0] == c) {
                return pD - *p_data;
            }
            pD--;
        }
    }
    return npos;
}

// 0x800168C8
extern "C" unsigned int rfind__Q25x_std6stringCFPCcUi(const void *object, const char *s, unsigned int pos)
{
    const char * const *p_data = static_cast<const char * const *>(object);
    unsigned int length = *reinterpret_cast<const unsigned int *>(*p_data - 8);

    if (length > 0) {
        if (pos == npos || pos >= length) {
            pos = length - 1;
        }

        if (s == 0 || s[0] == 0) {
            // No need to search
        } else {
            const char * const Find = s;
            const char * const SearchEnd = &(*p_data)[0];
            const char * Search = &(*p_data)[pos];
            for (; Search >= SearchEnd; Search--) {
                if (Search[0] == Find[0]) {
                    const char * Check = Search;
                    const char * Compare = Find;
                    do {
                        Check++;
                        Compare++;
                        if (Compare[0] == 0) {
                            return Search - *p_data;
                        }
                    } while (Check[0] == Compare[0]);
                }
            }
        }
    }
    return npos;
}

// 0x80016974
extern "C" unsigned int find_last_of__Q25x_std6stringCFPCcUi(const void *object, const char *s, unsigned int pos)
{
    const char * const *p_data = static_cast<const char * const *>(object);
    unsigned int length = *reinterpret_cast<const unsigned int *>(*p_data - 8);

    if (length > 0) {
        if (pos == npos || pos >= length) {
            pos = length - 1;
        }

        if (s == 0 || s[0] == 0) {
            // No need to search
        } else {
            const char * const Find = s;
            const char * Search = &(*p_data)[pos];
            const char * const SearchEnd = &(*p_data)[0];
            for (; Search >= SearchEnd; Search--) {
                const char S = Search[0];
                const char * F;
                for (F = Find; F[0] != 0; F++) {
                    if (S == F[0]) {
                        return Search - *p_data;
                    }
                }
            }
        }
    }
    return npos;
}

// 0x80016A0C
extern "C" void x_to_upper__Q25x_std6stringFv(void *object)
{
    char *data = *static_cast<char **>(object);
    if (!data) return;
    char *cursor = data;
    unsigned char character = static_cast<unsigned char>(*cursor);
    if (!character) return;
    do {
        if (character >= 'a' && character <= 'z')
            *cursor = static_cast<char>(character - 32);
        character = static_cast<unsigned char>(*++cursor);
    } while (character);
}
