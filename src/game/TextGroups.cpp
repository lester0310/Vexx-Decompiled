// CTextGroup: retail 0x80082434..0x80083C48.
// INFERRED: the file name, from the class.
struct XString;
struct CTextGroupVec;
struct CTextGroupData;
extern "C" { extern char* m_EmptyData__Q25x_std6string; void Delete__Q25x_std6stringFv(XString*); void fn_8023144C(CTextGroupVec*, CTextGroupData**); }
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
    unsigned char pad1D[3];         // 0x1D -> sizeof == 0x20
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
    inline void push_back(CTextGroupData* val) {fn_8023144C(this,&val);}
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
    unsigned char pad0B;            // 0x0B -> sizeof == 0x0C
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

struct ParserVTableSlot {
    short delta;
    short pad;
    void* fn;
};

struct CTextFileParserStub {
    ParserVTableSlot* vtable;       // 0x00 (slot 10 @ 0x50 = GetValue, slot 11 @ 0x58 = IsKey)
};

extern "C" {
struct CGameTextStub;
extern CGameTextStub* _g_Game;
extern char* m_EmptyData__Q25x_std6string;
extern int lbl_802A4B30;
extern unsigned char lbl_80307920[256];
extern const TextEntityEntry SymbolEntities__18_unnamed_Text_cpp_[42];
extern const char lbl_802621E4[];
extern const char lbl_8026270C[];
extern const char lbl_8026277C[];
extern const char m_MemberProperties__17CTextSubstitution[];
extern char lbl_80307E0C[];

void LogWarning__5CGameFPCce(void*, const char*, ...);
void fn_802314BC(unsigned char*, unsigned char*, const unsigned char*);
void Clear__19CIndexedStringGroupFv(CIndexedStringGroupStub*);
void Compact__12CStringGroupFUi(CIndexedStringGroupStub*, unsigned int, unsigned int);
void fn_802314DC(CTextGroupVec*, void*);
void fn_80231328(CTextGroupVec*, int);
void fn_8023144C(CTextGroupVec*, CTextGroupData**);
void __dt__19CIndexedStringGroupFv(CIndexedStringGroupStub*, int);
void Delete__Q25x_std6stringFv(XString*);
void __builtin_delete(void*);
void fn_80231504(CTextGroupVec*);
void fn_8023128C(CTextGroupVec*, int);
int x_stricmp__FPCcT0(const char*, const char*);
int Load__10CTextGroupFPCc(CTextGroupData*, const char*);
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int x_strcmp__FPCcT0(const char*, const char*);
int FindProperty__15CTextFileParserFPC9CProperty(void*, const void*);
const char* Apply__17CTextSubstitutionCFPCc(CTextSubData*, const char*);
char* x_strcpy__FPcPCc(char*, const char*);
}


extern "C" {







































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
    char pad00[0xB0];
    void* histMgr;              // 0xB0 (176)
    char padB4[0x10];
    CTextManagerData* textMgr;  // 0xC4 (196)
    char padC8[0x10];
    void* locMgr;               // 0xD8 (216)
};

struct CPlainTextFileParserStub {
    ParserVTableSlot* vtable;   // 0x0000
    char pad04[0x0890];         // 0x0004..0x0893
    int isOpen;                 // 0x0894 (2196)
    int tokenType;              // 0x0898 (2200)
    char valueBuf[0x0C24];      // 0x089C (2204)..0x14BF -> sizeof == 0x14C0 (5312)
};

