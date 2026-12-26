// Vexx (GJXP51) - text_fonts
// INFERRED: the file name, from the class.
// Address: 0x80124384 - 0x80124704, 5 functions.

#include "game/x_vector.hpp"

extern "C" {
extern void* _g_Game;
extern void __ct__Q25x_std6stringFPCc(void*, const char*);
extern void NormalizePath__5CGameFRQ25x_std6string(void*);
extern void* __nw__FUi(unsigned int);
extern int FindFontId__6CFontsCFPCc(void*, const char*);
extern void* safe_cfont_ctor(void*, void*);
extern void push_back__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__FRCP5CFont(void*, void*);
extern void Print__7CDebugIFiPCce(void*, int, const char*, ...);
extern int m_EmptyData__Q25x_std6string;
extern void Delete__Q25x_std6stringFv(void*);
extern const char lbl_8026E954[];
extern char lbl_80309C00[];

// 0x80124384 (256 bytes): Add__6CFontsFPCc — look up or load a CFont by normalized
// path into the font vector at self+4/+8, returning its index (or 0 on empty name).
int Add__6CFontsFPCc(void* self, const char* name) {
    int idx = 0;
    if (name != 0 && name[0] != 0) {
        char buf[0x108];
        char* game = (char*)_g_Game;
        char* vt = *(char**)(game + 0x104);
        const char* fullPath = ((const char* (*)(void*, const char*, char*))(*(void**)(vt + 0x13c)))(
            game + *(short*)(vt + 0x138), name, buf);
        int str[2];
        __ct__Q25x_std6stringFPCc(str, fullPath);
        NormalizePath__5CGameFRQ25x_std6string(str);
        idx = FindFontId__6CFontsCFPCc(self, (const char*)str[0]);
        if (idx == 0) {
            idx = (*(void***)((char*)self + 8) - *(void***)((char*)self + 4));
            void* font = safe_cfont_ctor(__nw__FUi(0x20), (void*)str[0]);
            void* pFont = font;
            push_back__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__FRCP5CFont(self, &pFont);
            Print__7CDebugIFiPCce(lbl_80309C00, 0, lbl_8026E954, (void*)str[0]);
        }
        if (str[0] != m_EmptyData__Q25x_std6string) {
            Delete__Q25x_std6stringFv(str);
        }
    }
    return idx;
}
extern const char* DataFileName__5CGameCFPCc(void*, const char*);
extern void __ct__20CPlainTextFileParserFPCc(void*, const char*);
extern void __dt__20CPlainTextFileParserFv(void*, int);
extern void ReportSeriousError__5CGameFPCce(void*, const char*, ...);
extern int GetNext__20CPlainTextFileParserFPQ25x_std6string(void*, void*);
extern const char lbl_8026E968[];
extern const char lbl_8026E98C[];

static inline bool parser_is_open(void* p) {
    return *(void**)((char*)p + 0x894) != 0;
}

// 0x80124484 (248 bytes): AddListedFonts__6CFontsFPCc — open text file via CPlainTextFileParser,
// report error if file handle at +0x894 is null, else load each font line via Add__6CFontsFPCc.
void AddListedFonts__6CFontsFPCc(void* self, const char* filename) {
    char parser[0x14c0];
    const char* path = DataFileName__5CGameCFPCc(_g_Game, filename);
    __ct__20CPlainTextFileParserFPCc(parser, path);
    if (!parser_is_open(parser)) {
        ReportSeriousError__5CGameFPCce(_g_Game, lbl_8026E968, filename);
    } else {
        int str = m_EmptyData__Q25x_std6string;
        while (GetNext__20CPlainTextFileParserFPQ25x_std6string(parser, &str) != 0) {
            Add__6CFontsFPCc(self, (const char*)str);
            Print__7CDebugIFiPCce(lbl_80309C00, 0, lbl_8026E98C, (void*)str);
        }
        if (str != m_EmptyData__Q25x_std6string) {
            Delete__Q25x_std6stringFv(&str);
        }
    }
    __dt__20CPlainTextFileParserFv(parser, 2);
}
extern void __ct__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__FRCQ25x_std18allocator_P5CFont_(void*, void*);

// 0x8012457C (72 bytes): CFonts::__ct — two container helpers with stack-slot
// arguments (slot 1 at r1+8 passed uninitialized, slot 2 at r1+12 zeroed);
// returns self. Retail :: name via safe-name wrapper + sym_fixups rename.
void* safe_cfonts_ctor(void* self) {
    char a;
    __ct__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__FRCQ25x_std18allocator_P5CFont_(self, &a);
    int b = 0;
    push_back__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__FRCP5CFont(self, &b);
    return self;
}
extern void pop_back__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__Fv(void*);
extern void __dt__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__Fv(void*, int);
extern void __builtin_delete(void*);

// 0x801245C4 (144 bytes): __dt__6CFontsFv — CFonts dtor: delete each element via
// virtual dtor at +28 (vtable +8/+12, arg 3), pop via pop_back__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__Fv, destroy
// vector via __dt__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__Fv(self, 2), and conditionally __builtin_delete(self).
void __dt__6CFontsFv(void* self, int flags) {
    x_std::vector<void*>* fonts = (x_std::vector<void*>*)self;
    while (fonts->end() > fonts->begin()) {
        void* item = fonts->back();
        if (item != 0) {
            char* vt = *(char**)((char*)item + 28);
            short delta = *(short*)(vt + 8);
            void (*fn)(void*, int) = *(void (**)(void*, int))(vt + 12);
            fn((char*)item + delta, 3);
        }
        pop_back__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__Fv(self);
    }
    __dt__Q25x_std44vector_P5CFont_Q25x_std18allocator_P5CFont__Fv(self, 2);
    if (flags & 1) {
        __builtin_delete(self);
    }
}
extern int x_stricmp__FPCcT0(const char*, const char*);

struct PointerEntries {
    int pad;
    char** first;
    char** last;

    int Count() const { return last - first; }
    char*& At(int i) { return first[i]; }
};

// 0x80124654 (176 bytes): FindFontId__6CFontsCFPCc — CFonts::FindFont: search entries
// 1..N-1 for x_stricmp(entry->name, name) == 0; returns index or 0.
int FindFontId__6CFontsCFPCc(void* self, const char* name) {
    int result = 0;
    if (name != 0 && name[0] != 0) {
        int i = 1;
        while (result == 0 && i < ((PointerEntries*)self)->Count()) {
            char* entry = ((PointerEntries*)self)->At(i);
            if (x_stricmp__FPCcT0(*(const char**)entry, name) == 0) {
                result = i;
            }
            i++;
        }
    }
    return result;
}
}
