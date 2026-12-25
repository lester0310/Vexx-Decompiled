// Vexx (GJXP51): scene_paths_physics_suite
//
// INFERRED: a name such as field324, Slot76 or Argument1_... only tells the place: the byte offset of a field, the number of a virtual
// function or the position of an argument. The types come from how the code uses the values.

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
extern Data_lbl_802A9E90 lbl_802A9E90;
void sym_dl__19CGameClassAllocatorPv(Argument0_fn_80079B6C*);
void sym_dt__Q25x_std7stringsFv(int, int);
void fn_0x802235C0(int, int);
void fn_0x8022FE80(int, Local8___ct__6CPathsFv*);
void fn_800796C4(Argument0_fn_800796C4*);
void fn_800797D4(Argument0_fn_800796C4*, float, float, float);
void fn_80079BA0(Argument0_fn_800796C4*, float, float, float);
void fn_80079BD8(Argument0_fn_80079BD8*, int);
void fn_80079BE0(Argument0_fn_800796C4*, float, float, float);
void fn_80079BFC(Argument0_fn_80079BFC*, int);
void fn_80079C04(Argument0_fn_80079C04*, float);
void fn_8007A4B0(struct PerformanceGroups*);
void fn_80230170(int, int);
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
struct PathNode {
    int word0;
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
    quaternion Orientation() const { return orientation; }
    virtual ~PathNode();  // the virtual table pointer is at 168
    virtual int ParseProperty(struct Parser* parser);
};
typedef Items<PathNode*> PathNodes;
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
    void AddNode(PathNode* node);
    int NodeCount() const { return nodes.size(); }
    vector3 NodePosition(int index) const;
    vector3 NodeScale(int index) const;
    quaternion NodeOrientation(int index) const { return nodes[index]->Orientation(); }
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
    virtual PathNode* CreatePathNode();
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
int fn_800B9984(const CompiledParser*);
const char* fn_800B99F0(const Parser*);
Performance* sym_CreatePerformance(Parser*);
void fn_80230630(PerformanceGroup*, Performance* const&);
const char* DataFileName__5CGameCFPCc(const void*, const char*);
void NormalizePath__5CGameFRQ25x_std6string(String&);
void Print__7CDebugIFiPCce(void*, int, const char*, ...);
extern const char lbl_80261148[], lbl_802611C8[], lbl_802611D0[], lbl_802611D8[], lbl_802611E0[], lbl_80261388[], lbl_802612D0[], lbl_802612D8[], lbl_80261540[],
    lbl_8026154C[], lbl_8026159C[], lbl_80261658[], lbl_802A9E70[];
