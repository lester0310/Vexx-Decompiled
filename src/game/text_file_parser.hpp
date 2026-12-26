#ifndef GAME_TEXT_FILE_PARSER_HPP
#define GAME_TEXT_FILE_PARSER_HPP

// Readers of text files, plain and compiled. Method names and argument types are from the PS2 release.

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
    string(const char* text);
    string(const string& other);
    ~string() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete();
    }
    string& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");
    string& operator=(const string& other) __asm__("__as__Q25x_std6stringFRCQ25x_std6string");
    unsigned int size() const;
    int compare(const string& other) const __asm__("compare__Q25x_std6stringCFRCQ25x_std6string");
    unsigned int find(const char* text, unsigned int start) const __asm__("find__Q25x_std6stringCFPCcUi");
    string substr(unsigned int start, unsigned int length) const __asm__("substr__Q25x_std6stringCFUiUi");
    void RemoveLast(unsigned int count) __asm__("fn_80015358");
    void CutAt(unsigned int length) { RemoveLast(reinterpret_cast<const int*>(data)[-2] - length); }
    void ToLower() __asm__("x_to_lower__Q25x_std6stringFv");
    void Resize(unsigned int length) __asm__("x_resize__Q25x_std6stringFUi");
    void Reserve(unsigned int length) __asm__("reserve__Q25x_std6stringFUi");
    char* Data() __asm__("x_data__Q25x_std6stringFv");
    void Delete() __asm__("Delete__Q25x_std6stringFv");
};
}

class CTextFile {
public:
    // One word of the file.
    struct tokentype {
        int type;
        char name[1024];        // 4
        char field1028[4];
        float floatValue;       // 1032
        int intValue;           // 1036
        int number;             // 1040: see kNumberFloat
        int indentation;        // 1044
        int count;              // 1048
        char value[2052];       // 1052

        int operator==(const char* text) const __asm__("__eq__Q29CTextFile9tokentypeCFPCc");
    };

    int line;
    char field4[2084];
    int length;                 // 2088
    char field2092[8];
    const char* data;           // 2100
    char field2104[88];

    CTextFile();
    ~CTextFile();
    int Load(const char* name, int mode) __asm__("LoadTextFile__9CTextFileFPCc");
    int Load(char* text, int length) __asm__("LoadTextFile__9CTextFileFPci");
    void Unload() __asm__("UnloadTextFile__9CTextFileFv");
    const char* GetFilename() const;
    int GetPosition();
    void Skip(int count) __asm__("SeekRelative__9CTextFileFi");
    int GetToken(tokentype* token, int peek) __asm__("GetToken__9CTextFileFPQ29CTextFile9tokentypei");
    int Get(vector2* value) __asm__("Get_800B1528__9CTextFile");
    int Get(vector3* value) __asm__("Get_800B1568__9CTextFile");
    int Get(vector4* value) __asm__("Get__9CTextFileFP7vector4");
    int Get(quaternion* value) __asm__("Get__9CTextFileFP10quaternion");
    int Get(double* value) __asm__("Get__9CTextFileFPd");
    int Get(x_std::string* value) __asm__("Get__9CTextFileFPQ25x_std6string");
};
enum { kTokenText = 2, kTokenNumber = 4, kTokenEnd = 5 };  // tokentype::type
enum { kNumberFloat = 1, kNumberInt = 2 };                 // tokentype::number

// One entry of the file.
class CCompiledTextPart {
public:
    const void* data;
    int field4;
    int field8;
    const char* name;
    const char* value;  // 16
    const void* following;  // 20, INFERRED
    int field24;
    int indentation;    // 28
    int count;          // 32
    int field36;

    CCompiledTextPart();
    const void* Next() const __asm__("Next__17CCompiledTextPartCFv");
    // The part after this one; parts of the kinds 1 and 2 keep its address. INFERRED
    const void* Following() const {
        if (field4 == 1 || field4 == 2)
            return following;
        return Next();
    }
    void Open(const void* data) __asm__("Open__17CCompiledTextPartFPCv");
    int Get(vector2& value, int index) const __asm__("fn_8012E358");
    int Get(vector3& value, int index) const __asm__("fn_8012E3B4");
    int Get(vector4& value, int index) const;
    int Get(quaternion& value, int index) const __asm__("fn_8012E46C");
    int Get(double& value, int index) const __asm__("fn_8012E2C8");
    int Get(float& value, int index) const __asm__("fn_8012E310");
    int Get(int& value, int index) const __asm__("Get__17CCompiledTextPartCFRii");
    int Get(short& value, int index) const __asm__("Get__17CCompiledTextPartCFRsi");
    int Get(signed char& value, int index) const __asm__("Get__17CCompiledTextPartCFRSci");
    int Get(unsigned short& value, int index) const __asm__("Get__17CCompiledTextPartCFRUsi");
    int Get(unsigned char& value, int index) const __asm__("Get__17CCompiledTextPartCFRUci");
    int Get(x_std::string& value) const __asm__("Get__17CCompiledTextPartCFRQ25x_std6string");
    int GetNext(x_std::string& value, int& position) const __asm__("GetNext__17CCompiledTextPartCFRQ25x_std6stringRi");
    int GetBoolean(int& value) const __asm__("GetBoolean__17CCompiledTextPartCFRi");
    int GetInteger(int& value, int index) const __asm__("GetInteger__17CCompiledTextPartCFRii");
};

