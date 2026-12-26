#ifndef GAME_PROP_HPP
#define GAME_PROP_HPP
// CProp: an object of a level that only stands there and is drawn: a mesh with a place, but no actor.
// Class and function names are from the PS2 build. INFERRED: the member names, from the functions that use them.

#pragma interface  // Prop.cpp writes the method table

#include "game/actor.hpp"
#include "game/property_parser.hpp"

class CProp : public CGameClassAllocator {
public:
    // The number of props. INFERRED: the name of the class.
    struct CTotalCount {
        int m_count;
        int m_highest;
    };

    CProp(const CActorTypeInfo* typeInfo);
    virtual ~CProp();                                                        // 1
    virtual int ParseProperty(CTextFileParser& parser);                      // 2
    virtual void Setup();                                                    // 3
    virtual const CActor::dynamic_cast_info_type* dynamic_cast_info() const; // 4
    virtual void SetActorTypeInfo(const CActorTypeInfo* typeInfo);           // 5

    void RenderProp(float distance) const;  // the square of the distance
    void LoadGeometry();
    void RemoveActorTypeInfo();
    void RemoveRenderPlacement(CLevel& level);
    void SetRenderPlacement(CLevel& level);

    static CActor::dynamic_cast_info_type m_dynamic_cast_info;
    static const CProperty m_MemberProperties[];
    static CTotalCount m_TotalCount;

    char unknown4[8];                  // the base class takes the first 4 bytes
    float m_nearDistance;              // 12: the square; property "p_nd"
    float m_farDistance;               // 16: the square; property "p_md"
    float m_radius;                    // 20
    const CActorTypeInfo* m_typeInfo;  // 24
    unsigned char m_flags;             // 28: property "p_fl"
    matrix4 m_world;                   // 32
    int m_placement;                   // 96: in the render optimizer
    // 100: the method table
};

#endif
