// CCalculator: compiles and evaluates arithmetic expressions such as "m1 = max(x * 2, 0.5)" (0x800ADB3C-0x800AF8E0).
// INFERRED: the file name, from the class.
// The names of the classes and of the public functions are from the PS2 release; all other names are guesses.

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80266A18[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80266A44[] = "OS HALTED in DebugHalt()\n";
}
int x_strlen(const char* text) __asm__("x_strlen__FPCc");
int x_strnicmp(const char* a, const char* b, int length) __asm__("x_strnicmp__FPCcT0i");
int x_tolower(int c) __asm__("x_tolower__Fi");

namespace x_std {
class string {
public:
    struct Header {
        unsigned int length;
        unsigned int capacity;
    };
    char* text;

    unsigned int size() const { return reinterpret_cast<Header*>(text)[-1].length; }
    void clear() __asm__("clear__Q25x_std6stringFv");
    void reserve(unsigned int size) __asm__("reserve__Q25x_std6stringFUi");
    string& append(const char* from, unsigned int size) __asm__("append__Q25x_std6stringFPCcUi");
    string& append(unsigned int count, char c) __asm__("append__Q25x_std6stringFUic");
    const char* data() const __asm__("x_data__Q25x_std6stringFv");
};
const float& min(const float& a, const float& b) __asm__("min_f___5x_stdFRCfRCf");
const float& max(const float& a, const float& b) __asm__("max__H1Zf_5x_stdRCX01T1_RCX01");
void fill(float* first, float* last, const float& value) __asm__("fill_Pf_f___5x_stdFPfPfRCf");
}

// The steps of a compiled calculation. Values are kept on a stack.
enum {
    kEnd,
    kStore,          // + index of the memory
    kLoad,           // + index of the memory
    kX,
    kConstant,       // + index of the constant
    kAdd,
    kSubtract,
    kMultiply,
    kDivide,
    kModulo,
    kNegate,
    kEqual,
    kNotEqual,
    kGreater,
    kGreaterOrEqual,
    kLess,
    kLessOrEqual,
    kAnd,
    kOr,
    kMax,            // + number of values
    kMin             // + number of values
};

struct CParsingState {
    const char* text;
    char* code;
    float* constants;
    float* constant;  // the next free one
};

static inline bool InRange(char c, char first, char last) { return c >= first && c <= last; }

static inline void SkipBlanks(CParsingState& state) {
    while (*state.text == ' ' || *state.text == '\t')
        state.text++;
}

static inline char Peek(CParsingState& state) {
    SkipBlanks(state);
    return *state.text;
}

#pragma implementation
#pragma interface

class CCalculator {
public:
    class CCompiledCalculation {
    public:
        x_std::string data;       // the steps, then the constants
        const float* constants;   // 4
    };

    float memory[11];

    CCalculator() { x_std::fill(memory, memory + 11, 0.0f); }
    ~CCalculator() {}
    static int CompileCalculation(CCompiledCalculation& calculation, const char* text);
    float Calculate(const CCompiledCalculation& calculation, float x);
};

int ParseAssignment(CParsingState& state);
int ParseExpression(CParsingState& state);

int ParseWord(CParsingState& state, const char* word) {
    int found = 0;
    SkipBlanks(state);
    int length = x_strlen(word);
    if (x_strnicmp(state.text, word, length) == 0) {
        char c = state.text[length];
        if (InRange(c, 'a', 'z') || InRange(c, 'A', 'Z') || InRange(c, '0', '9') || c == '_') {
            found = 0;
        } else {
            found = 1;
            state.text += length;
        }
    }
    return found;
}

// "m1" to "m10"; 0 when there is none.
int ParseMemory(CParsingState& state) {
    int index = 0;
    SkipBlanks(state);
    if (*state.text == 'm' || *state.text == 'M') {
        char c = state.text[1];
        if (InRange(c, '1', '9')) {
            index = c - '0';
            if (state.text[2] == '0') {
                state.text += 3;
                index *= 10;
            } else {
                state.text += 2;
            }
        }
    }
    return index;
}