// The method tables belong to another part of the original file, so this file only refers to them.
#pragma interface

struct CProperty {
    struct CEnumeration {
        const char* name;
        int value;
    };
    const char* name;
    int kind;
    int offset;
    const void* extra;          // scale, mask or enumerations, by kind
};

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
    virtual int Get(const char* name, vector2* value);
    virtual int Get(const char* name, vector3* value);
    virtual int Get(const char* name, vector4* value);
    virtual int Get(const char* name, quaternion* value);
    virtual int Get(const char* name, float* value);
    virtual int Get(const char* name, int* value);
    virtual int Get(const char* name, short* value);
    virtual int Get(const char* name, signed char* value);
    virtual int Get(const char* name, unsigned short* value);
    virtual int Get(const char* name, unsigned char* value);
    virtual int Get(const char* name, x_std::string* value);
    virtual int GetBoolean(const char* name, int* value);
    virtual int GetBoolean(const char* name, unsigned char* value);
    virtual int GetInteger(const char* name, int* value);
    virtual int FloatIsNext() = 0;
    virtual int IntegerIsNext() = 0;
    virtual void NoteSuccess(const char* text) const;
    virtual void NoteFailure(const char* text) const;
    virtual void SavePosition() = 0;
    virtual void RestorePosition() = 0;

    int GetProperty(void* object, const CProperty& property);
    const CProperty* FindProperty(const CProperty* properties);
    int GetProperty(void* object, const CProperty* properties);
};

class CPlainTextFileParser : public CTextFileParser {
public:
    struct CPosition {
        int offset;
        int line;
    };

    CTextFile text;             // 4
    CTextFile* file;            // 2196
    CTextFile::tokentype token; // 2200
    CPosition saved;            // 5304

    CPlainTextFileParser(const char* name);
    virtual ~CPlainTextFileParser();
    int Load(const char* name, int mode);
    int Load(char* data, int length);
    int Load(CTextFile* source);
    int IsReady() const;
    virtual const char* FileName() const;
    virtual int LineNumber() const;
    virtual int IsDone() const;
    virtual int GetNext();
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
    virtual int FloatIsNext();
    virtual int IntegerIsNext();
    virtual void SavePosition();
    virtual void RestorePosition();
    virtual int Get(const char* name, vector2* value);
    virtual int Get(const char* name, vector3* value);
    virtual int Get(const char* name, vector4* value);
    virtual int Get(const char* name, quaternion* value);
    virtual int Get(const char* name, float* value);
    virtual int Get(const char* name, int* value);
    virtual int Get(const char* name, short* value);
    virtual int Get(const char* name, signed char* value);
    virtual int Get(const char* name, unsigned short* value);
    virtual int Get(const char* name, unsigned char* value);
    virtual int Get(const char* name, x_std::string* value);
    virtual int GetBoolean(const char* name, int* value);
    virtual int GetBoolean(const char* name, unsigned char* value);
    virtual int GetInteger(const char* name, int* value);
    void SavePosition(CPosition& position) const;
    void RestorePosition(const CPosition& position);

    void Save(CPosition& position) const {
        position.line = file->line;
        position.offset = file->GetPosition();
    }
    void Restore(const CPosition& position) {
        file->Skip(position.offset - file->GetPosition());
        file->line = position.line;
    }
    bool HasFile() const { return file != 0; }
    const CTextFile::tokentype& Token() const { return token; }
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
    virtual const char* FileName() const;
    virtual int LineNumber() const;
    virtual int GetNext();
    int OpenFile(const char* name, int offset);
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
    virtual int FloatIsNext();
    virtual int IntegerIsNext();
    virtual void SavePosition();
    virtual void RestorePosition();

    void Reset() {
        data = 0;
        dataLength = 0;
        started = 0;
    }
    bool HasStream() const { return data && dataLength; }
};

#endif
