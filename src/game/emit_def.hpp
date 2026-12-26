#ifndef GAME_EMIT_DEF_HPP
#define GAME_EMIT_DEF_HPP
#pragma interface
// CEmitDef and CEffect: the definitions of an emitter and of an effect, read from their text files. Class and method names are from the PS2 build.
#include "game/load_particle_types.hpp"

extern "C" const char lbl_8026F708[];  // "_simpleadd"

struct CEmitDef {
    CStringHash name;               // 0
    int shape;                      // 4
    unsigned int flags;             // 8
    int maxParticles;               // 12
    int totalParticles;             // 16
    float minDistance;              // 20: squared
    float maxDistance;              // 24: squared; below 0 for the usual distance
    float firstDelay;               // 28
    float delay;                    // 32: time between two emissions
    float randomDelay;              // 36
    int word40;                     // 40
    float chanceToChange;           // 44: chance that a particle changes into the effect
    float chanceToEmit;             // 48
    CStringHash effectName;         // 52
    CStringHash simpleEffectName;   // 56
    struct CEffect* effect;         // 60
    Vector4 shapeSize;              // 64
    Vector3 scale;                  // 80
    Vector3 rotate;                 // 92
    Vector3 translate;              // 104
    int word116;
    Matrix4 matrix;                 // 120
    int points;                     // 184
    float randomAngle;              // 188
    CEmitDef();
    int getFlag(unsigned int mask) const __asm__("IsSet__8CEmitDefCFi");
    void setFlag(unsigned int mask, int on) __asm__("SetFlag__8CEmitDefFii");
    int GetFlag(unsigned int mask) const { return getFlag(mask); }
    void SetFlag(unsigned int mask, int on) { setFlag(mask, on); }
    void SetScale(const Vector3& v) { scale = v; }
    float GetDelay() const { return delay; }
    void SetNames(const x_std::string& name) {
        effectName = name;
        const x_std::string& simpleName = name + lbl_8026F708;
        simpleEffectName = simpleName;
    }
    const Vector3& GetScale() const { return scale; }
    const Vector3& GetRotate() const { return rotate; }
    const Vector3& GetTranslate() const { return translate; }
    void SetRotate(const Vector3& v) { rotate = v; }
    void SetTranslate(const Vector3& v) { translate = v; }
    void SetShapeSize(const Vector4& v) { shapeSize = v; }
    void Clear();
    void StreamlineData();
    static int GetShapeType(char* name);
};

// A particle definition with its emitter and place, as a part of an effect.
struct CEffectItem {
    CPartDef* partDef;              // 0
    CEmitDef* emitDef;              // 4
    int hasMatrix;                  // 8
    int word12;
    Matrix4 matrix;                 // 16
    Vector3 scale;                  // 80
    Vector3 rotate;                 // 92
    Vector3 translate;              // 104
    CEffectItem(CPartDef* partDef_, CEmitDef* emitDef_, int hasMatrix_, const Matrix4& matrix_, Vector3 scale_, Vector3 rotate_, Vector3 translate_) {
        partDef = partDef_;
        emitDef = emitDef_;
        hasMatrix = hasMatrix_;
        matrix = matrix_;
        scale = scale_;
        rotate = rotate_;
        translate = translate_;
    }
};

struct CEffectItemList {
    struct Allocator {
        Allocator() {}
    };
    CEffectItemList(const Allocator& allocator = Allocator()) __asm__(
        "__ct__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__FRCQ25x_std24allocator_11CEffectItem_");
    ~CEffectItemList();             // the destructor of x_std::list<CEffectItem>
    void push_back(const CEffectItem& item) __asm__("push_back__Q25x_std54list_11CEffectItem_Q25x_std24allocator_11CEffectItem__FRC11CEffectItem");

    int words[5];
};

struct CEffect {
    CStringHash name;               // 0
    unsigned int itemCount;         // 4
    CEffectItemList items;          // 8
    float cullRadius;               // 28
    CEffect();
    void Clear();
    void AddEffectItem(const CEffectItem& item);
};

#endif