extern char lbl_80309C00[];
extern Game* _g_Game;
extern const char lbl_802612A0[], lbl_80261268[], lbl_802612B8[], lbl_8026161C[];
extern const char lbl_802610B8[], lbl_802610D4[], lbl_802610DC[], lbl_80260FF8[], lbl_802610E4[], lbl_80261028[];
extern int sym_Limiter;
extern char lbl_80309C16[];
float x_fmod__Fff(float, float);
void fn_80221FC0(PathNodes*, int);
void fn_8022FDB0(PathNodes*, PathNode* const&);
void CalculateSplineCoefficients__9CBasePathCFv(const Path*);
void fn_80078CB0(Path*);
PathNode* fn_800799C4(Parser*);
float x_sqrt__Ff(float);
void x_sincos__FfRfRf(float, float&, float&);
float Length__10quaternionCFv(const quaternion*);
quaternion fn_8022FEF8(const quaternion&, const quaternion&);
int GetPosition__5CPathCFfP7vector3P10quaternionP7vector3(const Path*, float, vector3*, quaternion*, vector3*);
void SetTime__9CPathNodeFf(PathNode*, float);
void fn_80079C20(PathNode*, float);
void fn_80079BB0(const PathNode*, vector3*);
void CalculateTimes__9CBasePathFv(Path*);
float fn_800789B4(const Path*, int, int);
void fn_8022FC70(Items<float>*, unsigned int, float);
int fn_80083248(const char*, Items<String*>*, Items<String*>*, int);
void fn_80230554(PerformanceGroups*, unsigned int, PerformanceGroup*);
int x_stricmp__FPCcT0(const char*, const char*);
void fn_8022FE70(PathNodes*);
void fn_0x8022FEA8(Items<Path*>*);
void fn_0x8022FD14(Items<Path*>*, int);
void fn_8022FE48(PathNodes*, const Empty&);
void fn_80079110(Path*);
void fn_8022F7F0(PathNodes*, int);
void __dl__19CGameClassAllocatorPv(void*);
const vector3* Position__9CPathNodeCFv(const PathNode*);
const vector3* GetPhyVelocity__15CSimpleParticle(const PathNode*) __asm__("sym_CSimpleParticle_GetPhyVelocity");
float x_atan2__Fff(float, float);
float x_sin__Ff(float);
int GetProperty__15CTextFileParserFPvPC9CProperty(Parser*, void*, const void*);
void fn_80127E18(Performance*, int);
void fn_80230620(PerformanceGroup*);
void fn_802306E4(PerformanceGroups*, const Empty&);
void fn_0x80223C28(Items<String*>*, const Empty&);
void fn_0x80223C50(Items<int>*, const Empty&);
void clear__Q25x_std7stringsFv(Items<String*>*);
void fn_0x802306A0(PerformanceGroups*);
void fn_8022FFB0(Items<Performance*>*, int);
void fn_8007A38C(PerformanceGroup*);
void fn_801285B8(Performance*);
void fn_80129A40(Performance*);
void fn_80129A44(Performance*, void*);
int fn_80129AC0(Performance*, float);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(const void*);
void fn_8005E254(PerformanceGroup*, void* actor);
int* fn_8023070C(Items<int>*, int*);
int* fn_802306B0(int*, int*, const int&);
void fn_0x8022A3EC(Items<int>*, const int&);
void fn_802305F8(Items<Performance*>*, const Empty&);
void LogWarning__5CGameFPCce(void*, const char*, ...);
void fn_80079E48(PerformanceGroup*, float);
int fn_80079F64(PerformanceGroups*, int);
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
inline PerformanceGroup::~PerformanceGroup() { fn_8007A38C(this); }
inline int PerformanceGroup::Start(void* argument) {
    int isStarted = 1;
    time = 0.0f;
    for (int i = 0; i < size(); ++i)
        fn_80129A44((*this)[i], argument);
    isPlaying = 1;
    return isStarted;
}
inline vector3 Path::NodePosition(int index) const { return *Position__9CPathNodeCFv(nodes[index]); }
inline int* Find(const Items<int>& items, const int& value) { return fn_802306B0(items.Begin(), items.End(), value); }
inline void Path::AddNode(PathNode* node) { fn_8022FDB0(&nodes, node); }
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
    if (sine < 0.001 && sine > -0.001)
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
    *this = fn_8022FEF8(turn, *this);
}
inline void quaternion::RotateY(float angle) {
    float sine, cosine;
    x_sincos__FfRfRf(angle * 0.5f, sine, cosine);
    quaternion turn;
    turn.y = sine;
    turn.w = cosine;
    turn.x = 0.0f;
    turn.z = 0.0f;
    *this = fn_8022FEF8(turn, *this);
}
inline void quaternion::RotateZ(float angle) {
    float sine, cosine;
    x_sincos__FfRfRf(angle * 0.5f, sine, cosine);
    quaternion turn;
    turn.z = sine;
    turn.w = cosine;
    turn.x = 0.0f;
    turn.y = 0.0f;
    *this = fn_8022FEF8(turn, *this);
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

extern "C" {
void CalculateSplineCoefficients__9CBasePathCFv(const Path* self) {
    int count = self->nodes.size();
    for (int i = 0; i < count; ++i) {
        PathNode* node = self->nodes[i];
        PathNode* next;
        if (i + 1 < count)
            next = self->nodes[i + 1];
        else if (self->type == 2)
            next = self->nodes[0];
        else
            next = node;
        float leaveBefore = (1.0f - node->tension) * (1.0f + node->continuity) * (1.0f + node->bias);
        float leaveAfter = (1.0f - node->tension) * (1.0f - node->continuity) * (1.0f - node->bias);
        float arriveBefore = (1.0f - next->tension) * (1.0f + next->continuity) * (1.0f - node->bias);
        float arriveAfter = (1.0f - next->tension) * (1.0f - next->continuity) * (1.0f + node->bias);
        vector3 before;
        vector3 start = *Position__9CPathNodeCFv(node);
        vector3 end = *Position__9CPathNodeCFv(next);
        vector3 after;
        if (i + 2 < count)
            after = self->NodePosition(i + 2);
        else
            after = end;
        if (self->type == 2)
            after = self->NodePosition((i + 2) % count);
        if (i > 0)
            before = self->NodePosition(i - 1);
        else
            before = start;
        if (self->type == 2) {
            int last = count - 1;
            before = self->NodePosition((i + last) % count);
        }
        vector3 leaving;
        leaving.x = (leaveBefore * (start.x - before.x) + leaveAfter * (end.x - start.x)) * 0.5f;
        leaving.y = (leaveBefore * (start.y - before.y) + leaveAfter * (end.y - start.y)) * 0.5f;
        leaving.z = (leaveBefore * (start.z - before.z) + leaveAfter * (end.z - start.z)) * 0.5f;
        vector3 arriving;
        arriving.x = (arriveBefore * (end.x - start.x) + arriveAfter * (after.x - end.x)) * 0.5f;
        arriving.y = (arriveBefore * (end.y - start.y) + arriveAfter * (after.y - end.y)) * 0.5f;
        arriving.z = (arriveBefore * (end.z - start.z) + arriveAfter * (after.z - end.z)) * 0.5f;
        CurveCoefficients(start, end, leaving, arriving, node->cubic, node->square, node->linear, node->constant);
    }
}

void CalculateTimes__9CBasePathFv(Path* self) {
    PathNode* node = 0;
    int count = self->nodes.size();
    if (count == 0)
        return;
    float time = 0.0f;
    int i;
    for (i = 0; i < count; ++i) {
        node = self->nodes[i];
        if (i != 0)
            time += node->duration;
        node->arriveTime = time;
        float leave = time + node->pause;
        node->leaveTime = leave;
        time = leave;
    }
    if (self->type == 3) {
        time -= node->pause;
        for (i = count - 1; i >= 0; --i) {
            node = self->nodes[i];
            if (i != count - 1)
                time += self->nodes[i + 1]->duration;
            node->returnArriveTime = time;
            float leave = time + node->pause;
            node->returnLeaveTime = leave;
            time = leave;
        }
        time -= node->pause;
    }
    if (self->type == 2)
        time += self->nodes[0]->duration;
    self->length = time;
}

int GetPosition__5CPathCFfP7vector3P10quaternionP7vector3(const Path* self, float time, vector3* position, quaternion* rotation, vector3* scale) {
    if (self->type == 1) {
        if (time >= self->length) {
            int last = self->nodes.size() - 1;
            *position = self->NodePosition(last);
            if (rotation && self->hasTurns)
                *rotation = self->NodeOrientation(last);
            if (scale && self->hasScales)
                *scale = self->NodeScale(last);
            return last;
        }
    } else
        time = x_fmod__Fff(time, self->length);
    int index = -1;
    int isReturning = 0;
    float start = 0.0f;
    float end = 0.0f;
    int count = self->nodes.size();
    int i = 0;
    if (count > 0) {
        do {
            PathNode* node = self->nodes[i];
            PathNode* next;
            int nextIndex;
            start = node->leaveTime;
            if (i < count - 1) {
                nextIndex = i + 1;
                next = self->nodes[nextIndex];
                end = next->arriveTime;
            } else if (self->type == 2) {
                nextIndex = 0;
                next = self->nodes[0];
                end = start + next->duration;
            } else {
                next = node;
                nextIndex = i;
                end = next->arriveTime;
            }
            if (time >= node->arriveTime && time < node->leaveTime) {
                *position = self->NodePosition(i);
                if (rotation && self->hasTurns)
                    *rotation = self->NodeOrientation(i);
                if (scale && self->hasScales)
                    *scale = self->NodeScale(i);
                return i;
            }
            if (time >= start && time < end) {
                index = i;
                break;
            }
            if (self->type == 3) {
                start = next->returnLeaveTime;
                end = node->returnArriveTime;
                if (time >= next->returnArriveTime && time < start) {
                    *position = self->NodePosition(nextIndex);
                    if (rotation && self->hasTurns)
                        *rotation = self->NodeOrientation(nextIndex);
                    if (scale && self->hasScales)
                        *scale = self->NodeScale(nextIndex);
                    return nextIndex;
                }
                if (time >= start && time < end) {
                    index = nextIndex;
                    isReturning = 1;
                    break;
                }
            }
        } while (++i < count);
    }
    if (index == -1) {
        *position = self->NodePosition(0);
        if (rotation && self->hasTurns)
            *rotation = self->NodeOrientation(0);
        if (scale && self->hasScales)
            *scale = self->NodeScale(0);
        return 0;
    }
    int nextIndex;
    if (!isReturning) {
        if (index < count - 1)
            nextIndex = index + 1;
        else if (self->type == 2)
            nextIndex = 0;
        else {
            *position = self->NodePosition(index);
            if (rotation && self->hasTurns)
                *rotation = self->NodeOrientation(index);
            if (scale && self->hasScales)
                *scale = self->NodeScale(index);
            return index;
        }
    } else {
        if (index > 0)
            nextIndex = index - 1;
        else {
            *position = self->NodePosition(index);
            if (rotation && self->hasTurns)
                *rotation = self->NodeOrientation(index);
            if (scale && self->hasScales)
                *scale = self->NodeScale(index);
            return index;
        }
    }
    PathNode* node = self->nodes[index];
    PathNode* next = self->nodes[nextIndex];
    PathNode* first = node;
    float part = (time - start) / (end - start);
    if (self->type == 3 && nextIndex < index) {
        node = next;
        next = first;
        part = 1.0f - part;
    }
    if (position)
        CurvePoint(position, part, node->cubic, node->square, node->linear, node->constant);
    if (rotation && self->hasTurns) {
        quaternion from = node->orientation;
        quaternion to = next->Orientation();
        *rotation = Blend(from, to, part);
    }
    if (scale && self->hasScales) {
        vector3 change;
        change = *GetPhyVelocity__15CSimpleParticle(next) - *GetPhyVelocity__15CSimpleParticle(node);
        *scale = change * part + *GetPhyVelocity__15CSimpleParticle(node);
    }
    return index;
}

vector3 UnitTangent__9CBasePathCFf(const Path* self, float time) {
    PathNode* node = 0;
    if (self->type == 1)
        time = Clamp(time, 0.0f, self->length);
    else {
        while (time < 0.0f)
            time += self->length;
        time = x_fmod__Fff(time, self->length);
    }
    int count = self->nodes.size();
    int isReturning = 0;
    PathNode* previous = 0;
    float part = 0.0f;
    for (int i = 0; node == 0 && i < count; ++i) {
        PathNode* current = self->nodes[i];
        int isLast = i == count - 1;
        if (time < current->arriveTime) {
            node = previous;
            part = (time - node->arriveTime) / (current->arriveTime - node->arriveTime);
        } else if (time <= current->leaveTime) {
            node = current;
            part = 0.0f;
        } else if (self->type == 2) {
            if (isLast) {
                node = current;
                part = (time - current->arriveTime) / (self->length - current->arriveTime);
            }
        } else if (self->type == 1) {
            if (isLast) {
                node = current;
                part = (time - current->arriveTime) / (self->nodes[0]->duration + current->leaveTime - current->arriveTime);
            }
        } else if (self->type == 3) {
            if (time >= current->returnLeaveTime) {
                node = previous;
                isReturning = 1;
                part = (time - node->returnArriveTime) / (current->returnArriveTime - node->returnArriveTime);
                part = 1.0f - part;
            }
        }
        previous = current;
    }
    part = Clamp(part, 0.0f, 1.0f);
    const vector3& cubic = node->cubic;
    const vector3& square = node->square;
    const vector3& linear = node->linear;
    vector3 tangent;
    tangent.x = (square.x * 2.0f * part + linear.x) + cubic.x * 3.0f * part * part;
    tangent.y = (square.y * 2.0f * part + linear.y) + cubic.y * 3.0f * part * part;
    tangent.z = (square.z * 2.0f * part + linear.z) + cubic.z * 3.0f * part * part;
    float length = x_sqrt__Ff(tangent.SquareLength());
    if (length > 0.0f)
        tangent *= 1.0f / length;
    else if (sym_Limiter > 0) {
        --sym_Limiter;
        LogWarning__5CGameFPCce(_g_Game, lbl_80261028);
    }
    if (isReturning)
        tangent.Negate();
    return tangent;
}

// The time of each node follows its place on the straight line from the first node to the last.
void fn_800785A0(Path* self) {
    const vector3& start = self->NodePosition(0);
    const vector3& end = self->NodePosition(self->NodeCount() - 1);
    vector3 direction = end - start;
    float length = x_sqrt__Ff(direction.SquareLength());
    direction *= 1.0f / length;
    float previous = 0.0f;
    for (int i = 0; i < self->nodes.size(); ++i) {
        PathNode* node = self->nodes[i];
        vector3 place = *Position__9CPathNodeCFv(node) - start;
        float time = Clamp(place.Dot(direction) / length, 0.0f, 1.0f);
        SetTime__9CPathNodeFf(node, Clamp(time - previous, 0.0f, 1.0f));
        previous = time;
    }
    CalculateTimes__9CBasePathFv(self);
}

void Unitize__9CBasePathFv(Path* self) {
    int i;
    int count = self->nodes.size();
    self->nodes[0]->distance = 0.0f;
    float total = 0.0f;
    for (i = 0; i < count - 1; ++i) {
        PathNode* node = self->nodes[i];
        PathNode* next = self->nodes[i + 1];
        float distance = 0.0f;
        vector3 position = *Position__9CPathNodeCFv(node);
        for (int step = 1; step <= 4; ++step) {
            vector3 place;
            float start = node->leaveTime;
            GetPosition__5CPathCFfP7vector3P10quaternionP7vector3(self, start + next->duration * (step * 0.25f), &place, 0, 0);
            distance += Distance(position, place);
            position = place;
        }
        next->distance = distance;
        total += distance;
    }
    for (i = 0; i < count; ++i)
        SetTime__9CPathNodeFf(self->nodes[i], self->nodes[i]->distance / total);
    CalculateTimes__9CBasePathFv(self);
}

float fn_800789B4(const Path* self, int index, int steps) {
    PathNode* node = self->nodes[index];
    int nextIndex = 0;
    if (index != self->nodes.size() - 1)
        nextIndex = index + 1;
    PathNode* next = self->nodes[nextIndex];
    vector3 position = *Position__9CPathNodeCFv(node);
    float distance = 0.0f;
    float step = next->duration / steps;
    float time = node->leaveTime + step;
    for (; steps > 0; --steps) {
        vector3 place;
        if (steps == 1)
            fn_80079BB0(next, &place);
        else
            GetPosition__5CPathCFfP7vector3P10quaternionP7vector3(self, time, &place, 0, 0);
        vector3 delta = place - position;
        distance += x_sqrt__Ff(delta.SquareLength());
        position = place;
        time += step;
    }
    return distance;
}

void fn_80078B3C(Path* self) {
    int count = self->nodes.size();
    Floats distances;
    fn_8022FC70(&distances, count, 0.0f);
    SetTime__9CPathNodeFf(self->nodes[0], 0.0f);
    fn_80079C20(self->nodes[0], 0.0f);
    for (int i = 1; i < count; ++i) {
        fn_80079C20(self->nodes[i], 0.0f);
        distances[i] = fn_800789B4(self, i - 1, 512);
    }
    for (int i = 0; i < count; ++i) {
        float distance = distances[i];
        SetTime__9CPathNodeFf(self->nodes[i], distance);
    }
    if (self->type == 2)
        SetTime__9CPathNodeFf(self->nodes[0], fn_800789B4(self, count - 1, 512));
    else if (self->type == 3)
        SetTime__9CPathNodeFf(self->nodes[0], fn_800789B4(self, 0, 512));
    CalculateTimes__9CBasePathFv(self);
}

void fn_80078CB0(Path* self) {
    int count = self->nodes.size();
    Floats distances;
    fn_8022FC70(&distances, count, 0.0f);
    SetTime__9CPathNodeFf(self->nodes[0], 0.0f);
    for (int i = 1; i < count; ++i)
        distances[i] = fn_800789B4(self, i - 1, 512);
    for (int i = 0; i < count; ++i) {
        float distance = distances[i];
        PathNode* node = self->nodes[i];
        if (node->duration != 0.0f)
            SetTime__9CPathNodeFf(node, distance / node->duration);
        else
            SetTime__9CPathNodeFf(node, distance);
    }
    if (self->type == 2)
        SetTime__9CPathNodeFf(self->nodes[0], fn_800789B4(self, count - 1, 512));
    else if (self->type == 3)
        SetTime__9CPathNodeFf(self->nodes[0], fn_800789B4(self, 0, 512));
    CalculateTimes__9CBasePathFv(self);
}

Path* CreateByParsing__5CPathFR15CTextFileParser(Parser* parser) {
    Path* path = _g_Game->CreatePath();
    const char* name = parser->Value();
    path->name = name;
    Print__7CDebugIFiPCce(lbl_80309C16, 0, lbl_802610B8, path->name.data);
    int depth = parser->Depth();
    parser->Next();
    while (!parser->IsAtEnd() && parser->Depth() >= depth + 1) {
        if (parser->Is(lbl_802610D4)) {
            fn_80221FC0(&path->nodes, parser->IntValue());
            parser->Next();
        } else if (parser->Is(lbl_802610DC)) {
            PathNode* node = fn_800799C4(parser);
            if (node)
                path->AddNode(node);
        } else if (path->ParseProperty(parser)) {
            parser->Message456(lbl_80260FF8);
            parser->Next();
        } else {
            parser->Message464(lbl_802610E4);
            parser->Next();
        }
    }
    CalculateSplineCoefficients__9CBasePathCFv(path);
    CalculateTimes__9CBasePathFv(path);
    if (path->word36 == 1)
        fn_80078CB0(path);
    return path;
}

Path* fn_80079078(const Items<Path*>* self, const char* name) {
    Path* found = 0;
    for (int i = 0; found == 0 && i < self->size(); ++i) {
        Path* path = (*self)[i];
        if (x_stricmp__FPCcT0(path->name.data, name) == 0)
            found = path;
    }
    return found;
}

void fn_80079110(Path* self) {
    self->type = 2;
    self->length = 0.0f;
}

void fn_80079128(Path* self) {
    while (self->nodes.End() > self->nodes.Begin()) {
        delete self->nodes.Back();
        fn_8022FE70(&self->nodes);
    }
}

int fn_800791A8(int argument0) {
    return reinterpret_cast<Argument0_fn_800791A8*>(argument0)->field8.DoArgument0_fn_800791A8_In80();
}

PathNode* sym_CBasePath_GetPoint(const Path* self, int index) {
    return self->nodes[index];
}

int GetType__9CBasePathCFv(Argument0_GetType__9CBasePathCFv* argument0) {
    return argument0->field4;
}

int fn_800791D8(const Path* self, const vector3* position) {
    int closest = -1;
    float distance = 0.0f;
    for (int i = 0; i < self->nodes.size(); ++i) {
        vector3 delta = *Position__9CPathNodeCFv(self->nodes[i]) - *position;
        float square = delta.SquareLength();
        if (closest < 0 || square < distance) {
            distance = square;
            closest = i;
        }
    }
    return closest;
}

int IsReturning__9CBasePathCFf(const Path* self, float time) {
    int isReturning = 0;
    if (self->type == 3) {
        while (time < 0.0f)
            time += self->length;
        while (time > self->length)
            time -= self->length;
        isReturning = time > self->nodes[self->nodes.size() - 1]->leaveTime;
    }
    return isReturning;
}

Path* fn_8007934C(Path* self) {
    Empty empty;
    fn_8022FE48(&self->nodes, empty);
    fn_80079110(self);
    PathFields* fields = reinterpret_cast<PathFields*>(self);
    fields->table = lbl_802A9E70;
    fields->name.data = static_cast<char*>(m_EmptyData__Q25x_std6string);
    fields->id = 0;
    fields->hasScales = 0;
    fields->hasTurns = 0;
    fields->isAbsolute = 0;
    fields->word36 = 0;
    return self;
}

void fn_800793BC(PathFields* self, int flags) {
    self->table = lbl_802A9E70;
    self->name.~String();
    fn_80079128(reinterpret_cast<Path*>(self));
    fn_8022F7F0(&self->nodes, 2);
    if (flags & 1)
        __dl__19CGameClassAllocatorPv(self);
}

int GetNextPosition__13CPathFollowerCFfP7vector3P10quaternionP7vector3(const Path* self, float time, vector3* position, quaternion* rotation, vector3* scale) {
    return GetPosition__5CPathCFfP7vector3P10quaternionP7vector3(self, time, position, self->hasTurns ? rotation : 0, self->hasScales ? scale : 0);
}

int fn_80079484(Path* self, Parser* parser) {
    int isUsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80261148))
        isUsed = 1;
    else if (parser->Is(lbl_802611C8)) {
        if (parser->ValueIs(lbl_802611D0)) {
            isUsed = 1;
            self->type = 1;
        } else if (parser->ValueIs(lbl_802611D8)) {
            isUsed = 1;
            self->type = 2;
        } else if (parser->ValueIs(lbl_802611E0)) {
            isUsed = 1;
            self->type = 3;
        }
    }
    return isUsed;
}

