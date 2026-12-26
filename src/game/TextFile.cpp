// CTextFile: words, numbers and formatted values from a text file (0x800AFA60-0x800B17F8).
// INFERRED: the file name, from the class.
// Method names and argument types are from the PS2 release; field names are guesses.
#include "game/platform_game_varargs.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80266AA0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80266ACC[] = "OS HALTED in DebugHalt()\n";
}

// No code of the game reads these
extern "C" {
extern const char lbl_80266AE8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80266B14[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80266B30[] = "\\/";
extern const char lbl_80266B34[] = "\n";
}

extern "C" {
extern void* (*_STDIO_Open)(const char* name, const char* mode);
extern int (*_STDIO_FileLength)(void* file);
extern int (*_STDIO_Close)(void* file);
extern int (*_STDIO_Read)(void* file, void* to, int size);  // read
void* x_fn_malloc_top__FiPCci(int size, const char* file, int line);     // allocates
void Free(void* memory) __asm__("x_free__FPv");
}
int x_strlen(const char* text) __asm__("x_strlen__FPCc");
char* x_strcpy(char* to, const char* from) __asm__("x_strcpy__FPcPCc");
char* x_strstr(const char* text, const char* part) __asm__("x_strstr__FPCcT0");
int x_stricmp(const char* a, const char* b) __asm__("x_stricmp__FPCcT0");
void* x_memcpy(void* to, const void* from, int size) __asm__("x_memcpy__FPvPCvi");
int x_toupper(int c) __asm__("x_toupper__Fi");
int x_atoi(const char* text) __asm__("x_atoi__FPCc");
double x_atof(const char* text) __asm__("x_atof__FPCc");
float x_pow(float base, float exponent) __asm__("x_pow__Fff");

namespace x_std {
class string {
public:
    char* data;
    string& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");
};
}
struct vector2 { float x, y; };
struct vector3 { float x, y, z; };
struct vector4 { float x, y, z, w; };
struct quaternion { float x, y, z, w; };

static const char Delimiters[] = ",[](){}";

enum { kTokenSymbol = 1, kTokenText = 2, kTokenString = 3, kTokenNumber = 4, kTokenEnd = 5 };
enum { kNumberFloat = 1, kNumberInt = 2 };
// What ZS_GetType and ZS_GetString return.
enum { kEnd = -1, kString = 0, kInt = 1, kFloat = 2, kDouble = 3 };

#define IS_DIGIT(c) ((c) >= '0' && (c) <= '9')
static inline int IsSpace(char c) { return c == '\t' || c == '\n' || c == '\r' || c == ' '; }

// SN's va_arg for a pointer, written out for the shared PlatformVaState (as in x_sscanf.cpp).
#define VA_POINTER(ap) (*({ void** p; \
    if ((signed char&)(ap).gpr + 1u <= 8) { p = (void**)((ap).saved + (signed char&)(ap).gpr * 4); (signed char&)(ap).gpr += 1; } \
    else if ((signed char&)(ap).gpr < 8) { (signed char&)(ap).gpr = 8; p = (void**)(ap).overflow; (ap).overflow += 4; } \
    else { p = (void**)(ap).overflow; (ap).overflow += 4; } p; }))

static inline void* OpenFile(const char* name, const char* mode) { return _STDIO_Open(name, mode); }

#pragma implementation
#pragma interface

class CTextFile {
public:
    // One entry of the file: "name[count] = value".
    struct tokentype {
        int type;
        char name[1028];     // 4: the text of the value
        float floatValue;    // 1032
        int intValue;        // 1036
        int number;          // 1040
        int indentation;     // 1044
        int count;           // 1048
        char value[1025];    // 1052: the word in capitals
        char original[1027]; // 2077: the word as written

        int operator==(const char* text) const;
    };

