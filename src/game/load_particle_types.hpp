#ifndef GAME_LOAD_PARTICLE_TYPES_HPP
#define GAME_LOAD_PARTICLE_TYPES_HPP
// Types of the particle definitions (CPartDef, CEmitDef, CEffect) and of their text file loader (CLoadParticle).
#include "game/safe_ptr.hpp"

extern "C" {
extern char* m_EmptyData__Q25x_std6string;
extern const unsigned int npos__Q25x_std6string;
}

namespace x_std {
// A pointer to the characters. The length and the capacity are in the two words before them.
class string {
public:
    char* data;

    string() : data(m_EmptyData__Q25x_std6string) {}
    string(const string& other) __asm__("__ct__Q25x_std6stringFRCQ25x_std6string");
    string(const char* text) __asm__("__ct__Q25x_std6stringFPCc");
    ~string() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete();
    }
    void Delete() __asm__("Delete__Q25x_std6stringFv");
    string& operator=(const string& other) __asm__("__as__Q25x_std6stringFRCQ25x_std6string");
    string& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");
    string& operator+=(const string& other) __asm__("__apl__Q25x_std6stringFRCQ25x_std6string");
    string& operator+=(const char* text) __asm__("__apl__Q25x_std6stringFPCc");
    string& append(const string& other, unsigned int start, unsigned int count) __asm__("append__Q25x_std6stringFRCQ25x_std6stringUiUi");
    void reserve(unsigned int count) __asm__("reserve__Q25x_std6stringFUi");
    void clear() __asm__("clear__Q25x_std6stringFv");
    int compare(const char* text) const __asm__("compare__Q25x_std6stringCFPCc");
    unsigned int rfind(const char* text, unsigned int start) const __asm__("rfind__Q25x_std6stringCFPCcUi");
    unsigned int rfind(char c, unsigned int start) const __asm__("rfind__Q25x_std6stringCFcUi");
    string& format(const char* text, ...) __asm__("x_format__Q25x_std6stringFPCce");
    const char* c_str() const { return data; }
    unsigned int length() const { return reinterpret_cast<const unsigned int*>(data)[-2]; }
    bool empty() const { return length() == 0; }
    bool operator!=(const char* text) const { return compare(text) != 0; }
    bool operator==(const char* text) const { return compare(text) == 0; }
};
string concatenate(const string& left, const char* right) __asm__("__pl__5x_stdFRCQ25x_std6stringPCc");
inline string operator+(const string& left, const char* right) { return concatenate(left, right); }
}

// The CRC of a name.
class CStringHash {
public:
    unsigned int value;
    CStringHash() {}
    CStringHash(int value_) : value(value_) {}
    CStringHash(const char* text) { *this = text; }
    CStringHash& operator=(const char* text) __asm__("__as__11CStringHashFPCc");
    CStringHash& operator=(const x_std::string& text) __asm__("__as__11CStringHashFRCQ25x_std6string");
};

// A word of flags.
class Flags {
public:
    unsigned int bits;
    int Get(unsigned int mask) const __asm__("IsSet__8CPartDefCFi");
    void Set(unsigned int mask, int on) __asm__("SetFlag__8CPartDefFii");
};

inline float Abs(float value) {
    return value < 0.0f ? -value : value;
}

struct Vector3 {
    float x, y, z;
    Vector3() {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) { x = x_; y = y_; z = z_; }
};

struct Vector4 {
    float x, y, z, w;
};

extern "C" void x_sincos__FfRfRf(float angle, float& sine, float& cosine);

struct Matrix4 {
    float m[4][4];
    void SetRotation(const Vector3& angles) {
        float sx, cx, sy, cy, sz, cz;
        x_sincos__FfRfRf(angles.x, sx, cx);
        x_sincos__FfRfRf(angles.y, sy, cy);
        x_sincos__FfRfRf(angles.z, sz, cz);
        float sxsz = sx * sz;
        float sxcz = sx * cz;
        m[0][0] = cy * cz + sy * sxsz;
        m[0][1] = cx * sz;
        m[0][2] = cy * sxsz - sy * cz;
        m[1][0] = sy * sxcz - sz * cy;
        m[1][1] = cx * cz;
        m[1][2] = sy * sz + sxcz * cy;
        m[2][0] = cx * sy;
        m[2][1] = -sx;
        m[2][2] = cx * cy;
        m[0][3] = m[1][3] = m[2][3] = m[3][0] = m[3][1] = m[3][2] = 0.0f;
        m[3][3] = 1.0f;
    }
    void Scale(const Vector3& scale) {
        m[0][0] *= scale.x;
        m[0][1] *= scale.x;
        m[0][2] *= scale.x;
        m[1][0] *= scale.y;
        m[1][1] *= scale.y;
        m[1][2] *= scale.y;
        m[2][0] *= scale.z;
        m[2][1] *= scale.z;
        m[2][2] *= scale.z;
    }
    void SetTranslation(const Vector3& position) {
        m[3][0] = position.x;
        m[3][1] = position.y;
        m[3][2] = position.z;
    }
};

