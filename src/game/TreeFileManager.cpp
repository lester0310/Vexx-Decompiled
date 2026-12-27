// Vexx (GJXP51) - CTreeFileManager: files that are packed into tree files, and the files outside of them
// INFERRED: the file name, from the class.
// Range: 0x80044D24 - 0x80045EFC.
#include "game/settings_and_files_types.hpp"

// INFERRED: nothing reads it. Retail has it here, perhaps of a source file that is otherwise gone.
static int lbl_802A4A28[2] __attribute__((aligned(8))) = {0, 0};

#pragma interface
CTreeFileManager* s_Instance;      // the only manager

extern "C" {
extern void (*_STDIO_Close)(void* file);
extern double startTime;
extern int s_BytesRead;
extern int s_ReadCalls;
extern int s_LargeReads;
extern int s_BufferFills;
double startTime = 0.0;                  // the time when the manager was made
int s_BytesRead = 0;                       // bytes that were read
int s_ReadCalls = 0;                       // calls of Read
int s_LargeReads = 0;                       // reads that are larger than the buffer
int s_BufferFills = 0;                       // times that a buffer was filled
extern const char lbl_80259C34[];           // the report of Read; retail has it after all other strings of the file

double x_GetTime__Fv();
int x_printf__FPCce(const char* format, ...);
int x_strcmp__FPCcT0(const char*, const char*);
int x_tolower__Fi(int);
void* x_memcpy_pointer(void*, const void*, int);
void UNREF__FRCi(const int&);
void UNREF_b___FRCb(const int&);               // UNREF
void sym_CTreeFileManager_Close(void* file);
void sym_CTreeFileManager_Flush(void* file);
int Tell__16CTreeFileManagerFPUi(void* file);
int AtEOF__16CTreeFileManagerFPUi(void* file);
int Filelength__16CTreeFileManagerFPUi(void* file);
void Synchronize__16CTreeFileManagerFv();
int FileExists__16CTreeFileManagerFPCc(const char* name);
extern const char lbl_80259B84[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80259BB0[] = "OS HALTED in DebugHalt()\n";
}

int CTreeFileManager::m_LookOutsideTreeFiles = 1;

CTreeFileManager::CTreeFileManager()
    : open(0), close(0), read(0), write(0), flush(0), seek(0), tell(0), endOfFile(0), fileLength(0), readAsync(0), synchronize(0),
      resolveFile(0), fileExists(0), unknown108(0) {
    m_LookOutsideTreeFiles = 1;
    startTime = x_GetTime__Fv();
    x_GetIOHandlers(&open, &close, &read, &write, &flush, &seek, &tell, &endOfFile, &fileLength, &readAsync, &synchronize, &resolveFile,
                    &fileExists);
    x_SetIOHandlers(Open__16CTreeFileManagerFPCcPCc, sym_CTreeFileManager_Close, sym_CTreeFileManager_Read, Write__16CTreeFileManagerFPUiPCUci, sym_CTreeFileManager_Flush,
                    Seek__16CTreeFileManagerFPUiii, Tell__16CTreeFileManagerFPUi, AtEOF__16CTreeFileManagerFPUi, Filelength__16CTreeFileManagerFPUi, AsyncLoad__16CTreeFileManagerFPCcPFPCvUiPv_vPvii, Synchronize__16CTreeFileManagerFv, ResolveFile__16CTreeFileManagerFPPCcPiPi, FileExists__16CTreeFileManagerFPCc);
    m_LookOutsideTreeFiles = 1;
    s_Instance = this;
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
    s_Instance = 0;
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
        void* handle = s_Instance->open(path, mode);
        if (handle) {
            int size = length == -1 ? s_Instance->fileLength(handle) : length;
            unsigned int crc = 0xFFFFFFFF;
            if (inTree) {
                int treeLength = -1;
                int treeOffset = 0;
                UNREF__FRCi(ResolveFile2__16CTreeFileManagerFPCcPPcPiPib(name, &path, &treeLength, &treeOffset, 0));
                crc = NameCrc(name);
            }
            s_Instance->files.push_back(CTreeFileHandle(name, size, offset, handle, crc));
            return &*s_Instance->files.last_position();
        }
    }
    return 0;
}

// CTreeFileManager::ResolveFileInternal
int ResolveFileInternal__16CTreeFileManagerFPCcPPcPiPib(const char* name, const char** path, int* length, int* offset, int recurse) {
    *path = name;
    for (TreeFiles::iterator it = s_Instance->trees.begin(); it != s_Instance->trees.end(); ++it) {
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
    s_BytesRead += size;
    s_ReadCalls++;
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
        unsigned int bufferCount = s_Instance->buffers.size();
        for (unsigned int i = 0; i < bufferCount; i++) {
            CLookAheadBuffer& ahead = s_Instance->buffers.first[i];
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
                s_BufferFills++;
                if (count < ahead.size) {
                    UNREF__FRCi(s_Instance->seek(file->handle, file->position + file->offset, 0));
                    s_Instance->read(file->handle, ahead.data, ahead.size);
                    file->mustSeek = 1;
                    ahead.position = offset + file->position;
                    s_ReadCalls--;
                    return done + sym_CTreeFileManager_Read(file, buffer, count);
                }
                x_printf__FPCce(lbl_80259C34, s_BytesRead, s_ReadCalls,
                                s_LargeReads, s_BufferFills);
                s_LargeReads++;
                break;
            }
        }
        if (!found) {
            file->crc = 0xFFFFFFFF;
            file->mustSeek = 1;
        }
    }
    if (file->mustSeek) {
        UNREF__FRCi(s_Instance->seek(file->handle, file->position + file->offset, 0));
        file->mustSeek = 0;
    }
    int got = s_Instance->read(file->handle, buffer, count);
    done += got;
    if (got != size)
        file->endOfFile = 1;
    file->position += got;
    return done;
}

// CTreeFileManager::MountTree
void MountTree__16CTreeFileManagerFPCcbUi(CTreeFileManager* self, const char* name, int unused, unsigned int bufferSize, char* buffer) {
    UNREF_b___FRCb(unused);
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
            _STDIO_Read(file, buffer, size);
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
        for (OpenFiles::iterator it = s_Instance->files.begin(); it != s_Instance->files.end(); ++it) {
            if (&*it == file) {
                s_Instance->close(file->handle);
                s_Instance->files.erase(it);
                break;
            }
        }
    }
}

// CTreeFileManager::Write
int Write__16CTreeFileManagerFPUiPCUci(void* handle, const void* buffer, int size) {
    CTreeFileHandle* file = static_cast<CTreeFileHandle*>(handle);
    if (file->mustSeek) {
        UNREF__FRCi(s_Instance->seek(file->handle, file->position + file->offset, 0));
        file->mustSeek = 0;
    }
    int written = s_Instance->write(file->handle, buffer, size);
    file->endOfFile = 0;
    file->position += written;
    return written;
}

void sym_CTreeFileManager_Flush(void* handle) { s_Instance->flush(static_cast<CTreeFileHandle*>(handle)->handle); }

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
    s_Instance->readAsync(path, callback, user, offset, length);
}

// CTreeFileManager::Synchronize, waits for all loads
void Synchronize__16CTreeFileManagerFv() { s_Instance->synchronize(); }

// CTreeFileManager::FileExists
int FileExists__16CTreeFileManagerFPCc(const char* name) { return s_Instance->fileExists(name); }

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

// INFERRED: nothing reads it; retail leaves room for it here
int lbl_80303A00;
