#include "game/level_internal.hpp"
#include "game/view.hpp"

extern "C" {
void fn_802262E4();
}

extern "C" void fn_800525D0(CLevel* self, int val)
{
    *(int*)((char*)self + 0x334) = val;
}

extern "C" void fn_800525D8(CLevel* self, unsigned int val)
{
    (void)self;
    (void)val;
}

void view::SetMatrixLocked(int locked)
{
    *(int*)((char*)this + 0x4C) = locked;
}

extern "C" void fn_80052638()
{
}

extern "C" void fn_8005263C(CLevel* self, int val)
{
    *(int*)((char*)self + 0x338) = val;
}

extern "C" void fn_80052644(CLevel* self)
{
    (void)self;
}
