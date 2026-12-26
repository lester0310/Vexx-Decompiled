#ifndef GAME_RAW_FIELDS_HPP
#define GAME_RAW_FIELDS_HPP
// Inherited map called this view::SetZLimits, but the observed routine only
// writes the incoming word at object+0x18 and leaves the object pointer in r3.
extern "C" void *SetFrame__16CMemoryHierarchyFUi(void *object, unsigned int value);
#endif