int ParseMin(CParsingState& state) {
    CParsingState saved = state;
    int ok = 0;
    if (ParseWord(state, "min")) {
        if (Peek(state) == '(') {
            state.text++;
            if (ParseAssignment(state)) {
                ok = 1;
                int count = 1;
                while (ok && Peek(state) == ',') {
                    state.text++;
                    if (ParseAssignment(state))
                        count++;
                    else
                        ok = 0;
                }
                ok = ok && Peek(state) == ')';
                if (ok) {
                    state.text++;
                    state.code[0] = kMin;
                    state.code[1] = count;
                    state.code += 2;
                }
            }
        }
    }
    if (!ok)
        state = saved;
    return ok;
}

int ParseMax(CParsingState& state) {
    CParsingState saved = state;
    int ok = 0;
    if (ParseWord(state, "max")) {
        if (Peek(state) == '(') {
            state.text++;
            if (ParseAssignment(state)) {
                ok = 1;
                int count = 1;
                while (ok && Peek(state) == ',') {
                    state.text++;
                    if (ParseAssignment(state))
                        count++;
                    else
                        ok = 0;
                }
                ok = ok && Peek(state) == ')';
                if (ok) {
                    state.text++;
                    state.code[0] = kMax;
                    state.code[1] = count;
                    state.code += 2;
                }
            }
        }
    }
    if (!ok)
        state = saved;
    return ok;
}

int ParseFunction(CParsingState& state) {
    CParsingState saved = state;
    int ok = 0;
    SkipBlanks(state);
    char c = x_tolower(*state.text);
    if (c == 'm')
        ok = ParseMin(state) || ParseMax(state);
    if (!ok)
        state = saved;
    return ok;
}

int ParseValue(CParsingState& state) {
    CParsingState saved = state;
    int ok = 0;
    SkipBlanks(state);
    char c = *state.text;
    if (c == '(') {
        state.text++;
        if (ParseExpression(state)) {
            if (Peek(state) == ')') {
                state.text++;
                ok = 1;
            }
        }
    } else if (ParseFunction(state)) {
        ok = 1;
    } else if (c == 'm' || c == 'M') {
        int index = ParseMemory(state);
        if (index > 0) {
            state.code[0] = kLoad;
            state.code[1] = index;
            state.code += 2;
            ok = 1;
        }
    } else if (c == 'x' || c == 'X') {
        state.text++;
        state.code[0] = kX;
        state.code++;
        ok = 1;
    } else if (InRange(c, '0', '9') || c == '.') {
        float value = 0.0f;
        while (InRange(*state.text, '0', '9')) {
            value = value * 10.0f + (*state.text - '0');
            state.text++;
        }
        if (*state.text == '.') {
            float scale = 0.1f;
            state.text++;
            while (InRange(*state.text, '0', '9')) {
                value += scale * (*state.text - '0');
                scale *= 0.1f;
                state.text++;
            }
        }
        *state.constant = value;
        state.code[0] = kConstant;
        state.code[1] = state.constant - state.constants;
        state.code += 2;
        state.constant++;
        ok = 1;
    }
    if (!ok)
        state = saved;
    return ok;
}

int ParseSigned(CParsingState& state) {
    CParsingState saved = state;
    int ok = 0;
    if (Peek(state) == '+') {
        state.text++;
        if (ParseValue(state))
            ok = 1;
    } else if (Peek(state) == '-') {
        state.text++;
        if (ParseValue(state)) {
            state.code[0] = kNegate;
            state.code++;
            ok = 1;
        }
    } else if (ParseValue(state)) {
        ok = 1;
    }
    if (!ok)
        state = saved;
    return ok;
}

int ParseProduct(CParsingState& state) {
    CParsingState saved = state;
    int ok = 0;
    if (ParseSigned(state)) {
        ok = 1;
        char c = Peek(state);
        while (ok && (c == '*' || c == '/' || c == '%')) {
            state.text++;
            ok = ParseSigned(state);
            switch (c) {
            case '*':
                state.code[0] = kMultiply;
                state.code++;
                break;
            case '/':
                state.code[0] = kDivide;
                state.code++;
                break;
            case '%':
                state.code[0] = kModulo;
                state.code++;
                break;
            }
            c = Peek(state);
        }
    }
    if (!ok)
        state = saved;
    return ok;
}

