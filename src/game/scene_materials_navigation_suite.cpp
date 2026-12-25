// Vexx (GJXP51) - ambient light volume, game materials
// Range: 0x800708D8 - 0x800711DC (2308 bytes, 19 functions).
// The class names CMaterial, CMaterials and CAmbientVolumeManager are from the game. CLightManager and the names of most members are INFERRED.

typedef unsigned int uint;
typedef __SIZE_TYPE__ size_t;

class CTextFileParser;
struct CProperty;

extern "C" {
extern const CProperty lbl_802609BC[];      // the properties of CMaterial
void* fn_8003C3E8(void* to, int value, int size, ...);
}
void x_memset(void* to, int value, int size) __asm__("x_memset__FPvii");
void* operator new[](size_t size) __asm__("__nwa__FUiPCci");

struct CDebugI {
    void Print(int level, const char* format, ...) __asm__("Print__7CDebugIFiPCce");
};

extern "C" {
extern CDebugI lbl_80309C16;
extern const char lbl_80260920[];           // ""
}

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
};
struct vector4 {
    float x, y, z, w;
    vector4() {}
    vector4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
    void Set(float x_, float y_, float z_, float w_) {
        x = x_;
        y = y_;
        z = z_;
        w = w_;
    }
};

class CGameClassAllocator {
public:
    void* operator new(size_t size);
    void operator delete(void* memory);
};

namespace x_std {
extern "C" char* m_EmptyData__Q25x_std6string;
class string {
public:
    string() : data(m_EmptyData__Q25x_std6string) {}
    ~string() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete();
    }
    string& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");
    const char* c_str() const { return data; }
private:
    char* data;
    void Delete() __asm__("Delete__Q25x_std6stringFv");
};

struct allocator {
    allocator() {}
};
}

#define UNUSED(n) virtual void unused##n();
#define UNUSED5(a, b, c, d, e) UNUSED(a) UNUSED(b) UNUSED(c) UNUSED(d) UNUSED(e)

// One cell of the tree of volumes.
struct CVolumeNode {
    char unknown0[32];
    int* data;                              // 32
    CVolumeNode* children[8];               // 36

    ~CVolumeNode();
};

class CLightManager;
typedef int (*IndexFunction)(CLightManager* self, int* data, int x, int y, int z);

class CLightManager {
public:
    int isEnabled;
    float unknown4;
    vector3 ambient;                        // 8
    vector3 direction;                      // 20
    int lightCount;                         // 32
    vector3 scale;                          // 36
    int id;                                 // 48
    int* volume;                            // 52
    vector3 lower;                          // 56
    vector3 upper;                          // 68
    float cellX, cellY, cellZ;              // 80
    int width;                              // 92
    int height;                             // 96
    int depth;                              // 100
    unsigned long long updateTime;          // 104
    vector4 lowerColor;                     // 112
    vector4 upperColor;                     // 128
    vector3 position;                       // 144
    int unknown156;
    CVolumeNode* root;                      // 160
    IndexFunction index;                    // 164
    // 168: table of virtual functions

    CLightManager();
    virtual ~CLightManager();                        // 1
    virtual void SetPosition();                      // 2
    virtual void SetLights();                        // 3
    virtual void SetMeshType();                      // 4
    virtual void Update();                           // 5
    virtual int GetLights();                         // 6
    virtual void Reset();                            // 7
    void DefaultVolume(int id);
};

class CActor;
class CDamageInfo {
public:
    CDamageInfo(float amount, int kind) __asm__("__11CDamageInfofi");
private:
    char unknown0[20];
};
class CActor {
public:
    char unknown0[52];
    uint types;                             // 52
    char unknown56[8];
    uint unknown64 : 18;
    uint isInvulnerable : 1;
    uint unknown64c : 13;
    char unknown68[540];
    // 608: table of virtual functions
    UNUSED5(1, 2, 3, 4, 5) UNUSED5(6, 7, 8, 9, 10) UNUSED5(11, 12, 13, 14, 15) UNUSED5(16, 17, 18, 19, 20)
    UNUSED5(21, 22, 23, 24, 25) UNUSED5(26, 27, 28, 29, 30) UNUSED5(31, 32, 33, 34, 35) UNUSED5(36, 37, 38, 39, 40)
    UNUSED5(41, 42, 43, 44, 45) UNUSED5(46, 47, 48, 49, 50) UNUSED5(51, 52, 53, 54, 55) UNUSED(56) UNUSED(57)
    virtual void Heal(int, float amount, int);                              // 58
    virtual void Damage(const CDamageInfo& info, int);                      // 59

    int CanBeDamaged() const { return !isInvulnerable; }
    bool IsType(uint mask) const { return (types & mask) != 0; }
};

class CTextFileParser {
public:
    // 0: table of virtual functions
    UNUSED(1) UNUSED(2) UNUSED(3)
    virtual int IsEnd();                                                    // 4
    virtual void GetNext();                                                 // 5
    virtual int Level();                                                    // 6
    UNUSED(7) UNUSED(8) UNUSED(9)
    virtual const char* Value();                                            // 10
    UNUSED(11) UNUSED(12) UNUSED(13) UNUSED(14) UNUSED(15)
    UNUSED5(16, 17, 18, 19, 20) UNUSED5(21, 22, 23, 24, 25) UNUSED5(26, 27, 28, 29, 30) UNUSED5(31, 32, 33, 34, 35)
    UNUSED5(36, 37, 38, 39, 40) UNUSED5(41, 42, 43, 44, 45) UNUSED5(46, 47, 48, 49, 50) UNUSED5(51, 52, 53, 54, 55) UNUSED(56)
    virtual void PropertyFound(const char* text);                           // 57
    virtual void PropertyUnknown(const char* text);                         // 58
    int GetProperty(void* object, const CProperty* properties) __asm__("GetProperty__15CTextFileParserFPvPC9CProperty");
};

