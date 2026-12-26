#ifndef GAME_RESOURCE_MANAGER_HPP
#define GAME_RESOURCE_MANAGER_HPP
// TResourceManager: a table of counted resources of one type, and what their PAK files hold. Class and method names are from the PS2 build.
// INFERRED: Load, the parameters and the members.
// The members of TResourceManager are separate functions elsewhere in the game (engine_quaternion_spline_trees.cpp, resource_pak_manager.cpp and
// others). The four files with a resource manager write the class tables.
// The file that includes this needs CMemoryManager and ResourceEntry first.
#pragma interface

typedef void (*ResourceArrived)(const void* data, unsigned int size, void* index);

// The data of a PAK file. The resources that came from it refer to it.
class CPAKFileData {
public:
    char* m_data;
    int m_size;                     // 4
    unsigned int m_argument;        // 8
    unsigned int m_hash;            // 12: of the path
    int m_users;                    // 16
    // 20: the method table

    CPAKFileData(unsigned int argument, unsigned int hash);
    virtual ~CPAKFileData();                                // 1
    virtual bool AllocateMemory(unsigned int size) = 0;     // 2
    virtual void FreeMemory() = 0;                          // 3
};

// Retail has a separate copy of the destructor only, in engine_quaternion_spline_trees.cpp
#pragma interface "resource_manager_inlines"
inline CPAKFileData::CPAKFileData(unsigned int argument, unsigned int hash) : m_data(0), m_size(0), m_argument(argument), m_hash(hash), m_users(1) {}
inline CPAKFileData::~CPAKFileData() {}
#pragma interface

template <class T> class TResourceManager {
public:
    TResourceManager(CMemoryManager& memory, unsigned int count, ResourceArrived arrived);
    virtual ~TResourceManager();                                                                                    // 1
    virtual void HandleObjectDeletion(unsigned int index);                                                          // 2
    virtual CPAKFileData* LoadAndParsePAKFile(char* path, unsigned int argument, unsigned int hash);                // 3
    virtual T* LookUp(unsigned int index);                                                                          // 4
    virtual void Unload(unsigned int index);                                                                        // 5
    virtual void Load(unsigned int index, const char* path);                                                        // 6

    void SetLoadedStatus(unsigned int index, unsigned int state, unsigned int bytes);
    void _RegisterPAKResource(unsigned int hash, T* resource, CPAKFileData* pak);

    x_std::vector<ResourceEntry> m_entries;
    int m_words16[6];
    CMemoryManager* m_memory;       // 40
    int m_word44;
    void (*m_release)();            // 48
    int m_words52[5];
    // 72: the method table
};

#endif
