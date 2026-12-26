#ifndef GAME_GC_DVD_HPP
#define GAME_GC_DVD_HPP

#include "game/actor_list.hpp"
#include "game/x_string_lifecycle.hpp"

typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned char byte;
typedef int xbool;
typedef int err;

#define ERR_SUCCESS 0

typedef void (*GC_DVD_MsgFunc)(s32 Message);
typedef void (*QSyncReadCallback)(s32 status);
typedef void (*AsyncLoadCallback)(const void *pData, u32 length, void *pUserData);

enum eGC_DVD_Messages
{
    GC_DVD_MSG_NONE         = 0,
    GC_DVD_MSG_BUSY         = 1,
    GC_DVD_MSG_WAITING      = 2,
    GC_DVD_MSG_READY        = 3,
    GC_DVD_MSG_FATALERROR   = 4,
    GC_DVD_MSG_NODISK       = 5,
    GC_DVD_MSG_COVEROPEN    = 6,
    GC_DVD_MSG_WRONGDISK    = 7,
    GC_DVD_MSG_RETRYERROR   = 8,
    GC_DVD_MSG_PAUSING      = 9,
    GC_DVD_MSG_IGNORED      = 10,
    GC_DVD_MSG_CANCELED     = 11,
    GC_DVD_MSG_COUNT        = 12
};

struct DVDCommandBlock;
typedef void (*DVDCBCallback)(s32 result, DVDCommandBlock *block);

struct DVDCommandBlock
{
    DVDCommandBlock *next;
    DVDCommandBlock *prev;
    u32 command;
    s32 state;
    u32 offset;
    u32 length;
    void *addr;
    u32 currTransferSize;
    u32 transferredSize;
    void *id;
    DVDCBCallback callback;
    void *userData;
};

struct DVDFileInfo;
typedef void (*DVDCallback)(s32 result, DVDFileInfo *fileInfo);

struct DVDFileInfo
{
    DVDCommandBlock cb;
    u32 startAddr;
    u32 length;
    DVDCallback callback;
};

template <class T> inline void DVDDelete(T *p) { if (p) delete p; }

namespace x_std {
template <class T>
class owner_ptr {
public:
    mutable T *ptr;
    owner_ptr() : ptr(0) {}
    owner_ptr(T *p) : ptr(p) {}
    owner_ptr(const owner_ptr &other) : ptr(other.release()) {}
    ~owner_ptr() { DVDDelete(ptr); }
    T *release() const { T *value = ptr; ptr = 0; return value; }
    owner_ptr &operator=(const owner_ptr &other) {
        T *value = other.release();
        if (ptr != value) DVDDelete(ptr);
        ptr = value;
        return *this;
    }
    T *get() const { return ptr; }
    T *operator->() const { return ptr; }
    operator T*() const { return ptr; }
};
}

extern "C" xbool DVDClose(DVDFileInfo *pFileInfo);
extern "C" void fn_8000B318(void *pDest, u32 fileOffset, u32 bytesToRead, DVDFileInfo *pFileInfo);

// Concrete GameCube buffered file descriptor (72 bytes / 0x48)
struct CBufferedFile
{
    u32         m_Filepos;   // 0x00
    u32         m_Filesize;  // 0x04
    DVDFileInfo m_FileInfo;  // 0x08 - 0x43 (size 0x3C = 60 bytes)
    u32         m_bEOF;      // 0x44 (size 4 bytes)

    CBufferedFile(const DVDFileInfo &info, u32 length)
        : m_Filepos(0), m_Filesize(length), m_FileInfo(info) {}
    ~CBufferedFile() { DVDClose(&m_FileInfo); }

    // Clamp the request to the file end, flag EOF on a short read, then
    // read through ReadProxy. GAMECUBE_Read is a thin wrapper around this.
    s32 Read(void *pDest, s32 bytesToRead)
    {
        s32 pos = m_Filepos;
        s32 size = m_Filesize;
        if (size > bytesToRead + pos)
            size = bytesToRead + pos;
        s32 actualBytes = size - pos;
        m_bEOF = (actualBytes != bytesToRead) ? 1 : 0;
        if (actualBytes <= 0)
            return 0;
        fn_8000B318(pDest, pos, actualBytes, &m_FileInfo);
        m_Filepos += actualBytes;
        return actualBytes;
    }
};

