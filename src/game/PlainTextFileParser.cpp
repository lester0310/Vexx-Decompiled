// Vexx (GJXP51) - the readers of text files: CTextFileParser, CPlainTextFileParser and CCompiledTextFileParser
// Range: 0x800B69FC - 0x800BA00C (13840 bytes, 134 functions). INFERRED: the file name, from the class.
// Owns .rodata 0x8026742C-0x80267524. The method names and argument types are from the PS2 release.
#pragma implementation "text_file_parser.hpp"
#pragma implementation "history_types.hpp"
#pragma implementation "materials_paths_types.hpp"
#pragma implementation "scene_materials_types.hpp"
#pragma implementation "property_parser.hpp"
#include "game/text_file_parser.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_802673E4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80267410[] = "OS HALTED in DebugHalt()\n";
}

extern "C" {
// Strings, with their text at the end of the file: GCC would make second copies of a text that it knows already here.
extern const char lbl_80267478[];  // "[%i]"
extern const char lbl_80267480[];  // message of NoteSuccess
extern const char lbl_802674A0[];  // message of NoteFailure
extern const char lbl_802674CC[];  // "false"
extern const char lbl_802674D4[];  // "true"
extern const char lbl_802674DC[];  // ",": end of a line
extern const char lbl_802674E0[];  // "rb": mode for reading

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
void (*m_DebugPrinter__15CTextFileParser)(const char* format, ...) __attribute__((aligned(8))) = 0;  // output of the messages

extern void* (*_STDIO_Open)(const char* name, const char* mode);
extern int (*_STDIO_FileLength)(void* stream);
extern int (*_STDIO_Seek)(void* stream, int offset, int origin);
extern int (*_STDIO_Read)(void* stream, void* to, int size);  // read
extern int (*_STDIO_Close)(void* stream);
void __builtin_delete(void* memory);
char* x_strcpy__FPcPCc(char* to, const char* from);
int x_strcmp__FPCcT0(const char* a, const char* b);
int x_sprintf__FPcPCce(char* to, const char* format, ...);
int GetFloat__7CParserFRPCcRf(const char*& text, float& value);
int thunk_FUN_8012e88c_8012E87C(const char*& text, int& value);
const CProperty::CEnumeration* FindEnumeration__9CPropertyFPCcPCQ29CProperty12CEnumeration(const char* name, const CProperty::CEnumeration* list);
const CProperty* FindProperty__15CTextFileParserCFPC9CProperty(const CProperty* properties, const char* name);
}

// Kinds of a property.
enum {
    kInt = 1, kSignedChar, kShort, kUnsigned, kUnsignedChar, kUnsignedShort, kBoolean = 8, kByteBoolean, kByteFlag, kShortFlag, kFlag,
    kFloat, kEnumeration, kString, kCharacters, kVector2, kVector3, kVector4, kQuaternion
};

