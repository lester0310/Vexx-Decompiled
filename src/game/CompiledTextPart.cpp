// Vexx (GJXP51) - compiled_text_part
// INFERRED: the file name, from the class.
// Address: 0x8012D9A4 - 0x8012E68C, 18 functions.

extern "C" {
extern int x_stricmp__FPCcT0(const char*, const char*);
extern void __as__Q25x_std6stringFPCc(void*, const char*);
extern int x_memcpy__FPvPCvi(void*, const void*, int);

struct CompiledTextPart {
    const void* m_Raw;
    int m_Type;
    unsigned int m_Size;
    const unsigned char* m_Name;
    const unsigned char* m_Str;
    const unsigned char* m_Data;
    unsigned int m_TotalSize;
    unsigned int m_Flags;
    unsigned int m_Count;
    int m_Pad;
    inline CompiledTextPart()
        : m_Raw(0), m_Pad(0), m_Type(0), m_Size(0), m_Name(0), m_Str(0),
          m_Data(0), m_TotalSize(0), m_Flags(0), m_Count(0) {}
};

// 0x8012D9A4 (632 bytes): Open__17CCompiledTextPartFPCv
void Open__17CCompiledTextPartFPCv(CompiledTextPart* self, const void* data) {
    *self = CompiledTextPart();
    if (data == 0) {
        return;
    }
    self->m_Raw = data;
    const unsigned char* p = (const unsigned char*)data;
    unsigned char hdr = *p;
    int h = (signed char)hdr;
    int sizeType = (h >> 6) & 3;
    self->m_Type = h & 0x1F;
    p++;
    self->m_Flags = *p;
    p++;
    switch (sizeType) {
    case 0:
        self->m_Size = 0;
        break;
    case 1:
        self->m_Size = *p++;
        break;
    case 2: {
        unsigned short v;
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        p += 2;
        self->m_Size = v;
        break;
    }
    case 3: {
        unsigned char* dst = (unsigned char*)&self->m_Size;
        dst[0] = p[0];
        dst[1] = p[1];
        dst[2] = p[2];
        dst[3] = p[3];
        p += 4;
        break;
    }
    }
    self->m_Count = 0;
    if ((hdr & 0x20) != 0) {
        unsigned short v;
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        p += 2;
        self->m_Count = v;
    }
    unsigned int nameLen = *p++;
    self->m_Name = p;
    p += nameLen;
    p++;
    self->m_Data = p;
    self->m_TotalSize = (unsigned int)(p - (const unsigned char*)data) + self->m_Size;
    if (self->m_Type == 2) {
        unsigned int vlen = *p++;
        self->m_Str = p;
        p += vlen;
        p++;
        self->m_Data = p;
    } else if (self->m_Type == 11) {
        self->m_Str = p;
    }
    switch (self->m_Type) {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        self->m_Count = self->m_Size;
        break;
    case 5:
        self->m_Count = self->m_Size;
        break;
    case 6:
        self->m_Count = self->m_Size >> 1;
        break;
    case 7:
        self->m_Count = self->m_Size >> 2;
        break;
    case 8:
        self->m_Count = self->m_Size;
        break;
    case 9:
        self->m_Count = self->m_Size >> 1;
        break;
    case 10:
        self->m_Count = self->m_Size >> 2;
        break;
    case 11:
    case 12:
        break;
    }
}

// 0x8012DC1C (268 bytes): Get__17CCompiledTextPartCFRii — CCompiledTextPart::Get(int&, int).
int Get__17CCompiledTextPartCFRii(void* self, int* out, int index) {
    int ok = 1;
    switch (((int*)self)[1]) {
    case 5: {
        signed char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = v;
        break;
    }
    case 6: {
        short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = v;
        break;
    }
    case 7: {
        int v;
        unsigned char* p = (unsigned char*)(index * 4 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        ((unsigned char*)&v)[2] = p[2];
        ((unsigned char*)&v)[3] = p[3];
        *out = v;
        break;
    }
    case 8: {
        unsigned char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = v;
        break;
    }
    case 9: {
        unsigned short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = v;
        break;
    }
    default:
        ok = 0;
        break;
    }
    return ok;
}

// 0x8012DD28 (268 bytes): Get__17CCompiledTextPartCFRsi — CCompiledTextPart::Get(short&, int).
int Get__17CCompiledTextPartCFRsi(void* self, short* out, int index) {
    int ok = 1;
    switch (((int*)self)[1]) {
    case 5: {
        signed char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = v;
        break;
    }
    case 6: {
        short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = v;
        break;
    }
    case 7: {
        int v;
        unsigned char* p = (unsigned char*)(index * 4 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        ((unsigned char*)&v)[2] = p[2];
        ((unsigned char*)&v)[3] = p[3];
        *out = (short)v;
        break;
    }
    case 8: {
        unsigned char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = v;
        break;
    }
    case 9: {
        unsigned short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = (short)v;
        break;
    }
    default:
        ok = 0;
        break;
    }
    return ok;
}

// 0x8012DE34 (248 bytes): Get__17CCompiledTextPartCFRSci — CCompiledTextPart::Get(signed char&, int).
int Get__17CCompiledTextPartCFRSci(void* self, signed char* out, int index) {
    int ok = 1;
    switch (((int*)self)[1]) {
    case 5: {
        signed char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = v;
        break;
    }
    case 6: {
        short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = (signed char)v;
        break;
    }
    case 7: {
        int v;
        unsigned char* p = (unsigned char*)(index * 4 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        ((unsigned char*)&v)[2] = p[2];
        ((unsigned char*)&v)[3] = p[3];
        *out = (signed char)v;
        break;
    }
    case 8: {
        unsigned char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = (signed char)v;
        break;
    }
    case 9: {
        unsigned short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = (signed char)v;
        break;
    }
    default:
        ok = 0;
        break;
    }
    return ok;
}

// 0x8012DF2C (268 bytes): Get__17CCompiledTextPartCFRUsi — CCompiledTextPart::Get(unsigned short&, int).
int Get__17CCompiledTextPartCFRUsi(void* self, unsigned short* out, int index) {
    int ok = 1;
    switch (((int*)self)[1]) {
    case 5: {
        signed char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = (unsigned short)v;
        break;
    }
    case 6: {
        short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = (unsigned short)v;
        break;
    }
    case 7: {
        int v;
        unsigned char* p = (unsigned char*)(index * 4 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        ((unsigned char*)&v)[2] = p[2];
        ((unsigned char*)&v)[3] = p[3];
        *out = (unsigned short)v;
        break;
    }
    case 8: {
        unsigned char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = v;
        break;
    }
    case 9: {
        unsigned short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = v;
        break;
    }
    default:
        ok = 0;
        break;
    }
    return ok;
}

// 0x8012E038 (248 bytes): Get__17CCompiledTextPartCFRUci — CCompiledTextPart::Get(unsigned char&, int).
int Get__17CCompiledTextPartCFRUci(void* self, unsigned char* out, int index) {
    int ok = 1;
    switch (((int*)self)[1]) {
    case 5: {
        signed char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = (unsigned char)v;
        break;
    }
    case 6: {
        short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = (unsigned char)v;
        break;
    }
    case 7: {
        int v;
        unsigned char* p = (unsigned char*)(index * 4 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        ((unsigned char*)&v)[2] = p[2];
        ((unsigned char*)&v)[3] = p[3];
        *out = (unsigned char)v;
        break;
    }
    case 8: {
        unsigned char v;
        ((unsigned char*)&v)[0] = (*(unsigned char**)((char*)self + 20))[index];
        *out = v;
        break;
    }
    case 9: {
        unsigned short v;
        unsigned char* p = (unsigned char*)(index * 2 + (int)*(unsigned char**)((char*)self + 20));
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        *out = (unsigned char)v;
        break;
    }
    default:
        ok = 0;
        break;
    }
    return ok;
}
extern void x_format__Q25x_std6stringFPCce(void*, const char*, ...);
extern const char lbl_80270028[];

// 0x8012E130 (324 bytes): Get__17CCompiledTextPartCFRQ25x_std6string — CCompiledTextPart::Get(x_std::string&).
int Get__17CCompiledTextPartCFRQ25x_std6string(void* self, void* out) {
    int ok = 0;
    switch (((int*)self)[1]) {
    case 11:
        __as__Q25x_std6stringFPCc(out, *(const char**)((char*)self + 20));
        ok = 1;
        break;
    case 5: {
        signed char v;
        ((unsigned char*)&v)[0] = (**(unsigned char**)((char*)self + 20));
        x_format__Q25x_std6stringFPCce(out, lbl_80270028, v);
        ok = 1;
        break;
    }
    case 6: {
        short v;
        unsigned char* p = *(unsigned char**)((char*)self + 20);
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        x_format__Q25x_std6stringFPCce(out, lbl_80270028, v);
        ok = 1;
        break;
    }
    case 7: {
        int v;
        unsigned char* p = *(unsigned char**)((char*)self + 20);
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        ((unsigned char*)&v)[2] = p[2];
        ((unsigned char*)&v)[3] = p[3];
        x_format__Q25x_std6stringFPCce(out, lbl_80270028, v);
        ok = 1;
        break;
    }
    case 8: {
        unsigned char v;
        ((unsigned char*)&v)[0] = (**(unsigned char**)((char*)self + 20));
        x_format__Q25x_std6stringFPCce(out, lbl_80270028, v);
        ok = 1;
        break;
    }
    case 9: {
        unsigned short v;
        unsigned char* p = *(unsigned char**)((char*)self + 20);
        ((unsigned char*)&v)[0] = p[0];
        ((unsigned char*)&v)[1] = p[1];
        x_format__Q25x_std6stringFPCce(out, lbl_80270028, v);
        ok = 1;
        break;
    }
    }
    return ok;
}

// 0x8012E274 (52 bytes): Initialize__23CCompiledTextFileParserFv — zero ten
// words. Self-return keeps the destination pseudo live (mr r9,r3 base copy);
// ascending stores let ProDG's scheduler emit retail's 0x24-first order
// (initializer-return lever, as __ct__14CRenderCounterFv).
void* Initialize__23CCompiledTextFileParserFv(void* self) {
    int* p = (int*)self;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    return self;
}

// 0x8012E2A8 (32 bytes): Next__17CCompiledTextPartCFv — cursor + stride at
// 0x18, or 0 when the cursor is null. The ternary shape reproduces retail's
// beq-to-tail layout and r9/r0 register allocation (probe v6, 8/8).
void* Next__17CCompiledTextPartCFv(void* self) {
    char* cursor = *(char**)(char*)self;
    return cursor ? cursor + *(int*)(char*)((char*)self + 0x18) : 0;
}

// 0x8012E2C8 (72 bytes): fn_8012E2C8 — compiled-text part accessor (int
// variant, suggested name Get__17CCompiledTextPartCFRdi): for format 10, copy
// the 4 bytes at self[0x14] + index*4 to out and return 1; else 0.
int fn_8012E2C8(void* self, void* out, int index) {
    int result = 0;
    if (((int*)self)[1] == 10) {
        unsigned int base = *(unsigned int*)((char*)self + 0x14);
        unsigned char* dst = (unsigned char*)out;
        dst[0] = *(unsigned char*)(char*)((int)index * 4 + (int)base);
        dst[1] = *(unsigned char*)(char*)((int)index * 4 + 1 + (int)base);
        dst[2] = *(unsigned char*)(char*)((int)index * 4 + 2 + (int)base);
        dst[3] = *(unsigned char*)(char*)((int)index * 4 + 3 + (int)base);
        result = 1;
    }
    return result;
}

// 0x8012E310 (72 bytes): fn_8012E310 — compiled-text part accessor (float
// variant, suggested name Get__17CCompiledTextPartCFRfi): identical body to
// fn_8012E2C8 (raw 4-byte copy).
int fn_8012E310(void* self, void* out, int index) {
    int result = 0;
    if (((int*)self)[1] == 10) {
        unsigned int base = *(unsigned int*)((char*)self + 0x14);
        unsigned char* dst = (unsigned char*)out;
        dst[0] = *(unsigned char*)(char*)((int)index * 4 + (int)base);
        dst[1] = *(unsigned char*)(char*)((int)index * 4 + 1 + (int)base);
        dst[2] = *(unsigned char*)(char*)((int)index * 4 + 2 + (int)base);
        dst[3] = *(unsigned char*)(char*)((int)index * 4 + 3 + (int)base);
        result = 1;
    }
    return result;
}

// 0x8012E358 (92 bytes): fn_8012E358 — for type 10 / subtype 8, memcpy
// 8 bytes from self[0x14] + index*8 to out and return 1; else 0.
int fn_8012E358(void* self, void* out, int index) {
    int result = 0;
    if (((int*)self)[1] == 10 && ((int*)self)[2] == 8) {
        x_memcpy__FPvPCvi(out, (char*)*(int*)((char*)self + 0x14) + index * 8, 8);
        result = 1;
    }
    return result;
}

// 0x8012E3B4 (92 bytes): fn_8012E3B4 — for type 10 / subtype 12, memcpy
// 12 bytes from self[0x14] + index*12 to out and return 1; else 0.
int fn_8012E3B4(void* self, void* out, int index) {
    int result = 0;
    if (((int*)self)[1] == 10 && ((int*)self)[2] == 12) {
        x_memcpy__FPvPCvi(out, (char*)*(int*)((char*)self + 0x14) + index * 12, 12);
        result = 1;
    }
    return result;
}

// 0x8012E410 (92 bytes): CCompiledTextPart::Get — when the part type at
// self[4] is 10 and self[8] is 16, copy the 16-byte entry at self[0x14] +
// index * 16 to out and return 1; else 0. Retail :: name via safe-name
// wrapper + sym_fixups rename.
int safe_compiled_text_part_get(void* self, void* out, int index) {
    int result = 0;
    if (((int*)self)[1] == 10 && ((int*)self)[2] == 16) {
        x_memcpy__FPvPCvi(out,
            (char*)*(unsigned int*)((char*)self + 0x14) + index * 16, 16);
        result = 1;
    }
    return result;
}

// 0x8012E46C (92 bytes): fn_8012E46C — for type 10 / subtype 16, memcpy
// 16 bytes from self[0x14] + index*16 to out and return 1; else 0.
int fn_8012E46C(void* self, void* out, int index) {
    int result = 0;
    if (((int*)self)[1] == 10 && ((int*)self)[2] == 16) {
        x_memcpy__FPvPCvi(out, (char*)*(int*)((char*)self + 0x14) + index * 16, 16);
        result = 1;
    }
    return result;
}
extern void assign__Q25x_std6stringFPCcUi(void*, const void*, unsigned int);

// 0x8012E4C8 (140 bytes): GetNext__17CCompiledTextPartCFRQ25x_std6stringRi — for format 12 and *offset < self[8],
// read 2-byte length from data + *offset, copy string via assign__Q25x_std6stringFPCcUi, and
// advance *offset by length + 3.
int GetNext__17CCompiledTextPartCFRQ25x_std6stringRi(void* self, void* out, int* offset) {
    int result = 0;
    if (((int*)self)[1] == 12) {
        int off = *offset;
        if (off < ((int*)self)[2]) {
            unsigned char* data = *(unsigned char**)((char*)self + 20);
            unsigned short len;
            ((unsigned char*)&len)[0] = data[off];
            unsigned char* p = data + off;
            ((unsigned char*)&len)[1] = p[1];
            assign__Q25x_std6stringFPCcUi(out, p + 2, len);
            *offset += len + 3;
            result = 1;
        }
    }
    return result;
}
extern const char lbl_8027002C[];
extern const char lbl_80270034[];

// 0x8012E554 (236 bytes): GetBoolean__17CCompiledTextPartCFRi — CCompiledTextPart::Get(bool&):
// handle tag 4 (raw bool byte), numeric via Get__17CCompiledTextPartCFRii, or tag 11 ("true"/"false").
int GetBoolean__17CCompiledTextPartCFRi(void* self, int* out) {
    char* s = (char*)self;
    int ok = 0;
    if (*(int*)(s + 4) == 4) {
        *out = (**(unsigned char**)(s + 0x14) != 0) ? 1 : 0;
        ok = 1;
    } else {
        int tmp;
        if (Get__17CCompiledTextPartCFRii(self, &tmp, 0) != 0) {
            *out = (tmp != 0) ? 1 : 0;
            ok = 1;
        } else if (*(int*)(s + 4) == 11) {
            const char* str = *(const char**)(s + 0x10);
            if (str != 0) {
                if (x_stricmp__FPCcT0(str, lbl_8027002C) == 0) {
                    ok = 1;
                    *out = 1;
                } else {
                    int cmp = x_stricmp__FPCcT0(*(const char**)(s + 0x10), lbl_80270034);
                    if (cmp == 0) {
                        ok = 1;
                        *out = cmp;
                    }
                }
            }
        }
    }
    return ok;
}
extern int fn_8012DC1C_2arg(void*, void*) __asm__("Get__17CCompiledTextPartCFRii");

// 0x8012E640 (76 bytes): GetInteger__17CCompiledTextPartCFRii — parse via Get__17CCompiledTextPartCFRii(self, &slot);
// when it returns non-zero, *out = slot and the result is 1, else 0.
int GetInteger__17CCompiledTextPartCFRii(void* self, void* out) {
    int result = 0;
    void* slot;
    if (fn_8012DC1C_2arg(self, &slot) != 0) {
        result = 1;
        *(void**)out = slot;
    }
    return result;
}
}
