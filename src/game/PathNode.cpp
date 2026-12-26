// Vexx (GJXP51) - the nodes of a path
// INFERRED: the file name, from the class.
// Range: 0x800796C4 - 0x80079CE0. Owns .rodata 0x80261274 - 0x802614EC.
#include "game/scene_paths_physics_types.hpp"

extern "C" {
extern const char emptyText80261268[] __asm__("lbl_80261268");

extern "C" {
extern const char lbl_80261220[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026124C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80261268[] = "";
extern const float lbl_8026126C = 2.0f;
extern const float lbl_80261270 = 0.25f;
}

void Initialize__9CPathNodeFv(Argument0_fn_800796C4* argument0) {
    SetPosition__9CPathNodeFfff(argument0, 0.0f, 0.0f, 0.0f);
    SetRotation__9CPathNodeFfff(argument0, 0.0f, 0.0f, 0.0f);
    SetScale__9CPathNodeFfff(argument0, 1.0f, 1.0f, 1.0f);
    SetArrivalRadius__9CPathNodeFf(reinterpret_cast<Argument0_fn_80079C04*>(argument0), 2.0f);
    argument0->field72 = 0.0f;
    SetUseRotation__9CPathNodeFi(reinterpret_cast<Argument0_fn_80079BD8*>(argument0), 0);
    SetUseScale__9CPathNodeFi(reinterpret_cast<Argument0_fn_80079BFC*>(argument0), 0);
    argument0->field64 = 0.0f;
    argument0->field60 = 2.0f;
    argument0->field68 = 0.0f;
    argument0->field84 = 0.0f;
    argument0->field88 = 0.0f;
    argument0->field92 = 0.0f;
    argument0->field96 = 0.0f;
    argument0->field100 = 0.0f;
    argument0->field104 = 0.0f;
    argument0->field108 = 0.0f;
    argument0->field112 = 0.0f;
    argument0->field116.DoArgument0_fn_800796C4_In1160();
    argument0->field128.DoArgument0_fn_800796C4_In1280();
    argument0->field140.DoArgument0_fn_800796C4_In1400();
    argument0->field152.DoArgument0_fn_800796C4_In1520();
}

// Constants of a function that the original linker removed (the same as those of SetRotation__9CPathNodeFfff); nothing here reads them.
extern const float lbl_80261280[] = {0.0174532925f, 0.0f, 1.0f, 0.5f};

void SetRotation__9CPathNodeFfff(Argument0_fn_800796C4* argument0, float x, float y, float z) {
    CPathNode* self = reinterpret_cast<CPathNode*>(argument0);
    self->rotation.Set(x, y, z);
    vector3 angles;
    angles.x = x * 0.0174532925f;
    angles.y = y * 0.0174532925f;
    angles.z = z * 0.0174532925f;
    self->orientation.SetAngles(angles);
}

CPathNode* CreateByParsing__9CPathNodeFR15CTextFileParser(Parser* parser) {
    CPathNode* node = _g_Game->CreatePathNode();
    Print__7CDebugIFiPCce(lbl_80309C16, 0, "Loading path node...\n");
    int depth = parser->Depth();
    parser->Next();
    while (!parser->IsAtEnd() && parser->Depth() >= depth + 1) {
        if (node->ParseProperty(*reinterpret_cast<CTextFileParser*>(parser))) {
            parser->Message456(emptyText80261268);
            parser->Next();
        } else {
            parser->Message464("Path node property");
            parser->Next();
        }
    }
    return node;
}

}

CPathNode::CPathNode() {
    Initialize__9CPathNodeFv(reinterpret_cast<Argument0_fn_800796C4*>(this));
}

CPathNode::~CPathNode() {}

extern "C" {
void SetPosition__9CPathNodeFfff(Argument0_fn_800796C4* self, float x, float y, float z) {
    reinterpret_cast<CPathNode*>(self)->position.Set(x, y, z);
}

void GetPosition__9CPathNodeCFP7vector3(const CPathNode* self, vector3* position) {
    *position = self->position;
}

const vector3* Position__9CPathNodeCFv(const CPathNode* self) {
    return &self->position;
}

void SetUseRotation__9CPathNodeFi(Argument0_fn_80079BD8* argument0, int argument1) {
    argument0->field76 = argument1;
}

void SetScale__9CPathNodeFfff(Argument0_fn_800796C4* self, float x, float y, float z) {
    reinterpret_cast<CPathNode*>(self)->scale.Set(x, y, z);
}

int sym_CSimpleParticle_GetPhyVelocity(int argument0) {
    return argument0 + 28;
}

void SetUseScale__9CPathNodeFi(Argument0_fn_80079BFC* argument0, int argument1) {
    argument0->field80 = argument1;
}

// The properties of a path node.
extern const CProperty MemberProperties__9CPathNode[] = {
    {"Pos", 18, 4, 0},
    {"QRot", 20, 40, 0},
    {"Scale", 18, 28, 0},
    {"Tension", 13, 104, 0},
    {"Bias", 13, 108, 0},
    {"Continuity", 13, 112, 0},
    {"Time", 13, 84, 0},
    {"StopTime", 13, 72, 0},
    {"ArrivalRadius", 13, 56, 0},
    {"EnterTime", 13, 88, 0},
    {"ExitTime", 13, 92, 0},
    {"LAT", 13, 60, 0},
    {"CrX", 13, 64, 0},
    {"CrY", 13, 68, 0},
    {"ReverseEnterTime", 13, 96, 0},
    {"ReverseExitTime", 13, 100, 0},
    {"EnterTime", 13, 88, 0},
    {"SplineA", 18, 116, 0},
    {"SplineB", 18, 128, 0},
    {"SplineC", 18, 140, 0},
    {"SplineD", 18, 152, 0},
    {0, 0, 0, 0},
};

void SetArrivalRadius__9CPathNodeFf(Argument0_fn_80079C04* argument0, float number1) {
    argument0->field56 = number1;
    if (!(number1 < 0.25f)) {
        return;
    }
    argument0->field56 = 0.25f;
}

void SetStopTime__9CPathNodeFf(CPathNode* argument0, float number1) {
    argument0->pause = number1;
}

void SetTime__9CPathNodeFf(CPathNode* argument0, float number1) {
    argument0->duration = number1;
}

}

int CPathNode::ParseProperty(CTextFileParser& textParser) {
    Parser* parser = reinterpret_cast<Parser*>(&textParser);
    int isUsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, this, MemberProperties__9CPathNode)) {
        isUsed = 1;
        if (parser->Is("QRot"))
            isTurn = 1;
        else if (parser->Is("Scale"))
            isJump = 1;
    }
    return isUsed;
}
