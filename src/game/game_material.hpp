#ifndef GAME_GAME_MATERIAL_HPP
#define GAME_GAME_MATERIAL_HPP
#pragma interface
#include "game/scene_materials_types.hpp"

// CGameMaterial: a material that makes the steps of the player loud
class CGameMaterial : public CMaterial {
public:
    CGameMaterial(const char* name);
    virtual ~CGameMaterial();
    virtual void Apply2(const CActor& self, CActor& other);
    virtual int ParseProperty(CTextFileParser& parser);

    // INFERRED: retail loads the constant as it does for an expanded function
    void Initialize() { m_noise = 0.0f; }

    float m_noise;  // 48: property "Noise"
};

#endif
