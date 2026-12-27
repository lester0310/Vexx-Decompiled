// x_files: console output and file access through replaceable handlers (0x8013A098-0x8013AC50).
// The names of the handlers without a symbol are INFERRED from their use.

#include "game/platform_game_varargs.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_802722A0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802722CC[] = "OS HALTED in DebugHalt()\n";

typedef unsigned int* FileHandle;
typedef void (*ReadCallback)(char* data, int size, void* user);

// A file that was read and whose callback waits for x_Synchronize.
struct PendingRead {
    ReadCallback callback;
    char* data;
    void* user;
    int size;
};

struct Allocator {
    Allocator() {}
};

namespace x_std {
extern void (*x_std_deallocator_function)(void*);
}

// The vector of pending reads. Two classes, because the original calls the constructor and the destructor of the
// local one and expands those of the static one.
class PendingReads {
public:
    Allocator allocator;
    PendingRead* first;
    PendingRead* last;
    PendingRead* capacity;

    PendingReads(const Allocator& a) : allocator(a), first(0), last(0), capacity(0) {}
    void clear() __asm__("clear__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__Fv");
    void push_back(const PendingRead& read) __asm__("push_back__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__FRC10_AsyncRead");
    void pop_back() __asm__("pop_back__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__Fv");
    PendingRead& back() { return last[-1]; }
    bool empty() const { return !(last > first); }
};

class StaticPendingReads : public PendingReads {
public:
    StaticPendingReads() : PendingReads(Allocator()) {}
    ~StaticPendingReads() {
        clear();
        char* memory = reinterpret_cast<char*>(first);
        if (x_std::x_std_deallocator_function)
            x_std::x_std_deallocator_function(memory);
        else
            delete[] memory;
    }
};

class LocalPendingReads {
public:
    Allocator allocator;
    PendingRead* first;
    PendingRead* last;
    PendingRead* capacity;

    LocalPendingReads(const Allocator& a = Allocator()) __asm__("__ct__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__FRCQ25x_std23allocator_10_AsyncRead_");
    ~LocalPendingReads();
    void push_back(const PendingRead& read) __asm__("push_back__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__FRC10_AsyncRead");
    void pop_back() __asm__("pop_back__Q25x_std54vector_10_AsyncRead_Q25x_std23allocator_10_AsyncRead__Fv");
    PendingRead& back() { return last[-1]; }
    bool empty() const { return !(last > first); }
};

extern "C" int vsprintf(char* buffer, const char* format, PlatformVaList arguments);  // x_vsprintf

// Marks a value as not used.
void UNREF(const int&);
void ignore_arena_count(const unsigned int&);
extern "C" void UNREF_PPCc___FRCPPCc(const char** const&);
extern "C" void UNREF__FRCPi(int* const&);

typedef void (*PrintFunc)(const char* text);
typedef void (*PrintAtFunc)(const char* text, int x, int y);
typedef FileHandle (*OpenFunc)(const char* name, const char* mode);
typedef void (*CloseFunc)(FileHandle file);
typedef int (*ReadFunc)(FileHandle file, void* data, int size);
typedef int (*WriteFunc)(FileHandle file, const void* data, int size);
typedef int (*FlushFunc)(FileHandle file);
typedef int (*SeekFunc)(FileHandle file, int offset, int origin);
typedef int (*TellFunc)(FileHandle file);
typedef int (*EofFunc)(FileHandle file);
typedef int (*FileLengthFunc)(FileHandle file);
typedef void (*ReadAsyncFunc)(const char* name, ReadCallback callback, void* user, int offset, int size);
typedef void (*SynchronizeFunc)();
typedef int (*ResolveFileFunc)(const char** name, int* offset, int* size);
typedef int (*FileExistsFunc)(const char* name);

extern "C" {
FileHandle DUMMY_Open__FPCcPCc(const char*, const char*);
int DUMMY_Read__FPUiPUci(FileHandle, void*, int);
int DUMMY_Write__FPUiPCUci(FileHandle, const void*, int);
int DUMMY_Seek__FPUiii(FileHandle, int, int);
int DUMMY_Tell__FPUi(FileHandle);
int DUMMY_FnEOF__FPUi(FileHandle);
void DUMMY_Close__FPUi(FileHandle);
int DUMMY_Flush__FPUi(FileHandle);
void DUMMY_AsyncLoad__FPCcPFPCvUiPv_vPvii(const char* name, ReadCallback callback, void* user, int offset, int size);
}
void DUMMY_Synchronize();
int DUMMY_ResolveFile(const char** name, int* offset, int* size);
int DUMMY_FileExists(const char* name);
void DUMMY_Print(const char*);
void DUMMY_PrintAt(const char*, int, int);
int DUMMY_FileLength(FileHandle file);

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
unsigned int s_Safety1 __attribute__((aligned(8))) = 0x12345678;
unsigned int s_Safety2 = 0x12345678;
PrintFunc _STDIO_Print = DUMMY_Print;
PrintAtFunc _STDIO_PrintAt = DUMMY_PrintAt;
OpenFunc _STDIO_Open = DUMMY_Open__FPCcPCc;
CloseFunc _STDIO_Close = DUMMY_Close__FPUi;
ReadFunc _STDIO_Read = DUMMY_Read__FPUiPUci;
WriteFunc _STDIO_Write = DUMMY_Write__FPUiPCUci;
FlushFunc _STDIO_Flush = DUMMY_Flush__FPUi;
SeekFunc _STDIO_Seek = DUMMY_Seek__FPUiii;
TellFunc _STDIO_Tell = DUMMY_Tell__FPUi;
EofFunc _STDIO_FnEOF = DUMMY_FnEOF__FPUi;
FileLengthFunc _STDIO_FileLength = DUMMY_FileLength;
ReadAsyncFunc _STDIO_AsyncLoad = DUMMY_AsyncLoad__FPCcPFPCvUiPv_vPvii;
SynchronizeFunc _STDIO_Synchronize = DUMMY_Synchronize;
ResolveFileFunc _STDIO_ResolveFile = DUMMY_ResolveFile;
FileExistsFunc _STDIO_FileExists = DUMMY_FileExists;

