#ifndef GAME_MORPH_RESOURCE_MANAGER_HPP
#define GAME_MORPH_RESOURCE_MANAGER_HPP
// CMorphResourceManager: loads the morphs. MorphResourceManager.cpp writes the class tables.
// The file that includes this needs CMorph and swoosh_tail_types.hpp first. INFERRED: the members.
#pragma interface
#include "game/resource_manager.hpp"
#pragma interface

class CMorphResourceManager : public TResourceManager<CMorph> {
public:
    class CMorphPAKFileData : public CPAKFileData {
    public:
        CMorphPAKFileData(unsigned int argument, unsigned int hash);  // the game never makes one
        virtual ~CMorphPAKFileData();
        virtual bool AllocateMemory(unsigned int size);
        virtual void FreeMemory();

        CMorph* m_morphs;  // 24
    };

    CMorphResourceManager(CMemoryManager& memory);
    virtual ~CMorphResourceManager();
    virtual CPAKFileData* LoadAndParsePAKFile(char* path, unsigned int argument, unsigned int hash);
    static void AsyncCallback(const void* data, unsigned int size, void* index);
    static void Install();
    static void Remove();
};

#endif
