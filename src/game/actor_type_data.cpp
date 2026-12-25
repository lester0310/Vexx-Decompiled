// Description of an actor type, read from an .atr file, 0x800D94D0 - 0x800DC15C.
// Class, method and member type names come from the PS2 build. Field names are INFERRED from the clauses that fill them.
typedef unsigned int uint;

class CLevel;
class CActor;
class CProp;
class CTextFileParser;
class CActorTypeInfo;
class CCollisionPart;

struct CProperty {
    const char* name;
    int type;
    int offset;
    int extra;
};

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    vector3 operator+(const vector3& v) const { return vector3(x + v.x, y + v.y, z + v.z); }
    vector3 operator-(const vector3& v) const { return vector3(x - v.x, y - v.y, z - v.z); }
    vector3 operator*(float s) const { return vector3(x * s, y * s, z * s); }
};
inline float LengthSquared(float x, float y, float z) { return x * x + y * y + z * z; }

extern "C" {
int x_stricmp__FPCcT0(const char*, const char*);
int x_strlen__FPCc(const char*);
void x_memset__FPvii(void*, int, int);
uint x_crc32__FPCUcUiUi(const char*, uint, uint);
float x_sqrt__Ff(float);
void CleanFileName__16CTreeFileManagerFPCcPc(const char*, char*);
void Print__7CDebugIFiPCce(const char*, int, const char*, ...);
extern const char lbl_80309C16[];
}

// Empty, but as a base class it takes the first word of an object with this compiler.
struct CGameClassAllocator {
    void* operator new(uint size);
    void operator delete(void* block);
};

namespace x_std {
template <class T> const T& max(const T& a, const T& b);
template <class I, class T> I find(I first, I last, const T& value);

class string {
public:
    string() : data(m_EmptyData) {}
    ~string() { if (data != m_EmptyData) Delete(); }
    string& operator=(const char* text);
    string& operator=(const string& other);
    string& operator+=(const char* text);
    string& operator+=(char c) { return append(1, c); }
    string& append(uint count, char c);
    string& append(const char* text, uint count);
    string& assign(uint count, char c);
    void reserve(uint count);
    void clear();
    const char* c_str() const { return data; }
    int length() const { return reinterpret_cast<const int*>(data)[-2]; }
private:
    void Delete();
    char* data;
    static char* m_EmptyData;
};

struct allocator { allocator() {} };

template <class T> class vector {
public:
    vector(const allocator& a = allocator());
    ~vector();
    T* begin() const { return first; }
    T* end() const { return last; }
    int size() const { return last - first; }
    bool empty() const { return !(last > first); }
    T& operator[](uint index) const { return first[index]; }
    T& back() const { return last[-1]; }
    void reserve(uint count);
    void resize(uint count, T value);
    void push_back(const T& value);
    void pop_back();
    T* erase(T* position);
private:
    allocator alloc;
    T *first, *last, *limit;
};

class strings {
public:
    strings(const allocator& a = allocator());
    ~strings();
private:
    int words[4];
};
}
using x_std::string;

// Reader of the clauses of a text file. The numbers of the virtual functions are the slots of the retail table.
class CTextFileParser {
public:
    virtual ~CTextFileParser();
    virtual const char* FileName();
    virtual int IsCompiled();
    virtual int AtEnd();
    virtual int GetNext();
    virtual int Depth();
    virtual void v7();
    virtual const char* Name();
    virtual int ChildCount();
    virtual const char* Value();
    virtual int Is(const char* name);
    virtual int IsNot(const char* name);
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual const char* RawData();
    virtual int RawDataLength();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual int GetFloat(float* value);
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual int GetString(string* value);
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual int Get(const char* name, float* value);
    virtual int Get(const char* name, int* value);
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual int Get(const char* name, string* value);
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void NoteFailure(const char* text) const;
    int GetProperty(void* object, const CProperty* properties);
};
class CPlainTextFileParser : public CTextFileParser {
public:
    CPlainTextFileParser(const char* fileName);
    virtual ~CPlainTextFileParser();
    virtual int GetNext();
    int Load(const char* text, int length);
private:
    char data[5308];
};
class CCompiledTextFileParser : public CTextFileParser {
public:
    CCompiledTextFileParser();
    virtual ~CCompiledTextFileParser();
    virtual int GetNext();
    int OpenStream(const void* data, int length);
private:
    char data[68];
};

