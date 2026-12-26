// List of actor types, 0x800DC15C - 0x800DCD78.
struct Level;
struct String { const char* data; int length() const { return ((const int*)data)[-2]; } };
struct Parser {
    virtual void v1();
    virtual const char* fileName();
    virtual void v3();
    virtual int atEnd();
    virtual void next();
    virtual int depth();
    virtual void v7();
    virtual const char* name();
    virtual void v9();
    virtual const char* value();
    virtual int is(const char* name);
    virtual int isNot(const char* name);
    virtual void v13();
    virtual void v14();
    virtual int length();
    virtual void v16();
    virtual void v17();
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
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual int read(const char* name, float* value);
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual int read(const char* name, String* value);
};
class CActorTypeInfo {
public:
    void Setup();
    void ParseVariables(Parser* parser);
    void RemoveReference(const Level* level);
    char field0[12];
    int fileName;
    String name, meshName, codeName;
    char actorInstances[16], cacheFiles[16];
    String variables;
    char field40[108];
    float groundOffset;
    char fieldB0[52];
    String splitRegion;
    char fieldE8[48];
    int references;
    int field11C;
    const Level* level;
    void* levels;
    bool usedByLevel() const { return level != 0; }
    bool unused() const { return !references && !usedByLevel(); }
};
struct Allocator { Allocator() {} };
struct TypeArray {
    int allocator;
    CActorTypeInfo **first, **last, **limit;
    int size() const { return last - first; }
    unsigned capacity() const { return limit - first; }
    CActorTypeInfo** begin() const { return first; }
    CActorTypeInfo** end() const { return last; }
    CActorTypeInfo* back() const { return last[-1]; }
    CActorTypeInfo* const& at(unsigned i) const { return first[i]; }
};
class CActorTypeList {
public:
    CActorTypeList(const char* fileName);
    ~CActorTypeList();
    CActorTypeInfo* AddTypeInfoFromFile(const char* name);
    CActorTypeInfo* AddTypeInfo(Parser& parser);
    CActorTypeInfo* FindType(const char* name) const;
    int BytesReadFromAtrFiles() const;
    int BytesSavedFromAtrFiles() const;
    void Update();
    void DeleteUnusedTypes();
    void RemoveReferences(const Level* level);

