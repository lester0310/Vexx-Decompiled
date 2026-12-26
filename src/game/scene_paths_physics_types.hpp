// Vexx (GJXP51) - types that path.cpp, path_node.cpp and performance_group.cpp share
// INFERRED: a name such as field324 or Slot76 only tells the place: the byte offset of a field or the number of a virtual function.
#ifndef GAME_SCENE_PATHS_PHYSICS_TYPES_HPP
#define GAME_SCENE_PATHS_PHYSICS_TYPES_HPP

struct Data_lbl_802A9E90;
struct Local8___ct__6CPathsFv;
struct Argument0_GetType__9CBasePathCFv;
struct Argument0_SetTime__9CPathNodeFf;
struct Argument0_fn_80079110;
struct Argument0_fn_800791A8;
struct Argument0_fn_800791A8_In8;
struct Argument0_fn_800796C4;
struct Argument0_fn_800796C4_In116;
struct Argument0_fn_800796C4_In128;
struct Argument0_fn_800796C4_In140;
struct Argument0_fn_800796C4_In152;
struct Argument0_fn_80079B30;
struct Argument0_fn_80079B6C;
struct Argument0_fn_80079BD8;
struct Argument0_fn_80079BFC;
struct Argument0_fn_80079C04;
struct Argument0_fn_80079C20;

struct Argument0_fn_800796C4_In116 {
    float field0;
    float field4;
    float field8;
    void DoArgument0_fn_800796C4_In1160();
};

struct Argument0_fn_800796C4_In152 {
    float field0;
    float field4;
    float field8;
    void DoArgument0_fn_800796C4_In1520();
};

struct Argument0_fn_800796C4_In140 {
    float field0;
    float field4;
    float field8;
    void DoArgument0_fn_800796C4_In1400();
};

struct Argument0_fn_800796C4_In128 {
    float field0;
    float field4;
    float field8;
    void DoArgument0_fn_800796C4_In1280();
};

struct Argument0_fn_800791A8_In8 {
    char unknown0[4];
    int field4;
    int field8;
    int DoArgument0_fn_800791A8_In80() const;
};

struct Data_lbl_802A9E90 {
    int field0;
};

struct Local8___ct__6CPathsFv {
    char unknown0[8];
};

struct Argument0_fn_80079BD8 {
    char unknown0[76];
    int field76;
};

struct Argument0_fn_80079BFC {
    char unknown0[80];
    int field80;
};

struct Argument0_fn_80079C04 {
    char unknown0[56];
    float field56;
};

struct Argument0_fn_80079B6C {
    char unknown0[168];
    int field168;
};

struct Argument0_fn_80079C20 {
    char unknown0[72];
    float field72;
};

struct Argument0_fn_80079B30 {
    char unknown0[168];
    int field168;
};

struct Argument0_GetType__9CBasePathCFv {
    char unknown0[4];
    int field4;
};

struct Argument0_SetTime__9CPathNodeFf {
    char unknown0[84];
    float field84;
};

struct Argument0_fn_800791A8 {
    char unknown0[8];
    Argument0_fn_800791A8_In8 field8;
};

struct Argument0_fn_80079110 {
    char unknown0[4];
    int field4;
    char unknown8[16];
    float field24;
};

struct Argument0_fn_800796C4 {
    char unknown0[60];
    float field60;
    float field64;
    float field68;
    float field72;
    char unknown76[8];
    float field84;
    float field88;
    float field92;
    float field96;
    float field100;
    float field104;
    float field108;
    float field112;
    Argument0_fn_800796C4_In116 field116;
    Argument0_fn_800796C4_In128 field128;
    Argument0_fn_800796C4_In140 field140;
    Argument0_fn_800796C4_In152 field152;
};