namespace x_std {
class string {
public:
    char *m_data;
    static char *m_EmptyData;
    string() : m_data(m_EmptyData) {}
    string(const char *s);
    string(const string &other);
    ~string() {
        if (m_data != m_EmptyData) {
            Delete();
        }
    }
    string &operator=(const string &other);
    void x_to_upper();
    void Delete();
    u32 size() const { return *(u32 *)(m_data - 8); }
    char &operator[](u32 i) { return m_data[i]; }
    const char &operator[](u32 i) const { return m_data[i]; }
    const char *c_str() const { return m_data; }
};
string operator+(const char *lhs, const string &rhs);
}

// Asynchronous file streaming request (20 bytes / 0x14)
struct CAsyncRequest
{
    x_std::string     m_Filename;     // 0x00
    AsyncLoadCallback m_Callback;     // 0x04
    void*             m_UserData;     // 0x08
    s32               m_Offset;       // 0x0C
    s32               m_Bytes;        // 0x10

    CAsyncRequest() {}
    CAsyncRequest(const x_std::string &fn, AsyncLoadCallback cb, void *ud, s32 off, s32 bytes)
        : m_Filename(fn), m_Callback(cb), m_UserData(ud), m_Offset(off), m_Bytes(bytes) {}
};

// DVD-specific list ABI declarations. The existing actor specialization is
// independent. Each iterator is the single node pointer returned via hidden r3.
namespace x_std {
template <> class list<owner_ptr<CBufferedFile>, allocator<owner_ptr<CBufferedFile> > > : public CGameClassAllocator {
    struct link { link *next; link *previous; };
public:
    struct iterator { void *position; };
    list(const allocator<owner_ptr<CBufferedFile> > &) __asm__("__ct__Q25x_std100list_Q25x_std26owner_ptr_13CBufferedFile__Q25x_std47allocator_Q25x_std26owner_ptr_13CBufferedFile___FRCQ25x_std47allocator_Q25x_std26owner_ptr_13CBufferedFile__");
    ~list();
    void push_back(const owner_ptr<CBufferedFile> &) __asm__("push_back__Q25x_std100list_Q25x_std26owner_ptr_13CBufferedFile__Q25x_std47allocator_Q25x_std26owner_ptr_13CBufferedFile___FRCQ25x_std26owner_ptr_13CBufferedFile_");
    iterator rbegin() __asm__("rbegin__Q25x_std100list_Q25x_std26owner_ptr_13CBufferedFile__Q25x_std47allocator_Q25x_std26owner_ptr_13CBufferedFile___Fv");
    iterator begin() __asm__("begin__Q25x_std100list_Q25x_std26owner_ptr_13CBufferedFile__Q25x_std47allocator_Q25x_std26owner_ptr_13CBufferedFile___Fv");
    iterator end() const __asm__("end__Q25x_std100list_Q25x_std26owner_ptr_13CBufferedFile__Q25x_std47allocator_Q25x_std26owner_ptr_13CBufferedFile___Fv");
    iterator erase(iterator) __asm__("erase__Q25x_std100list_Q25x_std26owner_ptr_13CBufferedFile__Q25x_std47allocator_Q25x_std26owner_ptr_13CBufferedFile___FQ35x_std100list_Q25x_std26owner_ptr_13CBufferedFile__Q25x_std47allocator_Q25x_std26owner_ptr_13CBufferedFile___8iterator");
private:
    allocator<owner_ptr<CBufferedFile> > allocator_0;
    struct root_storage { allocator<owner_ptr<CBufferedFile> > allocator_4; link links; } root;
    unsigned int count;
};
template <> class list<CAsyncRequest, allocator<CAsyncRequest> > : public CGameClassAllocator {
    struct link { link *next; link *previous; };
public:
    struct iterator { void *position; };
    list(const allocator<CAsyncRequest> &) __asm__("__ct__Q25x_std58list_13CAsyncRequest_Q25x_std26allocator_13CAsyncRequest__FRCQ25x_std26allocator_13CAsyncRequest_");
    ~list();
    void push_back(const CAsyncRequest &) __asm__("push_back__Q25x_std58list_13CAsyncRequest_Q25x_std26allocator_13CAsyncRequest__FRC13CAsyncRequest");
    iterator begin() __asm__("begin__Q25x_std58list_13CAsyncRequest_Q25x_std26allocator_13CAsyncRequest__Fv");
    iterator end() const __asm__("end__Q25x_std58list_13CAsyncRequest_Q25x_std26allocator_13CAsyncRequest__Fv");
    iterator erase(iterator) __asm__("erase__Q25x_std58list_13CAsyncRequest_Q25x_std26allocator_13CAsyncRequest__FQ35x_std58list_13CAsyncRequest_Q25x_std26allocator_13CAsyncRequest__8iterator");
    bool empty() const __asm__("fn_8022108C");
private:
    allocator<CAsyncRequest> allocator_0;
    struct root_storage { allocator<CAsyncRequest> allocator_4; link links; } root;
    unsigned int count;
};
}

