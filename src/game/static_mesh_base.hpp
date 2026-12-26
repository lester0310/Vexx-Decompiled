#ifndef GAME_STATIC_MESH_BASE_HPP
#define GAME_STATIC_MESH_BASE_HPP
// CStaticMeshBase: the part of a mesh without a skeleton that is the same on all consoles. Class and function names are from the PS2 build.
// StaticMeshBase.cpp writes the method table.
#include "game/mesh_resource.hpp"
#pragma interface

class CStaticMeshResource;

class CStaticMeshBase : public CMesh {
public:
    CStaticMeshBase(CMeshResource* resource);
#ifdef STATIC_MESH_BASE_SOURCE
    // Only StaticMeshBase.cpp declares it. The original class has no destructor of its own, and retail keeps the one that the compiler makes at
    // 0x8025660C, among the shared copies of inline functions; without this line the compiler would write another copy next to the method table.
    virtual ~CStaticMeshBase();                                              // 1
#endif
    virtual void SetMaterialVisibility(int material, float visibility);      // 11
    virtual int GetLocalMaterialIndexByName(const char* name) const;         // 12

    CStaticMeshResource* m_resource;  // 92
};

#endif
