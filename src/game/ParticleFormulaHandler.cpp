// CParticleFormulaHandler: evaluates the formulas of the particle definitions (0x8009FFDC - 0x800A12AC).
// INFERRED: the file name, from the class.
// The game normally uses functions that were generated from the formulas, and `Evaluate` handles the text form.
#include "game/swoosh_particles_types.hpp"
#include "game/particle_formula.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_802654B0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802654DC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802654F8[] = "Filename not saved in release builds.";
}

int x_strlen(const char* text);
int x_strcmp(const char* a, const char* b);
int x_printf(const char* format, ...);
int x_tolower(int character);
double x_atof(const char* text);
int x_rand();
float x_pow(float base, float exponent);
float x_fmod(float a, float b);
float x_sqrt(float value);
float x_sin(float angle);
float x_cos(float angle);
float x_tan(float angle);
float x_asin(float value);
float x_acos(float value);
float x_atan(float value);
float x_log10(float value);
float x_log(float value);
float x_floor(float value);
float x_ceil(float value);

class CParticleFormulaHandler {
public:
    static FormulaFunction GetFunctionAddress(const char* formula);
    static float Evaluate(const char* formula, int* error);

    static CParticle* _m_pParticle;
    static float _ActualTime;
};
CParticle* CParticleFormulaHandler::_m_pParticle;
float CParticleFormulaHandler::_ActualTime;

int _tablesSetup = 0;
// One character stands for each operator and function: '~' is a negation, '#' is "!=", '{' is "<=" and '}' is ">=".
int precedence[256];
int is_unary[256];
int is_infix[256];
int _evaluate_error;
char operator_stack[256];
float value_stack[256];
int _stack_depth;
float _current_val;
int _current_valid;

void InitializeLookups();
void add_operator(char op);
void add_value(float value);