class CLinks : public CGameClassAllocator {
public:
    CLinks();
    ~CLinks();
    void ParseAndAddLinks(CTextFileParser& parser, int context);
private:
    int data[5];
};

// Links of one animation: which file, and at what time they start.
class CAnimationLinks : public CGameClassAllocator {
public:
    CAnimationLinks() : crc(0), time(0.0f), links(0) {}
    ~CAnimationLinks() {
        if (links) {
            delete links;
            links = 0;
        }
    }
    uint crc;
    float time;
    CLinks* links;
};
class CAnimationLinksList : public x_std::vector<CAnimationLinks*> {};

class CHotPoint : public CGameClassAllocator {
public:
    CHotPoint(int bone, const vector3& position);
    int field4;
    int bone;
    vector3 position;
};
class CHotPoints {
public:
    CHotPoints();
    ~CHotPoints();
    int Count() const { return points.size(); }
    CHotPoint* Get(int index) const { return points[index]; }
    void Reserve(uint count);
    void Add(CHotPoint* point);
    void AddByParsing(CTextFileParser& parser);
    int FindIndex(const char* name) const;
private:
    x_std::vector<CHotPoint*> points;
};

class CCollisionPart {
public:
    class CPartInfo {
    public:
        CPartInfo();
        CCollisionPart* New() const;
        int ParseProperty(CTextFileParser& parser);
        bool IsMeshProxy() const { return (flags & 4) != 0; }
        vector3 position;
        vector3 size;
        short bone;
        short hotPoint;
        unsigned char type, flags;
        char field1E[6];
        string name;
    };
};
class CCollisionGeometry {
public:
    void Clear();
    void AddPart(CCollisionPart* part);
};

class CStringGroup {
public:
    void Compact(uint size, int count);
protected:
    const char* text;
};
class CIndexedStringGroup : public CStringGroup {
public:
    CIndexedStringGroup();
    ~CIndexedStringGroup();
    void Add(const char* text, uint value);
    const char* operator[](int index) const {
        int offset = offsets[index];
        return offset ? text + offset : 0;
    }
private:
    x_std::vector<int> offsets;
};

// Properties of an animation mode. The game creates them.
class CModeProperties {
public:
    char data[16];
    virtual ~CModeProperties();
    virtual int ParseProperty(CTextFileParser& parser);
};

class CActor {
public:
    void SetActorTypeInfo(const CActorTypeInfo* info);
    void ForceRefresh();
    void SetCollision(float radius, int type);
    void SetAnimationLinksList(CAnimationLinksList* list);
    char field0[164];
    CCollisionGeometry* collision;
    char fieldA8[24];
    float groundOffset;
    char fieldC4[412];
    char field260[1];
};
struct ActorVirtuals {
    char data[608];
    virtual void v1();
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45();
    virtual int ParseProperty(CTextFileParser& parser);
};
class CProp {
public:
    char data[100];
    virtual ~CProp();
    virtual int ParseProperty(CTextFileParser& parser);
};

class CGame {
public:
    const char* DataFileName(const char* name) const;
    void LogWarning(const char* format, ...);
    char field0[144];
    int time;
    char field94[112];
    virtual ~CGame();
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28();
    virtual CModeProperties* CreateModeProperties();
};
extern "C" CGame* _g_Game;

class CGeometry;
class CGeometryManager {
public:
    char data[72];
    virtual ~CGeometryManager();
    virtual void v2();
    virtual void v3();
    virtual CGeometry** Get(void* resource);
};
extern "C" {
extern CGeometryManager* gGeometryResourceManager;
void LoadResources__24CGeometryResourceManagerFPCciScb(void* handle, CGeometryManager*, const char* name, int, int, int);
void DelReference__38TResourceManager_18CGeometryResources_FUi(CGeometryManager*, void*);
void* CreateFromResource__11CMeshLoaderFP13CMeshResource(CGeometry*);
void Unload__11CMeshLoaderFP5CMesh(void*);
}
class CGeometryHandle {
public:
    CGeometryHandle(const char* name) { LoadResources__24CGeometryResourceManagerFPCciScb(this, gGeometryResourceManager, name, 0, 0, 0); }
    ~CGeometryHandle() { DelReference__38TResourceManager_18CGeometryResources_FUi(manager, resource); }
    CGeometry* Get() const { return *manager->Get(resource); }
private:
    void* resource;
    CGeometryManager* manager;
};