int ParseSum(CParsingState& state) {
    CParsingState saved = state;
    int ok = 0;
    if (ParseProduct(state)) {
        ok = 1;
        char c = Peek(state);
        while (ok && (c == '+' || c == '-')) {
            state.text++;
            ok = ParseProduct(state);
            switch (c) {
            case '+':
                state.code[0] = kAdd;
                state.code++;
                break;
            case '-':
                state.code[0] = kSubtract;
                state.code++;
                break;
            }
            c = Peek(state);
        }
    }
    if (!ok)
        state = saved;
    return ok;
}

// The step for a comparison; 0 when there is none.
int ParseComparison(CParsingState& state) {
    int step = 0;
    SkipBlanks(state);
    switch (*state.text) {
    case '=':
        if (state.text[1] == '=') {
            state.text += 2;
            step = kEqual;
        }
        break;
    case '!':
        if (state.text[1] == '=') {
            state.text += 2;
            step = kNotEqual;
        }
        break;
    case '<':
        if (state.text[1] == '=') {
            state.text += 2;
            step = kLessOrEqual;
        } else {
            state.text++;
            step = kLess;
        }
        break;
    case '>':
        if (state.text[1] == '=') {
            state.text += 2;
            step = kGreaterOrEqual;
        } else {
            state.text++;
            step = kGreater;
        }
        break;
    }
    return step;
}

static inline int ParseRelation(CParsingState& state) {
    CParsingState saved = state;
    int ok = 0;
    if (ParseSum(state)) {
        ok = 1;
        int step = ParseComparison(state);
        while (ok && step) {
            if (!ParseSum(state)) {
                ok = 0;
            } else {
                state.code[0] = step;
                state.code++;
                step = ParseComparison(state);
            }
        }
    }
    if (!ok)
        state = saved;
    return ok;
}

// "and" and "or" cannot be mixed without parentheses.
int ParseCondition(CParsingState& state) {
    CParsingState saved = state;
    int ok = 0;
    if (ParseRelation(state)) {
        ok = 1;
        int isAnd = ParseWord(state, "and");
        int ands = 0;
        int ors = 0;
        int isOr = !isAnd && ParseWord(state, "or");
        while (ok && (isAnd || isOr)) {
            if (isAnd)
                ands++;
            else if (isOr)
                ors++;
            if (ParseRelation(state)) {
                if (isAnd && ors == 0) {
                    state.code[0] = kAnd;
                    state.code++;
                } else if (isOr && ands == 0) {
                    state.code[0] = kOr;
                    state.code++;
                } else {
                    ok = 0;
                }
            } else {
                ok = 0;
            }
            if (ok) {
                isAnd = ParseWord(state, "and");
                isOr = !isAnd && ParseWord(state, "or");
            }
        }
    }
    if (!ok)
        state = saved;
    return ok;
}

int ParseAssignment(CParsingState& state) {
    CParsingState saved = state;
    int ok = 0;
    int index = ParseMemory(state);
    if (index > 0) {
        if (Peek(state) == '=' && state.text[1] != '=') {
            state.text++;
            if (ParseAssignment(state)) {
                state.code[0] = kStore;
                state.code[1] = index;
                state.code += 2;
                ok = 1;
            }
        }
    }
    if (!ok) {
        state = saved;
        ok = ParseCondition(state);
        if (!ok)
            state = saved;
    }
    return ok;
}

inline int ParseExpression(CParsingState& state) {
    CParsingState saved = state;
    int ok = 0;
    if (ParseAssignment(state)) {
        ok = 1;
        while (ok && Peek(state) == ',') {
            state.text++;
            ok = ParseAssignment(state);
        }
    }
    if (!ok)
        state = saved;
    return ok;
}