extern "C" {
extern Data_lbl_802A9E90 __vt__9CPathNode;
void sym_dl__19CGameClassAllocatorPv(void*);
void sym_dt__Q25x_std7stringsFv(int, int);
void __dt__Q25x_std32vector_i_Q25x_std12allocator_i__Fv(int, int);
void __ct__Q25x_std44vector_P5CPath_Q25x_std18allocator_P5CPath__FRCQ25x_std18allocator_P5CPath_(int, Local8___ct__6CPathsFv*);
void Initialize__9CPathNodeFv(Argument0_fn_800796C4*);
void SetRotation__9CPathNodeFfff(Argument0_fn_800796C4*, float, float, float);
void SetPosition__9CPathNodeFfff(Argument0_fn_800796C4*, float, float, float);
void SetUseRotation__9CPathNodeFi(Argument0_fn_80079BD8*, int);
void SetScale__9CPathNodeFfff(Argument0_fn_800796C4*, float, float, float);
void SetUseScale__9CPathNodeFi(Argument0_fn_80079BFC*, int);
void SetArrivalRadius__9CPathNodeFf(Argument0_fn_80079C04*, float);
void Clear__18CPerformanceGroupsFv(struct PerformanceGroups*);
void __dt__Q25x_std70vector_P17CPerformanceGroup_Q25x_std31allocator_P17CPerformanceGroup__Fv(int, int);
}

inline void Argument0_fn_800796C4_In116::DoArgument0_fn_800796C4_In1160() {
    (this)->field0 = 0.0f;
    (this)->field4 = 0.0f;
    (this)->field8 = 0.0f;
}
inline void Argument0_fn_800796C4_In152::DoArgument0_fn_800796C4_In1520() {
    (this)->field0 = 0.0f;
    (this)->field4 = 0.0f;
    (this)->field8 = 0.0f;
}
inline void Argument0_fn_800796C4_In140::DoArgument0_fn_800796C4_In1400() {
    (this)->field0 = 0.0f;
    (this)->field4 = 0.0f;
    (this)->field8 = 0.0f;
}
inline int Argument0_fn_800791A8_In8::DoArgument0_fn_800791A8_In80() const {
    return (this)->field8 - (this)->field4 >> 2;
}
inline void Argument0_fn_800796C4_In128::DoArgument0_fn_800796C4_In1280() {
    (this)->field0 = 0.0f;
    (this)->field4 = 0.0f;
    (this)->field8 = 0.0f;
}

// Types of this file. The names of members are INFERRED where the PS2 build has none.
struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float newX, float newY, float newZ) : x(newX), y(newY), z(newZ) {}
    vector3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    void Negate() {
        x = -x;
        y = -y;
        z = -z;
    }
    vector3 operator-(const vector3& other) const { return vector3(x - other.x, y - other.y, z - other.z); }
    float Dot(const vector3& other) const { return x * other.x + y * other.y + z * other.z; }
    float SquareLength() const { return x * x + y * y + z * z; }
    void Set(float newX, float newY, float newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }
};
inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 operator*(const vector3& a, float b) { return vector3(a.x * b, a.y * b, a.z * b); }
extern "C" void* m_EmptyData__Q25x_std6string;
struct String {
    char* data;
    String() : data(static_cast<char*>(m_EmptyData__Q25x_std6string)) {}
    ~String() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete();
    }
    void Delete() __asm__("Delete__Q25x_std6stringFv");
    String& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");
};
struct Empty {
    Empty() {}
};
template <class T> struct Items {
    Empty allocator;
    T* first;     // 4
    T* last;      // 8
    T* capacity;  // 12
    int size() const { return last - first; }
    T& operator[](int index) const { return *(first + index); }
    T* Begin() const { return first; }
    T* End() const { return last; }
    T& Back() { return *(last - 1); }
    int IsEmpty() const { return !(last > first); }
};
struct quaternion {
    float x, y, z, w;
    quaternion() {}
    quaternion(const vector3& axis, float newW);
    void SetIdentity() {
        x = y = z = 0.0f;
        w = 1.0f;
    }
    void Normalize();
    void RotateX(float angle);
    void RotateY(float angle);
    void RotateZ(float angle);
    // The turns are in radians: first around z, then x, then y.
    void SetAngles(const vector3& angles);
};
class CTextFileParser;
// Gives its classes their own new and delete.
class CGameClassAllocator {
public:
    void operator delete(void* object);

