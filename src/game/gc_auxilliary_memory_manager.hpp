#ifndef GAME_GC_AUXILLIARY_MEMORY_MANAGER_HPP
#define GAME_GC_AUXILLIARY_MEMORY_MANAGER_HPP
// CGCAuxilliaryMemoryManager: like CDefraggingMemoryManager without moving blocks, in the audio memory of the GameCube. aux_defragging_memory_manager.cpp
// writes the class table. The file that includes this needs AllocNodes first.
// INFERRED: the class name (retail has the file name GCAuxilliaryMemoryManager.cpp), AllocatePool and the names of the members.
#pragma interface
#include "game/memory_manager.hpp"
#pragma interface

class CGCAuxilliaryMemoryManager : public CAuxilliaryMemoryManager {
public:
    typedef void (*FreeSome)(CMemoryManager& manager, void* argument, unsigned int size);

    AllocNodes m_nodes;             // 24
    char* m_pool;                   // 44
    unsigned int m_size;            // 48
    FreeSome m_freeSome;            // 52: called when there is no room
    void* m_argument;               // 56
    unsigned int m_used;            // 60
    int m_canMove;                  // 64

    CGCAuxilliaryMemoryManager(int size, FreeSome freeSome, void* argument, int canMove);
    virtual ~CGCAuxilliaryMemoryManager();
    virtual unsigned int AllocateMemory(unsigned int size, const char* file, int line);
    virtual void FreeMemory(unsigned int key);
    virtual int Defragment();
    virtual void* LookUp(unsigned int key) const;
    virtual void Report() const;
    virtual unsigned int TryAllocate(unsigned int size, const char* file, int line);
    virtual void CopyIn(void* to, const void* from, int size);
    virtual void CopyOut(void* to, const void* from, int size);
    virtual void AllocatePool();    // 10
};

#endif
