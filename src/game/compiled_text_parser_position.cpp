// Vexx (GJXP51) - Compiled text parser access and positioning

class CCompiledTextFileParser {
public:
    int GetNext(void* out);
    void RestorePosition();
};

extern "C" void Open__17CCompiledTextPartFPCv(void*, const void*);

extern "C" int fn_8012E4C8(void*, void*, int*);

// 0x800B9FA0 (40 bytes): CCompiledTextFileParser::GetNext
int CCompiledTextFileParser::GetNext(void* out) {
    char* self = reinterpret_cast<char*>(this);
    return fn_8012E4C8(self + 0x10, out, reinterpret_cast<int*>(self + 0x44));
}

extern "C" {
// 0x800B9FC8 (8 bytes): fn_800B9FC8
int fn_800B9FC8() {
    return 0;
}
}

extern "C" {
// 0x800B9FD0 (8 bytes): fn_800B9FD0
int fn_800B9FD0() {
    return 0;
}
}

extern "C" {
// 0x800B9FD8 (12 bytes): fn_800B9FD8
void fn_800B9FD8(char* self) {
    *reinterpret_cast<const void**>(self + 0x40) =
        *reinterpret_cast<const void**>(self + 0x10);
}
}

// 0x800B9FE4 (40 bytes): CCompiledTextFileParser::RestorePosition
void CCompiledTextFileParser::RestorePosition() {
    char* self = reinterpret_cast<char*>(this);
    Open__17CCompiledTextPartFPCv(
        self + 0x10, *reinterpret_cast<const void**>(self + 0x40));
}
