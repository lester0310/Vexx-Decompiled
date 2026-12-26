#ifndef GAME_MATERIAL_HPP
#define GAME_MATERIAL_HPP
// CMaterial: what a surface does to the actors that touch it. Material.cpp writes the class table.
// scene_materials_types.hpp includes this after CGameClassAllocator, x_std::string and CBounceBehaviour.
#pragma interface

class CMaterial : public CGameClassAllocator {
public:
    x_std::string name;                     // 4: the base takes the first word
    int types;                              // 8
    int flags;                              // 12
    float friction;                         // 16
    float glow;                             // 20
    uint damagees;                          // 24: the types of actors that it hurts
    float damage;                           // 28: for each second; less than 0 heals
    int damageKind;                         // 32
    CBounceBehaviour* bounce;               // 36
    int specular;                           // 40
    // 44: table of virtual functions

    CMaterial(const char* name);
    virtual ~CMaterial();                            // 1
    virtual void Apply1(const CActor& self, CActor& other) const;  // 2
    virtual void Apply2(const CActor& self, CActor& other) const;  // 3
    virtual int ParseProperty(CTextFileParser& parser);      // 4
    static CMaterial* CreateByParsing(CTextFileParser& parser);
};

#endif