// Bone and offset of a hot point or of a collision part that has a bone.
struct CAttachPoint {
    int bone;
    vector3 position;
    CAttachPoint() : bone(-1) {}
};

struct CUserMode {
    int id;
    const char* name;
    int unused[6];
};

struct CAnimationStreamFileNames {
    string animation, morph;
};

class CActorTypeInfo : public CGameClassAllocator {
public:
    class CModeAnimation {
    public:
        float frequency;
        int index;
        int play;
        float scale;
        CModeAnimation() : frequency(0.0f), index(-1), play(0), scale(1.0f) {}
    };
    class CModeInformation : public CGameClassAllocator {
    public:
        CModeInformation() : properties(0) { field4 = 0; }
        ~CModeInformation() {
            if (properties) delete properties;
            properties = 0;
        }
        int field4;
        string name;
        x_std::vector<CModeAnimation> animations;
        CModeProperties* properties;
    };
    struct CAnimationBlendValues {
        int mode;
        float time;
        int finish;
        int field12;
        int valid;
        CAnimationBlendValues() : mode(0), time(0.0f), finish(0), field12(0), valid(0) {}
    };
    class CTransitionTarget {
    public:
        int field0;
        int mode;
        float time;
        int finish;
        int field10;
        string animation, name;
    };
    class CTransition : public CGameClassAllocator {
    public:
        int field4;
        x_std::vector<CTransitionTarget> targets;
        string name;
    };
    class CMorph : public CGameClassAllocator {
    public:
        string name, file;
        int field0C;                    // INFERRED: nothing here uses it, but the size of a CMorph is 16
    };

    CActorTypeInfo();
    ~CActorTypeInfo();
    void Setup();
    void SetupActor(CActor* actor) const;
    void SetupProp(CProp* prop) const;
    void ParseCollisionParts(CTextFileParser& parser);
    void ParseUserModes(CTextFileParser& parser);
    int RemoveReference(const CLevel* level);
    void LoadGeometry();
    void ParseVariables(CTextFileParser& parser);
    void ParseBounds(CTextFileParser& parser);
    void ParseAnimations(CTextFileParser& parser);
    void ParseDefaultAnimationBlendValues(CTextFileParser& parser);
    void ParseTransitions(CTextFileParser& parser);
    void ParseMorphs(CTextFileParser& parser);
    void ParseEventList(CTextFileParser& parser);
    void SetAnimationEventsListPtr(CActor* actor) const;
    void ParseGeneralLinks(CTextFileParser& parser);
    int ParseProperty(CTextFileParser& parser);
    void AddHotPoints(CTextFileParser& parser);
    int HasHotPoints() const;
    int HotPointCount() const;
    int FindHotPointIndex(const char* name) const;
    CHotPoint* HotPoint(int index) const;
    int AddReference() const;
    int RemoveReference() const;
    const CCollisionPart::CPartInfo* CollisionPartMeshProxyInfo() const;
    void AddReference(const CLevel* level) const;
    int GetMorphIndex(const char* name) const;

private:
    static const CProperty MemberProperties[];
    typedef x_std::vector<const CLevel*> LevelList;
    struct FileId {
        int value;
        FileId() : value(0) {}
    };
    void* geometry;
    CGeometryHandle* geometryHandle;
    FileId fileName;
    string name, meshName, codeName;
    x_std::strings actorInstances, cacheFiles;
    string variables;
    CAnimationLinksList* animationLinks;
    CHotPoints* hotPoints;
    CAttachPoint* attachPoints;
    x_std::vector<CAnimationStreamFileNames> animationFiles;
    x_std::vector<CModeInformation*> modes;
    int field6C, field70;
    CAnimationBlendValues blend;
    x_std::vector<CTransition*> transitions;
    int field98;
    x_std::vector<CMorph*> morphs;
    float groundOffset;
    vector3 scale;
    vector3 bounds[3];
    float radius;
    string splitRegion;
    x_std::vector<CCollisionPart::CPartInfo> collisionParts;
    CLinks* links;
    CUserMode* userModes;
    CIndexedStringGroup userModeNames;
    int isProp;
    mutable int references, referenceTime;
    mutable const CLevel* firstLevel;
    mutable LevelList* levels;
};

