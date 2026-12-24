// CCompiledTextFileParser (0x800B9768-0x800BA00C): reads a compiled ("binary") text file part by part. The method names
// and argument types are from the PS2 release. The first two functions are the end of CPlainTextFileParser.

struct vector2;
struct vector3;
struct vector4;
struct quaternion;

extern "C" const char lbl_80267474[];  // "", shared with the rest of the original file
extern "C" char* m_EmptyData__Q25x_std6string;
int x_stricmp(const char* a, const char* b) __asm__("x_stricmp__FPCcT0");

namespace x_std {
class string {
public:
    char* data;

    string() : data(m_EmptyData__Q25x_std6string) {}
    ~string() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete();
    }
    string& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");
    void Delete() __asm__("Delete__Q25x_std6stringFv");
};
}

class CTextFile {
public:
    int line;

    int GetPosition();
    void Skip(int count) __asm__("fn_800B12B8");
};

struct TextPosition {
    int offset;
    int line;
};

class CPlainTextFileParser {
public:
    char field0[2196];
    CTextFile* file;
    char field2200[3104];
    TextPosition saved;  // 5304

    void SavePosition();
    void RestorePosition();
};

// One entry of the file.
class CCompiledTextPart {
public:
    const void* data;
    int field4;
    int field8;
    const char* name;
    const char* value;  // 16
    int length;         // 20, INFERRED
    int field24;
    int indentation;    // 28
    int count;          // 32
    int field36;

    CCompiledTextPart() { Initialize(); }
    void Initialize() __asm__("Initialize__23CCompiledTextFileParserFv");
    void Open(const void* data) __asm__("Open__17CCompiledTextPartFPCv");
    int Get(vector2& value, int index) const __asm__("fn_8012E358");
    int Get(vector3& value, int index) const __asm__("fn_8012E3B4");
    int Get(vector4& value, int index) const;
    int Get(quaternion& value, int index) const __asm__("fn_8012E46C");
    int Get(double& value, int index) const __asm__("fn_8012E2C8");
    int Get(float& value, int index) const __asm__("fn_8012E310");
    int Get(int& value, int index) const __asm__("fn_8012DC1C");
    int Get(short& value, int index) const __asm__("fn_8012DD28");
    int Get(signed char& value, int index) const __asm__("fn_8012DE34");
    int Get(unsigned short& value, int index) const __asm__("fn_8012DF2C");
    int Get(unsigned char& value, int index) const __asm__("fn_8012E038");
    int Get(x_std::string& value) const __asm__("fn_8012E130");
    int GetNext(x_std::string& value, int& position) const __asm__("fn_8012E4C8");
    int GetBoolean(int& value) const __asm__("fn_8012E554");
    int GetInteger(int& value, int index) const __asm__("fn_8012E640");
};

// The method tables belong to another part of the original file, so this file only refers to them.
#pragma interface

class CTextFileParser {
public:
    CTextFileParser() {}
    virtual ~CTextFileParser() {}
    virtual const char* FileName() const = 0;
    virtual int LineNumber() const = 0;  // INFERRED name
    virtual int IsDone() const = 0;
    virtual int GetNext() = 0;
    virtual int Indentation() const = 0;
    virtual int FileIndentation() const = 0;
    virtual const char* Name() const = 0;
    virtual int Count() const = 0;
    virtual const char* Value() const = 0;
    virtual int operator==(const char* text) const = 0;
    virtual int operator!=(const char* text) const = 0;
    virtual int HasValue(const char* text) const = 0;
    virtual const char* RawData() const = 0;
    virtual int RawDataLength() const = 0;
    virtual const char* SectionData() const = 0;
    virtual int SectionDataLength() const = 0;
    virtual int Get(double* value) const = 0;
    virtual int Get(float* value) const = 0;
    virtual int Get(int* value) const = 0;
    virtual int Get(short* value) const = 0;
    virtual int Get(signed char* value) const = 0;
    virtual int Get(unsigned short* value) const = 0;
    virtual int Get(unsigned char* value) const = 0;
    virtual int Get(x_std::string* value) const = 0;
    virtual int GetBoolean(int* value) const = 0;
    virtual int GetBoolean(unsigned char* value) const = 0;
    virtual int GetInteger(int* value) const = 0;
    virtual int GetNext(vector2* value) = 0;
    virtual int GetNext(vector3* value) = 0;
    virtual int GetNext(vector4* value) = 0;
    virtual int GetNext(quaternion* value) = 0;
    virtual int GetNext(double* value) = 0;
    virtual int GetNext(float* value) = 0;
    virtual int GetNext(int* value) = 0;
    virtual int GetNext(short* value) = 0;
    virtual int GetNext(signed char* value) = 0;
    virtual int GetNext(unsigned short* value) = 0;
    virtual int GetNext(unsigned char* value) = 0;
    virtual int GetNext(x_std::string* value) = 0;
    // 14 methods that take the name of a property follow here, then NoteSuccess and others.
};

class CCompiledTextFileParser : public CTextFileParser {
public:
    x_std::string fileName;  // 4
    const void* data;        // 8
    int dataLength;          // 12
    CCompiledTextPart part;  // 16
    int started;             // 56, INFERRED
    x_std::string text;      // 60, INFERRED
    const void* savedPart;   // 64
    int index;               // 68: the value that GetNext reads next

