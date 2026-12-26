#ifndef GAME_ANIMATION_RESOURCE_MANAGER_HPP
#define GAME_ANIMATION_RESOURCE_MANAGER_HPP
// CAnimationResourceManager: loads the animations. AnimationResourceManager.cpp writes the class tables.
// The file that includes this needs CSkeletonStream and swoosh_tail_types.hpp first. INFERRED: Load and the members.
#pragma interface
#include "game/resource_manager.hpp"
#pragma interface

class CAnimationResourceManager : public TResourceManager<CSkeletonStream> {
public:
    enum { kBufferSize = 40960 };

    // The sample data and the animations that refer to it
    class CAnimationPAKFileData : public CPAKFileData {
    public:
        CAnimationPAKFileData(unsigned int argument, unsigned int hash);
        virtual ~CAnimationPAKFileData();
        virtual bool AllocateMemory(unsigned int size);
        virtual void FreeMemory();
        int AllocateAnimations(unsigned int count);

        CSkeletonStream* m_animations;  // 24
    };

    CAnimationResourceManager(CMemoryManager& memory);
    virtual ~CAnimationResourceManager();
    virtual CPAKFileData* LoadAndParsePAKFile(char* path, unsigned int argument, unsigned int hash);
    virtual void Load(unsigned int index, const char* path);
    static void AsyncCallback(const void* data, unsigned int size, void* index);
    static void Install();
    static void Remove();

    char* m_buffer;                 // 76
};

// Retail has no separate copy of this function
#pragma interface "animation_resource_manager_inlines"
inline CAnimationResourceManager::CAnimationPAKFileData::CAnimationPAKFileData(unsigned int argument, unsigned int hash)
    : CPAKFileData(argument, hash), m_animations(0) {}
#pragma interface

#endif