extern "C" {
// Strings of the inline functions in x_debug.hpp.
extern const char lbl_8026801C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80268048[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80268064[] = "Filename not saved in release builds.";
extern const char lbl_8026808C[] = "";
}

CActorTypeInfo::CActorTypeInfo() {
    animationLinks = 0;
    field70 = 0;
    field98 = 0;
    field6C = 0;
    groundOffset = 0.0f;
    hotPoints = 0;
    links = 0;
    scale.Set(1.0f, 1.0f, 1.0f);
    userModes = 0;
    attachPoints = 0;
    references = 0;
    referenceTime = 0;
    firstLevel = 0;
    levels = 0;
    isProp = 0;
    geometry = 0;
    geometryHandle = 0;
    radius = 0.0f;
}

void CActorTypeInfo::Setup() {
    int hotPointCount = 0;
    isProp = !x_stricmp__FPCcT0(codeName.c_str(), "Prop");
    int partCount = 0;
    for (uint i = 0; i < collisionParts.size(); ++i)
        if (collisionParts[i].bone >= 0) ++partCount;
    if (hotPoints) hotPointCount = hotPoints->Count();
    int count = hotPointCount + partCount;
    if (count) {
        attachPoints = new CAttachPoint[count];
        if (!hotPoints) hotPoints = new CHotPoints;
        for (int i = 0; i < hotPointCount; ++i) {
            attachPoints[i].bone = hotPoints->Get(i)->bone;
            attachPoints[i].position = hotPoints->Get(i)->position;
        }
        hotPoints->Reserve(count);
        int index = hotPointCount;
        for (uint i = 0; i < collisionParts.size(); ++i) {
            CCollisionPart::CPartInfo& part = collisionParts[i];
            if (part.bone >= 0) {
                CHotPoint* point = new CHotPoint(part.bone, part.position);
                hotPoints->Add(point);
                part.hotPoint = index;
                attachPoints[index].bone = part.bone;
                attachPoints[index].position = part.position;
                ++index;
            }
        }
    }
}

CActorTypeInfo::~CActorTypeInfo() {
    field6C = 0;
    while (!morphs.empty()) {
        delete morphs.back();
        morphs.pop_back();
    }
    while (!modes.empty()) {
        delete modes.back();
        modes.pop_back();
    }
    while (!transitions.empty()) {
        delete transitions.back();
        transitions.pop_back();
    }
    if (animationLinks) {
        while (animationLinks->end() > animationLinks->begin()) {
            delete animationLinks->back();
            animationLinks->pop_back();
        }
        delete animationLinks;
        animationLinks = 0;
    }
    delete[] userModes;
    userModes = 0;
    delete hotPoints;
    hotPoints = 0;
    delete links;
    links = 0;
    delete[] attachPoints;
    attachPoints = 0;
    delete levels;
    levels = 0;
    if (geometry) {
        Unload__11CMeshLoaderFP5CMesh(geometry);
        geometry = 0;
    }
    delete geometryHandle;
    geometryHandle = 0;
}

void CActorTypeInfo::SetupActor(CActor* actor) const {
    actor->SetActorTypeInfo(this);
    actor->groundOffset = groundOffset;
    actor->ForceRefresh();
    const char* text = variables.c_str();
    int length = variables.length();
    if (length) {
        if (*text == 1) {
            ++text;
            --length;
            CCompiledTextFileParser parser;
            parser.OpenStream(text, length);
            while (parser.GetNext())
                if (!reinterpret_cast<ActorVirtuals*>(actor)->ParseProperty(parser)) parser.NoteFailure("  Type default");
        } else {
            CPlainTextFileParser parser(0);
            const char* line = variables.c_str();
            const char* end = line + (variables.length() - 1);
            while (line <= end) {
                int lineLength = x_strlen__FPCc(line);
                if (lineLength > 0) {
                    parser.Load(line, lineLength);
                    if (!parser.GetNext() || !reinterpret_cast<ActorVirtuals*>(actor)->ParseProperty(parser))
                        parser.NoteFailure("  Type default");
                }
                line += lineLength + 1;
            }
        }
    }
    SetAnimationEventsListPtr(actor);
    if (collisionParts.end() > collisionParts.begin()) {
        actor->SetCollision(0.0f, 0);
        actor->collision->Clear();
        for (CCollisionPart::CPartInfo* part = collisionParts.begin(); part != collisionParts.end(); ++part)
            if (!part->IsMeshProxy()) actor->collision->AddPart(part->New());
    }
}

void CActorTypeInfo::SetupProp(CProp* prop) const {
    const char* text = variables.c_str();
    int length = variables.length();
    if (length) {
        if (*text == 1) {
            ++text;
            --length;
            CCompiledTextFileParser parser;
            parser.OpenStream(text, length);
            while (parser.GetNext())
                if (!prop->ParseProperty(parser)) parser.NoteFailure("  Type default");
        } else {
            CPlainTextFileParser parser(0);
            const char* line = variables.c_str();
            const char* end = line + (variables.length() - 1);
            while (line <= end) {
                int lineLength = x_strlen__FPCc(line);
                if (lineLength > 0) {
                    parser.Load(line, lineLength);
                    if (!parser.GetNext() || !prop->ParseProperty(parser)) parser.NoteFailure("  Type default");
                }
                line += lineLength + 1;
            }
        }
    }
}

// Retail emits the inline functions below after the others, in the order of their definitions. The pragmas make this
// file their home (normal globals in .text, not linkonce copies).
#pragma implementation
#pragma interface

inline void CActorTypeInfo::SetAnimationEventsListPtr(CActor* actor) const { actor->SetAnimationLinksList(animationLinks); }

void CActorTypeInfo::ParseCollisionParts(CTextFileParser& parser) {
    collisionParts.reserve(parser.ChildCount());
    Print__7CDebugIFiPCce(lbl_80309C16, 0, "Loading collision parts ...\n");
    int depth = parser.Depth();
    parser.GetNext();
    while (!parser.AtEnd() && parser.Depth() >= depth + 1) {
        if (parser.Is("Coll")) {
            CCollisionPart::CPartInfo info;
            int partDepth = parser.Depth();
            parser.GetNext();
            while (!parser.AtEnd() && parser.Depth() > partDepth) {
                if (!parser.Is("PRPS") && !info.ParseProperty(parser)) parser.NoteFailure("Collision part property");
                parser.GetNext();
            }
            // INFERRED: format of a debug print that the original compiled out; nothing reads it.
            static const char format[] = "  Collision part: type=%i pos=[%4.1f,%4.1f,%4.1f] size=[%4.1f,%4.1f,%4.1f]\n";
            collisionParts.push_back(info);
        } else {
            parser.NoteFailure("Collision parts");
            parser.GetNext();
        }
    }
}

inline void CActorTypeInfo::ParseGeneralLinks(CTextFileParser& parser) {
    Print__7CDebugIFiPCce(lbl_80309C16, 0, "Loading .atr general links.");
    if (!links) links = new CLinks;
    links->ParseAndAddLinks(parser, 1);
}

void CActorTypeInfo::ParseUserModes(CTextFileParser& parser) {
    int i = 0;
    int count = parser.ChildCount();
    userModes = new CUserMode[count + 1];
    x_memset__FPvii(userModes, 0, (count + 1) * sizeof(CUserMode));
    Print__7CDebugIFiPCce(lbl_80309C16, 0, "Loading user modes ...\n");
    for (; i < count; ++i) {
        string mode;
        if (parser.GetString(&mode)) {
            Print__7CDebugIFiPCce(lbl_80309C16, 0, "  User mode: %s\n", mode.c_str());
            userModeNames.Add(mode.c_str(), 0);
            userModes[i].id = i + 1;
            userModes[i].name = 0;
        }
    }
    userModeNames.Compact(100, 30);
    for (i = 0; i < count; ++i) userModes[i].name = userModeNames[i];
    parser.GetNext();
    userModes[count].id = 0;
}

const CProperty CActorTypeInfo::MemberProperties[] = {{"Scale", 18, 176, 0}, {0, 0, 0, 0}};

inline int CActorTypeInfo::ParseProperty(CTextFileParser& parser) {
    int handled = 0;
    if (parser.GetProperty(this, MemberProperties)) handled = 1;
    return handled;
}

inline void CActorTypeInfo::AddHotPoints(CTextFileParser& parser) {
    if (!hotPoints) hotPoints = new CHotPoints;
    hotPoints->AddByParsing(parser);
}

inline int CActorTypeInfo::HasHotPoints() const { return hotPoints ? 1 : 0; }

inline int CActorTypeInfo::HotPointCount() const { return hotPoints ? hotPoints->Count() : 0; }

inline int CActorTypeInfo::FindHotPointIndex(const char* name) const {
    if (!hotPoints) return -1;
    return hotPoints->FindIndex(name);
}

inline CHotPoint* CActorTypeInfo::HotPoint(int index) const {
    if (index >= 0 && index < HotPointCount()) return hotPoints->Get(index);
    return 0;
}

inline int CActorTypeInfo::AddReference() const {
    ++references;
    referenceTime = _g_Game->time;
    return references;
}

inline int CActorTypeInfo::RemoveReference() const {
    --references;
    referenceTime = _g_Game->time;
    return references;
}

inline const CCollisionPart::CPartInfo* CActorTypeInfo::CollisionPartMeshProxyInfo() const {
    const CCollisionPart::CPartInfo* found = 0;
    for (uint i = 0; !found && i < collisionParts.size(); ++i)
        if (collisionParts[i].IsMeshProxy()) found = &collisionParts[i];
    return found;
}

inline void CActorTypeInfo::AddReference(const CLevel* level) const {
    if (level == firstLevel) return;
    if (levels && x_std::find(levels->begin(), levels->end(), level) != levels->end()) return;
    if (!firstLevel) firstLevel = level;
    else {
        if (!levels) {
            levels = new LevelList;
            levels->reserve(5);
        }
        levels->push_back(level);
    }
}

int CActorTypeInfo::RemoveReference(const CLevel* level) {
    int removed = 0;
    if (level == firstLevel) {
        removed = 1;
        firstLevel = 0;
        if (levels) {
            if (levels->end() > levels->begin()) {
                firstLevel = levels->back();
                levels->pop_back();
            }
            if (levels->empty()) {
                delete levels;
                levels = 0;
            }
        }
    } else if (levels) {
        const CLevel** end = levels->end();
        const CLevel** found = x_std::find(levels->begin(), end, level);
        if (found != end) {
            removed = 1;
            levels->erase(found);
        }
        if (levels->empty()) {
            delete levels;
            levels = 0;
        }
    }
    return removed;
}

void CActorTypeInfo::LoadGeometry() {
    if (!geometryHandle) {
        // INFERRED: both locals. Retail reads the name and takes the address of the vector before the handle is made.
        const char* fileName = meshName.c_str();
        const x_std::vector<CAnimationStreamFileNames>& files = animationFiles;
        geometryHandle = new CGeometryHandle(fileName);
        if (files.end() > files.begin())
            _g_Game->LogWarning("Ignoring animations for prop actor %s", name.c_str());
    }
    if (!geometry && geometryHandle) geometry = CreateFromResource__11CMeshLoaderFP13CMeshResource(geometryHandle->Get());
}

void CActorTypeInfo::ParseVariables(CTextFileParser& parser) {
    if (parser.IsCompiled()) {
        variables.reserve(parser.RawDataLength() + 1);
        variables.assign(1, 1);
        const char* data = parser.RawData();
        variables.append(data, parser.RawDataLength());
        if (parser.RawDataLength() <= 0) variables.clear();
        int depth = parser.Depth();
        parser.GetNext();
        while (!parser.AtEnd() && parser.Depth() > depth) parser.GetNext();
    } else {
        string text;
        text.reserve(8192);
        int depth = parser.Depth();
        parser.GetNext();
        while (!parser.AtEnd() && parser.Depth() > depth) {
            text.append(1, '*');
            string& line = text;
            line += parser.Name();
            line += " = ";
            line += '"';
            line += parser.Value();
            line += '"';
            line += '\0';
            parser.GetNext();
        }
        variables = text;
    }
}

void CActorTypeInfo::ParseBounds(CTextFileParser& parser) {
    for (int i = 0; i < 3; ++i) {
        parser.GetFloat(&bounds[i].x);
        parser.GetFloat(&bounds[i].y);
        parser.GetFloat(&bounds[i].z);
    }
    const vector3& size = bounds[1];
    const vector3& center = bounds[0];
    float x = size.x * 0.5f, y = size.y * 0.5f, z = size.z * 0.5f;
    vector3 low(center.x - x, center.y - y, center.z - z);
    vector3 high(center.x + x, center.y + y, center.z + z);
    float corner0 = LengthSquared(high.x, high.y, high.z);
    float corner1 = LengthSquared(high.x, high.y, low.z);
    float corner2 = LengthSquared(high.x, low.y, high.z);
    float corner3 = LengthSquared(high.x, low.y, low.z);
    float corner4 = LengthSquared(low.x, high.y, high.z);
    float corner5 = LengthSquared(low.x, high.y, low.z);
    float corner6 = LengthSquared(low.x, low.y, high.z);
    float corner7 = LengthSquared(low.x, low.y, low.z);
    float square = x_std::max(corner0, corner1);
    square = x_std::max(square, corner2);
    square = x_std::max(square, corner3);
    square = x_std::max(square, corner4);
    square = x_std::max(square, corner5);
    square = x_std::max(square, corner6);
    square = x_std::max(square, corner7);
    radius = x_sqrt__Ff(square);
    parser.GetNext();
}

void CActorTypeInfo::ParseAnimations(CTextFileParser& parser) {
    if (parser.ChildCount() > 0) modes.resize(parser.ChildCount(), 0);
    uint modeIndex = 0;
    int animationIndex = 0;
    int depth = parser.Depth();
    parser.GetNext();
    while (!parser.AtEnd() && parser.Depth() > depth) {
        if (!modes[modeIndex]) modes[modeIndex] = new CModeInformation;
        CModeInformation* mode = modes[modeIndex];
        if (parser.Is("MODE")) {
            mode->name = parser.Value();
            parser.GetNext();
            int modeDepth = parser.Depth();
            while (!parser.AtEnd() && parser.Depth() >= modeDepth) {
                if (parser.Is("ANIM")) {
                    x_std::vector<CAnimationStreamFileNames>& list = animationFiles;
                    {
                        CAnimationStreamFileNames noFiles;
                        list.push_back(noFiles);
                    }
                    CAnimationStreamFileNames* files = &list.back();
                    mode->animations.push_back(CModeAnimation());
                    CModeAnimation* animation = &mode->animations.back();
                    parser.GetNext();
                    int animationDepth = parser.Depth();
                    int play = 0;
                    while (!parser.AtEnd() && parser.Depth() >= animationDepth) {
                        if (parser.Get("ANIM_FILE", &files->animation)) parser.GetNext();
                        else if (parser.Get("MORPH_FILE", &files->morph)) parser.GetNext();
                        else if (parser.Get("FREQ", &animation->frequency)) parser.GetNext();
                        else if (parser.Get("PLAY", &play)) {
                            animation->play = play;
                            parser.GetNext();
                        } else if (parser.Get("SCAL", &animation->scale)) parser.GetNext();
                        else {
                            _g_Game->LogWarning("Skipping '%s' section inside the 'ANIM' chunk", parser.Value());
                            parser.GetNext();
                        }
                    }
                    animation->index = animationIndex;
                    ++animationIndex;
                } else if (parser.Is("PROP")) {
                    if (!mode->properties) mode->properties = _g_Game->CreateModeProperties();
                    int propertyDepth = parser.Depth();
                    parser.GetNext();
                    while (!parser.AtEnd() && parser.Depth() > propertyDepth) {
                        if (!mode->properties->ParseProperty(parser)) parser.NoteFailure("Mode property");
                        parser.GetNext();
                    }
                } else {
                    _g_Game->LogWarning("Skipping '%s' section inside the 'MODE' chunk", parser.Value());
                    parser.GetNext();
                }
            }
            ++modeIndex;
        } else parser.GetNext();
    }
}

void CActorTypeInfo::ParseDefaultAnimationBlendValues(CTextFileParser& parser) {
    parser.GetNext();
    int depth = parser.Depth();
    while (!parser.AtEnd() && parser.Depth() >= depth) {
        if (!parser.Get("BLND", &blend.mode) && !parser.Get("TIME", &blend.time) && !parser.Get("FNSH", &blend.finish))
            _g_Game->LogWarning("Skipping '%s' section inside the 'Step' (Transition) chunk", parser.Value());
        parser.GetNext();
    }
    blend.valid = 1;
}

void CActorTypeInfo::ParseTransitions(CTextFileParser& parser) {
    if (parser.ChildCount() > 0) transitions.resize(parser.ChildCount(), 0);
    uint index = 0;
    int depth = parser.Depth();
    parser.GetNext();
    while (!parser.AtEnd() && parser.Depth() > depth) {
        if (!transitions[index]) transitions[index] = new CTransition;
        CTransition* transition = transitions[index];
        if (parser.Is("TRAN")) {
            transition->name = parser.Value();
            transition->targets.resize(parser.ChildCount(), CTransitionTarget());
            transition->field4 = 0;
            parser.GetNext();
            int targetDepth = parser.Depth();
            uint targetIndex = 0;
            while (!parser.AtEnd() && parser.Depth() >= targetDepth) {
                if (parser.Is("To")) {
                    CTransitionTarget& target = transition->targets[targetIndex];
                    target.name = parser.Value();
                    target.field0 = 0;
                    target.animation = &lbl_8026808C[0];  // the shared empty text; the plain name becomes a second literal
                    if (blend.valid) {
                        target.mode = blend.mode;
                        target.time = blend.time;
                        target.finish = blend.finish;
                    } else {
                        target.mode = 0;
                        target.time = 0.0f;
                        target.finish = 0;
                    }
                    target.field10 = 0;
                    parser.GetNext();
                    int stepDepth = parser.Depth();
                    while (!parser.AtEnd() && parser.Depth() >= stepDepth) {
                        if (parser.Is("Step")) {
                            parser.GetNext();
                            int valueDepth = parser.Depth();
                            while (!parser.AtEnd() && parser.Depth() >= valueDepth) {
                                if (parser.Get("BLND", &target.mode)) parser.GetNext();
                                else if (parser.Get("TIME", &target.time)) parser.GetNext();
                                else if (parser.Get("ANIM", &target.animation)) parser.GetNext();
                                else if (parser.Get("FNSH", &target.finish)) parser.GetNext();
                                else {
                                    _g_Game->LogWarning("Skipping '%s' section inside the 'Step' (Transition) chunk", parser.Value());
                                    parser.GetNext();
                                }
                            }
                        }
                    }
                    ++targetIndex;
                } else {
                    _g_Game->LogWarning("Skipping '%s' section inside the 'To' (Transition) chunk", parser.Value());
                    parser.GetNext();
                }
            }
            ++index;
        } else parser.GetNext();
    }
}

void CActorTypeInfo::ParseMorphs(CTextFileParser& parser) {
    if (parser.ChildCount() > 0) morphs.resize(parser.ChildCount(), 0);
    uint index = 0;
    int depth = parser.Depth();
    parser.GetNext();
    while (!parser.AtEnd() && parser.Depth() > depth) {
        if (!morphs[index]) morphs[index] = new CMorph;
        CMorph* morph = morphs[index];
        if (parser.Is("Mrph")) {
            morph->name = parser.Value();
            parser.GetNext();
            if (parser.Is("File")) {
                morph->file = parser.Value();
                parser.GetNext();
            }
            ++index;
        } else parser.GetNext();
    }
}

inline int CActorTypeInfo::GetMorphIndex(const char* name) const {
    int found = -1;
    for (uint i = 0; i < morphs.size() && found == -1; ++i)
        if (!x_stricmp__FPCcT0(morphs[i]->name.c_str(), name)) found = i;
    return found;
}

void CActorTypeInfo::ParseEventList(CTextFileParser& parser) {
    int count = parser.ChildCount();
    animationLinks = new CAnimationLinksList;
    animationLinks->reserve(count);
    int depth = parser.Depth();
    parser.GetNext();
    while (!parser.AtEnd() && parser.Depth() > depth) {
        float time = 0.0f;
        if (parser.Is("LINKS")) {
            CAnimationLinks* entry = new CAnimationLinks;
            char path[1024];
            CleanFileName__16CTreeFileManagerFPCcPc(_g_Game->DataFileName(parser.Value()), path);
            entry->crc = x_crc32__FPCUcUiUi(path, x_strlen__FPCc(path), 0);
            animationLinks->push_back(entry);
            animationLinks->back()->links = new CLinks;
            parser.GetNext();
        } else if (parser.Get("ANIM_TIME", &time)) {
            animationLinks->back()->time = time;
            parser.GetNext();
        } else if (parser.Is("LINK")) animationLinks->back()->links->ParseAndAddLinks(parser, 1);
    }
}

// Message and constants of a function that the original linker removed; nothing reads them (actor_type_list has the same message).
extern const char lbl_80268390[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_802683B8[4] = { 0.0f, 1.0f, 0.0f, 0.0f };  // INFERRED