    int depth;               // braces that are open
    int type;                // 4: of the last element read, with the next fields
    char symbol;             // 8
    char text[1025];         // 9
    char upper[1026];        // 1034
    float floatValue;        // 2060
    int intValue;            // 2064
    int number;              // 2068
    int linesSkipped;        // 2072
    const char* format;      // 2076
    char* word;              // 2080
    void* file;              // 2084
    unsigned int length;     // 2088
    unsigned int position;   // 2092
    int field2096;
    char* data;              // 2100
    char* filename;          // 2104
    int external;            // 2108: the text belongs to the caller
    int lineNumber;          // 2112
    int field2116;
    int levelCount;          // 2120
    int levels[12];          // 2124
    int opensBlock;          // 2172: the last token is followed by a brace
    int bufferSize;          // 2176
    char* buffer;            // 2180
    int field2184;
    int borrowed;            // 2188: the text is in the caller's buffer

    CTextFile() {
        length = 0;
        position = 0;
        lineNumber = 0;
        data = 0;
        filename = 0;
        file = 0;
        field2116 = 0;
        levelCount = 0;
        depth = 0;
        external = 0;
        bufferSize = 4096;
        buffer = new char[4096];
        word = new char[2048];
        borrowed = 0;
        field2184 = 1;
        InitTokenizer();
    }

    ~CTextFile() {
        CloseTextFile();
        UnloadTextFile();
        delete[] word;
        word = 0;
        delete[] buffer;
        buffer = 0;
    }

    int LoadTextFile(char* newText, int newLength) {
        external = 1;
        position = 0;
        field2096 = 0;
        data = newText;
        length = newLength;
        return 1;
    }

    void UnloadTextFile() {
        delete[] filename;
        filename = 0;
        if (!external) {
            if (borrowed)
                borrowed = 0;
            else
                Free(data);
        }
        data = 0;
    }

    int CloseTextFile() {
        if (file) {
            _STDIO_Close(file);
            file = 0;
        }
        return 1;
    }

    char* GetFilename() const {
        return filename;
    }

    int SeekRelative(int offset) {
        unsigned int target = position + offset;
        if (target >= length)
            return 0;
        unsigned int old = position;
        position = target;
        unsigned int first = target;
        if (target > old)
            first = old;
        unsigned int last = target;
        if (target < old)
            last = old;
        int lines = 0;
        for (unsigned int i = first + 1; i < last; i++) {
            if (data[i] == '\n')
                lines++;
        }
        if (lines) {
            if (target <= old)
                lineNumber -= lines;
            else
                lineNumber += lines;
        }
        return 1;
    }

    int GetPosition() const {
        return position;
    }

    void InitTokenizer() {
        symbol = ' ';
        linesSkipped = 0;
        type = 0;
        floatValue = 0.0f;
        intValue = 0;
        text[0] = 0;
        number = kNumberFloat;
        upper[0] = 0;
    }

    int Get(double* value);
    int Get(float* value);
    int Get(int* value);
    int Get(unsigned int* value);
    int Get(char* value);
    int Get(vector2* v);
    int Get(vector3* v);
    int Get(vector4* v);
    int Get(quaternion* v);
    int Get(x_std::string* value);
    int LoadTextFile(const char* name, char* space);
    float StrToFloat(const char* number);
    int ReadTokenElement(int whole);
    int GetToken(tokentype* token, int whole);
    int GetSectionToken(tokentype* token);
    int fastsscanf(const char* newFormat, ...);
    int ZS_GetType();
    int ZS_GetString(int anyText);
    int NextCharIsOpeningBrace();
};

// The PS2 release has the next functions as methods. This build has no separate copies of them: the original linker removed them.
static inline int IsEof(const CTextFile* file) { return file->position >= file->length; }

static inline void NextLine(CTextFile* file) {
    file->linesSkipped++;
    file->lineNumber++;
}

static inline int SkipWhiteSpace(CTextFile* file) {
    if (IsEof(file))
        return 0;
    while (file->data[file->position] <= ' ' && file->position < file->length) {
        if (file->data[file->position] == '\n')
            NextLine(file);
        file->position++;
    }
    return file->position != file->length;
}

static inline char GetNextChar(CTextFile* file) {
    if (IsEof(file))
        return 0;
    if (file->data[file->position] == '\n')
        file->lineNumber++;
    return file->data[file->position++];
}