    CCompiledTextFileParser();
    virtual ~CCompiledTextFileParser();
    void Close();
    int OpenStream(const void* stream, int length);
    int IsReady() const;
    virtual int IsDone() const;
    virtual int Indentation() const;
    virtual int FileIndentation() const;
    virtual const char* Name() const;
    virtual int Count() const;
    virtual const char* Value() const;
    virtual int operator==(const char* text) const;
    virtual int operator!=(const char* text) const;
    virtual int HasValue(const char* text) const;
    virtual const char* RawData() const;
    virtual int RawDataLength() const;
    virtual const char* SectionData() const;
    virtual int SectionDataLength() const;
    virtual int Get(double* value) const;
    virtual int Get(float* value) const;
    virtual int Get(int* value) const;
    virtual int Get(short* value) const;
    virtual int Get(signed char* value) const;
    virtual int Get(unsigned short* value) const;
    virtual int Get(unsigned char* value) const;
    virtual int Get(x_std::string* value) const;
    virtual int GetBoolean(int* value) const;
    virtual int GetBoolean(unsigned char* value) const;
    virtual int GetInteger(int* value) const;
    virtual int GetNext(vector2* value);
    virtual int GetNext(vector3* value);
    virtual int GetNext(vector4* value);
    virtual int GetNext(quaternion* value);
    virtual int GetNext(double* value);
    virtual int GetNext(float* value);
    virtual int GetNext(int* value);
    virtual int GetNext(short* value);
    virtual int GetNext(signed char* value);
    virtual int GetNext(unsigned short* value);
    virtual int GetNext(unsigned char* value);
    virtual int GetNext(x_std::string* value);
    int FloatIsNext();
    int IntegerIsNext();
    void SavePosition();
    void RestorePosition();

    void Reset() {
        data = 0;
        dataLength = 0;
        started = 0;
    }
    bool HasStream() const { return data && dataLength; }
};

void CPlainTextFileParser::SavePosition() {
    TextPosition& position = saved;
    position.line = file->line;
    position.offset = file->GetPosition();
}

void CPlainTextFileParser::RestorePosition() {
    const TextPosition& position = saved;
    file->Skip(position.offset - file->GetPosition());
    file->line = position.line;
}

CCompiledTextFileParser::CCompiledTextFileParser() {
    Reset();
    savedPart = 0;
}

CCompiledTextFileParser::~CCompiledTextFileParser() {
    Close();
}

void CCompiledTextFileParser::Close() {
    Reset();
}

int CCompiledTextFileParser::OpenStream(const void* stream, int length) {
    data = stream;
    if (stream)
        dataLength = length;
    else
        dataLength = 0;
    text = lbl_80267474;
    return IsReady();
}

int CCompiledTextFileParser::IsReady() const {
    return data && dataLength;
}

int CCompiledTextFileParser::IsDone() const {
    return !HasStream() || !dataLength || (started && !part.field4);
}

int CCompiledTextFileParser::Indentation() const {
    return part.indentation;
}

int CCompiledTextFileParser::FileIndentation() const {
    return 0;
}

const char* CCompiledTextFileParser::Name() const {
    if (!IsDone())
        return part.name;
    return lbl_80267474;
}

int CCompiledTextFileParser::Count() const {
    return part.count;
}

const char* CCompiledTextFileParser::Value() const {
    return part.value ? part.value : lbl_80267474;
}

int CCompiledTextFileParser::operator==(const char* other) const {
    return x_stricmp(other, Name()) == 0;
}

int CCompiledTextFileParser::operator!=(const char* other) const {
    return !(*this == other);
}

int CCompiledTextFileParser::HasValue(const char* other) const {
    return Value() && x_stricmp(other, Value()) == 0;
}

const char* CCompiledTextFileParser::RawData() const {
    return reinterpret_cast<const char*>(part.length);
}

int CCompiledTextFileParser::RawDataLength() const {
    return part.field8;
}

const char* CCompiledTextFileParser::SectionData() const {
    return reinterpret_cast<const char*>(part.length);
}

int CCompiledTextFileParser::SectionDataLength() const {
    return part.field8;
}

int CCompiledTextFileParser::Get(double* value) const {
    return part.Get(*value, 0);
}

int CCompiledTextFileParser::Get(float* value) const {
    return part.Get(*value, 0);
}

int CCompiledTextFileParser::Get(int* value) const {
    return part.Get(*value, 0);
}

int CCompiledTextFileParser::Get(short* value) const {
    return part.Get(*value, 0);
}

int CCompiledTextFileParser::Get(signed char* value) const {
    return part.Get(*value, 0);
}

int CCompiledTextFileParser::Get(unsigned short* value) const {
    return part.Get(*value, 0);
}

int CCompiledTextFileParser::Get(unsigned char* value) const {
    return part.Get(*value, 0);
}

int CCompiledTextFileParser::Get(x_std::string* value) const {
    return part.Get(*value);
}

int CCompiledTextFileParser::GetBoolean(int* value) const {
    return part.GetBoolean(*value);
}

int CCompiledTextFileParser::GetBoolean(unsigned char* value) const {
    int boolean;
    int found = part.GetBoolean(boolean);
    if (found)
        *value = boolean;
    return found;
}

int CCompiledTextFileParser::GetInteger(int* value) const {
    return part.GetInteger(*value, 0);
}

int CCompiledTextFileParser::GetNext(vector2* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(vector3* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(vector4* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(quaternion* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(double* value) {
    return 0;
}

int CCompiledTextFileParser::GetNext(float* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(int* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(short* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(signed char* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(unsigned short* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(unsigned char* value) {
    return part.Get(*value, index++);
}

int CCompiledTextFileParser::GetNext(x_std::string* value) {
    return part.GetNext(*value, index);
}

int CCompiledTextFileParser::FloatIsNext() {
    return 0;
}

int CCompiledTextFileParser::IntegerIsNext() {
    return 0;
}

void CCompiledTextFileParser::SavePosition() {
    savedPart = part.data;
}

void CCompiledTextFileParser::RestorePosition() {
    part.Open(savedPart);
}