int sym_ct__6CPathsFv(int argument0) {
    Local8___ct__6CPathsFv local8;
    fn_0x8022FE80(argument0, &local8);
    return argument0;
}

void sym_dt__6CPathsFv(Items<Path*>* self, int flags) {
    while (!self->IsEmpty()) {
        delete self->Back();
        fn_0x8022FEA8(self);
    }
    fn_0x8022FD14(self, 2);
    if (flags & 1)
        operator delete(self);
}

Path* PathWithId__6CPathsCFi(const Items<Path*>* self, int id) {
    Path* found = 0;
    for (int i = 0; found == 0 && i < self->size(); ++i) {
        Path* path = (*self)[i];
        if (path->id == id)
            found = path;
    }
    return found;
}

void fn_800796C4(Argument0_fn_800796C4* argument0) {
    fn_80079BA0(argument0, 0.0f, 0.0f, 0.0f);
    fn_800797D4(argument0, 0.0f, 0.0f, 0.0f);
    fn_80079BE0(argument0, 1.0f, 1.0f, 1.0f);
    fn_80079C04(reinterpret_cast<Argument0_fn_80079C04*>(argument0), 2.0f);
    argument0->field72 = 0.0f;
    fn_80079BD8(reinterpret_cast<Argument0_fn_80079BD8*>(argument0), 0);
    fn_80079BFC(reinterpret_cast<Argument0_fn_80079BFC*>(argument0), 0);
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

void fn_800797D4(Argument0_fn_800796C4* argument0, float x, float y, float z) {
    PathNode* self = reinterpret_cast<PathNode*>(argument0);
    self->rotation.Set(x, y, z);
    vector3 angles;
    angles.x = x * 0.0174532925f;
    angles.y = y * 0.0174532925f;
    angles.z = z * 0.0174532925f;
    self->orientation.SetAngles(angles);
}

PathNode* fn_800799C4(Parser* parser) {
    PathNode* node = _g_Game->CreatePathNode();
    Print__7CDebugIFiPCce(lbl_80309C16, 0, lbl_802612A0);
    int depth = parser->Depth();
    parser->Next();
    while (!parser->IsAtEnd() && parser->Depth() >= depth + 1) {
        if (node->ParseProperty(parser)) {
            parser->Message456(lbl_80261268);
            parser->Next();
        } else {
            parser->Message464(lbl_802612B8);
            parser->Next();
        }
    }
    return node;
}

int fn_80079B30(Argument0_fn_80079B30* argument0) {
    argument0->field168 = reinterpret_cast<int>(&lbl_802A9E90);
    fn_800796C4(reinterpret_cast<Argument0_fn_800796C4*>(argument0));
    return reinterpret_cast<int>(argument0);
}

void fn_80079B6C(Argument0_fn_80079B6C* argument0, int argument1) {
    argument0->field168 = reinterpret_cast<int>(&lbl_802A9E90);
    if ((argument1 & 1) != 0) {
        sym_dl__19CGameClassAllocatorPv(argument0);
    }
}

void fn_80079BA0(Argument0_fn_800796C4* self, float x, float y, float z) {
    reinterpret_cast<PathNode*>(self)->position.Set(x, y, z);
}

void fn_80079BB0(const PathNode* self, vector3* position) {
    *position = self->position;
}

const vector3* Position__9CPathNodeCFv(const PathNode* self) {
    return &self->position;
}

void fn_80079BD8(Argument0_fn_80079BD8* argument0, int argument1) {
    argument0->field76 = argument1;
}

void fn_80079BE0(Argument0_fn_800796C4* self, float x, float y, float z) {
    reinterpret_cast<PathNode*>(self)->scale.Set(x, y, z);
}

int sym_CSimpleParticle_GetPhyVelocity(int argument0) {
    return argument0 + 28;
}

void fn_80079BFC(Argument0_fn_80079BFC* argument0, int argument1) {
    argument0->field80 = argument1;
}

void fn_80079C04(Argument0_fn_80079C04* argument0, float number1) {
    argument0->field56 = number1;
    if (!(number1 < 0.25f)) {
        return;
    }
    argument0->field56 = 0.25f;
}

void fn_80079C20(PathNode* argument0, float number1) {
    argument0->pause = number1;
}

void SetTime__9CPathNodeFf(PathNode* argument0, float number1) {
    argument0->duration = number1;
}

int fn_80079C30(PathNode* self, Parser* parser) {
    int isUsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, lbl_80261388)) {
        isUsed = 1;
        if (parser->Is(lbl_802612D0))
            self->isTurn = 1;
        else if (parser->Is(lbl_802612D8))
            self->isJump = 1;
    }
    return isUsed;
}

