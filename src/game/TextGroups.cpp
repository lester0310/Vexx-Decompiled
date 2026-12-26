// CTextGroup: retail 0x80082434..0x80083C48.
// INFERRED: the file name, from the class.
#include "game/property_parser.hpp"
struct XString;
struct CTextGroupVec;
struct CTextGroupData;
extern "C" { extern char* m_EmptyData__Q25x_std6string; void Delete__Q25x_std6stringFv(XString*); void push_back__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__FRCP10CTextGroup(CTextGroupVec*, CTextGroupData**); }
struct XString {
    char* data;
    inline unsigned int length() const { return *reinterpret_cast<unsigned int*>(data - 8); }
    inline void Destroy() { if (data != m_EmptyData__Q25x_std6string) Delete__Q25x_std6stringFv(this); }
};

struct U32Vec {
    void* alloc;
    unsigned int* m_begin;
    unsigned int* m_end;
    unsigned int* m_cap;
    inline unsigned int* begin() { return m_begin; }
    inline unsigned int* end() { return m_end; }
    inline unsigned int size() const {return (unsigned int)(m_end-m_begin);}
    inline int ssize() const {return (int)(m_end-m_begin);}
    inline unsigned int& operator[](unsigned int i) {return *(begin()+i);}
};

struct CIndexedStringGroupStub {
    char* buffer;     // 0x00
    U32Vec offsets;   // 0x04 -> sizeof == 0x14
};

struct CTextGroupData {
    short id;                       // 0x00
    short pad02;                    // 0x02
    XString name;                   // 0x04
    CIndexedStringGroupStub strings;// 0x08 (offsets at +0x0C)
    unsigned char failed;           // 0x1C
    unsigned char unknown29[3];         // 0x1D -> sizeof == 0x20
};

struct CTextGroupVec {
    void* alloc;
    CTextGroupData** m_begin;
    CTextGroupData** m_end;
    CTextGroupData** m_cap;
    inline CTextGroupData** begin() { return m_begin; }
    inline CTextGroupData** end() { return m_end; }
    inline CTextGroupData*& back() { return *(m_end - 1); }
    inline unsigned int size() const {return (unsigned int)(m_end-m_begin);}
    inline CTextGroupData*& operator[](unsigned int i) {return *(begin()+i);}
    inline void push_back(CTextGroupData* val) {push_back__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__FRCP10CTextGroup(this,&val);}
};

struct CTextManagerData {
    CTextGroupVec groups;           // 0x00
};

struct CTextId {
    int fullId;                     // 0x00
    short groupId;                  // 0x04
    unsigned short index;           // 0x06
};

struct TextEntityEntry {
    const char* name;               // 0x00
    int len;                        // 0x04
    unsigned char ch;               // 0x08
    unsigned char unk09;            // 0x09
    unsigned char mapped;           // 0x0A
    unsigned char unknown11;            // 0x0B -> sizeof == 0x0C
};

struct CTextSubData {
    int type;                       // 0x00
    XString pattern;                // 0x04
    XString source;                 // 0x08
    int index;                      // 0x0C
};

struct CTextSubVec {
    void* alloc;
    CTextSubData** m_begin;
    CTextSubData** m_end;
    CTextSubData** m_cap;
};

class CTextFileParser;
extern "C" {
struct CGameTextStub;
extern CGameTextStub* _g_Game;
extern char* m_EmptyData__Q25x_std6string;
int s_NormalCharactersReady = 0;
unsigned char NormalCharacters[255];
extern const TextEntityEntry SymbolEntities__18_unnamed_Text_cpp_[42];
extern const char text_802621E4[] __asm__("lbl_802621E4");
extern const char text_8026277C[] __asm__("lbl_8026277C");
extern const CProperty m_MemberProperties__17CTextSubstitution[];

void LogWarning__5CGameFPCce(void*, const char*, ...);
void fill_Pc_c___5x_stdFPcPcRCc(unsigned char*, unsigned char*, const unsigned char*);
void Clear__19CIndexedStringGroupFv(CIndexedStringGroupStub*);
void Compact__12CStringGroupFUi(CIndexedStringGroupStub*, unsigned int, unsigned int);
void __ct__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__FRCQ25x_std24allocator_P10CTextGroup_(CTextGroupVec*, void*);
void reserve__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__FUi(CTextGroupVec*, int);
void push_back__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__FRCP10CTextGroup(CTextGroupVec*, CTextGroupData**);
void __dt__19CIndexedStringGroupFv(CIndexedStringGroupStub*, int);
void Delete__Q25x_std6stringFv(XString*);
void __builtin_delete(void*);
void pop_back__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__Fv(CTextGroupVec*);
void __dt__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__Fv(CTextGroupVec*, int);
int x_stricmp__FPCcT0(const char*, const char*);
int Load__10CTextGroupFPCc(CTextGroupData*, const char*);
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int x_strcmp__FPCcT0(const char*, const char*);
int FindProperty__15CTextFileParserFPC9CProperty(void*, const void*);
const char* Apply__17CTextSubstitutionCFPCc(CTextSubData*, const char*);
char* x_strcpy__FPcPCc(char*, const char*);
}