static inline bool IsSpace(char c) {
    return c == '\t' || c == '\n' || c == '\r' || c == ' ';
}
static inline bool IsDigit(char c) {
    return c >= '0' && c <= '9';
}
static inline bool IsAlpha(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

FormulaFunction CParticleFormulaHandler::GetFunctionAddress(const char* formula) {
    if (!x_strlen(formula))
        return 0;
    char text[256];
    int i = 0;
    int length = 0;
    for (; formula[i]; ++i) {
        if (formula[i] != ' ')
            text[length++] = formula[i];
    }
    text[length] = 0;

    i = 0;
    while (x_strcmp(g_FormulaTable[i].formula, text) && x_strcmp(g_FormulaTable[i].formula, "FormulaTable END"))
        ++i;
    if (!x_strcmp(g_FormulaTable[i].formula, text))
        return g_FormulaTable[i].function;
    x_printf("PARTICLE FORMULA [%s] NOT FOUND IN EXPORTED FILE!!  RE-EXPORT THE FORMULA.\n", text);
    return 0;
}

float CParticleFormulaHandler::Evaluate(const char* formula, int* error) {
    if (!_tablesSetup) {
        InitializeLookups();
        _tablesSetup = 1;
    }
    _current_val = 0.0f;
    _stack_depth = 0;
    _current_valid = 0;
    _evaluate_error = 0;
    int length;
    while (*formula && !_evaluate_error) {
        if (IsSpace(*formula)) {
            ++formula;
            continue;
        }
        switch (*formula) {
        case '(':
            add_operator('(');
            ++formula;
            break;
        case ')':
            add_operator(')');
            ++formula;
            break;
        case '+':
            add_operator('+');
            ++formula;
            break;
        case '-':
            add_operator('-');
            ++formula;
            break;
        case '*':
            add_operator('*');
            ++formula;
            break;
        case '/':
            add_operator('/');
            ++formula;
            break;
        case '^':
            add_operator('^');
            ++formula;
            break;
        case '%':
            add_operator('%');
            ++formula;
            break;
        case '\\':
            add_operator('\\');
            ++formula;
            break;
        case '|':
            add_operator('|');
            ++formula;
            break;
        case '&':
            add_operator('&');
            ++formula;
            break;
        case '=':
            if (formula[1] == '=') {
                add_operator('=');
                formula += 2;
            } else {
                _evaluate_error = 1;
            }
            break;
        case '!':
            if (formula[1] == '=') {
                add_operator('#');
                formula += 2;
            } else {
                add_operator('!');
                ++formula;
            }
            break;
        case '<':
            if (formula[1] == '=') {
                add_operator('{');
                formula += 2;
            } else {
                add_operator('<');
                ++formula;
            }
            break;
        case '>':
            if (formula[1] == '=') {
                add_operator('}');
                formula += 2;
            } else {
                add_operator('>');
                ++formula;
            }
            break;
        case '0': case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9': {
            char number[256];
            length = 0;
            while (IsDigit(formula[length]) || formula[length] == '.') {
                number[length] = formula[length];
                ++length;
            }
            number[length] = 0;
            add_value(x_atof(number));
            formula += length;
            break;
        }
        default: {
            char name[256];
            length = 0;
            while (IsAlpha(formula[length]) || formula[length] == '_') {
                name[length] = x_tolower(formula[length]);
                ++length;
            }
            name[length] = 0;
            formula += length;
            if (!x_strcmp(name, "t")) {
                add_value(_m_pParticle->GetEffectiveTime());
            } else if (!x_strcmp(name, "tsec")) {
                add_value(_ActualTime);
            } else if (!x_strcmp(name, "eir")) {
                add_value(_m_pParticle->emitIndexRatio);
            } else if (!x_strcmp(name, "tr")) {
                add_value(_m_pParticle->GetTimeRatio());
            } else if (!x_strcmp(name, "ei")) {
                add_value(_m_pParticle->emitIndex);
            } else if (!x_strcmp(name, "tmax")) {
                add_value(_m_pParticle->GetMaxTime());
            } else if (!x_strcmp(name, "ttd")) {
                add_value(_m_pParticle->GetTimeToDeath());
            } else if (!x_strcmp(name, "n")) {
                int count = _m_pParticle->CountSiblings();
                if (!count)
                    count = 1;
                add_value(count);
            } else if (!x_strcmp(name, "pi")) {
                add_value(3.14159265f);
            } else if (!x_strcmp(name, "e")) {
                add_value(2.7182818f);
            } else if (!x_strcmp(name, "sqrt")) {
                add_operator('q');
            } else if (!x_strcmp(name, "sqr")) {
                add_operator('u');
            } else if (!x_strcmp(name, "rad")) {
                add_operator('d');
            } else if (!x_strcmp(name, "sin")) {
                add_operator('s');
            } else if (!x_strcmp(name, "cos")) {
                add_operator('c');
            } else if (!x_strcmp(name, "tan")) {
                add_operator('t');
            } else if (!x_strcmp(name, "asin")) {
                add_operator('S');
            } else if (!x_strcmp(name, "acos")) {
                add_operator('C');
            } else if (!x_strcmp(name, "atan")) {
                add_operator('T');
            } else if (!x_strcmp(name, "log")) {
                add_operator('l');
            } else if (!x_strcmp(name, "ln")) {
                add_operator('L');
            } else if (!x_strcmp(name, "ceil")) {
                add_operator('e');
            } else if (!x_strcmp(name, "floor")) {
                add_operator('f');
            } else if (!x_strcmp(name, "round")) {
                add_operator('r');
            } else if (!x_strcmp(name, "abs")) {
                add_operator('a');
            } else if (!x_strcmp(name, "rand")) {
                add_value(x_rand() * (1.0f / 2147483648.0f));
                if (*formula == '(')
                    return 0.0f;
            } else {
                if (error)
                    *error = 1;
                return 0.0f;
            }
            break;
        }
        }
    }
    if (_evaluate_error || !_current_valid) {
        if (error)
            *error = 1;
        return 0.0f;
    }
    add_operator(' ');
    if (_stack_depth != 1) {
        if (error)
            *error = 1;
        return 0.0f;
    }
    if (error)
        *error = 0;
    return value_stack[0];
}

