#ifndef GAME_METHOD_TABLE_HPP
#define GAME_METHOD_TABLE_HPP

class CActor;

// For the functions that change the method table of an actor by hand
inline void SetMethodTable(CActor* actor, const void* table) {
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(actor) + 608) = table;
}

#endif