class CBounceBehaviour {
public:
    int isSet;
    int unknown4[28];
    CBounceBehaviour() __asm__("fn_801008C4");
    int ParseProperty(CTextFileParser& parser) __asm__("fn_801015B4");
    int IsEmpty() const { return !isSet; }
};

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
    virtual void Apply(CActor& self, CActor& other); // 2
    virtual void Apply2(const CActor& self, CActor& other);  // 3
    virtual int ParseProperty(CTextFileParser& parser);      // 4
    static CMaterial* CreateByParsing(CTextFileParser& parser);
};

class CGame {
public:
    char unknown0[132];
    float frameTime;                        // 132
    char unknown136[124];
    // 260: table of virtual functions
    UNUSED5(1, 2, 3, 4, 5) UNUSED5(6, 7, 8, 9, 10) UNUSED5(11, 12, 13, 14, 15) UNUSED5(16, 17, 18, 19, 20)
    UNUSED5(21, 22, 23, 24, 25) UNUSED(26)
    virtual CMaterial* CreateMaterial(const char* name);                    // 27
};
extern CGame* _g_Game;

namespace x_std {
class materials_base {
public:
    allocator alloc;
    CMaterial** first;                      // 4
    CMaterial** last;                       // 8
    CMaterial** capacity;                   // 12

    materials_base(const allocator& a = allocator());
    ~materials_base();
    void pop_back() __asm__("fn_8022DCB8");
    bool empty() const { return !(last > first); }
    CMaterial*& back() { return *(last - 1); }
};
}
class CMaterials {
public:
    x_std::materials_base list;
    CMaterials();
    ~CMaterials();
};

// 0x800708D8 (264 bytes)
CLightManager::CLightManager()
    : isEnabled(1), unknown4(0.0f), ambient(0.0f, 0.0f, 0.0f), direction(0.0f, 0.0f, 0.0f), lightCount(0), scale(1.0f, 1.0f, 1.0f),
      id(0), volume(0), lower(0.0f, 0.0f, 0.0f), upper(0.0f, 0.0f, 0.0f),
      cellX(0.0f), cellY(0.0f), cellZ(0.0f), width(0), height(0), depth(0), updateTime(0),      lowerColor(0.0f, 0.0f, 0.0f, 0.0f), upperColor(0.0f, 0.0f, 0.0f, 0.0f), position(0.0f, 0.0f, 0.0f), unknown156(1), root(0) {
}

extern "C" int fn_80070BF8(CLightManager* self, int* data, int x, int y, int z);

// 0x800709E0 (280 bytes)
void CLightManager::Reset() {
    lower.x = 0.0f;
    lower.y = 0.0f;
    lower.z = 0.0f;
    upper.x = 1.0f;
    upper.y = 1.0f;
    upper.z = 1.0f;
    lowerColor.x = 0.0f;
    lowerColor.y = 0.0f;
    lowerColor.z = 0.0f;
    lowerColor.w = 0.0f;
    upperColor.x = 1.0f;
    upperColor.y = 1.0f;
    upperColor.z = 1.0f;
    upperColor.w = 1.0f;
    width = 4;
    height = 4;
    depth = 4;
    unknown156 = 1;
    index = fn_80070BF8;
    if (root) {
        delete root;
        root = 0;
    }
    delete[] volume;
    volume = new int[width * width * width];
    x_memset(volume, 255, width * width * width * 4);
    isEnabled = 0;
    ambient.Set(0.0f, 0.0f, 0.0f);
    lightCount = 0;
}

// 0x80070AF8 (124 bytes)
CLightManager::~CLightManager() {
    if (volume) {
        delete[] volume;
        volume = 0;
    }
    if (root) {
        delete root;
        root = 0;
    }
}

void CLightManager::SetPosition() {}
void CLightManager::SetLights() {}
void CLightManager::SetMeshType() {}
void CLightManager::Update() {}
int CLightManager::GetLights() { return 0; }

// 0x80070B8C (108 bytes)
void CLightManager::DefaultVolume(int volumeId) {
    if (volumeId == id)
        Reset();
    ambient.Set(0.1f, 0.1f, 0.1f);
    lightCount = 0;
}

// 0x80070BF8 (40 bytes)
extern "C" int fn_80070BF8(CLightManager* self, int* data, int x, int y, int z) {
    return data[z * (self->width * self->height) + y * self->width + x];
}

// 0x80070C20 (120 bytes)
CVolumeNode::~CVolumeNode() {
    for (uint i = 0; i < 8; ++i)
        delete children[i];
    delete[] data;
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
            parser.PropertyFound(lbl_80260920);
            parser.GetNext();
        } else {
            parser.PropertyUnknown(lbl_80260920);
            parser.GetNext();
        }
    }
    if (!bounce.IsEmpty())
        material->bounce = new CBounceBehaviour(bounce);
    return material;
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
    if (parser.GetProperty(this, lbl_802609BC))
        found = 1;
    return found;
}

void CMaterial::Apply(CActor&, CActor&) {}

// 0x80071038 (224 bytes)
void CMaterial::Apply2(const CActor&, CActor& other) {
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