    TypeArray types;
    int bytesRead, bytesSaved, field18;
};
struct PlainTextFileParser { char data[5312]; };
struct CompiledTextFileParser { char data[72]; };
extern "C" {
// Strings of the inline functions in x_debug.hpp.
extern const char lbl_802683C8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802683F4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80268410[] = "Filename not saved in release builds.";
extern const char lbl_80268438[] = "";
extern const char lbl_8026843C[] = "atr";

void Print__7CDebugIFiPCce(const char*, int, const char*, ...);
void Fatal__FPCce(const char*, ...);
void LogWarning__5CGameFPCce(void*, const char*, ...);
void GetDataFileName__5CGameCFPCcPc(void*, const char*, char*);
int x_stricmp__FPCcT0(const char*, const char*);
int x_strlen__FPCc(const char*);
int x_memcmp__FPCvT0i(const void*, const void*, int);
void* __nw__FUi(unsigned);
void* __nw__19CGameClassAllocatorUi(unsigned);
void __builtin_delete(void*);
void* __ct__20CPlainTextFileParserFPCc(PlainTextFileParser*, const char*);
int Load__20CPlainTextFileParserFPCc(PlainTextFileParser*, const char*, int);
const char* RawData__20CPlainTextFileParserCFv(PlainTextFileParser*);
int RawDataLength__20CPlainTextFileParserCFv_800B8668(PlainTextFileParser*);
void __dt__20CPlainTextFileParserFv(PlainTextFileParser*, int);
void __ct__23CCompiledTextFileParserFv(CompiledTextFileParser*);
int OpenStream__23CCompiledTextFileParserFPCvi(CompiledTextFileParser*, const char*, int);
void __dt__23CCompiledTextFileParserFv(CompiledTextFileParser*, int);
CActorTypeInfo* __ct__14CActorTypeInfoFv(void*);
void __dt__14CActorTypeInfoFv(CActorTypeInfo*, int);
void __as__13CHashedStringFPCc(int*, const char*);
int ParseProperty__14CActorTypeInfoFR15CTextFileParser(CActorTypeInfo*, Parser*);
void __as__Q25x_std6stringFPCc(String*, const char*);
String* __ct__Q25x_std6stringFPCc(void*, const char*);
void push_back__Q25x_std7stringsFPQ25x_std6string(void*, String*);
void ParseCollisionParts__14CActorTypeInfoFR15CTextFileParser(CActorTypeInfo*, Parser*);
void ParseAnimations__14CActorTypeInfoFR15CTextFileParser(CActorTypeInfo*, Parser*);
void ParseUserModes__14CActorTypeInfoFR15CTextFileParser(CActorTypeInfo*, Parser*);
void ParseDefaultAnimationBlendValues__14CActorTypeInfoFR15CTextFileParser(CActorTypeInfo*, Parser*);
void ParseTransitions__14CActorTypeInfoFR15CTextFileParser(CActorTypeInfo*, Parser*);
void ParseMorphs__14CActorTypeInfoFR15CTextFileParser(CActorTypeInfo*, Parser*);
void ParseEventList__14CActorTypeInfoFR15CTextFileParser(CActorTypeInfo*, Parser*);
void ParseGeneralLinks__14CActorTypeInfoFR15CTextFileParser(CActorTypeInfo*, Parser*);
void AddHotPoints__14CActorTypeInfoFR15CTextFileParser(CActorTypeInfo*, Parser*);
void ParseBounds__14CActorTypeInfoFR15CTextFileParser(CActorTypeInfo*, Parser*);
void push_back__Q25x_std64vector_P14CActorTypeInfo_Q25x_std28allocator_P14CActorTypeInfo__FRCP14CActorTypeInfo(TypeArray*, CActorTypeInfo* const&);
void __ct__Q25x_std64vector_P14CActorTypeInfo_Q25x_std28allocator_P14CActorTypeInfo__FRCQ25x_std28allocator_P14CActorTypeInfo_(TypeArray*, const Allocator&);
void reserve__Q25x_std64vector_P14CActorTypeInfo_Q25x_std28allocator_P14CActorTypeInfo__FUi(TypeArray*, unsigned);
void __dt__Q25x_std64vector_P14CActorTypeInfo_Q25x_std28allocator_P14CActorTypeInfo__Fv(TypeArray*, int);
void pop_back__Q25x_std64vector_P14CActorTypeInfo_Q25x_std28allocator_P14CActorTypeInfo__Fv(TypeArray*);
CActorTypeInfo** erase__Q25x_std64vector_P14CActorTypeInfo_Q25x_std28allocator_P14CActorTypeInfo__FPP14CActorTypeInfo(TypeArray*, CActorTypeInfo**);
extern void* _g_Game;
extern const char lbl_80309C00[], lbl_80309C16[];
const char *CompiledPrefix = lbl_8026843C;
}

struct PrefixLength {
    int value;
    PrefixLength(const char* text) : value(x_strlen__FPCc(text)) {}
    operator int() const { return value; }
};
PrefixLength CompiledPrefixLength(CompiledPrefix);


