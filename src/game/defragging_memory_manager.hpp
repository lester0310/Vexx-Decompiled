#ifndef GAME_DEFRAGGING_MEMORY_MANAGER_HPP
#define GAME_DEFRAGGING_MEMORY_MANAGER_HPP
// CDefraggingMemoryManager: cuts blocks from one large block, and moves them together when no gap is large enough. DefraggingMemoryManager.cpp writes
// the class table. The file that includes this needs AllocNodes first. INFERRED: the names of the members.
#pragma interface
#include "game/memory_manager.hpp"
#pragma interface

class CDefraggingMemoryManager : public CMemoryManager {
public:
    typedef void (*FreeSome)(CMemoryManager& manager, void* argument, unsigned int size);

    AllocNodes m_nodes;             // 24
    char* m_pool;                   // 44
    unsigned int m_size;            // 48
    FreeSome m_freeSome;            // 52: called when there is no room
    void* m_argument;               // 56
    unsigned int m_used;            // 60
    int m_canMove;                  // 64

    CDefraggingMemoryManager(unsigned int size, FreeSome freeSome, void* argument, bool canMove);
    virtual ~CDefraggingMemoryManager();
    virtual unsigned int AllocateMemory(unsigned int size, const char* file, int line);
    virtual void FreeMemory(unsigned int key);
    virtual int Defragment();
    virtual void* LookUp(unsigned int key) const;
    virtual void Report() const;
};

#endif