void InitializeLookups() {
    for (int i = 0; i < 256; ++i) {
        precedence[i] = -1;
        is_unary[i] = 0;
        is_infix[i] = 0;
    }
    precedence['('] = 1;
    precedence[')'] = 1;
    precedence[' '] = 2;
    precedence['|'] = 3;
    precedence['&'] = 3;
    precedence['='] = 4;
    precedence['#'] = 4;
    precedence['<'] = 4;
    precedence['>'] = 4;
    precedence['{'] = 4;
    precedence['}'] = 4;
    precedence['+'] = 5;
    precedence['-'] = 5;
    precedence['*'] = 6;
    precedence['/'] = 6;
    precedence['%'] = 6;
    precedence['\\'] = 6;
    precedence['^'] = 7;
    precedence['~'] = 8;
    precedence['!'] = 8;
    precedence['q'] = 8;
    precedence['u'] = 8;
    precedence['d'] = 8;
    precedence['s'] = 8;
    precedence['c'] = 8;
    precedence['t'] = 8;
    precedence['S'] = 8;
    precedence['C'] = 8;
    precedence['T'] = 8;
    precedence['l'] = 8;
    precedence['L'] = 8;
    precedence['e'] = 8;
    precedence['f'] = 8;
    precedence['r'] = 8;
    precedence['a'] = 8;
    is_unary['~'] = 1;
    is_unary['q'] = 1;
    is_unary['u'] = 1;
    is_unary['s'] = 1;
    is_unary['c'] = 1;
    is_unary['t'] = 1;
    is_unary['S'] = 1;
    is_unary['C'] = 1;
    is_unary['T'] = 1;
    is_unary['l'] = 1;
    is_unary['L'] = 1;
    is_unary['e'] = 1;
    is_unary['f'] = 1;
    is_unary['r'] = 1;
    is_unary['a'] = 1;
    is_unary['!'] = 1;
    is_unary['d'] = 1;
    is_infix['+'] = 1;
    is_infix['-'] = 1;
    is_infix['*'] = 1;
    is_infix['/'] = 1;
    is_infix['^'] = 1;
    is_infix['%'] = 1;
    is_infix['\\'] = 1;
    is_infix['='] = 1;
    is_infix['#'] = 1;
    is_infix['<'] = 1;
    is_infix['>'] = 1;
    is_infix['{'] = 1;
    is_infix['}'] = 1;
    is_infix['|'] = 1;
    is_infix['&'] = 1;
}

static inline float Absolute(float value) {
    return value < 0.0f ? -value : value;
}