    int unknown0;
};
struct CPathNode : public CGameClassAllocator {
    vector3 position;  // 4
    vector3 rotation;  // 16: in degrees
    vector3 scale;     // 28
    quaternion orientation;  // 40
    float speed;       // 56
    float word60, word64, word68;
    float pause;       // 72
    int isTurn;        // 76
    int isJump;        // 80
    float duration;    // 84
    float arriveTime;  // 88
    float leaveTime;   // 92
    float returnArriveTime;  // 96
    float returnLeaveTime;   // 100
    float tension;     // 104
    float continuity;  // 108
    float bias;        // 112
    vector3 cubic;      // 116: the curve to the next node
    vector3 square;     // 128
    vector3 linear;     // 140
    vector3 constant;   // 152
    float distance;          // 164: from the node before

    CPathNode();

    // 168: the table of virtual functions (0x802A9E90)
    virtual ~CPathNode();                                // 1
    virtual int ParseProperty(CTextFileParser& parser);  // 2
};
static inline quaternion Orientation(const CPathNode* node) { return node->orientation; }
typedef Items<CPathNode*> PathNodes;
struct Path {
    int word0;
    int type;         // 4: 1 once, 2 loop, 3 there and back
    PathNodes nodes;  // 8
    float length;     // 24
    int hasScales, hasTurns, word36;
    char unknown40[12];
    String name;      // 52
    int id;           // 56
    int isAbsolute;   // 60
    int word64;
    void AddNode(CPathNode* node);
    int NodeCount() const { return nodes.size(); }
    vector3 NodePosition(int index) const;
    vector3 NodeScale(int index) const;
    quaternion NodeOrientation(int index) const { return ::Orientation(nodes[index]); }
    virtual ~Path();  // the virtual table pointer is at 68
    virtual int ParseProperty(struct Parser* parser);
};
// The fields of a path that its constructor and destructor write.
struct PathFields {
    int word0, word4;
    PathNodes nodes;   // 8
    float length;
    int hasScales, hasTurns, word36;
    char unknown40[12];
    String name;       // 52
    int id;
    int isAbsolute;
    int word64;
    const char* table;  // 68
};
struct Performance {
    char unknown0[28];
    int actor[4];   // 28: a weak pointer
    int isDone;     // 44
    int isRunning;  // 48
};
// The performances that play together.
struct PerformanceItems : Items<Performance*> {
    PerformanceItems(const Empty& newAllocator = Empty());
    ~PerformanceItems();
};
struct PerformanceGroup : PerformanceItems {
    int isPlaying;  // 16
    int isDone;     // 20
    float time;     // 24
    float speed;    // 28
    String name;    // 32
    String file;    // 36
    PerformanceGroup(const char* newName);
    ~PerformanceGroup();
    int Start(void* argument);
};
struct PerformanceGroups : Items<PerformanceGroup*> {
    Items<String*> names;  // 16
    Items<String*> files;  // 32
    Items<int> active;     // 48
};
struct Parser {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual int IsAtEnd();
    virtual void Next();
    virtual int Depth();
    virtual void Slot6();
    virtual void Slot7();
    virtual int IntValue();
    virtual const char* Value();
    virtual int Is(const char* name);
    virtual void Slot11();
    virtual int ValueIs(const char* value);
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Message456(const char* text);
    virtual void Message464(const char* text);
};
struct Game {
    char unknown0[260];
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual Path* CreatePath();
    virtual CPathNode* CreatePathNode();
};
// A parser that owns its file.
struct CompiledParser : Parser {
    int words[17];
    CompiledParser();
    ~CompiledParser();
};
extern "C" {
int sym_OpenFile(CompiledParser*, const char* name, int flags);
int IsReady__23CCompiledTextFileParserCFv(const CompiledParser*);
void GetNext__23CCompiledTextFileParserFv(Parser*);
int IsDone__23CCompiledTextFileParserCFv(const CompiledParser*);
const char* Name__23CCompiledTextFileParserCFv(const Parser*);
Performance* sym_CreatePerformance(Parser*);
void fn_80230630(PerformanceGroup*, Performance* const&);
const char* DataFileName__5CGameCFPCc(const void*, const char*);
void NormalizePath__5CGameFRQ25x_std6string(String&);
void Print__7CDebugIFiPCce(void*, int, const char*, ...);
struct CProperty {
    const char* name;
    int kind;
    int offset;
    const float* scale;
};
extern const char __vt__5CPath[];
extern char lbl_80309C00[];
extern Game* _g_Game;
extern char lbl_80309C16[];
float x_fmod__Fff(float, float);
void reserve__Q25x_std52vector_P9CPathNode_Q25x_std22allocator_P9CPathNode__FUi(PathNodes*, int);
void push_back__Q25x_std52vector_P9CPathNode_Q25x_std22allocator_P9CPathNode__FRCP9CPathNode(PathNodes*, CPathNode* const&);
void CalculateSplineCoefficients__9CBasePathCFv(const Path*);
void NormalizeBySpeed__9CBasePathFv(Path*);
CPathNode* CreateByParsing__9CPathNodeFR15CTextFileParser(Parser*);
float x_sqrt__Ff(float);
void x_sincos__FfRfRf(float, float&, float&);
float Length__10quaternionCFv(const quaternion*);
quaternion __ml__FRC10quaternionRC10quaternion(const quaternion&, const quaternion&);
int GetPosition__5CPathCFfP7vector3P10quaternionP7vector3(const Path*, float, vector3*, quaternion*, vector3*);
void SetTime__9CPathNodeFf(CPathNode*, float);
void SetStopTime__9CPathNodeFf(CPathNode*, float);
void GetPosition__9CPathNodeCFP7vector3(const CPathNode*, vector3*);
void CalculateTimes__9CBasePathFv(Path*);
float ApproximateSplineDistanceToNextNode__9CBasePathCFii(const Path*, int, int);
void resize__Q25x_std32vector_f_Q25x_std12allocator_f__FUif(Items<float>*, unsigned int, float);
int ReadKeyValuePairs__13TextKeyValuesFPCcRQ25x_std7stringsRQ25x_std7stringsi(const char*, Items<String*>*, Items<String*>*, int);
void resize__Q25x_std70vector_P17CPerformanceGroup_Q25x_std31allocator_P17CPerformanceGroup__FUiP17CPerformanceGroup(PerformanceGroups*, unsigned int, PerformanceGroup*);
int x_stricmp__FPCcT0(const char*, const char*);
void fn_8022FE70(PathNodes*);
void pop_back__Q25x_std44vector_P5CPath_Q25x_std18allocator_P5CPath__Fv(Items<Path*>*);
void __dt__Q25x_std44vector_P5CPath_Q25x_std18allocator_P5CPath__Fv(Items<Path*>*, int);
void fn_8022FE48(PathNodes*, const Empty&);
void fn_80079110(Path*);
void fn_8022F7F0(PathNodes*, int);
const vector3* Position__9CPathNodeCFv(const CPathNode*);
const vector3* GetPhyVelocity__15CSimpleParticle(const CPathNode*) __asm__("sym_CSimpleParticle_GetPhyVelocity");
float x_atan2__Fff(float, float);
float x_sin__Ff(float);
int GetProperty__15CTextFileParserFPvPC9CProperty(Parser*, void*, const void*);
void __dt__12CPerformanceFv(Performance*, int);
void pop_back__Q25x_std60vector_P12CPerformance_Q25x_std26allocator_P12CPerformance__Fv(PerformanceGroup*);
void __ct__Q25x_std70vector_P17CPerformanceGroup_Q25x_std31allocator_P17CPerformanceGroup__FRCQ25x_std31allocator_P17CPerformanceGroup_(PerformanceGroups*, const Empty&);
void __ct__Q25x_std62vector_PQ25x_std6string_Q25x_std27allocator_PQ25x_std6string__FRCQ25x_std27allocator_PQ25x_std6string_(Items<String*>*, const Empty&);
void __ct__Q25x_std32vector_i_Q25x_std12allocator_i__FRCQ25x_std12allocator_i_(Items<int>*, const Empty&);
void clear__Q25x_std7stringsFv(Items<String*>*);
void fn_0x802306A0(PerformanceGroups*);
void fn_8022FFB0(Items<Performance*>*, int);
void Clear__17CPerformanceGroupFv(PerformanceGroup*);
void RestorePerformerSettings__12CPerformanceFv(Performance*);
void fn_80129A40(Performance*);
void StartPlaying__12CPerformanceFR6CLevel(Performance*, void*);
int Update__12CPerformanceFf(Performance*, float);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(const void*);
void Trigger__26CPerformanceEndedLinkCauseFR17CPerformanceGroupR6CActor(PerformanceGroup*, void* actor);
int* erase__Q25x_std32vector_i_Q25x_std12allocator_i__FPi(Items<int>*, int*);
int* find_Pi_i___5x_stdFPiPiRCi(int*, int*, const int&);
void push_back__Q25x_std32vector_i_Q25x_std12allocator_i__FRCi(Items<int>*, const int&);
void fn_802305F8(Items<Performance*>*, const Empty&);
void LogWarning__5CGameFPCce(void*, const char*, ...);
void Update__17CPerformanceGroupFf(PerformanceGroup*, float);
int LoadGroup__18CPerformanceGroupsFi(PerformanceGroups*, int);
int sym_CPerformanceGroup_Load(PerformanceGroup*, const char*);
}
inline PerformanceItems::~PerformanceItems() { fn_8022FFB0(this, 2); }
inline PerformanceGroup::PerformanceGroup(const char* newName) {
    isPlaying = 0;
    time = 0.0f;
    speed = 1.0f;
    isDone = 0;
    name = newName;
}
inline PerformanceGroup::~PerformanceGroup() { Clear__17CPerformanceGroupFv(this); }
inline int PerformanceGroup::Start(void* argument) {
    int isStarted = 1;
    time = 0.0f;
    for (int i = 0; i < size(); ++i)
        StartPlaying__12CPerformanceFR6CLevel((*this)[i], argument);
    isPlaying = 1;
    return isStarted;
}
inline vector3 Path::NodePosition(int index) const { return *Position__9CPathNodeCFv(nodes[index]); }
inline int* Find(const Items<int>& items, const int& value) { return find_Pi_i___5x_stdFPiPiRCi(items.Begin(), items.End(), value); }
inline void Path::AddNode(CPathNode* node) { push_back__Q25x_std52vector_P9CPathNode_Q25x_std22allocator_P9CPathNode__FRCP9CPathNode(&nodes, node); }
inline vector3 Path::NodeScale(int index) const { return *GetPhyVelocity__15CSimpleParticle(nodes[index]); }
inline float Distance(const vector3& a, const vector3& b) {
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x_sqrt__Ff(x * x + y * y + z * z);
}
// A cubic curve a * t^3 + b * t^2 + c * t + d.
inline void CurvePoint(vector3* point, float t, const vector3& a, const vector3& b, const vector3& c, const vector3& d) {
    point->x = d.x + c.x * t + b.x * t * t + a.x * t * t * t;
    point->y = d.y + c.y * t + b.y * t * t + a.y * t * t * t;
    point->z = d.z + c.z * t + b.z * t * t + a.z * t * t * t;
}
// The curve from start to end with the given tangents.
inline void CurveCoefficients(const vector3& start, const vector3& end, const vector3& leaving, const vector3& arriving, vector3& a, vector3& b, vector3& c, vector3& d) {
    d.x = start.x;
    d.y = start.y;
    d.z = start.z;
    c.x = leaving.x;
    c.y = leaving.y;
    c.z = leaving.z;
    b.x = start.x * -3.0f + end.x * 3.0f - leaving.x * 2.0f - arriving.x;
    b.y = start.y * -3.0f + end.y * 3.0f - leaving.y * 2.0f - arriving.y;
    b.z = start.z * -3.0f + end.z * 3.0f - leaving.z * 2.0f - arriving.z;
    a.x = start.x * 2.0f - end.x * 2.0f + leaving.x + arriving.x;
    a.y = start.y * 2.0f - end.y * 2.0f + leaving.y + arriving.y;
    a.z = start.z * 2.0f - end.z * 2.0f + leaving.z + arriving.z;
}
inline float Clamp(float value, float low, float high) { return value <= low ? low : (value >= high ? high : value); }
struct Floats : Items<float> {
    Floats(const Empty& newAllocator = Empty());
    ~Floats();
};
inline quaternion::quaternion(const vector3& axis, float newW) : x(axis.x), y(axis.y), z(axis.z), w(newW) {}
// The rotation between a and b at a part of the way.
inline quaternion Blend(const quaternion& from, const quaternion& to, float part) {
    quaternion result;
    quaternion a = from;
    quaternion b = to;
    float cosine = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    if (cosine <= 0.0f) {
        b.x = -b.x;
        b.y = -b.y;
        b.z = -b.z;
        b.w = -b.w;
        cosine = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    }
    float sine = 1.0f - cosine * cosine;
    if (sine < 0.0f)
        sine = -sine;
    sine = x_sqrt__Ff(sine);
    if (sine < 0.001 && sine > -0.001)
        return a;
    float angle = x_atan2__Fff(sine, cosine);
    float turn = part * angle;
    float scale = 1.0f / sine;
    float first = x_sin__Ff(angle - turn) * scale;
    float second = x_sin__Ff(turn) * scale;
    result.x = first * a.x + second * b.x;
    result.y = first * a.y + second * b.y;
    result.z = first * a.z + second * b.z;
    result.w = first * a.w + second * b.w;
    return result;
}
inline void quaternion::Normalize() {
    float scale = 1.0f / Length__10quaternionCFv(this);
    x *= scale;
    y *= scale;
    z *= scale;
    w *= scale;
}
inline void quaternion::RotateX(float angle) {
    float sine, cosine;
    x_sincos__FfRfRf(angle * 0.5f, sine, cosine);
    quaternion turn;
    turn.x = sine;
    turn.w = cosine;
    turn.y = 0.0f;
    turn.z = 0.0f;
    *this = __ml__FRC10quaternionRC10quaternion(turn, *this);
}
inline void quaternion::RotateY(float angle) {
    float sine, cosine;
    x_sincos__FfRfRf(angle * 0.5f, sine, cosine);
    quaternion turn;
    turn.y = sine;
    turn.w = cosine;
    turn.x = 0.0f;
    turn.z = 0.0f;
    *this = __ml__FRC10quaternionRC10quaternion(turn, *this);
}
inline void quaternion::RotateZ(float angle) {
    float sine, cosine;
    x_sincos__FfRfRf(angle * 0.5f, sine, cosine);
    quaternion turn;
    turn.z = sine;
    turn.w = cosine;
    turn.x = 0.0f;
    turn.y = 0.0f;
    *this = __ml__FRC10quaternionRC10quaternion(turn, *this);
}
inline void quaternion::SetAngles(const vector3& angles) {
    SetIdentity();
    RotateZ(angles.z);
    RotateX(angles.x);
    RotateY(angles.y);
    Normalize();
}
inline void Clear(PerformanceGroups* self) {
    clear__Q25x_std7stringsFv(&self->names);
    clear__Q25x_std7stringsFv(&self->files);
    while (!self->IsEmpty()) {
        delete self->Back();
        fn_0x802306A0(self);
    }
}

#endif
