#ifndef GAME_SWOOSH_TAIL_TYPES_HPP
#define GAME_SWOOSH_TAIL_TYPES_HPP

// Types shared by the animation and geometry resource managers.
#include "game/resource_table.hpp"

class CMemoryManager;
extern "C" {
void push_back__Q25x_std32list_Ui_Q25x_std13allocator_Ui__FRCUi(CMemoryManager*, const int&);
int IsEmptySizes(CMemoryManager*);                  // CPrecisePathFollower::IsEmpty, the same code
int* top__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(CMemoryManager*);
void pop_back__Q25x_std32list_Ui_Q25x_std13allocator_Ui__Fv(CMemoryManager*);
}

// Manager of relocatable memory. It starts with a stack of the bytes that nested loads have used.
class CMemoryManager {
public:
    int words[5];
    virtual ~CMemoryManager();      // 20: table of virtual functions
    virtual void* AllocateMemory(unsigned int size, const char* file, int line);
    virtual void FreeMemory(void* handle);
    virtual int CheckHeap();
    virtual void* LookUp(void* handle);
    virtual void Report();
    virtual void Slot56();          // purpose unknown
    void BeginCount() { push_back__Q25x_std32list_Ui_Q25x_std13allocator_Ui__FRCUi(this, 0); }
    int EndCount() {
        int bytes = *top__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(this);
        pop_back__Q25x_std32list_Ui_Q25x_std13allocator_Ui__Fv(this);
        return bytes;
    }
    void* Allocate(unsigned int size) {
        void* handle = AllocateMemory(size, 0, 0);
        if (!IsEmptySizes(this))
            *top__Q25x_std52stack_Ui_Q25x_std32list_Ui_Q25x_std13allocator_Ui___Fv(this) += size;
        return handle;
    }
};

struct Iff;
extern "C" {
void open__3IffFPCcPCv(Iff*, const char* name, const void* data);
int open__3IffFPCci(Iff*, const char* path, int);
int seekForm__3IffFPCci(Iff*, const char* id, int);
int exitForm__3IffPointer(Iff*);
void close__3IffFv(Iff*);
int fileLength__3IffFv(Iff*);
void __builtin_delete(void*);
}
struct Iff {
    char words[1064];
    Iff(int mode);
    ~Iff();
};

// A counted resource table that owns the loader; the destructor is the first virtual function.
class CResourceManager {
public:
    x_std::vector<ResourceEntry> entries;
    int words16[6];
    CMemoryManager* memory;         // 40
    int word44;
    void (*release)();              // 48
    int words52[5];
    virtual ~CResourceManager();    // 72: table of virtual functions
};

#endif