struct Color {
    unsigned char r, g, b, a;
    Color() {}
    Color(int r_, int g_, int b_, int a_) { a = a_; r = r_; g = g_; b = b_; }
    void Fill(int value) { a = value; r = value; g = value; b = value; }
    void Set(const int& r_, const int& g_, const int& b_, const int& a_) { r = r_; g = g_; b = b_; a = a_; }
};

struct CLinks {
    int words[6];
    CLinks() __asm__("__ct__6CLinksFv");
    void ParseAndAddLinks(struct CPlainTextFileParser& parser, int context) __asm__("ParseAndAddLinks__6CLinksFR15CTextFileParserQ25CLink18ParsingContextType");
    ~CLinks();
};

struct CGeometry;
struct CSwooshDefinition;

// Definition of a particle, read from its text file.
struct CPartDef {
    Flags flags;                        // 0
    CStringHash name;                   // 4
    int priority;                       // 8
    int previousCount;                  // 12
    int previousSkip;                   // 16
    float speed;                        // 20
    Matrix4 firstMatrix;                // 24: made of the three vectors that follow
    Vector3 firstScale;                 // 88
    Vector3 firstRotate;                // 100
    Vector3 firstTranslate;             // 112
    float killTime;                     // 124
    Vector3 velocity;                   // 128
    Vector3 randomVelocity;             // 140
    float maxVelocity;                  // 152
    Vector3 acceleration;               // 156
    Vector3 firstRotation;              // 168
    Vector3 rotationSpeed;              // 180
    Vector3 rotation;                   // 192: acceleration of the rotation
    Vector3 randomFirstRotation;        // 204
    Vector3 randomRotationSpeed;        // 216
    float maxRotationSpeed;             // 228
    char bytes232[4];
    float oldestAge;                    // 236
    void* oldest;                       // 240
    int word244;                        // 244
    int word248;                        // 248
    float randomSpeed;                  // 252
    float randomKillTime;               // 256
    float mass;                         // 260
    float randomMass;                   // 264
    float drag;                         // 268
    float gravityRatio;                 // 272
    float randomGravityRatio;           // 276
    int ghostCount;                     // 280
    int align;                          // 284
    x_std::string swooshName;           // 288
    x_std::string textureName;          // 292
    int firstFrame;                     // 296
    int frameCount;                     // 300
    Vector3 textureScale;               // 304
    Vector3 vector316;                  // 316
    Vector3 randomTextureScale;         // 328
    float float340;                     // 340
    float framesPerSecond;              // 344
    float float348;                     // 348
    float fadeTime;                     // 352
    float fadeInTime;                   // 356
    int playType;                       // 360
    int textureAlign;                   // 364
    int textureBlend;                   // 368
    int colorPick;                      // 372
    int pulsePlay;                      // 376
    int colorRamp;                      // 380
    int drawOrder;                      // 384
    float pulsesPerSecond;              // 388
    Color color;                        // 392
    Color color2;                       // 396
    Color color3;                       // 400
    Color color4;                       // 404
    float color2Percent;                // 408
    float scaleNear;                    // 412
    float scaleFarDistance;             // 416
    float scaleNearDistance;            // 420
    float scaleFar;                     // 424
    float visibleNear;                  // 428
    float visibleFar;                   // 432
    unsigned int texturesUsed[2];       // 436: a bit per texture
    int word444;                        // 444
    CGeometry* geometry;                // 448
    x_std::string formulaTime;          // 452
    x_std::string formulaX;             // 456
    x_std::string formulaY;             // 460
    x_std::string formulaZ;             // 464
    x_std::string formulaRotationX;     // 468
    x_std::string formulaRotationY;     // 472
    x_std::string formulaRotationZ;     // 476
    x_std::string formulaScaleX;        // 480
    x_std::string formulaScaleY;        // 484
    x_std::string formulaScaleZ;        // 488
    x_std::string dropInFormula;            // 492
    x_std::string formulaRed;            // 496
    x_std::string formulaGreen;            // 500
    x_std::string formulaBlue;            // 504
    x_std::string formulaAlpha;            // 508
    void* linkedTime;                   // 512
    void* linkedX;                      // 516
    void* linkedY;                      // 520
    void* linkedZ;                      // 524
    void* linkedRotationX;              // 528
    void* linkedRotationY;              // 532
    void* linkedRotationZ;              // 536
    void* linkedScaleX;                 // 540
    void* linkedScaleY;                 // 544
    void* linkedScaleZ;                 // 548
    void* linked552;                    // 552
    void* linked556;                    // 556
    void* linked560;                    // 560
    void* linked564;                    // 564
    CLinks links;                       // 568: 24 bytes
    int firstTexture;                   // 592: index in the textures of the loader
    const float* frameTable;            // 596
    unsigned int framesPerSide;         // 600: a texture holds the square of this many frames
    Vector3 boundCenter;                // 604
    float boundRadius;                  // 616
    int word620;                        // 620
    float collisionRadius;              // 624
    int word628;                        // 628