int CTextFileParser::GetProperty(void* object, const CProperty& property) {
    int result = 0;
    switch (property.kind) {
    case kInt:
    case kUnsigned:
        result = Get(reinterpret_cast<int*>(static_cast<char*>(object) + property.offset));
        break;
    case kShort:
        result = Get(reinterpret_cast<short*>(static_cast<char*>(object) + property.offset));
        break;
    case kSignedChar:
        result = Get(reinterpret_cast<signed char*>(static_cast<char*>(object) + property.offset));
        break;
    case kUnsignedShort:
        result = Get(reinterpret_cast<unsigned short*>(static_cast<char*>(object) + property.offset));
        break;
    case kUnsignedChar:
        result = Get(reinterpret_cast<unsigned char*>(static_cast<char*>(object) + property.offset));
        break;
    case kEnumeration: {
        int* value = reinterpret_cast<int*>(static_cast<char*>(object) + property.offset);
        const CProperty::CEnumeration* list = static_cast<const CProperty::CEnumeration*>(property.extra);
        if (list) {
            const CProperty::CEnumeration* found = FindEnumeration__9CPropertyFPCcPCQ29CProperty12CEnumeration(Value(), list);
            if (found) {
                *value = found->value;
                result = 1;
            }
        } else {
            result = GetInteger(value);
        }
        break;
    }
    case kBoolean:
        result = GetBoolean(reinterpret_cast<int*>(static_cast<char*>(object) + property.offset));
        break;
    case kByteBoolean:
        result = GetBoolean(reinterpret_cast<unsigned char*>(static_cast<char*>(object) + property.offset));
        break;
    case kByteFlag: {
        int on;
        result = GetBoolean(&on);
        unsigned char* flags = reinterpret_cast<unsigned char*>(static_cast<char*>(object) + property.offset);
        unsigned char mask = *static_cast<const unsigned char*>(property.extra);
        *flags = on ? *flags | mask : *flags & ~mask;
        break;
    }
    case kShortFlag: {
        int on;
        result = GetBoolean(&on);
        unsigned short* flags = reinterpret_cast<unsigned short*>(static_cast<char*>(object) + property.offset);
        unsigned short mask = *static_cast<const unsigned short*>(property.extra);
        *flags = on ? *flags | mask : *flags & ~mask;
        break;
    }
    case kFlag: {
        int on;
        result = GetBoolean(&on);
        unsigned int* flags = reinterpret_cast<unsigned int*>(static_cast<char*>(object) + property.offset);
        unsigned int mask = *static_cast<const unsigned int*>(property.extra);
        *flags = on ? *flags | mask : *flags & ~mask;
        break;
    }
    case kFloat: {
        float* value = reinterpret_cast<float*>(static_cast<char*>(object) + property.offset);
        result = Get(value);
        if (result && property.extra) {
            float scale = *static_cast<const float*>(property.extra);
            value[0] *= scale;
        }
        break;
    }
    case kString:
        result = Get(reinterpret_cast<x_std::string*>(static_cast<char*>(object) + property.offset));
        break;
    case kCharacters:
        x_strcpy__FPcPCc(static_cast<char*>(object) + property.offset, Value());
        result = 1;
        break;
    case kVector2: {
        float* value = reinterpret_cast<float*>(static_cast<char*>(object) + property.offset);
        result = GetNext(reinterpret_cast<vector2*>(value));
        if (result && property.extra) {
            float scale = *static_cast<const float*>(property.extra);
            value[0] *= scale;
            value[1] *= scale;
        }
        break;
    }
    case kVector3: {
        float* value = reinterpret_cast<float*>(static_cast<char*>(object) + property.offset);
        result = GetNext(reinterpret_cast<vector3*>(value));
        if (result && property.extra) {
            float scale = *static_cast<const float*>(property.extra);
            value[0] *= scale;
            value[1] *= scale;
            value[2] *= scale;
        }
        break;
    }
    case kVector4: {
        float* value = reinterpret_cast<float*>(static_cast<char*>(object) + property.offset);
        result = GetNext(reinterpret_cast<vector4*>(value));
        if (result && property.extra) {
            float scale = *static_cast<const float*>(property.extra);
            value[0] *= scale;
            value[1] *= scale;
            value[2] *= scale;
            value[3] *= scale;
        }
        break;
    }
    case kQuaternion:
        result = GetNext(reinterpret_cast<quaternion*>(static_cast<char*>(object) + property.offset));
        break;
    }
    return result;
}

int CCompiledTextFileParser::OpenFile(const char* name, int offset) {
    Close();
    text = name;
    void* stream = name && *name ? _STDIO_Open(name, lbl_802674E0) : 0;
    if (stream) {
        dataLength = _STDIO_FileLength(stream) - offset;
        _STDIO_Seek(stream, offset, 0);
        fileName.Resize(dataLength);
        data = fileName.data;
        char* to = fileName.Data();
        int size = dataLength;
        if (_STDIO_Read(stream, to, size) / size != 1)
            Close();
        _STDIO_Close(stream);
    }
    return IsReady();
}

