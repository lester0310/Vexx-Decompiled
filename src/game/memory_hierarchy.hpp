#ifndef GAME_MEMORY_HIERARCHY_HPP
#define GAME_MEMORY_HIERARCHY_HPP
// CMemoryHierarchy: keeps blocks in main memory and moves the oldest ones to a slower memory. memory_hierarchy.cpp writes the class table.
// INFERRED: the class name (from the file name MemoryHierarchy.cpp), and the names of the members.
// The file that includes this needs MemoryBlockList and AgeHeap first.
#pragma interface
#include "game/memory_manager.hpp"
#pragma interface

class CMemoryHierarchy : public CMemoryManager {
public:
    unsigned int age;               // 24
    int locked;                     // 28
    CMemoryManager* main;           // 32
    CAuxilliaryMemoryManager* aux;  // 36
    MemoryBlockList blocks;         // 40
    AgeHeap* heap;                  // 52
    int mainUsed;                   // 56
    int auxUsed;                    // 60
    int auxLimit;                   // 64

    CMemoryHierarchy(CMemoryManager* main, CAuxilliaryMemoryManager* aux, int auxLimit);
    virtual ~CMemoryHierarchy();
    virtual unsigned int AllocateMemory(unsigned int size, const char* file, int line);
    virtual void FreeMemory(unsigned int key);
    virtual int Defragment();
    virtual void* LookUp(unsigned int key) const;
    virtual void Report() const;
    virtual int MoveAllOut();       // 7: until the slower memory is full
    virtual int MainUsed() const;   // 8
    virtual int AuxUsed() const;    // 9
};

#endif