struct XStringVec {
    void* alloc;
    XString** m_begin;
    XString** m_end;
    XString** m_cap;
};

struct CHistEntry {
    int val;
    int unk04;
};

struct CHistVec {
    void* alloc;
    CHistEntry* m_begin;
    CHistEntry* m_end;
    CHistEntry* m_cap;
    inline int size() const {return (int)(m_end-m_begin);}
    inline CHistEntry& operator[](unsigned int i) {return *(m_begin+i);}
};

struct CGameTextStub {
    char unknown0[0xB0];
    void* histMgr;              // 0xB0 (176)
    char unknown180[0x10];
    CTextManagerData* textMgr;  // 0xC4 (196)
    char unknown200[0x10];
    void* locMgr;               // 0xD8 (216)
};

struct CPlainTextFileParserStub {
    const void* vtable;         // 0x0000
    char unknown4[0x0890];         // 0x0004..0x0893
    int isOpen;                 // 0x0894 (2196)
    int tokenType;              // 0x0898 (2200)
    char valueBuf[0x0C24];      // 0x089C (2204)..0x14BF -> sizeof == 0x14C0 (5312)
};

extern "C" {

extern const unsigned int npos__Q25x_std6string;
extern char lbl_80309C00[];
static char StaticBuffer_398[1001];
static char StaticBuffer_512[1001];
extern const char emptyText80262148[] __asm__("lbl_80262148");
extern const char text_8026214C[] __asm__("lbl_8026214C");
extern const char text_80262184[] __asm__("lbl_80262184");
extern const char text_802621B8[] __asm__("lbl_802621B8");
extern const char text_80262208[] __asm__("lbl_80262208");
extern const char emptyText80262708[] __asm__("lbl_80262708");
extern const char text_80262780[] __asm__("lbl_80262780");

int x_strncmp__FPCcT0i(const char*, const char*, int);
void erase__Q25x_std6stringFUiUi(XString*, unsigned int, unsigned int);
void replace__Q25x_std6stringFUiUiUic(XString*, unsigned int, unsigned int, unsigned int, signed char);
int x_atoi__FPCc(const char*);
XString* __ct__Q25x_std6stringFRCQ25x_std6string(XString*, const XString*);
unsigned int find_last_of__Q25x_std6stringCFPCcUi(const XString*, const char*, unsigned int);
void* Info__9LanguagesFQ29Languages12LanguageType(void*);
void insert__Q25x_std6stringFUiPCc(XString*, unsigned int, const char*);
void insert__Q25x_std6stringFUiUic(XString*, unsigned int, unsigned int, char);
void __as__Q25x_std6stringFPCc(XString*, const char*);
void Print__7CDebugIFiPCce(void*, int, const char*, ...);
const char* DataFileName__5CGameCFPCc(void*, const char*);
void __ct__20CPlainTextFileParserFPCc(CPlainTextFileParserStub*, const char*);
void* __nw__FUi(unsigned int);
void __ct__19CIndexedStringGroupFv(CIndexedStringGroupStub*);
int GetNext__20CPlainTextFileParserFPQ25x_std6string(CPlainTextFileParserStub*, XString*);
void __dt__20CPlainTextFileParserFv(CPlainTextFileParserStub*, int);
int GetNext__20CPlainTextFileParserFv(CPlainTextFileParserStub*);
XString* __ct__Q25x_std6stringFPCc(XString*, const char*);
void push_back__Q25x_std7stringsFPQ25x_std6string(XStringVec*, XString*);
void Add__19CIndexedStringGroupFPCcUi(CIndexedStringGroupStub*, const char*, unsigned int);
CHistVec* Find__10CHistoriesCFPCc(void*, const char*);
int x_sprintf__FPcPCce(char*, const char*, ...);
const char* x_strstr__FPCcT0(const char*, const char*);
void* x_memcpy_pointer(void*, const void*, int);

// Intra-TU forward declarations
void TranslateEscapeSequences__7CTextIdFPc(char* str);
void TranslateEscapeSequences__7CTextIdFRQ25x_std6string(XString* str);
int LoadLanguageVersion__10CTextGroupFv(CTextGroupData* self);
int Load__10CTextGroupFPCc(CTextGroupData* self, const char* name);
void WarnAboutMissingMessage__10CTextGroupCFUs(CTextGroupData* self, int idx);
unsigned short LastNumber__10CTextGroupCFv(CTextGroupData* self);
CTextGroupData* Find__11CTextGroupsCFPCc(CTextManagerData* self, const char* name);
void ParseIndexedValues__13TextKeyValuesFPCcR19CIndexedStringGroupi(const char* filename, CIndexedStringGroupStub* sg, int unescape);
}