int sym_CPerformanceGroup_Load(PerformanceGroup* self, const char* name) {
    int isGood = 1;
    while (!self->IsEmpty()) {
        Performance* performance = self->Back();
        if (performance)
            fn_80127E18(performance, 3);
        fn_80230620(self);
    }
    CompiledParser parser;
    self->file = DataFileName__5CGameCFPCc(_g_Game, name);
    NormalizePath__5CGameFRQ25x_std6string(self->file);
    sym_OpenFile(&parser, self->file.data, 0);
    if (IsReady__23CCompiledTextFileParserCFv(&parser)) {
        GetNext__23CCompiledTextFileParserFv(&parser);
        while (!fn_800B9984(&parser)) {
            Parser& words = parser;
            if (words.Is(lbl_80261540)) {
                Performance* performance = sym_CreatePerformance(&words);
                if (performance)
                    fn_80230630(self, performance);
            } else {
                isGood = 0;
                Print__7CDebugIFiPCce(lbl_80309C00, 0, lbl_8026154C, fn_800B99F0(&words));
                GetNext__23CCompiledTextFileParserFv(&words);
            }
        }
    }
    return isGood;
}

void fn_80079E48(PerformanceGroup* self, float dt) {
    float time = dt * self->speed;
    self->isPlaying = 0;
    self->isDone = 0;
    for (int i = 0; i < self->size(); ++i) {
        Performance* performance = (*self)[i];
        void* actor = __opP6CActor__Ct8safe_ptr1Z6CActor(performance->actor);
        if (fn_80129AC0(performance, time) == 1 && actor)
            fn_8005E254(self, actor);
        self->isPlaying = self->isPlaying || performance->isRunning;
        self->isDone = self->isDone || performance->isDone;
    }
    if (self->isPlaying)
        self->time += time;
}