StaticPendingReads sAsyncReads;
char s_Buf1[512];
char s_SafetyPadding[28];
char s_Buf2[512];

extern "C" {
// Formats into a shared buffer.
char* fs__FPCce(const char* format, ...) {
    PlatformVaList arguments;
    platform_va_start(arguments, format);
    vsprintf(s_Buf2, format, arguments);
    platform_va_end(arguments);
    return s_Buf2;
}
}

int x_printf(const char* format, ...) {
    PlatformVaList arguments;
    platform_va_start(arguments, format);
    int count = vsprintf(s_Buf1, format, arguments);
    platform_va_end(arguments);
    _STDIO_Print(s_Buf1);
    return count;
}

extern "C" {
// Name INFERRED (not recovered): describes what the code does.
int x_printfxy__FiiPCce(int x, int y, const char* format, ...) {
    PlatformVaList arguments;
    platform_va_start(arguments, format);
    int count = vsprintf(s_Buf1, format, arguments);
    platform_va_end(arguments);
    _STDIO_PrintAt(s_Buf1, x, y);
    return count;
}
}

int x_fprintf(FileHandle file, const char* format, ...) {
    PlatformVaList arguments;
    platform_va_start(arguments, format);
    int count = vsprintf(s_Buf1, format, arguments);
    platform_va_end(arguments);
    return _STDIO_Write(file, s_Buf1, count);
}

extern "C" {
// Without asynchronous files: reads now, and calls back at the next synchronization.
void DUMMY_AsyncLoad__FPCcPFPCvUiPv_vPvii(const char* name, ReadCallback callback, void* user, int offset, int size) {
    FileHandle file = _STDIO_Open(name, "rb");
    if (!file) {
        callback(0, 0, user);
        return;
    }
    UNREF(_STDIO_Seek(file, 0, 2));
    int length = _STDIO_Tell(file);
    if (!length) {
        callback(0, 0, user);
        _STDIO_Close(file);
        return;
    }
    UNREF(_STDIO_Seek(file, offset, 0));
    int count;
    if (size < 0)
        count = length - offset;
    else
        count = size;
    char* data = new char[count];
    PendingRead read;
    read.callback = callback;
    read.data = data;
    read.user = user;
    read.size = count;
    ignore_arena_count(_STDIO_Read(file, read.data, count) / count);
    sAsyncReads.push_back(read);
    _STDIO_Close(file);
}
}

void DUMMY_Synchronize() {
    LocalPendingReads pending;
    while (!sAsyncReads.empty()) {
        pending.push_back(sAsyncReads.back());
        sAsyncReads.pop_back();
    }
    while (!pending.empty()) {
        PendingRead read = pending.back();
        pending.pop_back();
        read.callback(read.data, read.size, read.user);
        delete[] read.data;
    }
}

