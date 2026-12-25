// Vexx (GJXP51) - CGameSettings, CHostInfo, CTreeFileManager and CLookAheadBuffer
// Range: 0x80044A4C - 0x80045EFC (5296 bytes, 32 functions). Owns .rodata 0x80259A5C-0x80259C80, so the constants must stay literals.
// Three original files are joined here: each one starts with the strings of x_debug.hpp in .rodata.
//
// A tree file is one large file on the disc that holds many game files. The manager replaces the file handlers of
// x_stdio, so that every open looks into the mounted tree files first. Names without a symbol are inferred.
#pragma interface

typedef __SIZE_TYPE__ size_t;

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

struct FloatRange {
    float low, high;
    FloatRange() {}
    FloatRange(const float& newLow, const float& newHigh) : low(newLow), high(newHigh) {}
};

// Settings of the game with their first values. Only the types are known.
class CGameSettings {
public:
    float unknown0;
    int unknown4;
    int unknown8;
    int unknown12;
    unsigned char unknown16;
    int unknown20, unknown24, unknown28;
    float unknown32, unknown36, unknown40;
    FloatRange unknown44, unknown52;
    unsigned char unknown60;
    float unknown64, unknown68, unknown72;
    int values[8];                  // 76
    CGameSettings();
    virtual ~CGameSettings();       // 108: table of virtual functions
private:
    void ResetFirstPart();
};

class CHostInfo {
public:
    int host;
    unsigned char hostMask;         // 4
    const char* hostName;           // 8
    x_std::string initialGameFile;  // 12
    int language;                   // 16
    CHostInfo();
    ~CHostInfo();
    const char* FileNameForInitialGameLoad();
    void DetermineHostName();
    void DetermineLanguage();
    static int HostBit(int host) { return host ? 1 << (host - 1) : 0; }
};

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
    CTreeFile*& front() __asm__("fn_802230E4");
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
    iterator last_position() __asm__("fn_8022339C");
    int size() const __asm__("sym_CGame_PreviousLevelName");
    iterator erase(iterator position) __asm__("erase__Q25x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__FQ35x_std44list_7TF_FILE_Q25x_std19allocator_7TF_FILE__8iterator");
    void push_back(const CTreeFileHandle& file) __asm__("fn_802232CC");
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
    void erase(CLookAheadBuffer* position) __asm__("fn_0x80223204");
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
extern CTreeFileManager* lbl_803039FC;      // the only manager; retail has it in .bss, next to those of other files