CActorTypeInfo* CActorTypeList::AddTypeInfoFromFile(const char* name) {
    char fileName[264];
    GetDataFileName__5CGameCFPCcPc(_g_Game, name, fileName);
    CActorTypeInfo* first = 0;
    PlainTextFileParser file;
    __ct__20CPlainTextFileParserFPCc(&file, 0);
    if (Load__20CPlainTextFileParserFPCc(&file, fileName, 0)) {
        Print__7CDebugIFiPCce(lbl_80309C16, 0, "Loading actor types from '%s'\n", fileName);
        const char* data = RawData__20CPlainTextFileParserCFv(&file);
        int length = RawDataLength__20CPlainTextFileParserCFv_800B8668(&file);
        int prefixLength = CompiledPrefixLength;
        if (length >= prefixLength && !x_memcmp__FPCvT0i(data, CompiledPrefix, prefixLength)) {
            CompiledTextFileParser compiled;
            __ct__23CCompiledTextFileParserFv(&compiled);
            if (OpenStream__23CCompiledTextFileParserFPCvi(&compiled, data + prefixLength, length - prefixLength))
                first = AddTypeInfo((Parser&)compiled);
            else LogWarning__5CGameFPCce(_g_Game, "Unable to open compiled .atr file: %s", fileName);
            __dt__23CCompiledTextFileParserFv(&compiled, 2);
        } else first = AddTypeInfo((Parser&)file);
    } else LogWarning__5CGameFPCce(_g_Game, "** ERROR ** Unable to read actor types from \"%s\"", fileName);
    __dt__20CPlainTextFileParserFv(&file, 2);
    return first;
}

// Message of a function that the original linker removed; nothing reads it.
extern const char lbl_802684C0[] = "Unable to open compiled .atr file";

CActorTypeInfo* CActorTypeList::AddTypeInfo(Parser& parser) {
    CActorTypeInfo* first = 0;
    Print__7CDebugIFiPCce(lbl_80309C16, 0, "Loading actor types from '%s'\n", parser.fileName());
    parser.next();
    while (!parser.atEnd()) {
        if (parser.isNot("Actor")) {
            const char* clause = parser.name();
            Print__7CDebugIFiPCce(lbl_80309C00, 0, "Error: Unrecognized clause '%s' in file %s.\n", clause, parser.fileName());
            parser.next();
            continue;
        }
        CActorTypeInfo* info = __ct__14CActorTypeInfoFv(__nw__19CGameClassAllocatorUi(sizeof(CActorTypeInfo)));
        char fileName[264];
        GetDataFileName__5CGameCFPCcPc(_g_Game, parser.value(), fileName);
        __as__13CHashedStringFPCc(&info->fileName, fileName);
        bytesRead += parser.length();
        if (!info->name.length()) Fatal__FPCce("Actor type is missing name, expecting *Type = \"name\"");
        if (!first) first = info;
        int depth = parser.depth();
        parser.next();
        while (!parser.atEnd() && parser.depth() > depth) {
            if (ParseProperty__14CActorTypeInfoFR15CTextFileParser(info, &parser)) parser.next();
            else if (parser.is("Actor_Mesh")) {
                __as__Q25x_std6stringFPCc(&info->meshName, parser.value());
                parser.next();
            } else if (parser.read("SplitRegion", &info->splitRegion)) parser.next();
            else if (parser.is("Actor_Code")) {
                __as__Q25x_std6stringFPCc(&info->codeName, parser.value());
                parser.next();
            } else if (parser.read("Grnd_Y", &info->groundOffset)) parser.next();
            else if (parser.is("ActorInstances")) {
                const char* value = parser.value();
                push_back__Q25x_std7stringsFPQ25x_std6string(info->actorInstances, __ct__Q25x_std6stringFPCc(__nw__FUi(4), value));
                parser.next();
            } else if (parser.is("PreCacheFile")) {
                const char* value = parser.value();
                push_back__Q25x_std7stringsFPQ25x_std6string(info->cacheFiles, __ct__Q25x_std6stringFPCc(__nw__FUi(4), value));
                parser.next();
            } else if (parser.is("Actor_Variables")) {
                info->ParseVariables(&parser);
                bytesSaved += info->variables.length();
            } else if (parser.is("Cols")) ParseCollisionParts__14CActorTypeInfoFR15CTextFileParser(info, &parser);
            else if (parser.is("Modes")) ParseAnimations__14CActorTypeInfoFR15CTextFileParser(info, &parser);
            else if (parser.is("UserModes")) ParseUserModes__14CActorTypeInfoFR15CTextFileParser(info, &parser);
            else if (parser.is("Deft")) ParseDefaultAnimationBlendValues__14CActorTypeInfoFR15CTextFileParser(info, &parser);
            else if (parser.is("Trns")) ParseTransitions__14CActorTypeInfoFR15CTextFileParser(info, &parser);
            else if (parser.is("MMDS")) ParseMorphs__14CActorTypeInfoFR15CTextFileParser(info, &parser);
            else if (parser.is("Link_Lists")) ParseEventList__14CActorTypeInfoFR15CTextFileParser(info, &parser);
            else if (parser.is("Links")) {
                parser.next();
                ParseGeneralLinks__14CActorTypeInfoFR15CTextFileParser(info, &parser);
            }
            else if (parser.is("HotPs")) {
                parser.next();
                AddHotPoints__14CActorTypeInfoFR15CTextFileParser(info, &parser);
            }
            else if (parser.is("Actor_Mesh_Bounds")) ParseBounds__14CActorTypeInfoFR15CTextFileParser(info, &parser);
            else parser.next();
        }
        info->Setup();
        bool fits = types.capacity() <= 1000;
        push_back__Q25x_std64vector_P14CActorTypeInfo_Q25x_std28allocator_P14CActorTypeInfo__FRCP14CActorTypeInfo(&types, info);
        bool exceeded = types.capacity() > 1000;
        if (fits && exceeded) LogWarning__5CGameFPCce(_g_Game, "Actor type list exceeded expected limit of %i", 1000);
        Print__7CDebugIFiPCce(lbl_80309C16, 0, "Added actor type: '%s'\n", info->name.data);
    }
    return first;
}