static inline int IsDelimiter(char c) {
    int i = 0;
    if (c == '*')
        return '*';
    while (Delimiters[i]) {
        if (c == Delimiters[i])
            return c;
        i++;
    }
    return 0;
}

int CTextFile::LoadTextFile(const char* name, char* space) {
    if (!name[0])
        return 0;
    external = 0;
    void* source = OpenFile(name, "rb");
    if (!source)
        return 0;
    length = _STDIO_FileLength(source);
    position = 0;
    data = static_cast<char*>(x_fn_malloc_top__FiPCci(length + 1, "", 0));
    if (!data) {
        if (!space) {
            _STDIO_Close(source);
            return 0;
        }
        data = space;
        borrowed = 1;
    }
    int size = length;
    if (size && _STDIO_Read(source, data, size) / size != 1) {
        if (borrowed)
            borrowed = 0;
        else
            Free(data);
        data = 0;
        _STDIO_Close(source);
        return 0;
    }
    data[length] = 0;
    filename = new char[x_strlen(name) + 1];
    x_strcpy(filename, name);
    _STDIO_Close(source);
    return 1;
}

// Modes of a function that the original linker removed; nothing reads them.
extern const char lbl_80266B40[] = "wt";
extern const char lbl_80266B44[] = "at";

float CTextFile::StrToFloat(const char* number) {
    float fraction = 0.0f;
    float sign = 1.0f;
    float divisor = 1.0f;
    while (*number == ' ')
        number++;
    if (*number == '-') {
        number++;
        sign = -1.0f;
    }
    if (*number == '+')
        number++;
    float whole = 0.0f;
    while (IS_DIGIT(*number)) {
        whole = whole * 10.0f + (*number - '0');
        number++;
    }
    if (*number == '.') {
        number++;
        fraction = 0.0f;
        while (IS_DIGIT(*number)) {
            divisor *= 10.0f;
            fraction = fraction * 10.0f + (*number - '0');
            number++;
        }
    }
    if (*number == 'e' || *number == 'E') {
        number++;
        float exponentSign = 1.0f;
        if (*number == '-') {
            number++;
            exponentSign = -1.0f;
        }
        if (*number == '+')
            number++;
        float exponent = 0.0f;
        while (IS_DIGIT(*number)) {
            exponent = exponent * 10.0f + (*number - '0');
            number++;
        }
        float power;
        if (exponent < 30.0f) {
            power = 1.0f;
            while (exponent != 0.0f) {
                exponent -= 1.0f;
                power *= 10.0f;
            }
        } else {
            power = x_pow(10.0f, exponent);
        }
        if (exponentSign < 0.0f)
            return sign * (whole + fraction / divisor) / power;
        return sign * (whole + fraction / divisor) * power;
    }
    return sign * (whole + fraction / divisor);
}

