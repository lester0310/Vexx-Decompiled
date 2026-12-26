// Vexx (GJXP51) - text_value_parsing
// INFERRED: the file name, from the class.
// Address: 0x8012E87C - 0x8012ECCC, 3 functions.

extern "C" {
extern void* __ct__14CRenderCounterFv(void*);

static inline bool is_parse_ws(char c) {
    return (c == '\t' || c == '\n' || c == '\r' || c == ' ');
}

static inline bool is_parse_digit(int c) {
    return (c >= '0' && c <= '9');
}

// 0x8012E87C (368 bytes): thunk_FUN_8012e88c_8012E87C
int thunk_FUN_8012e88c_8012E87C(char** pstr, int* out) {
    while (is_parse_ws(**pstr)) {
        (*pstr)++;
    }
    char* p = *pstr;
    int sign = 1;
    int val = 0;
    int digits = 0;
    if (*p == '+') {
        p++;
    } else if (*p == '-') {
        sign = -1;
        p++;
    }
    while (is_parse_digit(*p)) {
        val = val * 10 + (*p - '0');
        p++;
        digits++;
    }
    int ok = 0;
    if (digits > 0 && (is_parse_ws(*p) || *p == '\0')) {
        ok = 1;
    }
    if (ok) {
        *out = sign * val;
        *pstr = p;
        while (is_parse_ws(**pstr)) {
            (*pstr)++;
        }
    }
    return ok;
}
extern double x_atof__FPCc(const char*);

static inline void skip_parse_ws(char** pp) {
    while (is_parse_ws(**pp)) {
        (*pp)++;
    }
}

static inline int skip_parse_digits(char** pp) {
    int count = 0;
    while (is_parse_digit(**pp)) {
        count++;
        (*pp)++;
    }
    return count;
}

static inline bool is_parse_sign_mp(char c) {
    return (c == '-' || c == '+');
}

static inline bool is_parse_sign_pm(char c) {
    return (c == '+' || c == '-');
}

static inline bool is_parse_exp(char c) {
    return (c == 'e' || c == 'E');
}

static inline bool skip_parse_sign_mp(char** pp) {
    if (is_parse_sign_mp(**pp)) {
        (*pp)++;
        return true;
    }
    return false;
}

static inline bool skip_parse_sign_pm(char** pp) {
    if (is_parse_sign_pm(**pp)) {
        (*pp)++;
        return true;
    }
    return false;
}

static inline bool skip_parse_exp(char** pp) {
    bool r = is_parse_exp(**pp);
    if (r) {
        (*pp)++;
    }
    return r;
}

// 0x8012E9EC (704 bytes): GetFloat__7CParserFRPCcRf — parse float from string stream.
int GetFloat__7CParserFRPCcRf(char** pstr, float* out) {
    skip_parse_ws(pstr);
    char* p = *pstr;
    skip_parse_sign_mp(&p);
    int intDigits = skip_parse_digits(&p);
    if (*p == '.') {
        p++;
        skip_parse_ws(&p);
    }
    int fracDigits = skip_parse_digits(&p);
    int totalDigits = intDigits + fracDigits;
    bool hasExp = skip_parse_exp(&p);
    int expDigits = 0;
    if (hasExp) {
        skip_parse_sign_pm(&p);
        expDigits = skip_parse_digits(&p);
    }
    int ok = 0;
    if (totalDigits > 0 && (!hasExp || expDigits > 0)) {
        ok = 1;
    }
    if (ok) {
        *out = (float)x_atof__FPCc(*pstr);
        skip_parse_ws(&p);
        *pstr = p;
    }
    return ok;
}

// 0x8012ECAC (32 bytes): __ct__14CRenderCounterFv — zero five ints. The self-return keeps
// the destination pseudo live, reproducing retail's mr r9,r3 base copy
// (initializer-return lever, 2026-11-19).
void* __ct__14CRenderCounterFv(void* self) {
    int* p = (int*)self;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    return self;
}
}
