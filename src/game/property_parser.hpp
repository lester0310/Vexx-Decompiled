#ifndef GAME_PROPERTY_PARSER_HPP
#define GAME_PROPERTY_PARSER_HPP
// CTextFileParser, the reader that every ParseProperty gets, and CProperty, one line of the property table of a class. Method names and argument types
// are from the PS2 release. In a header of its own, because the files have their own forms of x_std::string.

struct vector2;
struct vector3;
struct vector4;
struct quaternion;
namespace x_std {
class string;
}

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

    static const CEnumeration* FindEnumeration(const char* name, const CEnumeration* enumerations);
};

class CTextFileParser {
public:
    CTextFileParser();
    virtual ~CTextFileParser();
    virtual const char* FileName() const = 0;
    virtual int IsCompiled() const = 0;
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

// Small functions that are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "property_parser_inlines"
inline CTextFileParser::CTextFileParser() {}
inline CTextFileParser::~CTextFileParser() {}
#pragma interface

#endif
