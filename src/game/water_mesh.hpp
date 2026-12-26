#ifndef GAME_WATER_MESH_HPP
#define GAME_WATER_MESH_HPP
// CWaterMeshBase and CWaterMeshBaseResource: the surface of water. Several meshes can share one resource. Class and function names are from the PS2
// build; the order of the virtual functions is from the method tables. INFERRED: the names of the fields.
// Without #pragma interface: so the compiler makes the method tables in WaterMeshBaseResource.cpp.
#include "game/mesh.hpp"

class CActor;
class CLevel;
class CWaterMeshBase;
class Iff;
namespace Intersection {
struct CContact;
}

// One point of the grid of 17 by 17. A vector4 in the PS2 build
struct CWaterPoint {
    CWaterPoint() {}

    vector3 m_normal;
    float m_height;       // 12
};

class CWaterMeshBaseResource {
public:
    CWaterMeshBaseResource(Iff* iff, CWaterMeshBase* mesh);
    CWaterMeshBaseResource(CWaterMeshBase* mesh);
    int IsRealVertex(const short* grid, int x, int z) const;             // it or a neighbour is a vertex of the surface
    int IsRealVertex(const short* grid, int x, int z, int limit) const;  // the same for the vertices below a limit

    int m_material;                 // 0: -1 for none
    int m_references;               // 4
    CWaterMeshBase* m_mesh;         // 8: that is drawn now
    unsigned short* m_rows;         // 12: the first vertex of each row
    unsigned int m_renderCount;     // 16
    int m_count;                    // 20
    vector3* m_vertices;            // 24
    unsigned char m_phases[256];    // 28: 16 rows of 16; the place in the sine table
    float unknown284;
    float m_viscosity;              // 288: the speed of the waves
    float m_dampening;              // 292
    float m_perturbation;           // 296: the height of the waves
    int m_width;                    // 300
    int m_height;                   // 304
    int unknown308;

    // 312: the virtual functions
    virtual void Load(Iff* iff, signed char deferred) = 0;                                                    // 1
    virtual void Update(float time);                                                                          // 2
    virtual void CreateWaterSurfaces(const CLevel& level, const matrix4& world, int detail, float scale);     // 3
    virtual void UpdateWaterPosition(float time);                                                             // 4
    virtual void Render(const matrix4& world, float alpha, const CMesh::CTimers* timers);                     // 5
    virtual ~CWaterMeshBaseResource();                                                                        // 6
    virtual void SetProperties(float viscosity, float dampening, float perturbation, int width, int height);  // 7
    virtual void Initialize();                                                                                // 8
    virtual void Destroy();                                                                                   // 9
    virtual int CollideVertex(int& vertex, Intersection::CContact& contact, const vector3& from, const vector3& to, float radius) const = 0;  // 10
    virtual int SnapPointToSurface(vector3& point) const = 0;                                                 // 11
    virtual void PerturbSurface(const vector3& point, float strength) = 0;                                    // 12
    virtual const void* GetDeferredRender() = 0;                                                              // 13
    virtual void CreatePlatformWaterSurfaces(const short* grid) = 0;                                          // 14
    virtual void UpdatePlatformWaterSurfaces(const CWaterPoint* points) = 0;                                  // 15
};

// The method table goes on after the one of CMesh.
class CWaterMeshBase : public CMesh {
public:
    CWaterMeshBase();
    virtual ~CWaterMeshBase();                                               // 1
    virtual void Update(float time, float* from, float* to);                 // 2
    virtual void Render(const matrix4& matrix, float alpha);                 // 3
    virtual int GetMaterialCount() const;                                    // 6
    virtual int GetMaterial(int part) const;                                 // 7
    virtual void Load(Iff* iff, signed char deferred) = 0;                   // 48
    virtual void SetProperties(const CActor* actor, int width, int height);  // 49
    virtual void SetMaterial(int material);                                  // 50
    virtual int CollideVertex(Intersection::CContact& contact, const vector3& from, const vector3& to, float radius) const;  // 51
    virtual int SnapPointToSurface(vector3& point) const;                    // 52
    virtual void PerturbSurface(const vector3& point, float strength);       // 53

    CWaterMeshBaseResource* m_resource;  // 92
};

#ifdef TARGET_GC
typedef char CWaterMeshBaseResource_has_316_bytes[sizeof(CWaterMeshBaseResource) == 316 ? 1 : -1];
typedef char CWaterMeshBase_has_96_bytes[sizeof(CWaterMeshBase) == 96 ? 1 : -1];
#endif

#endif
