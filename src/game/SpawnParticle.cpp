// Vexx (GJXP51) - CSpawnParticle: all that is needed to make a particle
// INFERRED: the file name, from the class.
// Range: 0x8012BD70 - 0x8012BDEC (124 bytes, 1 function). Built with -mps-float. Owns .rodata 0x8026FC10-0x8026FCAC.
#include "game/particle_types.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026FC10[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026FC3C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026FC58[] = "Filename not saved in release builds.";
extern const char lbl_8026FC80[] = "Blocking on an async load for CRC=%x.\n";
}

// 0x8012BD70 (124 bytes)
void CSpawnParticle::Clear(float time) {
    m_pDef = 0;
    m_pEmitDef = 0;
    m_pParent = 0;
    m_pSystem = 0;
    m_EmitIndex = 0;
    m_HasMatrix = 0;
    m_Words96[0] = 0;
    m_Words96[1] = 0;
    m_Time = time;
    m_Delay = 0.0f;
    m_Bounces = 1;
    m_Word140 = 1;
    m_Vars.m_Actor.link(0);
    m_Vars.m_TrackingId = 0;
    m_Vars.m_GameSpecificData = 0;
}

// No code of the game reads these
extern "C" {
extern const float lbl_8026FCAC = 0.0f;
}