int fn_80079F64(PerformanceGroups* self, int index) {
    int isLoaded = (*self)[index] != 0;
    if (!isLoaded) {
        PerformanceGroup* group = new PerformanceGroup(self->names[index]->data);
        const char* file = self->files[index]->data;
        isLoaded = sym_CPerformanceGroup_Load(group, file);
        if (isLoaded)
            (*self)[index] = group;
        else {
            delete group;
            LogWarning__5CGameFPCce(_g_Game, lbl_8026159C, file);
        }
    }
    return isLoaded;
}

int fn_8007A0B4(PerformanceGroups* self, const char* file) {
    int count = 0;
    Clear(self);
    if (file && *file) {
        count = fn_80083248(file, &self->names, &self->files, 0);
        fn_80230554(self, count, 0);
        for (int i = 0; i < self->files.size(); ++i) {
            String& name = *self->files[i];
            name = DataFileName__5CGameCFPCc(_g_Game, name.data);
            NormalizePath__5CGameFRQ25x_std6string(*self->files[i]);
        }
        if (count <= 0)
            LogWarning__5CGameFPCce(_g_Game, lbl_8026161C, file);
    }
    return count;
}

int fn_8007A248(PerformanceGroups* self, int index, void* argument) {
    int isStarted = 0;
    if (Find(self->active, index) != self->active.End())
        LogWarning__5CGameFPCce(_g_Game, lbl_80261658, self->names[index]->data);
    else if (fn_80079F64(self, index)) {
        PerformanceGroup* group = (*self)[index];
        if (!group->isPlaying && group->Start(argument))
            isStarted = 1;
        if (isStarted)
            fn_0x8022A3EC(&self->active, index);
    }
    return isStarted;
}

