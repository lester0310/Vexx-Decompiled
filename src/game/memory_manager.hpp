#ifndef GAME_MEMORY_MANAGER_HPP
#define GAME_MEMORY_MANAGER_HPP
// The memory managers. A block has a key, which LookUp turns into its address. memory_hierarchy.cpp writes the class tables of this file; most of the
// methods are in engine_quaternion_spline_trees.cpp. CMemoryManager and CMainHeapMemMgr are names of the PS2 build.
// INFERRED: the other two class names (retail has the file name GCAuxilliaryMemoryManager.cpp), TryAllocate, CopyIn, CopyOut and the members.
#pragma interface

class CMemoryManager {
public:
    int m_counts[5];                // x_std::stack<unsigned int>: see BeginCount in swoosh_tail_types.hpp
    // 20: the method table

    CMemoryManager();
    virtual ~CMemoryManager();                                                              // 1
    virtual unsigned int AllocateMemory(unsigned int size, const char* file, int line) = 0; // 2
    virtual void FreeMemory(unsigned int key) = 0;                                          // 3
    virtual int Defragment() = 0;                                                           // 4
    virtual void* LookUp(unsigned int key) const = 0;                                       // 5
    virtual void Report() const = 0;                                                        // 6
};

// The blocks are on the heap of the game, and the key is the address.
class CMainHeapMemMgr : public CMemoryManager {
public:
    void (*m_makeRoom)(CMemoryManager&, void* argument, unsigned int size);     // 24
    void* m_argument;                                                           // 28

    virtual ~CMainHeapMemMgr();
    virtual unsigned int AllocateMemory(unsigned int size, const char* file, int line);
    virtual void FreeMemory(unsigned int key);
    virtual int Defragment();
    virtual void* LookUp(unsigned int key) const;
    virtual void Report() const;
};

// A memory that the processor may not reach directly. The blocks are copied to it and back.
class CAuxilliaryMemoryManager : public CMemoryManager {
public:
    virtual ~CAuxilliaryMemoryManager();
    virtual unsigned int TryAllocate(unsigned int size, const char* file, int line) = 0;    // 7: 0 when there is no room
    virtual void CopyIn(void* to, const void* from, int size);                              // 8
    virtual void CopyOut(void* to, const void* from, int size);                             // 9
};

// Uses the heap of the game as the other memory. The game never makes one.
class CMainHeapAuxilliaryMemoryManager : public CAuxilliaryMemoryManager, public CMainHeapMemMgr {
public:
    CMainHeapAuxilliaryMemoryManager();
    virtual ~CMainHeapAuxilliaryMemoryManager();
    virtual unsigned int AllocateMemory(unsigned int size, const char* file, int line);
    virtual void FreeMemory(unsigned int key);
    virtual int Defragment();
    virtual void* LookUp(unsigned int key) const;
    virtual void Report() const;
    virtual unsigned int TryAllocate(unsigned int size, const char* file, int line);
};

#endif