// Runs the operators that wait on the stack and bind at least as strongly as `op`, then puts `op` on the stack.
void add_operator(char op) {
    if (op == '-' && !_current_valid)
        op = '~';
    if (is_infix[op] && !_current_valid) {
        _evaluate_error = 1;
        return;
    }
    if (op != '(') {
        while (_stack_depth > 0) {
            int level = precedence[op];
            char top = operator_stack[_stack_depth - 1];
            if (level > precedence[top] || (is_unary[top] && level >= precedence[top]))
                break;
            --_stack_depth;
            switch (top) {
            case '+':
                _current_val = value_stack[_stack_depth] + _current_val;
                break;
            case '-':
                _current_val = value_stack[_stack_depth] - _current_val;
                break;
            case '*':
                _current_val = value_stack[_stack_depth] * _current_val;
                break;
            case '/':
                if (_current_val != 0.0f)
                    _current_val = value_stack[_stack_depth] / _current_val;
                else
                    _current_val = 0.0f;
                break;
            case '^':
                _current_val = x_pow(value_stack[_stack_depth], _current_val);
                break;
            case '~':
                _current_val = -_current_val;
                break;
            case 'q':
                if (_current_val >= 0.0f)
                    _current_val = x_sqrt(_current_val);
                else
                    _current_val = 0.0f;
                break;
            case 'u':
                _current_val = _current_val * _current_val;
                break;
            case 'd':
                break;
            case 's':
                _current_val = x_sin(_current_val * (3.14159265f / 180.0f));
                break;
            case 'c':
                _current_val = x_cos(_current_val * (3.14159265f / 180.0f));
                break;
            case 't':
                _current_val = x_tan(_current_val);
                break;
            case 'S':
                if (_current_val >= -1.0f && _current_val <= 1.0f)
                    _current_val = x_asin(_current_val) * (180.0f / 3.14159265f);
                else
                    _current_val = 0.0f;
                break;
            case 'C':
                if (_current_val >= -1.0f && _current_val <= 1.0f)
                    _current_val = x_acos(_current_val) * (180.0f / 3.14159265f);
                else
                    _current_val = 0.0f;
                break;
            case 'T':
                _current_val = x_atan(_current_val) * (180.0f / 3.14159265f);
                break;
            case 'l':
                if (_current_val > 0.0f)
                    _current_val = x_log10(_current_val);
                else
                    _current_val = 0.0f;
                break;
            case 'L':
                if (_current_val > 0.0f)
                    _current_val = x_log(_current_val);
                else
                    _current_val = 0.0f;
                break;
            case 'e':
                _current_val = x_floor(_current_val);
                break;
            case 'f':
                _current_val = x_ceil(_current_val);
                break;
            case 'r':
                if (_current_val < 0.0f)
                    _current_val = static_cast<int>(_current_val - 0.5f);
                else
                    _current_val = static_cast<int>(_current_val + 0.5f);
                break;
            case 'a':
                _current_val = Absolute(_current_val);
                break;
            case '%':
                if (_current_val >= 1.0f)
                    _current_val = static_cast<int>(value_stack[_stack_depth]) % static_cast<int>(_current_val);
                else
                    _current_val = 0.0f;
                break;
            case '\\':
                if (_current_val >= 1.0f)
                    _current_val = x_fmod(value_stack[_stack_depth], _current_val);
                else
                    _current_val = 0.0f;
                break;
            case '=':
                _current_val = value_stack[_stack_depth] == _current_val ? 1.0f : 0.0f;
                break;
            case '#':
                _current_val = value_stack[_stack_depth] != _current_val ? 1.0f : 0.0f;
                break;
            case '<':
                _current_val = value_stack[_stack_depth] < _current_val ? 1.0f : 0.0f;
                break;
            case '>':
                _current_val = value_stack[_stack_depth] > _current_val ? 1.0f : 0.0f;
                break;
            case '{':
                _current_val = value_stack[_stack_depth] <= _current_val ? 1.0f : 0.0f;
                break;
            case '}':
                _current_val = value_stack[_stack_depth] >= _current_val ? 1.0f : 0.0f;
                break;
            case '|':
                _current_val = static_cast<int>(value_stack[_stack_depth]) || static_cast<int>(_current_val);
                break;
            case '&':
                _current_val = static_cast<int>(value_stack[_stack_depth]) && static_cast<int>(_current_val);
                break;
            case '!':
                _current_val = !static_cast<int>(_current_val) ? 1.0f : 0.0f;
                break;
            case '(':
                if (op == ')')
                    return;
                break;
            }
        }
    }
    if (op != ')') {
        operator_stack[_stack_depth] = op;
        value_stack[_stack_depth] = _current_val;
        ++_stack_depth;
        _current_val = 0.0f;
        _current_valid = 0;
    } else if (_stack_depth <= 0) {
        _evaluate_error = 1;
    }
}

void add_value(float value) {
    if (_current_valid) {
        _evaluate_error = 1;
        return;
    }
    _current_val = value;
    _current_valid = 1;
}

// String of the inline functions that wait for a resource.
extern const char lbl_80265658[] = "Blocking on an async load for CRC=%x.\n";

// INFERRED: nothing reads it; retail leaves room for it here
int lbl_80309374[24];
