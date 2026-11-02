#include "game/level_internal.hpp"
#include "game/safe_ptr.hpp"

extern "C" {
void __as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(void* dest, const void* src);
void link__t8safe_ptr1Z6CActorP6CActor(void* self, CActor* actor);
}

/**
 * @brief CLevel::SetFocus (0x80052340, 292 B)
 *
 * Sets camera focus target actor using safe_ptr tracking.
 */
extern "C" void fn_80052340(CLevel* self, int cameraIndex, CActor* pActor, int unk)
{
    (void)self;
    (void)cameraIndex;
    (void)pActor;
    (void)unk;
}