// Reads one word, number, string or symbol. With `whole` set, a symbol is only special at the start.
int CTextFile::ReadTokenElement(int whole) {
    char c;
    int i;
    InitTokenizer();
    if (IsEof(this)) {
        type = kTokenEnd;
        return kTokenEnd;
    }
    while (data[position] <= ' ' && position < length) {
        if (data[position] == '\n')
            NextLine(this);
        position++;
    }
    if (position == length) {
        type = kTokenEnd;
        return kTokenEnd;
    }
    if (whole == 0) {
        c = data[position];
        if (c == ',' || c == '[' || c == ']' || c == '(' || c == ')' || c == '{' || c == '}' || c == '*') {
            position++;
            type = kTokenSymbol;
            symbol = c;
            text[0] = c;
            upper[0] = c;
            text[1] = 0;
            upper[1] = 0;
            if (c == '{')
                depth++;
            if (c == '}')
                depth--;
            return type;
        }
    }
    c = data[position];
    if (IS_DIGIT(c) || c == '-' || c == '+') {
        i = 0;
        c = data[position];
        do {
            upper[i++] = c;
            position++;
            c = data[position];
        } while (IS_DIGIT(c) || c == '-' || c == '+' || c == 'E' || c == 'e' || c == '.' || c == '#' || c == 'Q' || c == 'N' || c == 'B' ||
                 c == 'I' || c == 'F' || c == 'A');
        upper[i] = 0;
        floatValue = StrToFloat(upper);
        intValue = x_atoi(upper);
        if (x_strstr(upper, ".")) {
            type = kTokenNumber;
            number = kNumberFloat;
        } else {
            type = kTokenNumber;
            number = kNumberInt;
        }
        return type;
    }
    if (c == ';' || c == '#') {
        while (data[position] != '\n' && position < length)
            position++;
        if (data[position] == '\n') {
            NextLine(this);
            position++;
        }
        return ReadTokenElement(0);
    }
    if (c == '"') {
        i = 0;
        position++;
        while (data[position] != '"') {
            text[i] = data[position];
            upper[i] = x_toupper(data[position]);
            i++;
            position++;
        }
        position++;
        text[i] = 0;
        upper[i] = 0;
        type = kTokenString;
        return kTokenString;
    }
    i = 0;
    while (position < length && i < 1023u && !IsSpace(data[position])) {
        if ((whole == 0 || i != 0) && IsDelimiter(data[position]))
            break;
        text[i] = data[position];
        upper[i] = x_toupper(data[position]);
        i++;
        position++;
        if (whole != 0 && i == 1 && IsDelimiter(upper[0]))
            break;
    }
    text[i] = 0;
    upper[i] = 0;
    type = kTokenText;
    return kTokenText;
}

// Formats of the print and read functions that the original linker removed. Only "%s" and "%f" are used here.
extern const char lbl_80266B6C[] = "%c%s";
extern const char lbl_80266B74[] = "[ %d ]";
extern const char lbl_80266B7C[] = " = ";
extern const char lbl_80266B80[] = "\"%s\"";
extern const char lbl_80266B88[] = "{\n";
extern const char lbl_80266B8C[] = "%s";
extern const char lbl_80266B90[] = "%f";
extern const char lbl_80266B94[] = "}\n\n";
extern const char lbl_80266B98[] = "%c%s = %d\n";
extern const char lbl_80266BA4[] = "%c%s = %s\n";
extern const char lbl_80266BB0[] = "%c%s = %f\n";
extern const char lbl_80266BBC[] = "%c%s = \"%s\"\n";
extern const char lbl_80266BCC[] = "%lf, ";
extern const char lbl_80266BD4[] = "%s, ";
extern const char lbl_80266BDC[] = "%f, ";
extern const char lbl_80266BE4[] = "%d, ";
extern const char lbl_80266BEC[] = "%u, ";
extern const char lbl_80266BF4[] = "%s, %s, ";
extern const char lbl_80266C00[] = "%f, %f, ";
extern const char lbl_80266C0C[] = "%s, %s, %s, ";
extern const char lbl_80266C1C[] = "%f, %f, %f, ";
extern const char lbl_80266C2C[] = "%s, %s, %s, %s, ";
extern const char lbl_80266C40[] = "%f, %f, %f, %f, ";
extern const char lbl_80266C54[] = ";%s\n";

inline int CTextFile::Get(double* value) {
    return fastsscanf("%lf", value) == 1;
}

inline int CTextFile::Get(float* value) {
    return fastsscanf(&lbl_80266B90[0], value) == 1;
}

inline int CTextFile::Get(int* value) {
    return fastsscanf("%d", value) == 1;
}

inline int CTextFile::Get(unsigned int* value) {
    return fastsscanf("%d", value) == 1;
}

inline int CTextFile::Get(char* value) {
    if (fastsscanf(&lbl_80266B8C[0], value) != 1)
        return 0;
    int size = x_strlen(value);
    if (size == 0)
        return 0;
    if (value[0] == '"') {
        x_memcpy(value, value + 1, size);
        size--;
    }
    if (size > 0 && value[size - 1] == '"')
        value[size - 1] = 0;
    return 1;
}

inline int CTextFile::Get(vector2* v) {
    return fastsscanf("%f %f", &v->x, &v->y) == 2;
}

inline int CTextFile::Get(vector3* v) {
    return fastsscanf("%f %f %f", &v->x, &v->y, &v->z) == 3;
}