    CPartDef();                         // __ct__8CPartDefFv
    ~CPartDef();                        // __dt__8CPartDefFv
    Vector3 Rotation() const { return rotation; }
    void SetFormulaTime(const char* text) { formulaTime = x_std::string(text); }
    void SetFormulaX(const char* text) { formulaX = x_std::string(text); }
    void SetFormulaY(const char* text) { formulaY = x_std::string(text); }
    void SetFormulaZ(const char* text) { formulaZ = x_std::string(text); }
    void SetFormulaRotationX(const char* text) { formulaRotationX = x_std::string(text); }
    void SetFormulaRotationY(const char* text) { formulaRotationY = x_std::string(text); }
    void SetFormulaRotationZ(const char* text) { formulaRotationZ = x_std::string(text); }
    void SetFormulaScaleX(const char* text) { formulaScaleX = x_std::string(text); }
    void SetFormulaScaleY(const char* text) { formulaScaleY = x_std::string(text); }
    void SetFormulaScaleZ(const char* text) { formulaScaleZ = x_std::string(text); }
    void SetFormulaRed(const char* text) { formulaRed = x_std::string(text); }
    void SetFormulaGreen(const char* text) { formulaGreen = x_std::string(text); }
    void SetFormulaBlue(const char* text) { formulaBlue = x_std::string(text); }
    void SetFormulaAlpha(const char* text) { formulaAlpha = x_std::string(text); }
    void SetTextureName(const x_std::string& text) { textureName = text; }
    void SetSwooshName(const x_std::string& text) { swooshName = text; }
    void SetFirstScale(const Vector3& vector) { firstScale = vector; }
    void SetFirstRotate(const Vector3& vector) { firstRotate = vector; }
    void SetFirstTranslate(const Vector3& vector) { firstTranslate = vector; }
    void SetVelocity(const Vector3& vector) { velocity = vector; }
    void SetRandomVelocity(const Vector3& vector) { randomVelocity = vector; }
    void SetAcceleration(const Vector3& vector) { acceleration = vector; }
    void SetFirstRotation(const Vector3& vector) { firstRotation = vector; }
    void SetRotationSpeed(const Vector3& vector) { rotationSpeed = vector; }
    void SetRotation(const Vector3& vector) { rotation = vector; }
    void SetRandomFirstRotation(const Vector3& vector) { randomFirstRotation = vector; }
    void SetRandomRotationSpeed(const Vector3& vector) { randomRotationSpeed = vector; }
    void SetTextureScale(const Vector3& vector) { textureScale = vector; }
    void SetVector316(const Vector3& vector) { vector316 = vector; }
    void SetRandomTextureScale(const Vector3& vector) { randomTextureScale = vector; }
    const Vector3& Vector316() const { return vector316; }
    // Number of textures for all the frames. The sum is taken before the `?`, so the result is only 0 or 1.
    int CountTextures() const {
        return (frameCount + firstFrame) / (framesPerSide * framesPerSide) + (frameCount + firstFrame) % (framesPerSide * framesPerSide) ? 1 : 0;
    }
    void StreamlineData();
    int LinkAllFormulae();
    // Numbers of the names in the text files. An unknown name gives the first number.
    static int GetAlignType(const char* name);  // GetAlignType__8CPartDefFPc
    static int GetPlayType(const char* name);  // GetPlayType__8CPartDefFPc
    static int GetTexAlignType(const char* name);  // GetTexAlignType__8CPartDefFPc
    static int GetTexBlendType(const char* name);  // GetTexBlendType__8CPartDefFPc
    static int GetColorPickType(const char* name);  // GetColorPickType__8CPartDefFPc
    static int GetColorRampType(const char* name);  // GetColorRampType__8CPartDefFPc
    static int GetPulsePlayType(const char* name);  // GetPulsePlayType__8CPartDefFPc
    static int GetDrawOrderType(const char* name);  // GetDrawOrderType__8CPartDefFPc
    void SetFramesPerTexture(int frames);  // SetFramesPerTexture__8CPartDefFi
    void ConsiderPossibleOldestParticle(void* particle, float age);  // ConsiderPossibleOldestParticle__8CPartDefFP9CParticlef
};

extern "C" {
int x_strcmp__FPCcT0(const char*, const char*);
char* x_strcpy__FPcPCc(char*, const char*);
int x_printf__FPCce(const char*, ...);
int x_sprintf__FPcPCce(char*, const char*, ...);
}

#endif