// A method in the PS2 release. This build has no separate copy: the original linker removed it.
static inline void AddOpcodesAndConstants(CCalculator::CCompiledCalculation& calculation, const char* code, int codeSize, const float* constants,
                                          int count) {
    int constantsSize = count * sizeof(float);
    int size = codeSize + constantsSize + 4;
    calculation.data.clear();
    calculation.data.reserve(size);
    calculation.data.append(code, codeSize);
    calculation.data.append((4 - codeSize % 4) % 4, ' ');
    int offset = calculation.data.size();
    calculation.data.append(reinterpret_cast<const char*>(constants), constantsSize);
    calculation.constants = reinterpret_cast<const float*>(calculation.data.data() + offset);
}

int CCalculator::CompileCalculation(CCompiledCalculation& calculation, const char* text) {
    char code[1000];
    float constants[100];
    CParsingState state;
    state.constants = constants;
    state.constant = constants;
    state.code = code;
    state.text = text;
    int ok = 0;
    if (ParseExpression(state))
        ok = Peek(state) == 0;
    *state.code = kEnd;
    state.code++;
    AddOpcodesAndConstants(calculation, code, state.code - code, constants, state.constant - constants);
    if (state.code > code + 1000 || state.constant > constants + 100)
        ok = 0;
    return ok;
}

float CCalculator::Calculate(const CCompiledCalculation& calculation, float x) {
    const unsigned char* code = reinterpret_cast<const unsigned char*>(calculation.data.text);
    const float* constants = calculation.constants;
    float stack[30];
    int top = -1;
    while (*code != kEnd) {
        switch (*code) {
        case kEnd:
            break;
        case kStore:
            memory[code[1]] = stack[top];
            code += 2;
            break;
        case kLoad:
            top++;
            stack[top] = memory[code[1]];
            code += 2;
            break;
        case kConstant:
            top++;
            stack[top] = constants[code[1]];
            code += 2;
            break;
        case kX:
            top++;
            stack[top] = x;
            code++;
            break;
        case kAdd:
            top--;
            stack[top] = stack[top] + stack[top + 1];
            code++;
            break;
        case kSubtract:
            top--;
            stack[top] = stack[top] - stack[top + 1];
            code++;
            break;
        case kMultiply:
            top--;
            stack[top] = stack[top] * stack[top + 1];
            code++;
            break;
        case kDivide:
            top--;
            stack[top] = stack[top] / stack[top + 1];
            code++;
            break;
        case kModulo:
            top--;
            stack[top] = static_cast<int>(stack[top]) % static_cast<int>(stack[top + 1]);
            code++;
            break;
        case kNegate:
            stack[top] = -stack[top];
            code++;
            break;
        case kEqual:
            top--;
            stack[top] = stack[top] == stack[top + 1] ? 1.0f : 0.0f;
            code++;
            break;
        case kNotEqual:
            top--;
            stack[top] = stack[top] != stack[top + 1] ? 1.0f : 0.0f;
            code++;
            break;
        case kGreater:
            top--;
            stack[top] = stack[top] > stack[top + 1] ? 1.0f : 0.0f;
            code++;
            break;
        case kGreaterOrEqual:
            top--;
            stack[top] = stack[top] >= stack[top + 1] ? 1.0f : 0.0f;
            code++;
            break;
        case kLess:
            top--;
            stack[top] = stack[top] < stack[top + 1] ? 1.0f : 0.0f;
            code++;
            break;
        case kLessOrEqual:
            top--;
            stack[top] = stack[top] <= stack[top + 1] ? 1.0f : 0.0f;
            code++;
            break;
        case kAnd:
            top--;
            stack[top] = stack[top] != 0.0f && stack[top + 1] != 0.0f ? 1.0f : 0.0f;
            code++;
            break;
        case kOr:
            top--;
            stack[top] = stack[top] != 0.0f || stack[top + 1] != 0.0f ? 1.0f : 0.0f;
            code++;
            break;
        case kMin: {
            int count = code[1];
            float value = stack[top];
            code += 2;
            top--;
            while (--count > 0) {
                value = x_std::min(value, stack[top]);
                top--;
            }
            top++;
            stack[top] = value;
            break;
        }
        case kMax: {
            int count = code[1];
            float value = stack[top];
            code += 2;
            top--;
            while (--count > 0) {
                value = x_std::max(value, stack[top]);
                top--;
            }
            top++;
            stack[top] = value;
            break;
        }
        }
    }
    return stack[top];
}