inline int CTextFile::Get(vector4* v) {
    return fastsscanf("%f %f %f %f", &v->x, &v->y, &v->z, &v->w) == 4;
}

inline int CTextFile::Get(quaternion* v) {
    return fastsscanf("%f %f %f %f", &v->x, &v->y, &v->z, &v->w) == 4;
}

inline int CTextFile::Get(x_std::string* value) {
    char* space = buffer;
    if (!Get(space))
        return 0;
    *value = space;
    return 1;
}

int CTextFile::GetToken(tokentype* token, int whole) {
    token->count = 0;
    x_strcpy(token->value, "");
    x_strcpy(token->name, "");
    token->floatValue = 0.0f;
    token->intValue = 0;
    token->number = 0;
    token->indentation = 0;
    opensBlock = 0;
    while (!IsEof(this)) {
        token->indentation = depth;
        ReadTokenElement(whole);
        if (whole) {
            token->type = type;
            opensBlock = 0;
            switch (token->type) {
            case kTokenText:
                x_strcpy(token->value, upper);
                x_strcpy(token->original, text);
                break;
            case kTokenString:
                x_strcpy(token->name, text);
                break;
            case kTokenNumber:
                x_strcpy(token->name, upper);
                if (number == kNumberFloat)
                    token->floatValue = floatValue;
                else
                    token->intValue = intValue;
                token->number = number;
                break;
            }
            return !IsEof(this);
        }
        if (type == kTokenSymbol && symbol == '*')
            break;
    }
    token->type = type;
    if (IsEof(this))
        return 0;
    ReadTokenElement(0);
    if (IsEof(this) || type != kTokenText)
        return 0;
    x_strcpy(token->value, upper);
    x_strcpy(token->original, text);
    ReadTokenElement(0);
    if (IsEof(this))
        return 0;
    if (type == kTokenSymbol && symbol == '[') {
        ReadTokenElement(0);
        if (IsEof(this))
            return 0;
        token->count = intValue;
        ReadTokenElement(0);
        ReadTokenElement(0);
        if (IsEof(this))
            return 0;
    }
    ReadTokenElement(0);
    if (type == kTokenString || type == kTokenNumber) {
        if (type == kTokenString) {
            x_strcpy(token->name, text);
        } else if (type == kTokenNumber) {
            x_strcpy(token->name, upper);
            if (number == kNumberFloat)
                token->floatValue = floatValue;
            else
                token->intValue = intValue;
            token->number = number;
        }
        if (NextCharIsOpeningBrace()) {
            opensBlock = 1;
            ReadTokenElement(0);
        }
    } else if (type == kTokenSymbol && symbol == '{') {
        opensBlock = 1;
    }
    return 1;
}

// The next token of the block that the caller is in; false at its closing brace.
int CTextFile::GetSectionToken(tokentype* token) {
    token->count = 0;
    x_strcpy(token->value, "");
    x_strcpy(token->name, "");
    token->floatValue = 0.0f;
    token->intValue = 0;
    token->number = 0;
    opensBlock = 0;
    while (!IsEof(this)) {
        ReadTokenElement(0);
        if (type == kTokenSymbol) {
            if (symbol == '*')
                break;
            if (symbol == '}' && levels[levelCount - 1] > depth)
                return 0;
        }
    }
    token->type = type;
    if (IsEof(this))
        return 0;
    ReadTokenElement(0);
    if (IsEof(this) || type != kTokenText)
        return 0;
    x_strcpy(token->value, upper);
    x_strcpy(token->original, text);
    ReadTokenElement(0);
    if (IsEof(this))
        return 0;
    if (type == kTokenSymbol && symbol == '[') {
        ReadTokenElement(0);
        if (IsEof(this))
            return 0;
        token->count = intValue;
        ReadTokenElement(0);
        ReadTokenElement(0);
        if (IsEof(this))
            return 0;
    }
    ReadTokenElement(0);
    if (IsEof(this))
        return 0;
    if (type == kTokenString || type == kTokenNumber) {
        if (type == kTokenString) {
            x_strcpy(token->name, text);
        } else if (type == kTokenNumber) {
            if (number == kNumberFloat)
                token->floatValue = floatValue;
            else
                token->intValue = intValue;
            token->number = number;
        }
        if (NextCharIsOpeningBrace()) {
            opensBlock = 1;
            ReadTokenElement(0);
        }
    }
    return 1;
}