extern "C" {
void x_SetIOHandlers(OpenFunc open, CloseFunc close, ReadFunc read, WriteFunc write, FlushFunc flush, SeekFunc seek, TellFunc tell, EofFunc eof,
                     FileLengthFunc fileLength, ReadAsyncFunc readAsync, SynchronizeFunc synchronize, ResolveFileFunc resolveFile,
                     FileExistsFunc fileExists) {
    _STDIO_Open = open;
    _STDIO_Close = close;
    _STDIO_Read = read;
    _STDIO_Write = write;
    _STDIO_Flush = flush;
    _STDIO_Seek = seek;
    _STDIO_Tell = tell;
    _STDIO_FnEOF = eof;
    _STDIO_FileLength = fileLength;
    _STDIO_AsyncLoad = readAsync;
    _STDIO_Synchronize = synchronize;
    _STDIO_ResolveFile = resolveFile;
    _STDIO_FileExists = fileExists;
    if (!_STDIO_Open)
        _STDIO_Open = DUMMY_Open__FPCcPCc;
    if (!_STDIO_Close)
        _STDIO_Close = DUMMY_Close__FPUi;
    if (!_STDIO_Read)
        _STDIO_Read = DUMMY_Read__FPUiPUci;
    if (!_STDIO_Write)
        _STDIO_Write = DUMMY_Write__FPUiPCUci;
    if (!_STDIO_Flush)
        _STDIO_Flush = DUMMY_Flush__FPUi;
    if (!_STDIO_Seek)
        _STDIO_Seek = DUMMY_Seek__FPUiii;
    if (!_STDIO_Tell)
        _STDIO_Tell = DUMMY_Tell__FPUi;
    if (!_STDIO_FnEOF)
        _STDIO_FnEOF = DUMMY_FnEOF__FPUi;
    if (!_STDIO_FileLength)
        _STDIO_FileLength = DUMMY_FileLength;
    if (!_STDIO_AsyncLoad)
        _STDIO_AsyncLoad = DUMMY_AsyncLoad__FPCcPFPCvUiPv_vPvii;
    if (!_STDIO_Synchronize)
        _STDIO_Synchronize = DUMMY_Synchronize;
    if (!_STDIO_ResolveFile)
        _STDIO_ResolveFile = DUMMY_ResolveFile;
    if (!_STDIO_FileExists)
        _STDIO_FileExists = DUMMY_FileExists;
}

// The functions from here to the end are inline functions that retail emits between the static initializer and its two
// stubs. The pragmas make this file their home, so they are normal globals.
#pragma implementation
#pragma interface
inline void x_InitSTDIO() {
    s_Safety1 = 0x12345678;
    s_Safety2 = 0x12345678;
    for (unsigned int i = 0; i < sizeof(s_SafetyPadding); i++)
        s_SafetyPadding[i] = i;
}
}

void x_SetPrintHandlers(PrintFunc print, PrintAtFunc printAt);

extern "C" inline void x_KillSTDIO() {
    x_SetIOHandlers(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    x_SetPrintHandlers(0, 0);
}

inline int DUMMY_ResolveFile(const char** name, int* offset, int* size) {
    UNREF_PPCc___FRCPPCc(name);
    UNREF__FRCPi(offset);
    UNREF__FRCPi(size);
    return 0;
}

inline int DUMMY_FileExists(const char* name) {
    const char* resolved = name;
    int offset = -1;
    int size = 0;
    if (_STDIO_ResolveFile(&resolved, &offset, &size))
        return 1;
    FileHandle file = _STDIO_Open(name, "rb");
    if (file)
        _STDIO_Close(file);
    return file != 0 ? 1 : 0;
}

extern "C" {
inline FileHandle DUMMY_Open__FPCcPCc(const char*, const char*) { return 0; }
inline int DUMMY_Read__FPUiPUci(FileHandle, void*, int) { return 0; }
inline int DUMMY_Write__FPUiPCUci(FileHandle, const void*, int) { return 0; }
inline int DUMMY_Seek__FPUiii(FileHandle, int, int) { return 0; }
inline int DUMMY_Tell__FPUi(FileHandle) { return 0; }
inline int DUMMY_FnEOF__FPUi(FileHandle) { return 0; }
}
inline void DUMMY_Print(const char*) {}
inline void DUMMY_PrintAt(const char*, int, int) {}
extern "C" {
inline void DUMMY_Close__FPUi(FileHandle) {}
inline int DUMMY_Flush__FPUi(FileHandle) { return 0; }
}

inline int DUMMY_FileLength(FileHandle file) {
    int position = _STDIO_Tell(file);
    _STDIO_Seek(file, 0, 2);
    int length = _STDIO_Tell(file);
    _STDIO_Seek(file, position, 0);
    return length;
}

extern "C" inline void x_GetIOHandlers(OpenFunc* open, CloseFunc* close, ReadFunc* read, WriteFunc* write, FlushFunc* flush, SeekFunc* seek, TellFunc* tell, EofFunc* eof,
                                FileLengthFunc* fileLength, ReadAsyncFunc* readAsync, SynchronizeFunc* synchronize, ResolveFileFunc* resolveFile,
                                FileExistsFunc* fileExists) {
    *open = _STDIO_Open;
    *close = _STDIO_Close;
    *read = _STDIO_Read;
    *write = _STDIO_Write;
    *flush = _STDIO_Flush;
    *seek = _STDIO_Seek;
    *tell = _STDIO_Tell;
    *eof = _STDIO_FnEOF;
    *fileLength = _STDIO_FileLength;
    *readAsync = _STDIO_AsyncLoad;
    *synchronize = _STDIO_Synchronize;
    *resolveFile = _STDIO_ResolveFile;
    *fileExists = _STDIO_FileExists;
}

inline void x_SetPrintHandlers(PrintFunc print, PrintAtFunc printAt) {
    _STDIO_Print = print;
    _STDIO_PrintAt = printAt;
    if (!print)
        _STDIO_Print = DUMMY_Print;
    if (!printAt)
        _STDIO_PrintAt = DUMMY_PrintAt;
}

// INFERRED: nothing reads it; retail leaves room for it here
int lbl_8030B31C[5];
