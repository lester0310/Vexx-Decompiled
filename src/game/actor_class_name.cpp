#include "game/actor_internal.hpp"

const char* CActor::ClassName() const
{
    unsigned int flags = *(const unsigned int*)((const char*)this + 0x44);
    if ((flags & 0x00010000) != 0)
    {
        const void* pTypeInfo = *(const void**)((const char*)this + 0x1FC);
        if (pTypeInfo != 0)
        {
            return *(const char**)((const char*)pTypeInfo + 0x18);
        }
        return "";
    }
    return *(const char**)((const char*)this + 0x78);
}

const char* CActor::GeometryFileName() const
{
    unsigned int flags = *(const unsigned int*)((const char*)this + 0x44);
    if ((flags & 0x00020000) != 0)
    {
        const void* pTypeInfo = *(const void**)((const char*)this + 0x1FC);
        if (pTypeInfo != 0)
        {
            return *(const char**)((const char*)pTypeInfo + 0x14);
        }
        return "";
    }
    return *(const char**)((const char*)this + 0xA0);
}
