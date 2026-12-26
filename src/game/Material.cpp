// Vexx (GJXP51) - game materials
// INFERRED: the file name, from the class.
// Range: 0x80070C98 - 0x800711DC. Owns .rodata 0x8026094C - 0x80260A90.

#pragma implementation "material.hpp"
#include "game/scene_materials_types.hpp"

extern "C" {
extern const char emptyText80260920[] __asm__("lbl_80260920");
}

extern "C" {
extern const char lbl_802608D8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80260904[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80260920[] = "";
extern const char lbl_80260924[] = "Filename not saved in release builds.";
}

// 0x80070C98 (596 bytes)
CMaterial* CMaterial::CreateByParsing(CTextFileParser& parser) {
    CMaterial* material = _g_Game->CreateMaterial(parser.Value());
    CBounceBehaviour bounce;
    lbl_80309C16.Print(0, "Loading material properties for '%s'...\n", material->name.c_str());
    int level = parser.Level();
    parser.GetNext();
    while (!parser.IsEnd() && parser.Level() >= level + 1) {
        if (material->ParseProperty(parser) || bounce.ParseProperty(parser)) {
            parser.PropertyFound(emptyText80260920);
            parser.GetNext();
        } else {
            parser.PropertyUnknown(emptyText80260920);
            parser.GetNext();
        }
    }
    if (!bounce.IsEmpty())
        material->bounce = new CBounceBehaviour(bounce);
    return material;
}

extern "C" {
extern const CProperty MemberProperties__9CMaterial[] = {
    {"Types", 4, 8, 0},
    {"Flags", 4, 12, 0},
    {"Friction", 13, 16, 0},
    {"Glow", 13, 20, 0},
    {"Damagees", 4, 24, 0},
    {"Damage", 13, 28, 0},
    {"Dk", 4, 32, 0},
    {"m_sp", 4, 40, 0},
    {0, 0, 0, 0},
};
// A string of the inline functions in a resource header, and constants of a removed function; nothing here reads them.
extern const char lbl_80260A4C[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_80260A74[] = {-1.0f, 0.0f, -1.0f, 0.0f};
}

// 0x80070EEC (116 bytes)
CMaterial::~CMaterial() {
    delete bounce;
    bounce = 0;
}

inline void Clear(CMaterial& material) {
    material.types = 0;
    material.flags = 0;
    material.friction = -1.0f;
    material.glow = 0.0f;
    material.damagees = 0;
    material.damage = 0.0f;
    material.damageKind = 0;
    material.bounce = 0;
    material.specular = 0;
}

// 0x80070F60 (132 bytes)
CMaterial::CMaterial(const char* materialName) {
    Clear(*this);
    name = materialName;
}

// 0x80070FE4 (80 bytes)
int CMaterial::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, MemberProperties__9CMaterial))
        found = 1;
    return found;
}

void CMaterial::Apply1(const CActor&, CActor&) const {}

// 0x80071038 (224 bytes)
void CMaterial::Apply2(const CActor&, CActor& other) const {
    if (other.IsType(damagees)) {
        float amount = damage * _g_Game->frameTime;
        if (amount > 0.0f && other.CanBeDamaged()) {
            CDamageInfo info(amount, damageKind);
            other.Damage(info, 1);
        } else if (amount < 0.0f)
            other.Heal(1, -amount, 0);
    }
}

// 0x80071118 (52 bytes)
CMaterials::CMaterials() {}

// 0x8007114C (144 bytes)
CMaterials::~CMaterials() {
    while (!list.empty()) {
        delete list.back();
        list.pop_back();
    }
}