void fn_8007A38C(PerformanceGroup* self) {
    while (!self->IsEmpty()) {
        Performance* performance = self->Back();
        if (performance)
            fn_80127E18(performance, 3);
        fn_80230620(self);
    }
}

PerformanceGroups* sym_CPerformanceGroups___ct(PerformanceGroups* self) {
    Empty empty0;
    fn_802306E4(self, empty0);
    Empty empty1;
    fn_0x80223C28(&self->names, empty1);
    Empty empty2;
    fn_0x80223C28(&self->files, empty2);
    Empty empty3;
    fn_0x80223C50(&self->active, empty3);
    return self;
}

void fn_8007A440(int argument0, int argument1) {
    fn_8007A4B0(reinterpret_cast<PerformanceGroups*>(argument0));
    fn_0x802235C0(argument0 + 48, 2);
    sym_dt__Q25x_std7stringsFv(argument0 + 32, 2);
    sym_dt__Q25x_std7stringsFv(argument0 + 16, 2);
    fn_80230170(argument0, 2);
    if ((argument1 & 1) != 0) {
        operator delete(reinterpret_cast<void*>(argument0));
    }
}

void fn_8007A4B0(PerformanceGroups* self) {
    Clear(self);
}

int fn_8007A564(const PerformanceGroups* self, const char* file) {
    int index = -1;
    for (int i = 0; index < 0 && i < self->size(); ++i) {
        if (x_stricmp__FPCcT0(self->files[i]->data, file) == 0)
            index = i;
    }
    return index;
}

void fn_8007A600(PerformanceGroups* self, int index) {
    PerformanceGroup* group = (*self)[index];
    for (int i = 0; i < group->size(); ++i) {
        Performance* performance = (*group)[i];
        fn_801285B8(performance);
        fn_80129A40(performance);
    }
    group->isPlaying = 0;
    group->isDone = 0;
}

void fn_8007A690(PerformanceGroups* self, float dt) {
    for (int* it = self->active.Begin(); it != self->active.End();) {
        PerformanceGroup* group = (*self)[*it];
        fn_80079E48(group, dt);
        if (group->isPlaying || group->isDone)
            ++it;
        else
            it = fn_8023070C(&self->active, it);
    }
}
}
