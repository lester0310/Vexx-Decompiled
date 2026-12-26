// Vexx (GJXP51) - CTreeFile: one large file on the disc that holds many game files
// Range: 0x80126960 - 0x80126BEC (652 bytes, 3 functions). Owns .rodata 0x8026ED68-0x8026EDCC.
#include "game/x_std_string.hpp"
#include "game/tree_file.hpp"

extern "C" {
extern void* (*_STDIO_Open)(const char* name, const char* mode);
extern int (*_STDIO_Read)(void* file, void* to, int size);  // _STDIO_Read
extern void (*_STDIO_Close)(void* file);
void UNREF__FRCi(const int&);  // for a result that is not used
unsigned int x_crc32__FPCUcUiUi(const char* data, unsigned int length, unsigned int start);
void resize__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__FUi10CFileEntry(CFileEntries*, unsigned int count, const CFileEntry& value);
}

// Reads `count` items and returns how many there were. INFERRED: the name.
static inline int ReadItems(void* file, void* to, int size, int count) { return _STDIO_Read(file, to, size * count) / size; }

// The loop that stood here checked something that left no code: the order of the entries, most likely.
static inline void CheckOrder(const CFileEntries& entries) {
    for (unsigned int i = 1; i < (unsigned int)entries.size(); i++) {
    }
}

// 0x80126960 (300 bytes)
CTreeFile::CTreeFile(const char* fileName) : m_name(fileName) {
    m_data = 0;
    void* file = _STDIO_Open(fileName, "rb");
    int count = 0;
    UNREF__FRCi(ReadItems(file, &count, sizeof(count), 1));
    CFileEntry none;
    resize__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__FUi10CFileEntry(&m_entries, count, none);
    UNREF__FRCi(ReadItems(file, m_entries.begin(), sizeof(CFileEntry), count));
    _STDIO_Close(file);
    CheckOrder(m_entries);
}

// 0x80126A8C (180 bytes)
CTreeFile::CTreeFile(const void* data) : m_name("Unnamed Memory Buffer") {
    m_data = data;
    unsigned int count = *static_cast<const unsigned int*>(data);
    resize__Q25x_std54vector_10CFileEntry_Q25x_std23allocator_10CFileEntry__FUi10CFileEntry(&m_entries, count, CFileEntry());
    x_memcpy_pointer(m_entries.begin(), static_cast<const unsigned int*>(data) + 1, count * sizeof(CFileEntry));
    CheckOrder(m_entries);
}

// x_std::lower_bound
struct CCompareCrc {
    CCompareCrc() { m_values[0] = 0; }
    char m_values[3];  // INFERRED: three objects of one byte. Retail reserves their place first, as for an array
};
extern "C" CFileEntry* lower_bound_PC10CFileEntry_10CFileEntry_17CFileEntryCompare___5x_stdFPC10CFileEntryPC10CFileEntryRC10CFileEntry17CFileEntryCompare(CFileEntry* first, CFileEntry* last, const CFileEntry& value, const CCompareCrc& compare);

// 0x80126B40 (172 bytes)
// Gives the index of the entry, or -1.
int CTreeFile::FindFileByName(const char* name) const {
    unsigned int crc = x_crc32__FPCUcUiUi(name, x_strlen(name), 0);
    CCompareCrc compare;
    CFileEntry* first = m_entries.begin();
    CFileEntry* last = m_entries.end();
    CFileEntry wanted(crc);
    CFileEntry* entry = lower_bound_PC10CFileEntry_10CFileEntry_17CFileEntryCompare___5x_stdFPC10CFileEntryPC10CFileEntryRC10CFileEntry17CFileEntryCompare(first, last, wanted, compare);
    if (entry != m_entries.end() && entry->m_nameCrc == crc) return entry - m_entries.begin();
    return -1;
}

// Strings of the inline functions in x_debug.hpp, emitted by this file
extern "C" {
extern const char lbl_8026ED84[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026EDB0[] = "OS HALTED in DebugHalt()\n";
}
