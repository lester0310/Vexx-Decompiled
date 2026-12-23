#ifndef GAME_SWOOSH_TYPES_HPP
#define GAME_SWOOSH_TYPES_HPP

// Swooshes: ribbons and tubes that follow a moving point.

class CLevel;
class CLoadParticle;
class CActor;

struct x_std_PlacementNewDummy;
void* operator new(unsigned int, x_std_PlacementNewDummy*);

// Map from a level to the first texture handle of a swoosh in that level.
struct TextureIndex {
    CLevel* level;
    int index;                      // 4
};
struct TextureIndexNode {
    TextureIndexNode* left;
    TextureIndexNode* right;        // 4
    TextureIndexNode* parent;       // 8
    TextureIndex value;             // 12
    int color;                      // 20
    TextureIndexNode(const TextureIndex& source);
    ~TextureIndexNode();
};
struct TextureIndexMap;
struct TextureIndexIterator {
    TextureIndexNode* node;
    TextureIndexMap* owner;
    TextureIndexIterator() : node(0), owner(0) {}
    TextureIndexIterator(TextureIndexNode* node_, TextureIndexMap* owner_) : node(node_), owner(owner_) {}
    TextureIndexIterator(const TextureIndexIterator& other) : node(other.node), owner(other.owner) {}
    bool operator!=(const TextureIndexIterator& other) const { return node != other.node; }
};
struct TextureIndexMap {
    char allocator;
    char compare;
    int words4[14];
    int count;                      // 60
};

enum SwooshShape { kShapeTube, kShapeRibbon };

class CSwooshDefinition {
public:
    char name[128];
    int verts;                      // 128: points of the cross section
    char textureName[256];          // 132
    float sizeStart;                // 388
    float sizeEnd;                  // 392
    float startAlphaAll;            // 396
    int fadeAll;                    // 400
    float timeFadeAll;              // 404
    float timeEndAll;               // 408
    float timeEndSeg;               // 412
    float timeFadeSeg;              // 416
    float texWidth;                 // 420
    float tiles;                    // 424
    unsigned int sideColorStart[8]; // 428: alpha, red, green, blue
    unsigned int sideColorEnd[8];   // 460
    int useRotate;                  // 492
    int useScale;                   // 496
    int useColor;                   // 500
    int useVertAlpha;               // 504
    int shape;                      // 508
    int texType;                    // 512
    int texBlendType;               // 516
    int type;                       // 520
    int playType;                   // 524
    float texFps;                   // 528
    unsigned int textureCount;      // 532
    float sampleFps;                // 536
    int useSplines;                 // 540
    int alignScreen;                // 544
    char hotpointName[128];         // 548
    TextureIndexMap textures;       // 676
    // The side colors as floats, set when the file has been read.
    float endRed[8];                // 740
    float startRed[8];              // 772
    float endGreen[8];              // 804
    float startGreen[8];            // 836
    float endBlue[8];               // 868
    float startBlue[8];             // 900
    float endAlpha[8];              // 932
    float startAlpha[8];            // 964
    int swipeType;                  // 996
    unsigned int textureBitset[2];  // 1000
};

// Lists of the swoosh code. An iterator has no copy constructor of its own.
template <class T> struct SwooshList {
    struct node {
        node* next;
        node* previous;
        T value;                    // 8
    };
    struct iterator {
        node* position;
        T& operator*() const { return position->value; }
        T* operator->() const { return &position->value; }
        iterator& operator++() {
            position = position->next;
            return *this;
        }
        bool operator!=(const iterator& other) const { return position != other.position; }
    };
    int words[5];
};
typedef SwooshList<CSwooshDefinition*> DefinitionList;

class CSwooshManager {
public:
    int count;
    DefinitionList definitions;     // 4
    CSwooshDefinition* AddSwooshDefinition();
    int LoadSwooshDefinitions(class CTextFile& file);
};

#endif