// Retail emits the functions from here on after the static initializer. They are inline functions, and the pragmas make
// this file their home (normal globals in .text, not linkonce copies).
#pragma implementation
#pragma interface

inline CActorTypeList::CActorTypeList(const char* fileName) {
    __ct__Q25x_std64vector_P14CActorTypeInfo_Q25x_std28allocator_P14CActorTypeInfo__FRCQ25x_std28allocator_P14CActorTypeInfo_(&types, Allocator());
    bytesRead = 0;
    bytesSaved = 0;
    field18 = 0;
    reserve__Q25x_std64vector_P14CActorTypeInfo_Q25x_std28allocator_P14CActorTypeInfo__FUi(&types, 1000);
    if (fileName) AddTypeInfoFromFile(fileName);
}

inline CActorTypeList::~CActorTypeList() {
    while (types.end() > types.begin()) {
        CActorTypeInfo* info = types.back();
        pop_back__Q25x_std64vector_P14CActorTypeInfo_Q25x_std28allocator_P14CActorTypeInfo__Fv(&types);
        if (info) __dt__14CActorTypeInfoFv(info, 3);
    }
    __dt__Q25x_std64vector_P14CActorTypeInfo_Q25x_std28allocator_P14CActorTypeInfo__Fv(&types, 2);
}

inline CActorTypeInfo* CActorTypeList::FindType(const char* name) const {
    CActorTypeInfo* found = 0;
    for (unsigned i = 0; !found && i < types.size(); ++i) {
        CActorTypeInfo* info = types.at(i);
        if (!x_stricmp__FPCcT0(info->name.data, name)) found = info;
    }
    return found;
}

inline int CActorTypeList::BytesReadFromAtrFiles() const { return bytesRead; }

inline int CActorTypeList::BytesSavedFromAtrFiles() const { return bytesSaved; }

inline void CActorTypeList::Update() {}

inline void CActorTypeList::DeleteUnusedTypes() {
    CActorTypeInfo** it = types.begin();
    while (it != types.end()) {
        CActorTypeInfo* info = *it;
        if (info->unused()) {
            it = erase__Q25x_std64vector_P14CActorTypeInfo_Q25x_std28allocator_P14CActorTypeInfo__FPP14CActorTypeInfo(&types, it);
            if (info) __dt__14CActorTypeInfoFv(info, 3);
        } else ++it;
    }
}

inline void CActorTypeList::RemoveReferences(const Level* level) {
    for (CActorTypeInfo** it = types.begin(); it != types.end(); ++it) (*it)->RemoveReference(level);
}

// Message of a function that the original linker removed; nothing reads it.
extern const char lbl_8026865C[] = "Blocking on an async load for CRC=%x.\n";