static inline const TextEntityEntry* FindEntity(const char*& p) {
    const TextEntityEntry* found = 0;
    if (*p == '&') {
        int lo = 0;
        int hi = 41;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            int cmp = x_strncmp__FPCcT0i(p + 1, SymbolEntities__18_unnamed_Text_cpp_[mid].name, SymbolEntities__18_unnamed_Text_cpp_[mid].len);
            if (cmp < 0)
                hi = mid - 1;
            else if (cmp > 0)
                lo = mid + 1;
            else {
                found = &SymbolEntities__18_unnamed_Text_cpp_[mid];
                lo = hi + 1;
            }
        }
        if (found != 0) {
            const char* semi = p + found->len + 1;
            if (*semi == ';')
                p = semi + 1;
            else
                found = 0;
        }
    }
    return found;
}

static inline int ParserIsKey(void* parser, const char* key) { return *static_cast<CTextFileParser*>(parser) == key; }

static inline const char* ParserGetValue(void* parser) { return static_cast<CTextFileParser*>(parser)->Value(); }

static inline int ParserGetInt(void* parser, int* out) { return static_cast<CTextFileParser*>(parser)->Get(out); }

static inline int ParserIsOpen(const CPlainTextFileParserStub& p) {
    int ret = 1;
    if (p.isOpen == 0)
        ret = 0;
    return ret;
}

static inline int ParserIsEOF(const CPlainTextFileParserStub& p) {
    return (!ParserIsOpen(p) || p.tokenType == 5);
}

static inline int IsValidStringIndex(const CIndexedStringGroupStub* sg,unsigned int idx) {return idx>=1 && idx<=sg->offsets.size();}
static inline int IsValidHistIndex(const CHistVec* h,int idx) {return idx>=1 && idx<=h->size();}
static inline void SetTextIdIndex(CTextId* self,unsigned short idx) {self->index=idx;self->fullId=((int)self->groupId << 16)|idx;}
template <typename T> static inline int InRange(T val,T lo,T hi) {return val>=lo && val<=hi;}
template <typename T> static inline int InRangeRef(const T& val,T lo,T hi) {return val>=lo && val<=hi;}
// Not through ParserIsKey: the copy of the key moves its address out of the loop
#define PARSER_IS_KEY(p, k) (*reinterpret_cast<const CTextFileParser*>(&(p)) == (k))
static inline void XStringInit(XString* s) {s->data=m_EmptyData__Q25x_std6string;}
static inline char* GetIndexedString(CIndexedStringGroupStub* sg, unsigned int idx) {
    unsigned int off = sg->offsets[idx - 1];
    return (off != 0) ? (sg->buffer + off) : 0;
}

extern "C" {

namespace x_std { class string { public: char* data; string() : data(m_EmptyData__Q25x_std6string) {} string(const string&); unsigned int find_last_of(const char*, unsigned int) const; string& insert(unsigned int,const char*); string& insert(unsigned int,unsigned int,char); string& operator=(const char*); inline ~string(){if(data!=m_EmptyData__Q25x_std6string) Delete__Q25x_std6stringFv(reinterpret_cast<XString*>(this));} }; }

struct CIndexedStringGroupObj : CIndexedStringGroupStub { CIndexedStringGroupObj() { __ct__19CIndexedStringGroupFv(this); } };
struct CTextGroupObj { short id; short pad02; x_std::string name; CIndexedStringGroupObj strings; unsigned char failed; CTextGroupObj() : failed(0) {} };

static inline bool LoadDefault(CTextGroupData* self) { ParseIndexedValues__13TextKeyValuesFPCcR19CIndexedStringGroupi(self->name.data,&self->strings,1); Compact__12CStringGroupFUi(&self->strings,100,30); int count=self->strings.offsets.ssize(); bool loaded=count!=0; if(loaded) Print__7CDebugIFiPCce(lbl_80309C00,0,text_80262184,self->name.data,count); return loaded; }

}

