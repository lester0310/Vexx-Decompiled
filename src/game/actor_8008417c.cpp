// Actor subsystem: retail 0x8008417C..0x800842C8; class name unknown.
extern "C" {
extern const void* lbl_802AA0F0[];
extern const char lbl_80262988[];

void* __nw__FUi(unsigned int);
void __ct__6CActorFPCcPCcPCc_800BA2D4(void*, const char*, const char*, const char*);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);
int GetProperty__15CTextFileParserFPvPC9CProperty(void*, void*, const void*);
int ParseProperty__6CActorFR15CTextFileParser(void*, void*);
void Setup__6CActorFv(void*);

void* fn_800841C4(void*, const char*, const char*, const char*);
void fn_80084208(void*);

void* Make__12CScreenProxyFPCcPCcPCc(const char* a, const char* b, const char* c) {
    void* p = __nw__FUi(616);
    return fn_800841C4(p, a, b, c);
}

void* fn_800841C4(void* self, const char* a, const char* b, const char* c) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, a, b, c);
    *reinterpret_cast<const void**>(static_cast<char*>(self) + 0x260) = lbl_802AA0F0;
    fn_80084208(self);
    return self;
}

void fn_80084208(void* self) {
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
}

int fn_8008422C(void* self, void* parser) {
    int ret=0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser,self,lbl_80262988) != 0) ret=1;
    else if (ParseProperty__6CActorFR15CTextFileParser(self,parser) != 0) ret=1;
    return ret;
}

void fn_80084294(void* self) {
    Setup__6CActorFv(self);
    char* level = *reinterpret_cast<char**>(static_cast<char*>(self) + 0x58);
    *reinterpret_cast<void**>(level + 0x1BC) = self;
}

}