int CCompiledTextFileParser::GetNext() {
    int result = 0;
    if (!IsDone()) {
        const void* next;
        index = 0;
        if (!started)
            next = data;
        else
            next = part.Following();
        started = 1;
        const char* end = static_cast<const char*>(data) + dataLength;
        if (!next || next >= end) {
            part = CCompiledTextPart();
        } else {
            result = 1;
            part.Open(next);
        }
    }
    return result;
}

int CPlainTextFileParser::IsCompiled() const { return 0; }

const char* CPlainTextFileParser::FileName() const {
    const char* name;
    if (IsReady())
        name = file->GetFilename();
    else
        name = lbl_80267474;
    return name;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CPlainTextFileParser::IsReady() const { return file != 0; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CPlainTextFileParser::IsDone() const { return !HasFile() || token.type == kTokenEnd; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CPlainTextFileParser::Indentation() const { return token.indentation; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CPlainTextFileParser::FileIndentation() const { return file->line; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
const char* CPlainTextFileParser::Name() const { return token.value; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CPlainTextFileParser::Count() const { return token.count; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
const char* CPlainTextFileParser::Value() const { return token.name; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CPlainTextFileParser::operator==(const char* other) const { return token == other; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CPlainTextFileParser::operator!=(const char* other) const { return !(token == other); }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CPlainTextFileParser::HasValue(const char* other) const { return x_stricmp(token.name, other) == 0; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
const char* CPlainTextFileParser::SectionData() const { return 0; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
int CPlainTextFileParser::SectionDataLength() const { return 0; }

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
int CPlainTextFileParser::Get(const char* name, vector2* value) { return *this == name && GetNext(value); }

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
int CPlainTextFileParser::Get(const char* name, vector3* value) { return *this == name && GetNext(value); }

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
int CPlainTextFileParser::Get(const char* name, vector4* value) { return *this == name && GetNext(value); }

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
int CPlainTextFileParser::Get(const char* name, quaternion* value) { return *this == name && GetNext(value); }

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
int CPlainTextFileParser::Get(const char* name, float* value) { return *this == name && Get(value); }

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
int CPlainTextFileParser::Get(const char* name, int* value) { return *this == name && Get(value); }

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
int CPlainTextFileParser::Get(const char* name, short* value) { return *this == name && Get(value); }

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
int CPlainTextFileParser::Get(const char* name, signed char* value) { return *this == name && Get(value); }

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
int CPlainTextFileParser::Get(const char* name, unsigned short* value) { return *this == name && Get(value); }

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
int CPlainTextFileParser::Get(const char* name, unsigned char* value) { return *this == name && Get(value); }

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
int CPlainTextFileParser::Get(const char* name, x_std::string* value) { return *this == name && Get(value); }

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
int CPlainTextFileParser::GetBoolean(const char* name, int* value) { return *this == name && GetBoolean(value); }

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
int CPlainTextFileParser::GetBoolean(const char* name, unsigned char* value) { return *this == name && GetBoolean(value); }

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
int CPlainTextFileParser::GetInteger(const char* name, int* value) { return *this == name && GetInteger(value); }

int CCompiledTextFileParser::IsCompiled() const { return 1; }

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
const char* CCompiledTextFileParser::FileName() const {
    if (IsReady())
        return text.data;
    return lbl_80267474;
}

// Separate copy of the inline destructor of CTextFileParser, for its method table.
extern "C" void __dt__15CTextFileParserFv(CTextFileParser* self, int flags) {
    self->CTextFileParser::~CTextFileParser();
    if (flags & 1)
        __builtin_delete(self);
}

int CTextFileParser::Get(const char* name, vector2* value) { return *this == name && GetNext(value); }

int CTextFileParser::Get(const char* name, vector3* value) { return *this == name && GetNext(value); }

int CTextFileParser::Get(const char* name, vector4* value) { return *this == name && GetNext(value); }

int CTextFileParser::Get(const char* name, quaternion* value) { return *this == name && GetNext(value); }

int CTextFileParser::Get(const char* name, float* value) { return *this == name && Get(value); }

int CTextFileParser::Get(const char* name, int* value) { return *this == name && Get(value); }

int CTextFileParser::Get(const char* name, short* value) { return *this == name && Get(value); }

int CTextFileParser::Get(const char* name, signed char* value) { return *this == name && Get(value); }

int CTextFileParser::Get(const char* name, unsigned short* value) { return *this == name && Get(value); }

int CTextFileParser::Get(const char* name, unsigned char* value) { return *this == name && Get(value); }

int CTextFileParser::Get(const char* name, x_std::string* value) { return *this == name && Get(value); }

int CTextFileParser::GetBoolean(const char* name, int* value) { return *this == name && GetBoolean(value); }

int CTextFileParser::GetBoolean(const char* name, unsigned char* value) { return *this == name && GetBoolean(value); }

int CTextFileParser::GetInteger(const char* name, int* value) { return *this == name && GetInteger(value); }

// Name INFERRED (not recovered): class and method from the PS2 build, argument types are ours.
const CProperty* CTextFileParser::FindProperty(const CProperty* properties) {
    const CProperty* property = 0;
    if (!IsDone())
        property = FindProperty__15CTextFileParserCFPC9CProperty(properties, Name());
    return property;
}

int CTextFileParser::GetProperty(void* object, const CProperty* properties) {
    int result = 0;
    const CProperty* property = 0;
    if (!IsDone())
        property = FindProperty__15CTextFileParserCFPC9CProperty(properties, Name());
    if (property)
        result = GetProperty(object, *property);
    return result;
}

void CTextFileParser::NoteSuccess(const char* text) const {
    if (m_DebugPrinter__15CTextFileParser) {
        char number[24];
        if (Count())
            x_sprintf__FPcPCce(number, lbl_80267478, Count());
        else
            number[0] = 0;
        m_DebugPrinter__15CTextFileParser(lbl_80267480, text ? text : lbl_80267474, Name(), number, Value());
    }
}

void CTextFileParser::NoteFailure(const char* text) const {
    if (m_DebugPrinter__15CTextFileParser) {
        char number[24];
        if (Count())
            x_sprintf__FPcPCce(number, lbl_80267478, Count());
        else
            number[0] = 0;
        m_DebugPrinter__15CTextFileParser(lbl_802674A0, text ? text : lbl_80267474, Name(), number, Value());
    }
}

CPlainTextFileParser::CPlainTextFileParser(const char* name) {
    file = 0;
    Load(name, 0);
}

CPlainTextFileParser::~CPlainTextFileParser() {
    if (file == &text)
        text.Unload();
    file = 0;
}

int CPlainTextFileParser::Load(const char* name, int mode) {
    if (file == &text)
        text.Unload();
    file = 0;
    if (name && text.Load(name, mode))
        file = &text;
    token.type = 0;
    return file != 0;
}

int CPlainTextFileParser::Load(char* data, int length) {
    if (file == &text)
        text.Unload();
    file = 0;
    if (data && text.Load(data, length))
        file = &text;
    token.type = 0;
    return file != 0;
}

int CPlainTextFileParser::Load(CTextFile* source) {
    if (file == &text)
        file->Unload();
    file = source;
    token.type = 0;
    return source != 0;
}

int CPlainTextFileParser::GetNext() {
    int result = file->GetToken(&token, 0);
    if (!result)
        token.type = kTokenEnd;
    return result;
}

const char* CPlainTextFileParser::RawData() const { return file->data; }

int CPlainTextFileParser::RawDataLength() const { return file->length; }

int CPlainTextFileParser::Get(double* value) const {
    float number;
    int result = 0;
    if (Get(&number)) {
        result = 1;
        *value = number;
    }
    return result;
}

int CPlainTextFileParser::Get(float* value) const {
    int result = 0;
    if (!IsDone()) {
        if (token.number == kNumberFloat) {
            *value = token.floatValue;
            result = 1;
        } else {
            const char* text = Value();
            float number;
            if (GetFloat__7CParserFRPCcRf(text, number) && !*text) {
                *value = number;
                result = 1;
            }
        }
    }
    return result;
}

int CPlainTextFileParser::Get(int* value) const {
    int result = 0;
    if (!IsDone()) {
        if (token.number == kNumberInt) {
            *value = token.intValue;
            result = 1;
        } else {
            const char* text = Value();
            int number;
            if (thunk_FUN_8012e88c_8012E87C(text, number)) {
                *value = number;
                result = 1;
            }
        }
    }
    return result;
}

int CPlainTextFileParser::Get(short* value) const {
    int result = 0;
    if (!IsDone()) {
        if (token.number == kNumberInt) {
            *value = static_cast<short>(token.intValue);
            result = 1;
        } else {
            const char* text = Value();
            int number;
            if (thunk_FUN_8012e88c_8012E87C(text, number)) {
                *value = static_cast<short>(number);
                result = 1;
            }
        }
    }
    return result;
}

int CPlainTextFileParser::Get(signed char* value) const {
    int result = 0;
    if (!IsDone()) {
        if (token.number == kNumberInt) {
            *value = static_cast<signed char>(token.intValue);
            result = 1;
        } else {
            const char* text = Value();
            int number;
            if (thunk_FUN_8012e88c_8012E87C(text, number)) {
                *value = static_cast<signed char>(number);
                result = 1;
            }
        }
    }
    return result;
}

int CPlainTextFileParser::Get(unsigned short* value) const {
    int result = 0;
    if (!IsDone()) {
        if (token.number == kNumberInt) {
            *value = static_cast<unsigned short>(token.intValue);
            result = 1;
        } else {
            const char* text = Value();
            int number;
            if (thunk_FUN_8012e88c_8012E87C(text, number)) {
                *value = static_cast<unsigned short>(number);
                result = 1;
            }
        }
    }
    return result;
}

int CPlainTextFileParser::Get(unsigned char* value) const {
    int result = 0;
    if (!IsDone()) {
        if (token.number == kNumberInt) {
            *value = static_cast<unsigned char>(token.intValue);
            result = 1;
        } else {
            const char* text = Value();
            int number;
            if (thunk_FUN_8012e88c_8012E87C(text, number)) {
                *value = static_cast<unsigned char>(number);
                result = 1;
            }
        }
    }
    return result;
}

int CPlainTextFileParser::GetInteger(int* value) const {
    int number;
    int result = Get(&number);
    *value = number;
    return result;
}

int CPlainTextFileParser::Get(x_std::string* value) const {
    int result = 0;
    if (!IsDone()) {
        result = 1;
        *value = Value();
    }
    return result;
}

int CPlainTextFileParser::GetBoolean(int* value) const {
    int result = 0;
    if (!IsDone()) {
        if (token.number == kNumberInt) {
            result = 1;
            *value = token.intValue ? 1 : 0;
        } else if (HasValue(lbl_802674CC)) {
            result = 1;
            *value = 0;
        } else if (HasValue(lbl_802674D4)) {
            result = 1;
            *value = 1;
        }
    }
    return result;
}

int CPlainTextFileParser::GetBoolean(unsigned char* value) const {
    int result = 0;
    if (!IsDone()) {
        if (token.number == kNumberInt) {
            result = 1;
            *value = token.intValue ? 1 : 0;
        } else if (HasValue(lbl_802674CC)) {
            result = 1;
            *value = 0;
        } else if (HasValue(lbl_802674D4)) {
            result = 1;
            *value = 1;
        }
    }
    return result;
}

int CPlainTextFileParser::GetNext(vector2* value) {
    int result = 0;
    if (!IsDone() && file->Get(value))
        result = 1;
    return result;
}

int CPlainTextFileParser::GetNext(vector3* value) {
    int result = 0;
    if (!IsDone() && file->Get(value))
        result = 1;
    return result;
}

int CPlainTextFileParser::GetNext(vector4* value) {
    int result = 0;
    if (!IsDone() && file->Get(value))
        result = 1;
    return result;
}

int CPlainTextFileParser::GetNext(quaternion* value) {
    int result = 0;
    if (!IsDone() && file->Get(value))
        result = 1;
    return result;
}

int CPlainTextFileParser::GetNext(double* value) {
    int result = 0;
    if (!IsDone() && file->Get(value))
        result = 1;
    return result;
}

int CPlainTextFileParser::GetNext(float* value) {
    int result = 0;
    if (!IsDone()) {
        CPosition position;
        SavePosition(position);
        CTextFile::tokentype word;
        for (file->GetToken(&word, 1); word.type == kTokenText && x_strcmp__FPCcT0(word.value, lbl_802674DC) == 0;)
            file->GetToken(&word, 1);
        result = word.type == kTokenNumber && word.number == kNumberFloat;
        if (result)
            *value = word.floatValue;
        else
            RestorePosition(position);
    }
    return result;
}

int CPlainTextFileParser::GetNext(int* value) {
    int result = 0;
    if (!IsDone()) {
        CPosition position;
        SavePosition(position);
        CTextFile::tokentype word;
        for (file->GetToken(&word, 1); word.type == kTokenText && x_strcmp__FPCcT0(word.value, lbl_802674DC) == 0;)
            file->GetToken(&word, 1);
        result = word.type == kTokenNumber && word.number == kNumberInt;
        if (result)
            *value = word.intValue;
        else
            RestorePosition(position);
    }
    return result;
}

int CPlainTextFileParser::GetNext(short* value) {
    int result = 0;
    if (!IsDone()) {
        CPosition position;
        SavePosition(position);
        CTextFile::tokentype word;
        for (file->GetToken(&word, 1); word.type == kTokenText && x_strcmp__FPCcT0(word.value, lbl_802674DC) == 0;)
            file->GetToken(&word, 1);
        result = word.type == kTokenNumber && word.number == kNumberInt;
        if (result)
            *value = static_cast<short>(word.intValue);
        else
            RestorePosition(position);
    }
    return result;
}

int CPlainTextFileParser::GetNext(signed char* value) {
    int result = 0;
    if (!IsDone()) {
        CPosition position;
        SavePosition(position);
        CTextFile::tokentype word;
        for (file->GetToken(&word, 1); word.type == kTokenText && x_strcmp__FPCcT0(word.value, lbl_802674DC) == 0;)
            file->GetToken(&word, 1);
        result = word.type == kTokenNumber && word.number == kNumberInt;
        if (result)
            *value = static_cast<signed char>(word.intValue);
        else
            RestorePosition(position);
    }
    return result;
}

int CPlainTextFileParser::GetNext(unsigned short* value) {
    int result = 0;
    if (!IsDone()) {
        CPosition position;
        SavePosition(position);
        CTextFile::tokentype word;
        for (file->GetToken(&word, 1); word.type == kTokenText && x_strcmp__FPCcT0(word.value, lbl_802674DC) == 0;)
            file->GetToken(&word, 1);
        result = word.type == kTokenNumber && word.number == kNumberInt;
        if (result)
            *value = static_cast<unsigned short>(word.intValue);
        else
            RestorePosition(position);
    }
    return result;
}

int CPlainTextFileParser::GetNext(unsigned char* value) {
    int result = 0;
    if (!IsDone()) {
        CPosition position;
        SavePosition(position);
        CTextFile::tokentype word;
        for (file->GetToken(&word, 1); word.type == kTokenText && x_strcmp__FPCcT0(word.value, lbl_802674DC) == 0;)
            file->GetToken(&word, 1);
        result = word.type == kTokenNumber && word.number == kNumberInt;
        if (result)
            *value = static_cast<unsigned char>(word.intValue);
        else
            RestorePosition(position);
    }
    return result;
}

int CPlainTextFileParser::GetNext(x_std::string* value) {
    int result = 0;
    if (!IsDone() && file->Get(value))
        result = 1;
    return result;
}

void CPlainTextFileParser::SavePosition(CPosition& position) const {
    position.line = file->line;
    position.offset = file->GetPosition();
}

void CPlainTextFileParser::RestorePosition(const CPosition& position) {
    CTextFile* source = file;
    source->Skip(position.offset - source->GetPosition());
    file->line = position.line;
}

int CPlainTextFileParser::FloatIsNext() {
    CPosition position;
    Save(position);
    CTextFile::tokentype word;
    int result = 0;
    if (file->GetToken(&word, 1))
        result = word.type == kTokenNumber && word.number == kNumberFloat;
    Restore(position);
    return result;
}

int CPlainTextFileParser::IntegerIsNext() {
    CPosition position;
    Save(position);
    CTextFile::tokentype word;
    int result = 0;
    if (file->GetToken(&word, 1))
        result = word.type == kTokenNumber && word.number == kNumberInt;
    Restore(position);
    return result;
}

void CPlainTextFileParser::SavePosition() {
    CPosition& position = saved;
    position.line = file->line;
    position.offset = file->GetPosition();
}

void CPlainTextFileParser::RestorePosition() {
    const CPosition& position = saved;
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
    return !HasStream() || !dataLength || (started && !part.m_type);
}

int CCompiledTextFileParser::Indentation() const {
    return part.m_indentation;
}

int CCompiledTextFileParser::FileIndentation() const {
    return 0;
}

const char* CCompiledTextFileParser::Name() const {
    if (!IsDone())
        return part.m_name;
    return lbl_80267474;
}

int CCompiledTextFileParser::Count() const {
    return part.m_count;
}

const char* CCompiledTextFileParser::Value() const {
    return part.m_text ? part.m_text : lbl_80267474;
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
    return reinterpret_cast<const char*>(part.m_values);
}

int CCompiledTextFileParser::RawDataLength() const {
    return part.m_size;
}

const char* CCompiledTextFileParser::SectionData() const {
    return reinterpret_cast<const char*>(part.m_values);
}

int CCompiledTextFileParser::SectionDataLength() const {
    return part.m_size;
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
    savedPart = part.m_start;
}

void CCompiledTextFileParser::RestorePosition() {
    part.Open(savedPart);
}

// The strings of the file, in the order of the retail game
extern "C" {
extern const char lbl_8026742C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";  // the first two: strings of x_debug.hpp, not used in this build
extern const char lbl_80267458[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80267474[] = "";
extern const char lbl_80267478[] = "[%i]";
extern const char lbl_80267480[] = "   %s Accepted: '%s'%s = '%s'\n";                // message of NoteSuccess
extern const char lbl_802674A0[] = "   %s ** ERROR ** Rejected: '%s'%s = '%s'\n";    // message of NoteFailure
extern const char lbl_802674CC[] = "false";
extern const char lbl_802674D4[] = "true";
extern const char lbl_802674DC[] = ",";   // end of a line
extern const char lbl_802674E0[] = "rb";  // mode for reading
// Strings of functions that wrote such files. The linker removed the functions.
extern const char lbl_802674E4[] = "%*s";
extern const char lbl_802674E8[] = "*%s";
extern const char lbl_802674EC[] = " = ";
extern const char lbl_802674F0[] = "\"%s\"";
extern const char lbl_802674F8[] = "\n%*s{\n";
extern const char lbl_80267500[] = "\n%*s}\n";
extern const char lbl_80267508[] = "\n%*s\n";
extern const char lbl_80267510[] = "%i,";
extern const char lbl_80267514[] = "%f,";
extern const char lbl_80267518[] = "\"%s\",\n";
extern const char lbl_80267520[] = "wt";
}
