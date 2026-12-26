#ifndef GAME_SETTINGS_AND_FILES_TYPES_HPP
#define GAME_SETTINGS_AND_FILES_TYPES_HPP
// Declarations that GameSettings.cpp, HostInfo.cpp, TreeFileManager.cpp share.
// Vexx (GJXP51) - CGameSettings, CHostInfo, CTreeFileManager and CLookAheadBuffer
// Range: 0x80044A4C - 0x80045EFC (5296 bytes, 32 functions). Owns .rodata 0x80259A5C-0x80259C80, so the constants must stay literals.
// Three original files are joined here: each one starts with the strings of x_debug.hpp in .rodata.
//
// A tree file is one large file on the disc that holds many game files. The manager replaces the file handlers of
// x_stdio, so that every open looks into the mounted tree files first. Names without a symbol are inferred.
#pragma interface

extern char* m_EmptyData__Q25x_std6string;
extern "C" void Delete__Q25x_std6stringFv(void*);

namespace x_std {
struct allocator {
    allocator() {}
};

struct string {
    char* data;
    string() : data(m_EmptyData__Q25x_std6string) {}
    string(const char* text) __asm__("__ct__Q25x_std6stringFPCc");
    ~string() {
        if (data != m_EmptyData__Q25x_std6string)
            Delete__Q25x_std6stringFv(this);
    }
    string& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");
    const char* c_str() const { return data; }
};
}

struct TreeFileEntry {
    int offset;
    int length;
    unsigned int crc;
    int unknown12;
};

struct TreeFileEntries {
    x_std::allocator alloc;
    TreeFileEntry* first;
    TreeFileEntry* last;
    TreeFileEntry* capacity;
    ~TreeFileEntries();
    TreeFileEntry& operator[](int index) const { return first[index]; }
};

class CTreeFile {
public:
    x_std::string name;
    TreeFileEntries entries;        // 4
    const void* data;               // 20
    CTreeFile(const char* name) __asm__("__ct__9CTreeFileFPCc");
    int FindFileByName(const char* name) const __asm__("FindFileByName__9CTreeFileCFPCc");
};

// An open file. The game sees the address of this object as its file handle.
class CTreeFileHandle {
public:
    x_std::string* name;
    int length;                     // 4
    int offset;                     // 8: of the file in its tree file
    int position;                   // 12
    int endOfFile;                  // 16
    int mustSeek;                   // 20
    void* handle;                   // 24
    unsigned int crc;               // 28: of the name, or -1 when the file cannot be in a look-ahead buffer
    CTreeFileHandle(const char* fileName, int fileLength, int fileOffset, void* fileHandle, unsigned int fileCrc) {
        name = new x_std::string(fileName);
        length = fileLength;
        offset = fileOffset;
        position = 0;
        endOfFile = 0;
        mustSeek = 1;
        handle = fileHandle;
        crc = fileCrc;
    }
    ~CTreeFileHandle() { delete name; }
};

// A part of a tree file that stays in memory.
class CLookAheadBuffer {
public:
    char* data;
    unsigned int size;              // 4
    unsigned int crc;               // 8: of the name of the tree file
    unsigned int position;          // 12: of the data in the tree file
    int ownsData;                   // 16
    CLookAheadBuffer(char* newData, unsigned int newSize, unsigned int newCrc, int owns) {
        data = newData;
        size = newSize;
        crc = newCrc;
        position = 0;
        ownsData = owns;
    }
    unsigned int CopyImpression(unsigned int from, unsigned int count, void* buffer) const;
    void Release() {
        if (ownsData && data)
            delete[] data;
    }
};

template <class T> struct ListNode {
    ListNode* next;
    ListNode* previous;
    T value;
};
template <class T> struct ListIterator {
    ListNode<T>* position;
    T& operator*() const { return position->value; }
    ListIterator& operator++() {
        position = position->next;
        return *this;
    }
    bool operator!=(const ListIterator& other) const {
        bool different = true;
        if (position == other.position)
            different = false;
        return different;
    }
};

struct TreeFiles {
    typedef ListIterator<CTreeFile*> iterator;
    x_std::allocator alloc;
    int unknown4;
    ListNode<CTreeFile*>* first;
    ListNode<CTreeFile*>* last;
    int count;
    TreeFiles(const x_std::allocator& a = x_std::allocator()) __asm__("__ct__Q25x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__FRCQ25x_std21allocator_9CTreeFile_");
    ~TreeFiles();
    iterator begin() __asm__("begin__Q25x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__Fv");
    iterator end() __asm__("end__Q25x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__Fv");
    int size() const __asm__("size__Q25x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__CFv");
    CTreeFile*& front() __asm__("front__Q25x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__Fv");
    iterator erase(iterator position) __asm__("erase__Q25x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__FQ35x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__8iterator");
    iterator insert(iterator position, CTreeFile* const& file) __asm__("insert__Q25x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__FQ35x_std48list_9CTreeFile_Q25x_std21allocator_9CTreeFile__8iteratorRC9CTreeFile");
};

struct OpenFiles {
    typedef ListIterator<CTreeFileHandle> iterator;
    x_std::allocator alloc;
    int unknown4;
    ListNode<CTreeFileHandle>* first;
    ListNode<CTreeFileHandle>* last;
    int count;
    OpenFiles(const x_std::allocator& a = x_std::allocator()) __asm__("__ct__Q25x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__FRCQ25x_std19allocator_7TF_FILE_");
    ~OpenFiles();
    iterator begin() __asm__("begin__Q25x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__Fv");
    iterator end() __asm__("end__Q25x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__Fv");
    iterator last_position() __asm__("rbegin__Q25x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__Fv");
    int size() const __asm__("sym_CGame_PreviousLevelName");
    iterator erase(iterator position) __asm__("erase__Q25x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__FQ35x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__8iterator");
    void push_back(const CTreeFileHandle& file) __asm__("push_back__Q25x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__FRC7TF_FILE");
};

