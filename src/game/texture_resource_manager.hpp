#ifndef GAME_TEXTURE_RESOURCE_MANAGER_HPP
#define GAME_TEXTURE_RESOURCE_MANAGER_HPP
// CTextureResourceManager: loads the textures. TextureResourceManager.cpp writes the class tables.
// The file that includes this needs x_bitmap and swoosh_tail_types.hpp first. INFERRED: Load and the members.
#pragma interface
#include "game/resource_manager.hpp"
#pragma interface

class CTextureResourceManager : public TResourceManager<x_bitmap> {
public:
    class CTexturePAKFileData : public CPAKFileData {
    public:
        CTexturePAKFileData(unsigned int argument, unsigned int hash);
        virtual ~CTexturePAKFileData();
        virtual bool AllocateMemory(unsigned int size);
        virtual void FreeMemory();
    };

    CTextureResourceManager(CMemoryManager& memory);
    virtual ~CTextureResourceManager();
    virtual void HandleObjectDeletion(unsigned int index);
    virtual CPAKFileData* LoadAndParsePAKFile(char* path, unsigned int argument, unsigned int hash);
    virtual x_bitmap* LookUp(unsigned int index);
    virtual void Load(unsigned int index, const char* path);
    static void AsyncCallback(const void* data, unsigned int size, void* index);
    static void Install();
};

// Retail has no separate copy of this function
#pragma interface "texture_resource_manager_inlines"
inline CTextureResourceManager::CTexturePAKFileData::CTexturePAKFileData(unsigned int argument, unsigned int hash) : CPAKFileData(argument, hash) {}
#pragma interface

#endif