extern "C" {

extern const unsigned int npos__Q25x_std6string;
extern char lbl_80309C00[];
extern char lbl_80307A20[];
extern const char lbl_80262148[];
extern const char lbl_8026214C[];
extern const char lbl_80262180[];
extern const char lbl_80262184[];
extern const char lbl_802621B8[];
extern const char lbl_80262208[];
extern const char lbl_80262238[];
extern const char lbl_802625EC[];
extern const char lbl_802625F0[];
extern const char lbl_802625F8[];
extern const char lbl_80262600[];
extern const char lbl_8026261C[];
extern const char lbl_80262674[];
extern const char lbl_802626A0[];
extern const char lbl_80262708[];
extern const char lbl_80262780[];
extern const char lbl_802627C0[];
extern const char lbl_8026280C[];
extern const char lbl_80262834[];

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

static inline int ParserIsKey(void* parser, const char* key) {
    typedef int (*IsKeyFn)(void*, const char*);
    ParserVTableSlot* slot = &static_cast<CTextFileParserStub*>(parser)->vtable[11];
    return ((IsKeyFn)slot->fn)((char*)parser + slot->delta, key);
}

static inline const char* ParserGetValue(void* parser) {
    typedef const char* (*GetValFn)(void*);
    ParserVTableSlot* slot = &static_cast<CTextFileParserStub*>(parser)->vtable[10];
    return ((GetValFn)slot->fn)((char*)parser + slot->delta);
}

static inline int ParserGetInt(void* parser, int* out) {
    typedef int (*GetIntFn)(void*, int*);
    ParserVTableSlot* slot = &static_cast<CTextFileParserStub*>(parser)->vtable[20];
    return ((GetIntFn)slot->fn)((char*)parser + slot->delta, out);
}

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
#define PARSER_IS_KEY(p,k) (((int (*)(void*, const char*))((p).vtable[11].fn))((char*)&(p)+(p).vtable[11].delta,(k)))
static inline void XStringInit(XString* s) {s->data=m_EmptyData__Q25x_std6string;}
static inline char* GetIndexedString(CIndexedStringGroupStub* sg, unsigned int idx) {
    unsigned int off = sg->offsets[idx - 1];
    return (off != 0) ? (sg->buffer + off) : 0;
}


extern "C" {







namespace x_std { class string { public: char* data; string() : data(m_EmptyData__Q25x_std6string) {} string(const string&); unsigned int find_last_of(const char*, unsigned int) const; string& insert(unsigned int,const char*); string& insert(unsigned int,unsigned int,char); string& operator=(const char*); inline ~string(){if(data!=m_EmptyData__Q25x_std6string) Delete__Q25x_std6stringFv(reinterpret_cast<XString*>(this));} }; }

struct CIndexedStringGroupObj : CIndexedStringGroupStub { CIndexedStringGroupObj() { __ct__19CIndexedStringGroupFv(this); } };
struct CTextGroupObj { short id; short pad02; x_std::string name; CIndexedStringGroupObj strings; unsigned char failed; CTextGroupObj() : failed(0) {} };




static inline bool LoadDefault(CTextGroupData* self) { ParseIndexedValues__13TextKeyValuesFPCcR19CIndexedStringGroupi(self->name.data,&self->strings,1); Compact__12CStringGroupFUi(&self->strings,100,30); int count=self->strings.offsets.ssize(); bool loaded=count!=0; if(loaded) Print__7CDebugIFiPCce(lbl_80309C00,0,lbl_80262184,self->name.data,count); return loaded; }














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

int ParseProperty__7CTextIdFR15CTextFileParserPCcPCc(CTextId* self, CTextFileParserStub* parser, const char* groupKey, const char* idxKey) {
    int ret = 0;
    if (ParserIsKey(parser, groupKey)) {
        ret = 1;
        if (ParserGetValue(parser)[0] != '\0') {
            CTextGroupData* g = Find__11CTextGroupsCFPCc(_g_Game->textMgr, ParserGetValue(parser));
            self->groupId = (g != 0) ? g->id : 0;
            if (self->groupId == 0) {
                LogWarning__5CGameFPCce(_g_Game, lbl_8026214C, ParserGetValue(parser));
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

int LoadLanguageVersion__10CTextGroupFv(CTextGroupData* self) {
    int ret = 0;
    void* locMgr = _g_Game->locMgr;
    if (locMgr != 0) {
        x_std::string path(*reinterpret_cast<const x_std::string*>(&self->name));
        unsigned int pos = path.find_last_of(lbl_80262180, npos__Q25x_std6string);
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
                LogWarning__5CGameFPCce(_g_Game, lbl_802621B8, self->name.data);
        }
    }
    self->failed = (unsigned char)(ret ^ 1);
    return ret;
}

const char* Text__10CTextGroupCFUs(CTextManagerData* self, int textId) {
    const char* ret = lbl_80262148;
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
                ret=lbl_80262148;
            }
        }
    }
    return ret;
}

void AddListedGroups__11CTextGroupsFPCc(CTextManagerData* self, const char* filename) {
    CPlainTextFileParserStub parser;
    __ct__20CPlainTextFileParserFPCc(&parser, DataFileName__5CGameCFPCc(_g_Game, filename));
    if (!ParserIsOpen(parser)) {
        LogWarning__5CGameFPCce(_g_Game, lbl_80262208, filename);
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
                fn_8023144C(&self->groups, &tmp);
            }
            Print__7CDebugIFiPCce(lbl_80309C00, 0, lbl_80262238, filename, line.data);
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

int fn_80082E80(int ch) {
    if (lbl_802A4B30 == 0) {
        lbl_802A4B30 = 1;
        unsigned char space = 32;
        fn_802314BC(lbl_80307920, lbl_80307920 + 255, &space);
        for (int i = 32; i < 127; ++i)
            lbl_80307920[i] = (unsigned char)i;
        const TextEntityEntry* entity = SymbolEntities__18_unnamed_Text_cpp_;
        for (int i = 0; i < 42; ++i, ++entity)
            lbl_80307920[entity->ch] = entity->mapped;
    }
    return (signed char)lbl_80307920[(unsigned char)ch];
}

void CTextGroup_Unload(CTextGroupData* self) {
    CIndexedStringGroupStub* sg = &self->strings;
    Clear__19CIndexedStringGroupFv(sg);
    Compact__12CStringGroupFUi(sg, 100, 30);
}

void WarnAboutMissingMessage__10CTextGroupCFUs(CTextGroupData* self, int idx) {
    LogWarning__5CGameFPCce(_g_Game, lbl_802621E4, idx, self->name.data);
}

unsigned short LastNumber__10CTextGroupCFv(CTextGroupData* self) {
    U32Vec& v = self->strings.offsets;
    return (unsigned short)(v.end() - v.begin());
}

CTextManagerData* __ct__11CTextGroupsFv(CTextManagerData* self) {
    unsigned char alloc;
    fn_802314DC(&self->groups, &alloc);
    fn_80231328(&self->groups, 10);
    CTextGroupData* nullGroup = 0;
    fn_8023144C(&self->groups, &nullGroup);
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
        fn_80231504(&self->groups);
    }
    fn_8023128C(&self->groups, 2);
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

void fn_800831D8(CTextManagerData* self) {
    for (CTextGroupData** it = self->groups.m_begin; it != self->groups.m_end; ++it) {
        if (*it != 0) {
            CIndexedStringGroupStub* sg = &(*it)->strings;
            Clear__19CIndexedStringGroupFv(sg);
            Compact__12CStringGroupFUi(sg, 100, 30);
        }
    }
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
            if (ParserIsKey(&parser, lbl_802625EC)) {
                XString* k = __ct__Q25x_std6stringFPCc(static_cast<XString*>(__nw__FUi(sizeof(XString))), parser.valueBuf);
                if (GetNext__20CPlainTextFileParserFv(&parser) && ParserIsKey(&parser, lbl_802625F0)) {
                    ok = 1;
                    XString* v = __ct__Q25x_std6stringFPCc(static_cast<XString*>(__nw__FUi(sizeof(XString))), parser.valueBuf);
                    push_back__Q25x_std7stringsFPQ25x_std6string(keys, k);
                    push_back__Q25x_std7stringsFPQ25x_std6string(vals, v);
                    if (unescape != 0)
                        TranslateEscapeSequences__7CTextIdFRQ25x_std6string(*(vals->m_end - 1));
                    ++count;
                }
            } else if (ParserIsKey(&parser, lbl_802625F8)) {
                ok = 1;
            }
            if (!ok)
                LogWarning__5CGameFPCce(game, lbl_80262600, path);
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
            if (ParserIsKey(&parser, lbl_802625EC)) {
                int k = x_atoi__FPCc(parser.valueBuf);
                if (k > maxKey)
                    maxKey = k;
                if (GetNext__20CPlainTextFileParserFv(&parser) && ParserIsKey(&parser, lbl_802625F0)) {
                    if (vals != 0) {
                        XString* v = __ct__Q25x_std6stringFPCc(static_cast<XString*>(__nw__FUi(sizeof(XString))), parser.valueBuf);
                        TranslateEscapeSequences__7CTextIdFRQ25x_std6string(v);
                        push_back__Q25x_std7stringsFPQ25x_std6string(vals, v);
                    }
                    ok = 1;
                    ++count;
                }
            } else if (ParserIsKey(&parser, lbl_802625F8)) {
                ok = 1;
            }
            if (!ok)
                LogWarning__5CGameFPCce(game, lbl_80262600, path);
        }
    }
    if (count != 0) {
        if (maxKey < count - 1)
            LogWarning__5CGameFPCce(game, lbl_8026261C, count, path);
        if (maxKey > count - 1)
            LogWarning__5CGameFPCce(game, lbl_80262674, path);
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
            if (PARSER_IS_KEY(parser, lbl_802625EC)) {
                int key = x_atoi__FPCc(parser.valueBuf);
                GetNext__20CPlainTextFileParserFv(&parser);
                while (PARSER_IS_KEY(parser, lbl_802625F0)) {
                    ok = 1;
                    if (key != 0) {
                        if ((unsigned int)key <= sg->offsets.size() &&
                            GetIndexedString(sg, key) != 0) {
                            LogWarning__5CGameFPCce(game, lbl_802626A0, key, filename);
                        } else {
                            Add__19CIndexedStringGroupFPCcUi(sg, parser.valueBuf, key);
                            if (unescape != 0)
                                TranslateEscapeSequences__7CTextIdFPc(GetIndexedString(sg, key));
                        }
                    }
                    GetNext__20CPlainTextFileParserFv(&parser);
                }
            } else if (PARSER_IS_KEY(parser, lbl_802625F8)) {
                ok = 1;
                GetNext__20CPlainTextFileParserFv(&parser);
            }
            if (!ok)
                LogWarning__5CGameFPCce(game, lbl_80262600, path);
        }
    }
    __dt__20CPlainTextFileParserFv(&parser, 2);
}

