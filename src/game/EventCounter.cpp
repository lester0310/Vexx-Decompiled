// Vexx (GJXP51) - text_file_properties
// INFERRED: the file name, from the class.
// Address: 0x8012E68C - 0x8012E87C, 6 functions.

extern "C" {
extern void* __ct__13CEventCounterFPCcP13CEventCounter(void*, void*, void*);
extern void __dt__13CEventCounterFv(void*, unsigned int);
extern void __builtin_delete(void*);
extern int x_stricmp__FPCcT0(const char*, const char*);
extern void Reset__13CEventCounterFv(void*);
extern void* m_GlobalList__13CEventCounter;

// 0x8012E68C (88 bytes): __ct__13CEventCounterFPCcP13CEventCounter — save the current head of the
// m_GlobalList__13CEventCounter list into self+20, clear the fields, link self as the
// new head, then call Reset__13CEventCounterFv; return self.
void* __ct__13CEventCounterFPCcP13CEventCounter(void* self, void* a, void* b) {
    void* old = m_GlobalList__13CEventCounter;
    *(void**)((char*)self + 4) = a;
    *(void**)((char*)self + 8) = b;
    *(int*)((char*)self + 12) = 0;
    *(int*)((char*)self + 16) = 0;
    *(int*)self = 0;
    *(void**)((char*)self + 20) = old;
    m_GlobalList__13CEventCounter = self;
    Reset__13CEventCounterFv(self);
    return self;
}
extern void RemoveFromGlobalList__13CEventCounterFP13CEventCounter(void*);

// 0x8012E6E4 (64 bytes): __dt__13CEventCounterFv — call RemoveFromGlobalList__13CEventCounterFP13CEventCounter(self), then delete
// self if the low bit of flags is set. Same shape as __dt__Q29Rendering28CBufferedLineSegmentVertexesFv (Render vs
// RemoveFromGlobalList__13CEventCounterFP13CEventCounter callee); args preserved in callee-saved r31/r30 across the call.
void __dt__13CEventCounterFv(void* self, unsigned int flags) {
    RemoveFromGlobalList__13CEventCounterFP13CEventCounter(self);
    if (flags & 1) {
        __builtin_delete(self);
    }
}

// 0x8012E724 (88 bytes): RemoveFromGlobalList__13CEventCounterFP13CEventCounter — unlink self from the
// m_GlobalList__13CEventCounter singly-linked list (next pointer at +20).
void RemoveFromGlobalList__13CEventCounterFP13CEventCounter(void* self) {
    void* head = m_GlobalList__13CEventCounter;
    if (head == 0) {
        return;
    }
    if (head == self) {
        m_GlobalList__13CEventCounter = *(void**)((char*)self + 20);
        return;
    }
    void* cur = head;
    while (cur != 0) {
        void* next = *(void**)((char*)cur + 20);
        if (next == self) {
            *(void**)((char*)cur + 20) = *(void**)((char*)self + 20);
            cur = 0;
        } else {
            cur = next;
        }
    }
}

// 0x8012E77C (28 bytes): Reset__13CEventCounterFv — field-order int stores (f[6]=0,
// f[7]=0, f[8]=-1, f[9]=0). ProDG's non-volatile store scheduler emits
// retail's 0x24,0x20,0x18,0x1c sequence, and inlining -1 (no named temp)
// keeps retail's constant registers (0->r0, -1->r9).
void Reset__13CEventCounterFv(void* self) {
    int* f = (int*)self;
    f[6] = 0;
    f[7] = 0;
    f[8] = -1;
    f[9] = 0;
}

// 0x8012E798 (116 bytes): FindEnumeration__9CPropertyFPCcPCQ29CProperty12CEnumeration
// — scan 8-byte (name, ...) entries until a null name, returning the
// first entry whose name matches case-insensitively.
void* FindEnumeration__9CPropertyFPCcPCQ29CProperty12CEnumeration(const char* name, void** array) {
    void* result = 0;
    if (name != 0 && array != 0) {
        void** entry = array;
        while (*(const char**)entry != 0) {
            if (x_stricmp__FPCcT0(name, (const char*)entry[0]) == 0) {
                result = entry;
            }
            entry += 2;
            if (result != 0) {
                return result;
            }
        }
    }
    return result;
}

// 0x8012E80C (112 bytes): FindProperty__15CTextFileParserCFPC9CProperty
// — same scan as FindEnumeration but over 16-byte entries, first arg is
// the entry array, second is the name.
void* FindProperty__15CTextFileParserCFPC9CProperty(void** array, const char* name) {
    void* result = 0;
    if (array != 0) {
        void** entry = array;
        while (*(const char**)entry != 0) {
            if (x_stricmp__FPCcT0(name, (const char*)entry[0]) == 0) {
                result = entry;
            }
            entry += 4;
            if (result != 0) {
                return result;
            }
        }
    }
    return result;
}
}