extern "C" {
extern void* (*_STDIO_Open)(const char* name, const char* mode);
extern int (*lbl_802A6738)(void* file, void* buffer, int size);     // read
extern void (*_STDIO_Close)(void* file);
extern double lbl_802A4A30;
extern int lbl_802A4A38;
extern int lbl_802A4A3C;
extern int lbl_802A4A40;
extern int lbl_802A4A44;
double lbl_802A4A30 = 0.0;                  // the time when the manager was made
int lbl_802A4A38 = 0;                       // bytes that were read
int lbl_802A4A3C = 0;                       // calls of Read
int lbl_802A4A40 = 0;                       // reads that are larger than the buffer
int lbl_802A4A44 = 0;                       // times that a buffer was filled
extern const char lbl_80259C34[];           // the report of Read; retail has it after all other strings of the file

double x_GetTime__Fv();
int x_printf__FPCce(const char* format, ...);
int x_strcmp__FPCcT0(const char*, const char*);
unsigned int x_strlen__FPCc(const char*);
unsigned int x_crc32__FPCUcUiUi(const char*, unsigned int length, unsigned int start);
int x_tolower__Fi(int);
void* x_memcpy_pointer(void*, const void*, int);
void UNREF__FRCi(const int&);
void fn_802233B0(const int&);               // UNREF
int OSGetLanguage();                          // OSGetLanguage
void fn_80222C20(int* first, int* last, const int& value);          // fill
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
void sym_CTreeFileManager_Close(void* file);
int Write__16CTreeFileManagerFPUiPCUci(void* file, const void* buffer, int size);
void sym_CTreeFileManager_Flush(void* file);
int Seek__16CTreeFileManagerFPUiii(void* file, int offset, int origin);
int Tell__16CTreeFileManagerFPUi(void* file);
int AtEOF__16CTreeFileManagerFPUi(void* file);
int Filelength__16CTreeFileManagerFPUi(void* file);
void AsyncLoad__16CTreeFileManagerFPCcPFPCvUiPv_vPvii(const char* name, ReadCallback callback, void* user, int offset, int length);
void fn_80045D70();
int fn_80045DA0(const char* name);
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

extern "C" {
// Strings of the inline functions in the shared headers. The code that used them is gone, but retail keeps one copy for each source file.
extern const char lbl_80259A5C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80259A88[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80259AA4[] = "Filename not saved in release builds.";
}

// INFERRED: the name and the split. Retail loads these constants late, as in an inline function.
inline void CGameSettings::ResetFirstPart() {
    unknown0 = 1.0f;
    unknown4 = 15;
    unknown8 = 0;
    unknown12 = 0;
    unknown16 = 0;
    unknown20 = 0;
    unknown24 = 0;
    unknown28 = 0;
    unknown32 = 1e28f;
    unknown36 = 1e28f;
    unknown40 = 1e28f;
    unknown44.low = 15.0f;
    unknown44.high = 25.0f;
    unknown52.low = 20.0f;
    unknown52.high = 25.0f;
}

CGameSettings::CGameSettings() {
    ResetFirstPart();
    unknown60 = 0;
    unknown64 = 40.0f;
    unknown68 = 8.94f;
    unknown72 = 1.0f;
    fn_80222C20(values, values + 8, 0);
}

extern "C" {
extern const char lbl_80259AE8[] = "Blocking on an async load for CRC=%x.\n";
// Constants that no function here reads: they belong to a function that the original linker removed.
extern const float lbl_80259B10[] = {1.0f, 15.0f, 25.0f, 20.0f, 25.0f, 1.0f};
}

CGameSettings::~CGameSettings() {}

extern "C" int fn_80044B58(const CGameSettings* self, int index) { return self->values[index]; }

extern "C" {
extern const char lbl_80259B28[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80259B54[] = "OS HALTED in DebugHalt()\n";
}

CHostInfo::CHostInfo() {
    DetermineHostName();
    hostMask = HostBit(host);
    DetermineLanguage();
}

CHostInfo::~CHostInfo() {}

const char* CHostInfo::FileNameForInitialGameLoad() {
    initialGameFile = "Game.txt";
    return initialGameFile.c_str();
}

void CHostInfo::DetermineHostName() {
    host = 3;
    hostName = "GC";
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void CHostInfo::DetermineLanguage() {
    language = 1;
    switch (OSGetLanguage()) {
    case 0: language = 1; break;
    case 1: language = 4; break;
    case 2: language = 3; break;
    case 3: language = 6; break;
    case 4: language = 7; break;
    case 5: language = 1; break;
    }
}

extern "C" int VideoSignal__9CHostInfoCFv() { return 1; }

extern "C" {
// A constant that no function here reads: it belongs to a function that the original linker removed.
extern const float lbl_80259B80 = 0.1f;
extern const char lbl_80259B84[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80259BB0[] = "OS HALTED in DebugHalt()\n";
}

int CTreeFileManager::m_LookOutsideTreeFiles = 1;

CTreeFileManager::CTreeFileManager()
    : open(0), close(0), read(0), write(0), flush(0), seek(0), tell(0), endOfFile(0), fileLength(0), readAsync(0), synchronize(0),
      resolveFile(0), fileExists(0), unknown108(0) {
    m_LookOutsideTreeFiles = 1;
    lbl_802A4A30 = x_GetTime__Fv();
    x_GetIOHandlers(&open, &close, &read, &write, &flush, &seek, &tell, &endOfFile, &fileLength, &readAsync, &synchronize, &resolveFile,
                    &fileExists);
    x_SetIOHandlers(Open__16CTreeFileManagerFPCcPCc, sym_CTreeFileManager_Close, sym_CTreeFileManager_Read, Write__16CTreeFileManagerFPUiPCUci, sym_CTreeFileManager_Flush,
                    Seek__16CTreeFileManagerFPUiii, Tell__16CTreeFileManagerFPUi, AtEOF__16CTreeFileManagerFPUi, Filelength__16CTreeFileManagerFPUi, AsyncLoad__16CTreeFileManagerFPCcPFPCvUiPv_vPvii, fn_80045D70, ResolveFile__16CTreeFileManagerFPPCcPiPi, fn_80045DA0);
    m_LookOutsideTreeFiles = 1;
    lbl_803039FC = this;
}

CTreeFileManager::~CTreeFileManager() {
    while (files.size()) {
        x_printf__FPCce("File [%s] still open on exit.\n", (*files.begin()).name->c_str());
        sym_CTreeFileManager_Close(&*files.begin());
    }
    while (trees.size()) {
        x_printf__FPCce("TreeFile [%s] still mounted on exit.\n", trees.front()->name.c_str());
        delete trees.front();
        trees.erase(trees.begin());
    }
    for (unsigned int i = 0; i < buffers.size(); i++)
        buffers[i].Release();
    lbl_803039FC = 0;
    x_SetIOHandlers(open, close, read, write, flush, seek, tell, endOfFile, fileLength, readAsync, synchronize, resolveFile, fileExists);
}

int CTreeFileManager::UnmountTree(const char* name) {
    for (TreeFiles::iterator it = trees.begin(); it != trees.end(); ++it) {
        if (x_strcmp__FPCcT0(name, (*it)->name.c_str()) == 0) {
            delete *it;
            trees.erase(it);
            unsigned int crc = NameCrc(name);
            for (CLookAheadBuffer* buffer = buffers.begin(); buffer != buffers.end(); ++buffer) {
                if (buffer->crc == crc) {
                    buffer->Release();
                    buffers.erase(buffer);
                    break;
                }
            }
            break;
        }
    }
}

extern "C" {
// CTreeFileManager::Open
void* Open__16CTreeFileManagerFPCcPCc(const char* name, const char* mode) {
    const char* path;
    int length = -1;
    int offset = 0;
    int inTree = ResolveFile2__16CTreeFileManagerFPCcPPcPiPib(name, &path, &length, &offset, 1);
    if (inTree || CTreeFileManager::m_LookOutsideTreeFiles) {
        void* handle = lbl_803039FC->open(path, mode);
        if (handle) {
            int size = length == -1 ? lbl_803039FC->fileLength(handle) : length;
            unsigned int crc = 0xFFFFFFFF;
            if (inTree) {
                int treeLength = -1;
                int treeOffset = 0;
                UNREF__FRCi(ResolveFile2__16CTreeFileManagerFPCcPPcPiPib(name, &path, &treeLength, &treeOffset, 0));
                crc = NameCrc(name);
            }
            lbl_803039FC->files.push_back(CTreeFileHandle(name, size, offset, handle, crc));
            return &*lbl_803039FC->files.last_position();
        }
    }
    return 0;
}

// CTreeFileManager::ResolveFileInternal
int ResolveFileInternal__16CTreeFileManagerFPCcPPcPiPib(const char* name, const char** path, int* length, int* offset, int recurse) {
    *path = name;
    for (TreeFiles::iterator it = lbl_803039FC->trees.begin(); it != lbl_803039FC->trees.end(); ++it) {
        int index = (*it)->FindFileByName(name);
        if (index >= 0) {
            CTreeFile* tree = *it;
            const char* treeName = tree->name.c_str();
            const TreeFileEntry& entry = tree->entries[index];
            int entryLength = entry.length;
            *offset += entry.offset;
            if (*length == -1)
                *length = entryLength;
            if (recurse)
                ResolveFileInternal__16CTreeFileManagerFPCcPPcPiPib(treeName, path, length, offset, 1);
            return 1;
        }
    }
    return 0;
}

int sym_CTreeFileManager_Read(void* handle, void* buffer, int size) {
    CTreeFileHandle* file = static_cast<CTreeFileHandle*>(handle);
    lbl_802A4A38 += size;
    lbl_802A4A3C++;
    int count;
    if (file->position + size >= 0) {
        int rest = file->length - file->position;
        count = size;
        if (size > rest)
            count = rest;
    } else {
        count = 0;
    }
    int done = 0;
    if (file->crc != 0xFFFFFFFF) {
        int found = 0;
        unsigned int bufferCount = lbl_803039FC->buffers.size();
        for (unsigned int i = 0; i < bufferCount; i++) {
            CLookAheadBuffer& ahead = lbl_803039FC->buffers.first[i];
            if (ahead.crc == file->crc) {
                found = 1;
                const char* path;
                int length, offset;
                offset = 0;
                length = -1;
                UNREF__FRCi(Resolve(file->name->c_str(), &path, &length, &offset, 0));
                int position = file->position;
                int copied = ahead.CopyImpression(offset + position, count, buffer);
                if (copied) {
                    file->mustSeek = 1;
                    file->position += copied;
                }
                buffer = static_cast<char*>(buffer) + copied;
                done = copied;
                count -= done;
                if (count == 0)
                    return done;
                lbl_802A4A44++;
                if (count < ahead.size) {
                    UNREF__FRCi(lbl_803039FC->seek(file->handle, file->position + file->offset, 0));
                    lbl_803039FC->read(file->handle, ahead.data, ahead.size);
                    file->mustSeek = 1;
                    ahead.position = offset + file->position;
                    lbl_802A4A3C--;
                    return done + sym_CTreeFileManager_Read(file, buffer, count);
                }
                x_printf__FPCce(lbl_80259C34, lbl_802A4A38, lbl_802A4A3C,
                                lbl_802A4A40, lbl_802A4A44);
                lbl_802A4A40++;
                break;
            }
        }
        if (!found) {
            file->crc = 0xFFFFFFFF;
            file->mustSeek = 1;
        }
    }
    if (file->mustSeek) {
        UNREF__FRCi(lbl_803039FC->seek(file->handle, file->position + file->offset, 0));
        file->mustSeek = 0;
    }
    int got = lbl_803039FC->read(file->handle, buffer, count);
    done += got;
    if (got != size)
        file->endOfFile = 1;
    file->position += got;
    return done;
}

// CTreeFileManager::MountTree
void MountTree__16CTreeFileManagerFPCcbUi(CTreeFileManager* self, const char* name, int unused, unsigned int bufferSize, char* buffer) {
    fn_802233B0(unused);
    x_printf__FPCce("MOUNT: Using Treefile %s.\n", name);
    MountTreeInternal__16CTreeFileManagerFPCcUi(self, name, bufferSize, buffer);
}

// CTreeFileManager::MountTreeInternal
void MountTreeInternal__16CTreeFileManagerFPCcUi(CTreeFileManager* self, const char* name, unsigned int size, char* buffer) {
    if (size) {
        int owns = 0;
        unsigned int crc = NameCrc(name);
        if (!buffer) {
            owns = 1;
            buffer = new char[size];
        }
        if (buffer) {
            void* file = _STDIO_Open(name, "rb");
            lbl_802A6738(file, buffer, size);
            _STDIO_Close(file);
            self->buffers.push_back(CLookAheadBuffer(buffer, size, crc, owns));
        }
    }
    self->trees.insert(self->trees.begin(), new CTreeFile(name));
}

// CTreeFileManager::SetFileExistsBehavior
void SetFileExistsBehavior__16CTreeFileManagerFb(CTreeFileManager*, int lookOutside) {
    CTreeFileManager::m_LookOutsideTreeFiles = lookOutside;
}

// CTreeFileManager::ResolveFile
int ResolveFile__16CTreeFileManagerFPPCcPiPi(const char** name, int* length, int* offset) {
    char clean[512];
    const char* path;
    CleanFileName__16CTreeFileManagerFPCcPc(*name, clean);
    int inTree = ResolveFileInternal__16CTreeFileManagerFPCcPPcPiPib(clean, &path, length, offset, 1);
    if (inTree)
        *name = path;
    return inTree;
}

// CTreeFileManager::ResolveFile2
int ResolveFile2__16CTreeFileManagerFPCcPPcPiPib(const char* name, const char** path, int* length, int* offset, int recurse) {
    return Resolve(name, path, length, offset, recurse);
}

void sym_CTreeFileManager_Close(void* handle) {
    CTreeFileHandle* file = static_cast<CTreeFileHandle*>(handle);
    if (file) {
        for (OpenFiles::iterator it = lbl_803039FC->files.begin(); it != lbl_803039FC->files.end(); ++it) {
            if (&*it == file) {
                lbl_803039FC->close(file->handle);
                lbl_803039FC->files.erase(it);
                break;
            }
        }
    }
}

// CTreeFileManager::Write
int Write__16CTreeFileManagerFPUiPCUci(void* handle, const void* buffer, int size) {
    CTreeFileHandle* file = static_cast<CTreeFileHandle*>(handle);
    if (file->mustSeek) {
        UNREF__FRCi(lbl_803039FC->seek(file->handle, file->position + file->offset, 0));
        file->mustSeek = 0;
    }
    int written = lbl_803039FC->write(file->handle, buffer, size);
    file->endOfFile = 0;
    file->position += written;
    return written;
}

void sym_CTreeFileManager_Flush(void* handle) { lbl_803039FC->flush(static_cast<CTreeFileHandle*>(handle)->handle); }

// CTreeFileManager::Seek
int Seek__16CTreeFileManagerFPUiii(void* handle, int offset, int origin) {
    CTreeFileHandle* file = static_cast<CTreeFileHandle*>(handle);
    const int base = origin == 0 ? 0 : origin == 1 ? file->position : file->length;
    const int position = base + offset;
    int clipped;
    if (position >= 0) {
        clipped = Smaller(position, file->length);
    } else {
        clipped = 0;
    }
    file->position = clipped;
    file->endOfFile = 0;
    file->mustSeek = 1;
    return base + offset < 0;
}

// CTreeFileManager::Tell
int Tell__16CTreeFileManagerFPUi(void* handle) { return static_cast<CTreeFileHandle*>(handle)->position; }

// CTreeFileManager::EndOfFile
int AtEOF__16CTreeFileManagerFPUi(void* handle) { return static_cast<CTreeFileHandle*>(handle)->endOfFile; }

// CTreeFileManager::FileLength
int Filelength__16CTreeFileManagerFPUi(void* handle) { return static_cast<CTreeFileHandle*>(handle)->length; }

// CTreeFileManager::AsyncLoad
void AsyncLoad__16CTreeFileManagerFPCcPFPCvUiPv_vPvii(const char* name, ReadCallback callback, void* user, int fileOffset, int fileLength) {
    char clean[512];
    CleanFileName__16CTreeFileManagerFPCcPc(name, clean);
    const char* path;
    int length, offset;
    offset = fileOffset;
    length = fileLength;
    ResolveFileInternal__16CTreeFileManagerFPCcPPcPiPib(clean, &path, &length, &offset, 1);
    lbl_803039FC->readAsync(path, callback, user, offset, length);
}

// CTreeFileManager::Synchronize, waits for all loads
void fn_80045D70() { lbl_803039FC->synchronize(); }

// CTreeFileManager::FileExists
int fn_80045DA0(const char* name) { return lbl_803039FC->fileExists(name); }

// Lower case, one backslash between folders, no spaces at the end.
void CleanFileName__16CTreeFileManagerFPCcPc(const char* name, char* clean) {
    unsigned int i = 0;
    unsigned int length = x_strlen__FPCc(name);
    char last = 0;
    char* out = clean;
    for (; i < length; i++) {
        char letter = x_tolower__Fi(name[i]);
        if (letter == '/')
            letter = '\\';
        if (letter != '\\' || last != '\\') {
            *out++ = letter;
            last = letter;
        }
    }
    while (out > clean && out[-1] == ' ')
        --out;
    *out = 0;
}
}

// Copies the part of the wanted range that is in memory and returns its size.
unsigned int CLookAheadBuffer::CopyImpression(unsigned int from, unsigned int count, void* buffer) const {
    if (from >= position && from < position + size) {
        unsigned int rest = position + size - from;
        unsigned int copied = count;
        if (copied > rest)
            copied = rest;
        x_memcpy_pointer(buffer, data + from - position, copied);
        return copied;
    }
    return 0;
}

extern "C" {
extern const char lbl_80259C34[] = "Big File! Bytes: %d    Read Calls: %d    Big Files: %d   Buffer Loads: %d\n";
}
