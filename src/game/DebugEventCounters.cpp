// Vexx (GJXP51) - DebugEventCounters: the counters that the debug screen shows, as a tree
// INFERRED: the file name, from the class of the PS2 build that has these counters as static members.
// Range: 0x801236B8 - 0x80123B10 (1112 bytes, 3 functions): the constructor and destructor calls of the counters, made by the compiler.
// Owns .rodata 0x8026E48C-0x8026E624 and .bss 0x8030A468-0x8030A828.
#include "game/event_counter.hpp"

CEventCounter lbl_8030A468("Per frame", 0);
CEventCounter lbl_8030A490("Collision", &lbl_8030A468);
CEventCounter RegionPointTests__18DebugEventCounters("Region point tests", &lbl_8030A490);
CEventCounter lbl_8030A4E0("Actor->Actor", &lbl_8030A490);
CEventCounter lbl_8030A508("Actor->Actor (quick)", &lbl_8030A490);
CEventCounter lbl_8030A530("Octree listings", &lbl_8030A490);
CEventCounter lbl_8030A558("Ray->Face", &lbl_8030A490);
CEventCounter lbl_8030A580("Ray->Face (quick)", &lbl_8030A490);
CEventCounter lbl_8030A5A8("Actor", &lbl_8030A468);
CEventCounter ActorRegionTests__18DebugEventCounters("Actor in region tests", &lbl_8030A490);
CEventCounter lbl_8030A5F8("Actor update checks", &lbl_8030A5A8);
CEventCounter lbl_8030A620("Actor updates", &lbl_8030A5A8);
CEventCounter ActorRenderChecks__18DebugEventCounters("Actor render checks", &lbl_8030A5A8);
CEventCounter lbl_8030A670("Actor renders", &lbl_8030A5A8);
CEventCounter lbl_8030A698("Actor wasted renders", &lbl_8030A5A8);
CEventCounter lbl_8030A6C0("Prop render checks", &lbl_8030A5A8);
CEventCounter lbl_8030A6E8("Prop renders", &lbl_8030A5A8);
CEventCounter lbl_8030A710("Particle", &lbl_8030A468);
CEventCounter ParticleSystems__18DebugEventCounters("Particle Systems", &lbl_8030A710);
CEventCounter lbl_8030A760("Particle Always", &lbl_8030A710);
CEventCounter lbl_8030A788("Particle High", &lbl_8030A710);
CEventCounter lbl_8030A7B0("Particle Avg", &lbl_8030A710);
CEventCounter lbl_8030A7D8("Particle Low", &lbl_8030A710);
CEventCounter lbl_8030A800("Particle None", &lbl_8030A710);

// The strings of the inline functions in x_debug.hpp follow in retail (0x8026E624-0x8026E67C). Constants with a name cannot stand behind the texts of global
// objects, so they are linked from the retail data.