// Nothing reads this one: it belongs to a function that the original linker removed.
extern const char lbl_80266C8C[] = "\t";

int CTextFile::fastsscanf(const char* newFormat, ...) {
    PlatformVaList args;
    platform_va_start(args, newFormat);
    format = newFormat;
    int count = 0;
    int kind;
    do {
        kind = ZS_GetType();
        switch (kind) {
        case kString: {
            if (ZS_GetString(1))
                return count;
            char* to = static_cast<char*>(VA_POINTER(args[0]));
            int i = 0;
            while (word[i])
                *to++ = word[i++];
            *to = 0;
            break;
        }
        case kInt: {
            if (ZS_GetString(0) != kInt)
                return count;
            int* to = static_cast<int*>(VA_POINTER(args[0]));
            *to = x_atoi(word);
            break;
        }
        case kFloat: {
            int found = ZS_GetString(0);
            if (!found)
                return count;
            if (found == kEnd)
                return 0;
            float* to = static_cast<float*>(VA_POINTER(args[0]));
            *to = x_atof(word);
            break;
        }
        case kDouble: {
            if (!ZS_GetString(0))
                return count;
            double* to = static_cast<double*>(VA_POINTER(args[0]));
            *to = x_atof(word);
            break;
        }
        }
        count++;
    } while (kind != kEnd);
    return count - 1;
}

// Copies the next word to `word` and tells what it can be: text, a whole number or a number with a point.
int CTextFile::ZS_GetString(int anyText) {
    int size = 0;
    int quoted = 0;
    char c = GetNextChar(this);
    while (c == ';' || c == ' ' || c == ',' || c == '\n' || c == '\r' || c == '\t') {
        if (c == ';') {
            while (c != '\n' && c != '\r') {
                c = GetNextChar(this);
                if (!c)
                    return kEnd;
            }
        }
        c = GetNextChar(this);
        if (!c)
            return kEnd;
    }
    // Never true here, but the PS2 version has this code too.
    if (c == ';') {
        while (c == '\n' || c == '\r' || c == '\t') {
            c = GetNextChar(this);
            if (!c)
                return kEnd;
        }
    }
    int kind = !anyText;
    if (c == '"') {
        quoted = 1;
        c = GetNextChar(this);
    }
    while (c && (c != ' ' || quoted) && c != '\n' && c != '\r' && c != '\t') {
        if ((c < '0' || c > '9') && (c != '-' && c != '.') && c != '+' && c != ',')
            kind = kString;
        if (c == '.' && kind)
            kind = kFloat;
        if (c != ',' || quoted)
            word[size++] = c;
        c = GetNextChar(this);
        if (quoted && c == '"') {
            word[size++] = c;
            break;
        }
    }
    word[size] = 0;
    return kind;
}

int CTextFile::NextCharIsOpeningBrace() {
    while (position < length && (data[position] == ';' || data[position] <= ' ')) {
        if (data[position] == ';') {
            while (data[position] != '\n' && position < length)
                position++;
        }
        if (position < length) {
            if (data[position] == '\n') {
                position++;
                NextLine(this);
            } else {
                position++;
            }
        }
    }
    unsigned int next = position;
    if (next >= length)
        return 0;
    while (data[next] <= ' ' && next < length)
        next++;
    if (next == length)
        return 0;
    return data[next] == '{';
}

inline int CTextFile::ZS_GetType() {
    while (*format) {
        if (*format++ == '%') {
            switch (*format) {
            case 's':
                return kString;
            case 'd':
                return kInt;
            case 'f':
                return kFloat;
            case 'l':
                format++;
                if (*format == 'f')
                    return kDouble;
                return kInt;
            }
        }
    }
    return kEnd;
}

inline int CTextFile::tokentype::operator==(const char* text) const {
    return x_stricmp(text, value) == 0;
}