extern "C" {

void TranslateEscapeSequences__7CTextIdFPc(char* str) {
    const char* src = str;
    char* dst = str;
    for (; *src != '\0'; ++src) {
        if (*src == '&') {
            const TextEntityEntry* e = FindEntity(src);
            if (e == 0) {
                *dst++ = *src;
            } else {
                *dst++ = (char)e->ch;
                --src;
            }
        } else if (*src != '\\') {
            *dst++ = *src;
        } else {
            if (src[1] != '\0') {
                ++src;
                switch (*src) {
                    case 'n':
                    case 'N':
                        *dst = '\n';
                        break;
                    case 't':
                    case 'T':
                        *dst = '\t';
                        break;
                    default:
                        *dst = *src;
                        break;
                }
                ++dst;
            }
        }
    }
    *dst = '\0';
}

void TranslateEscapeSequences__7CTextIdFRQ25x_std6string(XString* str) {
    for (unsigned int i = 0; i < str->length(); ++i) {
        if (str->data[i] == '\\' && i < str->length() - 1) {
            erase__Q25x_std6stringFUiUi(str, i, 1);
            switch (str->data[i]) {
                case 'n':
                case 'N':
                    str->data[i] = '\n';
                    break;
                case 't':
                case 'T':
                    str->data[i] = '\t';
                    break;
            }
        } else {
            const char* ptr=&str->data[i];
            if (*ptr=='&') {
              const char* p=ptr; const TextEntityEntry* e=FindEntity(p);
              if (e != 0) replace__Q25x_std6stringFUiUiUic(str,i,e->len+2,1,(signed char)e->ch);
            }
        }
    }
}

int ParseProperty__7CTextIdFR15CTextFileParserPCcPCc(CTextId* self, CTextFileParser* parser, const char* groupKey, const char* idxKey) {
    int ret = 0;
    if (ParserIsKey(parser, groupKey)) {
        ret = 1;
        if (ParserGetValue(parser)[0] != '\0') {
            CTextGroupData* g = Find__11CTextGroupsCFPCc(_g_Game->textMgr, ParserGetValue(parser));
            self->groupId = (g != 0) ? g->id : 0;
            if (self->groupId == 0) {
                LogWarning__5CGameFPCce(_g_Game, text_8026214C, ParserGetValue(parser));
            } else {
                self->fullId = ((int)g->id << 16) | self->index;
            }
        }
    } else if (ParserIsKey(parser, idxKey)) {
        ret = 1;
        int val;
        if (ParserGetValue(parser)[0] != '\0') {
            val = x_atoi__FPCc(ParserGetValue(parser));
        } else {
            if (!ParserGetInt(parser, &val))
                val = 0;
        }
        self->index=(unsigned short)val;
        self->fullId=((int)self->groupId << 16)|self->index;
    }
    return ret;
}

extern "C" {
extern const char lbl_80262148[] = "";
extern const char lbl_8026214C[] = "Widget property - text message file not found: %s";
}

int LoadLanguageVersion__10CTextGroupFv(CTextGroupData* self) {
    int ret = 0;
    void* locMgr = _g_Game->locMgr;
    if (locMgr != 0) {
        x_std::string path(*reinterpret_cast<const x_std::string*>(&self->name));
        unsigned int pos = path.find_last_of("\\/", npos__Q25x_std6string);
        if (pos != npos__Q25x_std6string) {
            void* langInfo = Info__9LanguagesFQ29Languages12LanguageType(locMgr);
            ret = 1;
            path.insert(pos, *reinterpret_cast<const char**>(static_cast<char*>(langInfo) + 8));
            path.insert(pos, 1, '\\');
            ParseIndexedValues__13TextKeyValuesFPCcR19CIndexedStringGroupi(path.data, &self->strings, 1);
            Compact__12CStringGroupFUi(&self->strings, 100, 30);
            if (self->strings.offsets.size() == 0)
                ret = 0;
        }

    }
    return ret;
}

int Load__10CTextGroupFPCc(CTextGroupData* self, const char* name) {
    int ret = 0;
    if (self->strings.offsets.size() != 0 &&
        x_stricmp__FPCcT0(name, self->name.data) == 0) {
        ret = 1;
    } else {
        if (name != 0)
            __as__Q25x_std6stringFPCc(&self->name, name);
        if (LoadLanguageVersion__10CTextGroupFv(self) != 0) {
            ret = 1;
        } else {
            bool loaded=LoadDefault(self);
            if (loaded)
                ret = 1;
            else
                LogWarning__5CGameFPCce(_g_Game, text_802621B8, self->name.data);
        }
    }
    self->failed = (unsigned char)(ret ^ 1);
    return ret;
}

const char* Text__10CTextGroupCFUs(CTextManagerData* self, int textId) {
    const char* ret = emptyText80262148;
    if (textId != 0) {
        unsigned short idx = (unsigned short)textId;
        short groupId = (short)(textId >> 16);
        if (groupId != 0) {
            CTextGroupData* g = self->groups[groupId];
            if (LastNumber__10CTextGroupCFv(g) == 0 && g->failed == 0)
                Load__10CTextGroupFPCc(g, g->name.data);
            if (InRange<unsigned int>(idx, 1, g->strings.offsets.size())) {
                ret=GetIndexedString(&g->strings, idx);
            } else {
                WarnAboutMissingMessage__10CTextGroupCFUs(g, idx);
                ret=emptyText80262148;
            }
        }
    }
    return ret;
}

extern "C" {
extern const char lbl_80262184[] = "Loaded messages from text group: %s (%i messages)\n";
extern const char lbl_802621B8[] = "Unable to read text group messages from %s";
extern const char lbl_802621E4[] = "Can't find message %i in group '%s'";
extern const char lbl_80262208[] = "Unable to load text messages index from '%s'";
}

void AddListedGroups__11CTextGroupsFPCc(CTextManagerData* self, const char* filename) {
    CPlainTextFileParserStub parser;
    __ct__20CPlainTextFileParserFPCc(&parser, DataFileName__5CGameCFPCc(_g_Game, filename));
    if (!ParserIsOpen(parser)) {
        LogWarning__5CGameFPCce(_g_Game, text_80262208, filename);
    } else {
        x_std::string line;
        while (GetNext__20CPlainTextFileParserFPQ25x_std6string(&parser, reinterpret_cast<XString*>(&line)) != 0) {
            const char* name = line.data;
            if (Find__11CTextGroupsCFPCc(self, name) == 0) {
                CTextGroupObj* created = new CTextGroupObj;
                CTextGroupData* g = reinterpret_cast<CTextGroupData*>(created);
                created->name = name;
                CTextGroupData* tmp=g;
                g->id = (short)(self->groups.m_end - self->groups.m_begin);
                push_back__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__FRCP10CTextGroup(&self->groups, &tmp);
            }
            Print__7CDebugIFiPCce(lbl_80309C00, 0, "Added text group from %s: %s\n", filename, line.data);
        }

    }
    __dt__20CPlainTextFileParserFv(&parser, 2);
}

CTextId* __ct__7CTextIdFv(CTextId* self) {
    self->groupId = 0;
    self->index = 0;
    self->fullId = 0;
    return self;
}

void SetTextId__7CTextIdFUi(CTextId* self, int val) {
    self->fullId = val;
    self->groupId = (short)(val >> 16);
    self->index = (unsigned short)val;
}

void SetGroupId__7CTextIdFs(CTextId* self, short groupId) {
    self->groupId = groupId;
    self->fullId = ((int)groupId << 16) | self->index;
}

void SetNumber__7CTextIdFUs(CTextId* self, unsigned short idx) {
    self->index = idx;
    self->fullId = ((int)self->groupId << 16) | idx;
}

// Name INFERRED (not recovered): describes what the code does.
int NormalizeCharacter__Fi(int ch) {
    if (s_NormalCharactersReady == 0) {
        s_NormalCharactersReady = 1;
        unsigned char space = 32;
        fill_Pc_c___5x_stdFPcPcRCc(NormalCharacters, NormalCharacters + 255, &space);
        for (int i = 32; i < 127; ++i)
            NormalCharacters[i] = (unsigned char)i;
        const TextEntityEntry* entity = SymbolEntities__18_unnamed_Text_cpp_;
        for (int i = 0; i < 42; ++i, ++entity)
            NormalCharacters[entity->ch] = entity->mapped;
    }
    return (signed char)NormalCharacters[(unsigned char)ch];
}

void CTextGroup_Unload(CTextGroupData* self) {
    CIndexedStringGroupStub* sg = &self->strings;
    Clear__19CIndexedStringGroupFv(sg);
    Compact__12CStringGroupFUi(sg, 100, 30);
}

void WarnAboutMissingMessage__10CTextGroupCFUs(CTextGroupData* self, int idx) {
    LogWarning__5CGameFPCce(_g_Game, text_802621E4, idx, self->name.data);
}

unsigned short LastNumber__10CTextGroupCFv(CTextGroupData* self) {
    U32Vec& v = self->strings.offsets;
    return (unsigned short)(v.end() - v.begin());
}

CTextManagerData* __ct__11CTextGroupsFv(CTextManagerData* self) {
    unsigned char alloc;
    __ct__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__FRCQ25x_std24allocator_P10CTextGroup_(&self->groups, &alloc);
    reserve__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__FUi(&self->groups, 10);
    CTextGroupData* nullGroup = 0;
    push_back__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__FRCP10CTextGroup(&self->groups, &nullGroup);
    return self;
}

void __dt__11CTextGroupsFv(CTextManagerData* self, int flags) {
    while (self->groups.end() > self->groups.begin()) {
        CTextGroupData* g = self->groups.back();
        if (g != 0) {
            __dt__19CIndexedStringGroupFv(&g->strings, 2);
            g->name.Destroy();
            __builtin_delete(g);
        }
        pop_back__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__Fv(&self->groups);
    }
    __dt__Q25x_std56vector_P10CTextGroup_Q25x_std24allocator_P10CTextGroup__Fv(&self->groups, 2);
    if (flags & 1)
        __builtin_delete(self);
}

CTextGroupData* Find__11CTextGroupsCFPCc(CTextManagerData* self, const char* name) {
    CTextGroupData* found = 0;
    for (CTextGroupData** it = self->groups.m_begin; !found && it != self->groups.m_end; ++it) {
        if (*it != 0 && x_stricmp__FPCcT0((*it)->name.data, name) == 0)
            found = *it;
    }
    return found;
}

CTextGroupData* Group__11CTextGroupsCFs(CTextManagerData* self, int idx) {
    if (idx > 0 && (unsigned int)idx < (unsigned int)(self->groups.m_end - self->groups.m_begin))
        return self->groups[idx];
    return 0;
}

void LoadAllGroups__11CTextGroupsFv(CTextManagerData* self) {
    for (CTextGroupData** it = self->groups.m_begin; it != self->groups.m_end; ++it) {
        if (*it != 0)
            Load__10CTextGroupFPCc(*it, 0);
    }
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CompactAllGroups__11CTextGroupsFv(CTextManagerData* self) {
    for (CTextGroupData** it = self->groups.m_begin; it != self->groups.m_end; ++it) {
        if (*it != 0) {
            CIndexedStringGroupStub* sg = &(*it)->strings;
            Clear__19CIndexedStringGroupFv(sg);
            Compact__12CStringGroupFUi(sg, 100, 30);
        }
    }
}

extern "C" {
extern const TextEntityEntry SymbolEntities__18_unnamed_Text_cpp_[42] = {
    {"Aacute", 6, 166, 193, 65, 0},
    {"Agrave", 6, 167, 192, 65, 0},
    {"Auml", 4, 142, 196, 65, 0},
    {"Ccedil", 6, 134, 199, 99, 0},
    {"Eacute", 6, 144, 201, 69, 0},
    {"Egrave", 6, 169, 200, 69, 0},
    {"Iacute", 6, 170, 205, 73, 0},
    {"Igrave", 6, 171, 204, 73, 0},
    {"Iuml", 4, 172, 207, 73, 0},
    {"Ntilde", 6, 165, 209, 78, 0},
    {"Oacute", 6, 157, 211, 79, 0},
    {"Ograve", 6, 158, 210, 79, 0},
    {"Ouml", 4, 153, 214, 79, 0},
    {"Uacute", 6, 155, 218, 85, 0},
    {"Ucirc", 5, 152, 251, 117, 0},
    {"Ugrave", 6, 156, 217, 85, 0},
    {"Uuml", 4, 154, 220, 85, 0},
    {"aacute", 6, 160, 225, 97, 0},
    {"acirc", 5, 131, 226, 97, 0},
    {"agrave", 6, 133, 224, 97, 0},
    {"auml", 4, 132, 228, 97, 0},
    {"ccedil", 6, 135, 231, 99, 0},
    {"eacute", 6, 130, 233, 101, 0},
    {"ecirc", 5, 136, 234, 101, 0},
    {"egrave", 6, 138, 232, 101, 0},
    {"iacute", 6, 161, 237, 105, 0},
    {"icirc", 5, 140, 238, 105, 0},
    {"iexcl", 5, 173, 161, 33, 0},
    {"igrave", 6, 141, 236, 105, 0},
    {"iquest", 6, 168, 191, 63, 0},
    {"iuml", 4, 139, 239, 105, 0},
    {"ntilde", 6, 164, 241, 110, 0},
    {"oacute", 6, 162, 243, 111, 0},
    {"ocirc", 5, 147, 244, 111, 0},
    {"ograve", 6, 149, 242, 111, 0},
    {"ouml", 4, 148, 246, 111, 0},
    {"quot", 4, 34, 34, 34, 0},
    {"szlig", 5, 175, 223, 83, 0},
    {"uacute", 6, 163, 250, 117, 0},
    {"ucirc", 5, 151, 251, 117, 0},
    {"ugrave", 6, 150, 249, 117, 0},
    {"uuml", 4, 129, 252, 117, 0},
};
extern const char lbl_802625A0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802625CC[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_802625E8 = 0.0f;
}

int ReadKeyValuePairs__13TextKeyValuesFPCcRQ25x_std7stringsRQ25x_std7stringsi(const char* filename, XStringVec* keys, XStringVec* vals, int unescape) {
    CGameTextStub* game = _g_Game;
    int count = 0;
    const char* path = DataFileName__5CGameCFPCc(game, filename);
    CPlainTextFileParserStub parser;
    __ct__20CPlainTextFileParserFPCc(&parser, path);
    while (!ParserIsEOF(parser)) {
        if (GetNext__20CPlainTextFileParserFv(&parser)) {
            int ok = 0;
            if (ParserIsKey(&parser, "Key")) {
                XString* k = __ct__Q25x_std6stringFPCc(static_cast<XString*>(__nw__FUi(sizeof(XString))), parser.valueBuf);
                if (GetNext__20CPlainTextFileParserFv(&parser) && ParserIsKey(&parser, "Value")) {
                    ok = 1;
                    XString* v = __ct__Q25x_std6stringFPCc(static_cast<XString*>(__nw__FUi(sizeof(XString))), parser.valueBuf);
                    push_back__Q25x_std7stringsFPQ25x_std6string(keys, k);
                    push_back__Q25x_std7stringsFPQ25x_std6string(vals, v);
                    if (unescape != 0)
                        TranslateEscapeSequences__7CTextIdFRQ25x_std6string(*(vals->m_end - 1));
                    ++count;
                }
            } else if (ParserIsKey(&parser, "Comment")) {
                ok = 1;
            }
            if (!ok)
                LogWarning__5CGameFPCce(game, "Invalid format in file: %s", path);
        }
    }
    __dt__20CPlainTextFileParserFv(&parser, 2);
    return count;
}

int ParseKeyValuePairs__13TextKeyValuesFPCcRiPQ25x_std7strings(const char* filename, int* outMaxKey, XStringVec* vals) {
    CGameTextStub* game = _g_Game;
    int count = 0;
    int maxKey = 0;
    const char* path = DataFileName__5CGameCFPCc(game, filename);
    CPlainTextFileParserStub parser;
    __ct__20CPlainTextFileParserFPCc(&parser, path);
    while (!ParserIsEOF(parser)) {
        if (GetNext__20CPlainTextFileParserFv(&parser)) {
            int ok = 0;
            if (ParserIsKey(&parser, "Key")) {
                int k = x_atoi__FPCc(parser.valueBuf);
                if (k > maxKey)
                    maxKey = k;
                if (GetNext__20CPlainTextFileParserFv(&parser) && ParserIsKey(&parser, "Value")) {
                    if (vals != 0) {
                        XString* v = __ct__Q25x_std6stringFPCc(static_cast<XString*>(__nw__FUi(sizeof(XString))), parser.valueBuf);
                        TranslateEscapeSequences__7CTextIdFRQ25x_std6string(v);
                        push_back__Q25x_std7stringsFPQ25x_std6string(vals, v);
                    }
                    ok = 1;
                    ++count;
                }
            } else if (ParserIsKey(&parser, "Comment")) {
                ok = 1;
            }
            if (!ok)
                LogWarning__5CGameFPCce(game, "Invalid format in file: %s", path);
        }
    }
    if (count != 0) {
        if (maxKey < count - 1)
            LogWarning__5CGameFPCce(game, "Key values do not match total number keys (%d) in file: %s. Possible duplicate keys.", count, path);
        if (maxKey > count - 1)
            LogWarning__5CGameFPCce(game, "Key values are not sequential in file: %s.", path);
    }
    *outMaxKey = maxKey;
    __dt__20CPlainTextFileParserFv(&parser, 2);
    return count;
}

void ParseIndexedValues__13TextKeyValuesFPCcR19CIndexedStringGroupi(const char* filename, CIndexedStringGroupStub* sg, int unescape) {
    CGameTextStub* game = _g_Game;
    const char* path = DataFileName__5CGameCFPCc(game, filename);
    CPlainTextFileParserStub parser;
    __ct__20CPlainTextFileParserFPCc(&parser, path);
    if (ParserIsOpen(parser)) {
        GetNext__20CPlainTextFileParserFv(&parser);
        while (!ParserIsEOF(parser)) {
            int ok = 0;
            if (PARSER_IS_KEY(parser, "Key")) {
                int key = x_atoi__FPCc(parser.valueBuf);
                GetNext__20CPlainTextFileParserFv(&parser);
                while (PARSER_IS_KEY(parser, "Value")) {
                    ok = 1;
                    if (key != 0) {
                        if ((unsigned int)key <= sg->offsets.size() &&
                            GetIndexedString(sg, key) != 0) {
                            LogWarning__5CGameFPCce(game, "Duplicate key = %i in file %s", key, filename);
                        } else {
                            Add__19CIndexedStringGroupFPCcUi(sg, parser.valueBuf, key);
                            if (unescape != 0)
                                TranslateEscapeSequences__7CTextIdFPc(GetIndexedString(sg, key));
                        }
                    }
                    GetNext__20CPlainTextFileParserFv(&parser);
                }
            } else if (PARSER_IS_KEY(parser, "Comment")) {
                ok = 1;
                GetNext__20CPlainTextFileParserFv(&parser);
            }
            if (!ok)
                LogWarning__5CGameFPCce(game, "Invalid format in file: %s", path);
        }
    }
    __dt__20CPlainTextFileParserFv(&parser, 2);
}

extern "C" {
extern const char lbl_802626C0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802626EC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80262708[] = "";
extern const CProperty m_MemberProperties__17CTextSubstitution[] = {
    {"w_sub", 14, 0, 0},
    {"w_subm", 15, 4, 0},
    {"w_suhf", 15, 8, 0},
    {"w_suhi", 4, 12, 0},
    {0, 0, 0, 0},
};
extern const char lbl_8026277C[] = "0";
extern const char lbl_80262780[] = "Text message substitution used unrecognized history file '%s'";
}

const char* Apply__17CTextSubstitutionCFPCc(CTextSubData* self, const char* str) {
    const char* ret = str;
    if (str != 0 && self->type != 0) {
        if (self->type == 1) {
            ret = emptyText80262708;
            CHistVec* hist = Find__10CHistoriesCFPCc(_g_Game->histMgr, self->source.data);
            if (hist == 0) {
                LogWarning__5CGameFPCce(_g_Game, text_80262780, self->source.data);
            } else {

                int idx = self->index;
                if (!InRangeRef<int>(idx,1,hist->size())) {
                    LogWarning__5CGameFPCce(_g_Game, "History Text message substitution  used unrecognized history item %i in %s.", idx, self->source.data);
                } else {
                    int val = (*hist)[self->index-1].val;
                    if (self->pattern.length() == 0) {
                        x_sprintf__FPcPCce(StaticBuffer_398, str, val);
                        ret = StaticBuffer_398;
                    } else {
                        const char* hit = x_strstr__FPCcT0(str, self->pattern.data);
                        if (hit == 0) {
                            LogWarning__5CGameFPCce(_g_Game, "Could not find marker '%s' in text '%s'", self->pattern.data, str);
                        } else {
                            char numBuf[24];
                            int numLen = x_sprintf__FPcPCce(numBuf, "%i", val);
                            int prefixLen = hit - str;
                            char* dst = StaticBuffer_398;
                            x_memcpy_pointer(dst, str, prefixLen);
                            dst += prefixLen;
                            x_memcpy_pointer(dst, numBuf, numLen);
                            x_strcpy__FPcPCc(dst + numLen, hit + self->pattern.length());
                            ret = StaticBuffer_398;
                        }
                    }
                }
            }
        } else {
            ret = emptyText80262708;
        }
    }
    return ret;
}

CTextSubData* __ct__17CTextSubstitutionFv(CTextSubData* self) {
    self->pattern.data = m_EmptyData__Q25x_std6string;
    self->source.data = m_EmptyData__Q25x_std6string;
    self->type = 0;
    self->index = 0;
    return self;
}

int ParseProperty__17CTextSubstitutionFR15CTextFileParser(CTextSubData* self, void* parser) {
    int ret = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, m_MemberProperties__17CTextSubstitution) != 0)
        ret = 1;
    return ret;
}

int IsStartedBy__17CTextSubstitutionFRC15CTextFileParser(CTextFileParser* parser) {
    int ret = 0;
    if (*parser == "w_sub") {
        if (x_strcmp__FPCcT0(parser->Value(), text_8026277C) != 0)
            ret = 1;
    }
    return ret;
}

int IsProperty__17CTextSubstitutionFRC15CTextFileParser(void* parser) {
    return FindProperty__15CTextFileParserFPC9CProperty(parser, m_MemberProperties__17CTextSubstitution) != 0;
}

const char* Apply__17CTextSubstitutionFRCQ25x_std70vector_P17CTextSubstitution_Q25x_std31allocator_P17CTextSubstitution__PCc(CTextSubVec* subs, const char* str) {
    const char* ret = str;
    if (subs->m_end > subs->m_begin && str != 0 && *str != 0) {
        if ((subs->m_end - subs->m_begin) == 1) {
            if (*subs->m_begin != 0)
                ret = Apply__17CTextSubstitutionCFPCc(*subs->m_begin, str);
        } else {
            x_strcpy__FPcPCc(StaticBuffer_512, str);
            for (CTextSubData** it = subs->m_begin; it != subs->m_end; ++it) {
                if (*it != 0) {
                    const char* res = Apply__17CTextSubstitutionCFPCc(*it, StaticBuffer_512);
                    if (res != StaticBuffer_512)
                        x_strcpy__FPcPCc(StaticBuffer_512, res);
                }
            }
            ret = StaticBuffer_512;
        }
    }
    return ret;
}

}
