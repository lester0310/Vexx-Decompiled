// Actor subsystem: retail 0x8008417C..0x800842C8; class name unknown.
extern "C" {
extern const void* __vt__12CScreenProxy[];

void* __nw__FUi(unsigned int);
void __ct__6CActorFPCcPCcPCc_800BA2D4(void*, const char*, const char*, const char*);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int ParseProperty__6CActorFR15CTextFileParser(void*, void*);
void Setup__6CActorFv(void*);

void* __ct__12CScreenProxyFPCcPCcPCc(void*, const char*, const char*, const char*);
void Initialize__12CScreenProxyFv(void*);

void* Make__12CScreenProxyFPCcPCcPCc(const char* a, const char* b, const char* c) {
    void* p = __nw__FUi(616);
    return __ct__12CScreenProxyFPCcPCcPCc(p, a, b, c);
}

void* __ct__12CScreenProxyFPCcPCcPCc(void* self, const char* a, const char* b, const char* c) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, a, b, c);
    *reinterpret_cast<const void**>(static_cast<char*>(self) + 0x260) = __vt__12CScreenProxy;
    Initialize__12CScreenProxyFv(self);
    return self;
}

void Initialize__12CScreenProxyFv(void* self) {
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80262914[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80262940[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026295C[] = "Filename not saved in release builds.";
extern const float lbl_80262984 = 0.0f;
}

int ParseProperty__12CScreenProxyFR15CTextFileParser(void* self, void* parser) {
    int ret=0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser,self,"") != 0) ret=1;
    else if (ParseProperty__6CActorFR15CTextFileParser(self,parser) != 0) ret=1;
    return ret;
}

void Setup__12CScreenProxyFv(void* self) {
    Setup__6CActorFv(self);
    char* level = *reinterpret_cast<char**>(static_cast<char*>(self) + 0x58);
    *reinterpret_cast<void**>(level + 0x1BC) = self;
}

}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const float lbl_8026298C = 0.0f;
extern const float lbl_80262990 = 0.0f;
extern const float lbl_80262994 = 0.0f;
extern const char lbl_80262998[] = "Blocking on an async load for CRC=%x.\n";
}