typedef x_std::list<x_std::owner_ptr<CBufferedFile>, x_std::allocator<x_std::owner_ptr<CBufferedFile> > > DVDFileList;
typedef x_std::list<CAsyncRequest, x_std::allocator<CAsyncRequest> > DVDRequestList;
extern "C" void DVDDeleteFileList(DVDFileList *, int) __asm__("__dt__Q25x_std100list_Q25x_std26owner_ptr_13CBufferedFile__Q25x_std47allocator_Q25x_std26owner_ptr_13CBufferedFile___Fv");
extern "C" void DVDDeleteRequestList(DVDRequestList *, int) __asm__("__dt__Q25x_std58list_13CAsyncRequest_Q25x_std26allocator_13CAsyncRequest__Fv");
// ProDG deleting-destructor entry points include the observed flag argument.
template <> inline void DVDDelete(DVDFileList *p) { if (p) DVDDeleteFileList(p, 3); }
template <> inline void DVDDelete(DVDRequestList *p) { if (p) DVDDeleteRequestList(p, 3); }

extern "C" {
// 0x8000B318 (size 0x220): Synchronous/asynchronous raw block reader with 32B bounce buffer
void fn_8000B318(void *pDest, u32 fileOffset, u32 bytesToRead, DVDFileInfo *pFileInfo);

// 0x8000B538 (size 0x0F8): Path normalization to uppercase and forward-slash root
x_std::string ProcessFilename(const char *pFilename);

// 0x8000B630 (size 0x1EC): File open handler
CBufferedFile *GAMECUBE_Open(const char *pFilename, const char *pMode);

// 0x8000B81C (size 0x114): Async file read request queueing
void GAMECUBE_AsyncLoad(const char *pFilename, AsyncLoadCallback pCallback, void *pUserData, int offset, int size);

// 0x8000B930 (size 0x1D8): Async poll and synchronous wait pump
void GAMECUBE_Synchronize(void);

// 0x8000BB08 (size 0x110): Internal worker initiating asynchronous read for request
s32 InitAsyncLoad(CAsyncRequest *pReq);

void DVD_InitModule(GC_DVD_MsgFunc pMsgFunc);

// 0x8000BD84 (size 0x07C): start-up code of the file, constructs and destroys the list of requests
void __sinit_GC_DVD_cpp(int param1, int param2);

// 0x8000BE00 (size 0x108): Drive state error check and prompt messaging
void GC_CheckDriveStatus(s32 status);

// 0x8000BF08 (size 0x0AC): File close handler
void GAMECUBE_Close(CBufferedFile *pFile);

// 0x8000BFB4 (size 0x090): File read handler
s32 GAMECUBE_Read(CBufferedFile *pFile, void *pDest, s32 bytesToRead);

// 0x8000C044 (size 0x008): Stubbed file write handler (returns 0)
s32 GAMECUBE_Write(CBufferedFile *pFile, const void *pSrc, u32 bytes);

// 0x8000C04C (size 0x008): Stubbed file flush handler (returns 0)
s32 GAMECUBE_Flush(CBufferedFile *pFile);

// 0x8000C054 (size 0x04C): File seek handler
s32 GAMECUBE_Seek(CBufferedFile *pFile, s32 offset, s32 origin);

// 0x8000C0A0 (size 0x008): File tell handler
s32 GAMECUBE_Tell(CBufferedFile *pFile);

// 0x8000C0A8 (size 0x008): File EOF check handler
xbool GAMECUBE_EOF(CBufferedFile *pFile);

// 0x8000C0B0 (size 0x008): File length handler
u32 GAMECUBE_FileLength(CBufferedFile *pFile);

// 0x8000C0B8 (size 0x03C): Internal DVD interrupt completion callback
void GCDVD_AsyncCallback(s32 result, DVDFileInfo *pFileInfo);

// 0x8000C0F4 (size 0x02C): High-level cleanup wrapper (mode 1)
void _GLOBAL__I_GC_DVD_cpp(void);

// 0x8000C120 (size 0x02C): High-level cleanup wrapper (mode 0)
void _GLOBAL__D_GC_DVD_cpp(void);
}

#endif // GAME_GC_DVD_HPP