struct LookAheadBuffers {
    x_std::allocator alloc;
    CLookAheadBuffer* first;
    CLookAheadBuffer* last;
    CLookAheadBuffer* capacity;
    LookAheadBuffers(const x_std::allocator& a = x_std::allocator()) __asm__("__ct__Q25x_std66vector_16CLookAheadBuffer_Q25x_std29allocator_16CLookAheadBuffer__FRCQ25x_std29allocator_16CLookAheadBuffer_");
    ~LookAheadBuffers();
    unsigned int size() const { return last - first; }
    CLookAheadBuffer* begin() { return first; }
    CLookAheadBuffer* end() { return last; }
    CLookAheadBuffer& operator[](unsigned int index) { return first[index]; }
    void push_back(const CLookAheadBuffer& buffer) __asm__("push_back__Q25x_std66vector_16CLookAheadBuffer_Q25x_std29allocator_16CLookAheadBuffer__FRC16CLookAheadBuffer");
    void erase(CLookAheadBuffer* position) __asm__("erase__Q25x_std66vector_16CLookAheadBuffer_Q25x_std29allocator_16CLookAheadBuffer__FP16CLookAheadBuffer");
};

typedef void (*ReadCallback)(const void* data, unsigned int size, void* user);

class CTreeFileManager {
public:
    // The handlers that were in use before this manager.
    void* (*open)(const char* name, const char* mode);
    void (*close)(void* handle);
    int (*read)(void* handle, void* buffer, int size);
    int (*write)(void* handle, const void* buffer, int size);
    void (*flush)(void* handle);
    int (*seek)(void* handle, int offset, int origin);
    int (*tell)(void* handle);
    int (*endOfFile)(void* handle);
    int (*fileLength)(void* handle);
    void (*readAsync)(const char* name, ReadCallback callback, void* user, int offset, int size);
    void (*synchronize)(void);
    int (*resolveFile)(const char** name, int* length, int* offset);
    int (*fileExists)(const char* name);
    TreeFiles trees;                // 52
    OpenFiles files;                // 72
    LookAheadBuffers buffers;       // 92
    int unknown108;

    static int m_LookOutsideTreeFiles __asm__("m_LookOutsideTreeFiles__16CTreeFileManager");

    CTreeFileManager();
    ~CTreeFileManager();
    int UnmountTree(const char* name);
};

extern "C" {
extern void* (*_STDIO_Open)(const char* name, const char* mode);
extern int (*_STDIO_Read)(void* file, void* buffer, int size);     // read
unsigned int x_strlen__FPCc(const char*);
unsigned int x_crc32__FPCUcUiUi(const char*, unsigned int length, unsigned int start);
void fill_Pi_i___5x_stdFPiPiRCi(int* first, int* last, const int& value);          // fill
void x_GetIOHandlers(void* (**)(const char*, const char*), void (**)(void*), int (**)(void*, void*, int),
                     int (**)(void*, const void*, int), void (**)(void*), int (**)(void*, int, int), int (**)(void*), int (**)(void*),
                     int (**)(void*), void (**)(const char*, ReadCallback, void*, int, int), void (**)(void),
                     int (**)(const char**, int*, int*), int (**)(const char*));
void x_SetIOHandlers(void* (*)(const char*, const char*), void (*)(void*), int (*)(void*, void*, int),
                     int (*)(void*, const void*, int), void (*)(void*), int (*)(void*, int, int), int (*)(void*), int (*)(void*),
                     int (*)(void*), void (*)(const char*, ReadCallback, void*, int, int), void (*)(void),
                     int (*)(const char**, int*, int*), int (*)(const char*));

void* Open__16CTreeFileManagerFPCcPCc(const char* name, const char* mode);
int ResolveFileInternal__16CTreeFileManagerFPCcPPcPiPib(const char* name, const char** path, int* length, int* offset, int recurse);
int sym_CTreeFileManager_Read(void* file, void* buffer, int size);
void MountTreeInternal__16CTreeFileManagerFPCcUi(CTreeFileManager* self, const char* name, unsigned int size, char* buffer);
int ResolveFile__16CTreeFileManagerFPPCcPiPi(const char** name, int* length, int* offset);
int ResolveFile2__16CTreeFileManagerFPCcPPcPiPib(const char* name, const char** path, int* length, int* offset, int recurse);
int Write__16CTreeFileManagerFPUiPCUci(void* file, const void* buffer, int size);
int Seek__16CTreeFileManagerFPUiii(void* file, int offset, int origin);
void AsyncLoad__16CTreeFileManagerFPCcPFPCvUiPv_vPvii(const char* name, ReadCallback callback, void* user, int offset, int length);
void CleanFileName__16CTreeFileManagerFPCcPc(const char* name, char* clean);
}


inline unsigned int NameCrc(const char* name) { return x_crc32__FPCUcUiUi(name, x_strlen__FPCc(name), 0); }
template <class T> inline T Smaller(T a, T b) {
    if (a <= b)
        return a;
    return b;
}

inline int Resolve(const char* name, const char** path, int* length, int* offset, int recurse) {
    char clean[512];
    CleanFileName__16CTreeFileManagerFPCcPc(name, clean);
    int inTree = ResolveFileInternal__16CTreeFileManagerFPCcPPcPiPib(clean, path, length, offset, recurse);
    if (!inTree)
        *path = name;
    return inTree;
}



#endif
