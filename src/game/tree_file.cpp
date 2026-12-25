// Vexx (GJXP51) - tree_file
// Address: 0x80126960 - 0x80126BEC, 3 functions.

extern "C" {
extern void __ct__Q25x_std6stringFPCc(void*, const char*);
extern void* (*_STDIO_Open)(const char*, const char*);
extern int (*lbl_802A6738)(void*, void*, int);
extern void (*_STDIO_Close)(void*);
extern const char lbl_8026ED68[];
extern void UNREF__FRCi(const int*);
extern void __ct__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__FRCQ25x_std23allocator_10CFileEntry_(void*, void*);
extern void resize__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__FUi10CFileEntry(void*, unsigned int, void*);

struct TreeFileEntry {
    int field0;
    int field4;
    unsigned int crc;
    int fieldC;
};

// Divide through an inlined item size to get retail's srawi/addze.
static inline int file_read_items(void* file, void* buffer, int size, int count) {
    return lbl_802A6738(file, buffer, size * count) / size;
}

// 0x80126960 (300 bytes): __ct__9CTreeFileFPCc — CTreeFile(const char* filename) ctor.
void* __ct__9CTreeFileFPCc(void* self, const char* filename) {
    __ct__Q25x_std6stringFPCc(self, filename);
    char* vec = (char*)self + 4;
    TreeFileEntry entry;
    char alloc;
    __ct__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__FRCQ25x_std23allocator_10CFileEntry_(vec, &alloc);
    typedef void* (*OpenFn)(const char*, const char*);
    OpenFn open = (OpenFn)_STDIO_Open;
    *(void**)((char*)self + 20) = 0;
    void* fp = open(filename, lbl_8026ED68);
    int count = 0;
    int r1 = file_read_items(fp, &count, 4, 1);
    UNREF__FRCi(&r1);
    TreeFileEntry* p = &entry;
    p->field0 = 0;
    p->field4 = 0;
    p->crc = 0;
    p->fieldC = 0;
    resize__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__FUi10CFileEntry(vec, count, p);
    int r2 = file_read_items(fp, *(void**)(vec + 4), 16, count);
    UNREF__FRCi(&r2);
    _STDIO_Close(fp);
    unsigned int n = (*(char**)(vec + 8) - *(char**)(vec + 4)) >> 4;
    unsigned int i;
    for (i = 1; i < n; i++) {
    }
    return self;
}
extern const char lbl_8026ED6C[];
extern void* x_memcpy_pointer(void*, void*, int);

// 0x80126A8C (180 bytes): __ct__9CTreeFileFPCv — init string "", init vector
// at +4, resize to header count, copy 16-byte entries, empty loop 1..N-1.
void* __ct__9CTreeFileFPCv(void* self, const void* data) {
    char* vec = (char*)self + 4;
    __ct__Q25x_std6stringFPCc(self, lbl_8026ED6C);
    TreeFileEntry entry;
    char alloc;
    __ct__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__FRCQ25x_std23allocator_10CFileEntry_(vec, &alloc);
    *(const void**)((char*)self + 20) = data;
    unsigned int count = *(const unsigned int*)data;
    TreeFileEntry* p = &entry;
    p->field0 = 0;
    p->field4 = 0;
    p->crc = 0;
    p->fieldC = 0;
    resize__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__FUi10CFileEntry(vec, count, p);
    x_memcpy_pointer(*(void**)(vec + 4), (char*)data + 4, count << 4);
    unsigned int n = (*(char**)(vec + 8) - *(char**)(vec + 4)) >> 4;
    unsigned int i;
    for (i = 1; i < n; i++) {
    }
    return self;
}
extern unsigned int x_strlen__FPCc(const char*);
extern unsigned int x_crc32__FPCUcUiUi(const char*, unsigned int, unsigned int);
extern char* fn_80248A60(void*, void*, void*, void*);

// 0x80126B40 (172 bytes): FindFileByName__9CTreeFileCFPCc — lower_bound on
// crc32(name) in 16-byte entry vector at +4; return index or -1.
int FindFileByName__9CTreeFileCFPCc(void* self, const char* name) {
    char* vec = (char*)self + 4;
    unsigned int len = x_strlen__FPCc(name);
    unsigned int crc = x_crc32__FPCUcUiUi(name, len, 0);
    char pred[3];
    pred[0] = 0;
    TreeFileEntry key;
    TreeFileEntry* p = &key;
    void* begin = *(void**)(vec + 4);
    void* end = *(void**)(vec + 8);
    p->field0 = 0;
    p->field4 = 0;
    key.crc = crc;
    p->fieldC = 0;
    char* it = fn_80248A60(begin, end, p, pred);
    if (it != *(char**)(vec + 8) && *(unsigned int*)(it + 8) == crc) {
        return (it - *(char**)(vec + 4)) >> 4;
    }
    return -1;
}
}
