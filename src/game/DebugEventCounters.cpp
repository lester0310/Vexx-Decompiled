// Vexx (GJXP51) - DebugEventCounters: the counters that the debug screen shows, as a tree
// INFERRED: the file name, from the class of the PS2 build that has these counters as static members.
// Range: 0x801236B8 - 0x80123B10 (1112 bytes, 3 functions): the constructor and destructor calls of the counters, made by the compiler.
// Owns .rodata 0x8026E48C-0x8026E624 and .bss 0x8030A468-0x8030A828.
#include "game/event_counter.hpp"

CEventCounter PerFrameCounts__18DebugEventCounters("Per frame", 0);
CEventCounter CollisionCounts__18DebugEventCounters("Collision", &PerFrameCounts__18DebugEventCounters);
CEventCounter RegionPointTests__18DebugEventCounters("Region point tests", &CollisionCounts__18DebugEventCounters);
CEventCounter ActorCollisionTestsToActor__18DebugEventCounters("Actor->Actor", &CollisionCounts__18DebugEventCounters);
CEventCounter ActorQuickCollisionTestsToActor__18DebugEventCounters("Actor->Actor (quick)", &CollisionCounts__18DebugEventCounters);
CEventCounter OctreeActorListings__18DebugEventCounters("Octree listings", &CollisionCounts__18DebugEventCounters);
CEventCounter RayCollisionTestsToFace__18DebugEventCounters("Ray->Face", &CollisionCounts__18DebugEventCounters);
CEventCounter RayQuickCollisionTestsToFace__18DebugEventCounters("Ray->Face (quick)", &CollisionCounts__18DebugEventCounters);
CEventCounter ActorCounts__18DebugEventCounters("Actor", &PerFrameCounts__18DebugEventCounters);
CEventCounter ActorRegionTests__18DebugEventCounters("Actor in region tests", &CollisionCounts__18DebugEventCounters);
CEventCounter ActorUpdateChecks__18DebugEventCounters("Actor update checks", &ActorCounts__18DebugEventCounters);
CEventCounter ActorUpdates__18DebugEventCounters("Actor updates", &ActorCounts__18DebugEventCounters);
CEventCounter ActorRenderChecks__18DebugEventCounters("Actor render checks", &ActorCounts__18DebugEventCounters);
CEventCounter ActorRenders__18DebugEventCounters("Actor renders", &ActorCounts__18DebugEventCounters);
CEventCounter ActorWastedRenders__18DebugEventCounters("Actor wasted renders", &ActorCounts__18DebugEventCounters);
CEventCounter PropRenderChecks__18DebugEventCounters("Prop render checks", &ActorCounts__18DebugEventCounters);
CEventCounter PropRenders__18DebugEventCounters("Prop renders", &ActorCounts__18DebugEventCounters);
CEventCounter ParticleCounts__18DebugEventCounters("Particle", &PerFrameCounts__18DebugEventCounters);
CEventCounter ParticleSystems__18DebugEventCounters("Particle Systems", &ParticleCounts__18DebugEventCounters);
CEventCounter ParticlePriority0__18DebugEventCounters("Particle Always", &ParticleCounts__18DebugEventCounters);
CEventCounter ParticlePriority1__18DebugEventCounters("Particle High", &ParticleCounts__18DebugEventCounters);
CEventCounter ParticlePriority2__18DebugEventCounters("Particle Avg", &ParticleCounts__18DebugEventCounters);
CEventCounter ParticlePriority3__18DebugEventCounters("Particle Low", &ParticleCounts__18DebugEventCounters);
CEventCounter ParticlePriority4__18DebugEventCounters("Particle None", &ParticleCounts__18DebugEventCounters);

// The strings of the inline functions in x_debug.hpp follow in retail (0x8026E624-0x8026E67C). Constants with a name cannot stand behind the texts of global
// objects, so they are linked from the retail data.
