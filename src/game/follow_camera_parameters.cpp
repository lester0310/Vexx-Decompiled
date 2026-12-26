// Vexx (GJXP51) - CFollowCameraParameters: the distances of a camera that follows an actor
// Range: 0x80117064 - 0x801171C0 (348 bytes, 3 functions)
//
// Owns .rodata 0x8026D6BC-0x8026D6F4 and .bss 0x8030A0C4-0x8030A114. The next constants in retail repeat those of the
// constructor: they belong to its own copy, which the original linker removed.
#include "game/actor_motion_math.hpp"
#include "game/follow_camera_parameters.hpp"

vector3 vCHASE_CAMERA_TARGET_PLAYER_RELATIVE(0.0f, 0.6f, -1.0f);
vector3 vCAMERA_FIRSTPERSON_OFFSET_FROM_PLAYER_ROOT(0.0f, 1.0f, 0.0f);
CFollowCameraParameters FreeFollowCamBehParameters;
