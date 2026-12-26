#ifndef GAME_EMIT_SHAPE_HPP
#define GAME_EMIT_SHAPE_HPP
#pragma interface

// The definition of an emitter and its progress over the points of a shape. Member names are descriptive.
#include "game/particle_types.hpp"

// One particle of an effect. INFERRED: the names of the members, and those of CEffect.
struct CEffectItem {
    CPartDef* m_pDef;           // 0
};
struct CEffectItemIterator {
    ListNode<CEffectItem>* position;
    CEffectItem& operator*() const { return position->value; }
};
struct CEffectItemList {
    int m_Words[3];
    CEffectItemIterator begin() __asm__("effectItemsBegin");
};
class CEffect {
public:
    int m_Word0;
    int m_Count;                // 4
    CEffectItemList m_Items;    // 8
};

// The width, the angle, the height or depth and a last number that depends on the shape
struct CShapeSize : vector3 {
    float w;
};

struct CEmitDef {
    enum ShapeType {
        kNoShape, kLine, kRect, kRectEdge, kTri, kTriEdge, kTriCenter, kCircle, kSphere, kSphereEdge, kBox, kBoxEdge,
        kCylinder, kCylinderSide, kCone, kConeSide, kConic, kConicSide, kEnagon, kEnagonSide, kPyramid, kPyramidSide
    };
    enum Flag { RandomInterval = 1, AlignToShape = 4, RandomPoint = 8, HasMatrix = 16, NeverCulled = 32 };

    const char* m_pName;        // 0
    int m_ShapeType;            // 4
    int m_Word8;
    unsigned int m_Count;       // 12: particles at one time, 0 for no limit
    unsigned int m_Total;       // 16: particles in all, 0 for no limit
    float m_MinDistance;        // 20: squared
    float m_MaxDistance;        // 24: squared, -1 for no limit
    int m_Word28;
    float m_Interval;           // 32
    float m_IntervalRandom;     // 36
    int m_EmitterCount;         // 40: emitters that use this now
    int m_Word44;
    float m_Chance;             // 48: above 0, the chance that a particle comes
    int m_Words52[2];
    CEffect* m_pEffect;         // 60
    CShapeSize m_Size;          // 64
    int m_Words80[10];
    matrix4 m_Matrix;           // 120
    unsigned int m_Points;      // 184: of the shape, 0 for random places
    float m_Angle;              // 188

    int IsSet(int flag) const __asm__("IsSet__8CEmitDefCFi");
    void SetFlag(int flag, int on) __asm__("SetFlag__8CEmitDefFii");
    // The definition of the particles of a simple emitter
    CPartDef* FirstParticle() const { return (*m_pEffect->m_Items.begin()).m_pDef; }
    unsigned int Count() const { return m_Count; }
    unsigned int Total() const { return m_Total; }
    float Interval() const { return m_Interval; }
};

// The progress of an emitter over the points of its shape: 100 bytes
class CEmitShapeData : public CGameClassAllocator {
public:
    float m_Spacing;            // 4
    float m_StepX;              // 8: or the step of the angle
    float m_StepY;              // 12
    float m_StepRadius;         // 16
    float m_Along;              // 20: the place on the edge
    float m_X;                  // 24
    float m_Z;                  // 28
    float m_Y;                  // 32: or the length of the edge
    float m_Angle;              // 36
    float m_Turn;               // 40
    float m_Radius;             // 44
    float m_BaseRadius;         // 48
    unsigned int m_Index;       // 52
    int m_Word56;
    unsigned int m_Column;      // 60
    unsigned int m_Columns;     // 64
    unsigned int m_Layer;       // 68
    unsigned int m_Layers;      // 72
    unsigned int m_Row;         // 76
    unsigned int m_Rows;        // 80
    unsigned int m_Point;       // 84
    unsigned int m_PointCount;  // 88
    int m_Word92;
    unsigned int m_Rings;       // 96
};

#endif
