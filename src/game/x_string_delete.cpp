#include "x_string_lifecycle.hpp"

extern "C" void Delete__Q25x_std6stringFv(void *object)
{
    char *data = *static_cast<char **>(object);
    if (data != m_EmptyData__Q25x_std6string) {
        char *base = data - 8;
        if (!_deallocator_function) {
            if (base) __builtin_vec_delete(base);
        } else {
            _deallocator_function(base);
        }
        *static_cast<char **>(object) = m_EmptyData__Q25x_std6string;
    }
}
