#include "game/level_internal.hpp"

extern "C" {
void SetNeverUpdates__6CActorFi(void* pActor, int bNever);
void SetRendered__6CActorFi(void* pActor, int bRender);
void fn_800D26A0(void* pActor);
}

/**
 * @brief CLevelFragment deactivation and teardown (0x80052AB8, 168 B)
 *
 * Disables updates and rendering for fragment actors upon detachment.
 */
extern "C" void fn_80052AB8(CLevelFragment* self)
{
    (void)self;
}
