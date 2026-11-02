
// x_std::strings container (vector of strings)
struct x_strings {
    void** m_Data;
    unsigned int m_Size;
    unsigned int m_Capacity;
};

extern "C" {
    void fn_80016D78(x_strings* s);
}

void fn_80016A84(void) {}
void fn_80016A88(void) {}

void fn_80016A8C(x_strings* s)
{
    s->m_Data = 0;
    s->m_Size = 0;
    s->m_Capacity = 0;
}

void fn_80016CEC(x_strings* s)
{
    fn_80016D78(s);
}

void fn_80016D78(x_strings* s)
{
    s->m_Size = 0;
}

void fn_80016E14(x_strings* s)
{
    if (s->m_Size > 0) {
        s->m_Size--;
    }
}

void fn_80016E68(x_strings* s, int index, void* str)
{
}

void fn_80016EE0(x_strings* s, int index)
{
}

void fn_80016F20(x_strings* s, int start, int count)
{
}

int fn_80016F5C(const x_strings* s, const char* str, int mode)
{
    return -1;
}

void fn_80017008(x_strings* s, void* str)
{
}

void fn_800170E4(void) {}
void fn_800171C0(void) {}
void fn_8001726C(void) {}
void fn_80017504(void) {}
void fn_80017508(void) {}
void fn_8001750C(void) {}
void fn_80017514(void) {}
void fn_8001751C(void) {}
void fn_80017524(void) {}
void fn_80017528(void) {}
void fn_8001752C(void) {}