const char* Apply__17CTextSubstitutionCFPCc(CTextSubData* self, const char* str) {
    const char* ret = str;
    if (str != 0 && self->type != 0) {
        if (self->type == 1) {
            ret = lbl_80262708;
            CHistVec* hist = Find__10CHistoriesCFPCc(_g_Game->histMgr, self->source.data);
            if (hist == 0) {
                LogWarning__5CGameFPCce(_g_Game, lbl_80262780, self->source.data);
            } else {

                int idx = self->index;
                if (!InRangeRef<int>(idx,1,hist->size())) {
                    LogWarning__5CGameFPCce(_g_Game, lbl_802627C0, idx, self->source.data);
                } else {
                    int val = (*hist)[self->index-1].val;
                    if (self->pattern.length() == 0) {
                        x_sprintf__FPcPCce(lbl_80307A20, str, val);
                        ret = lbl_80307A20;
                    } else {
                        const char* hit = x_strstr__FPCcT0(str, self->pattern.data);
                        if (hit == 0) {
                            LogWarning__5CGameFPCce(_g_Game, lbl_8026280C, self->pattern.data, str);
                        } else {
                            char numBuf[24];
                            int numLen = x_sprintf__FPcPCce(numBuf, lbl_80262834, val);
                            int prefixLen = hit - str;
                            char* dst = lbl_80307A20;
                            x_memcpy_pointer(dst, str, prefixLen);
                            dst += prefixLen;
                            x_memcpy_pointer(dst, numBuf, numLen);
                            x_strcpy__FPcPCc(dst + numLen, hit + self->pattern.length());
                            ret = lbl_80307A20;
                        }
                    }
                }
            }
        } else {
            ret = lbl_80262708;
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

int IsStartedBy__17CTextSubstitutionFRC15CTextFileParser(CTextFileParserStub* parser) {
    int ret = 0;
    typedef int (*IsKeyFn)(void*, const char*);
    typedef const char* (*GetValFn)(void*);
    ParserVTableSlot* isKey = &parser->vtable[11];
    if (((IsKeyFn)isKey->fn)((char*)parser + isKey->delta, lbl_8026270C) != 0) {
        ParserVTableSlot* getVal = &parser->vtable[10];
        if (x_strcmp__FPCcT0(((GetValFn)getVal->fn)((char*)parser + getVal->delta), lbl_8026277C) != 0)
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
            x_strcpy__FPcPCc(lbl_80307E0C, str);
            for (CTextSubData** it = subs->m_begin; it != subs->m_end; ++it) {
                if (*it != 0) {
                    const char* res = Apply__17CTextSubstitutionCFPCc(*it, lbl_80307E0C);
                    if (res != lbl_80307E0C)
                        x_strcpy__FPcPCc(lbl_80307E0C, res);
                }
            }
            ret = lbl_80307E0C;
        }
    }
    return ret;
}

}
