#ifndef GAME_GEOMETRY_RESOURCE_MANAGER_HPP
#define GAME_GEOMETRY_RESOURCE_MANAGER_HPP
// CGeometryResourceManager: loads the meshes. GeometryResourceManager.cpp writes the class tables.
// The file that includes this needs CMeshResource, ArgsList, KeyList and swoosh_tail_types.hpp first. INFERRED: the members.
#pragma interface
#include "game/resource_manager.hpp"
#pragma interface

class CGeometryResourceManager : public TResourceManager<CMeshResource> {
public:
    CGeometryResourceManager(CMemoryManager& memory);
    virtual ~CGeometryResourceManager();
    static void AsyncCallback(const void* data, unsigned int size, void* index);
    static void Install();
    static void Remove();

    ArgsList m_arguments;           // 76: the load arguments of entries whose file is on its way
    KeyList m_memoryKeys;           // 96
};

#endif
