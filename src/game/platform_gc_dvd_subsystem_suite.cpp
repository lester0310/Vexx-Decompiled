// Vexx (GJXP51) - Span 10: platform_gc_dvd_subsystem_suite
// 0x8000B318 - 0x8000C14C

#include "game/GC_DVD.hpp"
#include "game/raw_fields.hpp"
#include "game/x_memory.hpp"
#include "game/x_string.hpp"

#ifndef TARGET_GC
#include <cstdio>
#include <cstring>
#include <cstdint>
#else
typedef unsigned int uintptr_t;
#endif

extern "C" {
void  GC_CheckForReset(void);
void  CheckDVDResult__FRCi(const s32 &);
s32   DVDGetDriveStatus(void);
void  DVDInit(void) __asm__("DVDInit");
xbool DVDClose(DVDFileInfo *pFileInfo);
s32   DVDReadAsyncPrio(DVDFileInfo *pFileInfo, void *addr, s32 length, s32 offset, DVDCallback callback, s32 prio);
xbool DVDOpen(const char *fileName, DVDFileInfo *fileInfo);
u32   DVDGetLength(DVDFileInfo *fileInfo);
int   x_printf(const char *format, ...);
void  x_SetIOHandlers(void *openFn, void *closeFn, void *readFn, void *writeFn,
                      void *flushFn, void *seekFn, void *tellFn, void *eofFn,
                      void *lenFn, void *asyncLoadFn, void *syncFn,
                      void *p12, void *p13);
}


// Global state lives in the retail .data/.bss splits; this unit only
// references it, under the retail labels.
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
QSyncReadCallback s_SyncReadCallback __asm__("s_SyncReadCallback") __attribute__((aligned(8))) = (QSyncReadCallback)GC_CheckDriveStatus;
s32 s_bAsyncComplete __asm__("s_bAsyncComplete") = 0;
s32 s_bAsyncBusy __asm__("s_bAsyncBusy") = 0;
u32 s_AsyncLength __asm__("s_AsyncLength") = 0;
void *s_pAsyncBuffer __asm__("s_pAsyncBuffer") = 0;
void *s_pAsyncAlignedBuf __asm__("s_pAsyncAlignedBuf") = 0;
CAsyncRequest *s_pActiveRequest __asm__("s_pActiveRequest") = 0;

// 64 KB bounce buffer, used from its first multiple of 32. INFERRED: its size; the last 4 bytes may be another variable.
u8 s_ReadProxyBuffer[0x10000 + 68];

// Tracked active file and async request collections
x_std::list<x_std::owner_ptr<CBufferedFile>, x_std::allocator<x_std::owner_ptr<CBufferedFile> > >* s_pFileList __asm__("s_pFileList");
x_std::list<CAsyncRequest, x_std::allocator<CAsyncRequest> >* s_pAsyncRequestList __asm__("s_pAsyncRequestList");
DVDFileInfo s_AsyncFileInfo __asm__("s_AsyncFileInfo");

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80258448[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80258474[] = "OS HALTED in DebugHalt()\n";

// The messages of GC_CheckDriveStatus. In retail they stand before the constants of the functions above it.
extern const char lbl_80258490[] = "FATAL ERROR\n";
extern const char lbl_802584A0[] = "An error has occurred. Turn the power off and refer to the\n";
extern const char lbl_802584DC[] = "Nintendo GameCube TM Instruction Booklet for further instructions.\n";
extern const char lbl_80258520[] = "NO DISC\n";
extern const char lbl_8025852C[] = "Please insert the correct Game Disc.\n";
extern const char lbl_80258554[] = "DISC COVER OPEN\n";
extern const char lbl_80258568[] = "Please close the Disc Cover.\n";
extern const char lbl_80258588[] = "WRONG DISC\n";
extern const char lbl_80258594[] = "RETRY ERROR\n";
extern const char lbl_802585A4[] = "The Game Disc could not be read. Please read the\n";
extern const char lbl_802585D8[] = "Nintendo GameCube TM Instruction Booklet for more information.\n";
}

// A node of an x_std::list: two links, then the value
struct ListLinks
{
    void *next;
    void *previous;
};
static inline void *ValueOf(void *node) { return static_cast<ListLinks *>(node) + 1; }

static inline void WaitForDrive()
{
    while (DVDGetDriveStatus() != 0)
    {
        s32 status;
        do
        {
            GC_CheckForReset();
            status = DVDGetDriveStatus();
            if ((u32)status > 3)
                s_SyncReadCallback(status);
        } while ((u32)status > 3);
    }
}

extern "C" {

// 0x8000B318 (size 0x220): Synchronous block reader with 32B cache alignment & bounce buffer
void fn_8000B318(void *pDest, u32 fileOffset, u32 bytesToRead, DVDFileInfo *pFileInfo)
{
    if (((uintptr_t)pDest & 0x1F) == 0 && (fileOffset & 0x03) == 0 && (bytesToRead & 0x1F) == 0)
    {
        CheckDVDResult__FRCi(DVDReadAsyncPrio(pFileInfo, pDest, bytesToRead, fileOffset, 0, 2));
        WaitForDrive();
        return;
    }

    if (bytesToRead <= 0x10000)
    {
        u32 pad = (fileOffset & 0x03) + 0x1F;
        CheckDVDResult__FRCi(DVDReadAsyncPrio(pFileInfo, (void *)((uintptr_t)(s_ReadProxyBuffer + 0x1F) & ~0x1F), (bytesToRead + pad) & ~0x1F, fileOffset & ~0x03, 0, 2));
        WaitForDrive();
        x_memcpy_pointer(pDest, (void *)(((uintptr_t)(s_ReadProxyBuffer + 0x1F) & ~0x1F) | (fileOffset & 0x03)), bytesToRead);
        return;
    }

    u8 *dst = (u8 *)pDest;
    u32 pos = fileOffset;
    u32 remaining = bytesToRead;
    while ((s32)remaining > 0)
    {
        u8 *bounce = (u8 *)((uintptr_t)(s_ReadProxyBuffer + 0x1F) & ~0x1F);
        u32 lead = pos & 0x03;
        u32 n = remaining;
        u32 readOffset = pos - lead;
        if (n > 0x10000)
            n = 0x10000;
        u32 chunk = n + ((n + lead + 0x1F) & 0x1F);
        if (chunk > remaining)
            chunk = remaining;
        CheckDVDResult__FRCi(DVDReadAsyncPrio(pFileInfo, bounce, (chunk + lead + 0x1F) & ~0x1F, readOffset, 0, 2));
        WaitForDrive();
        x_memcpy_pointer(dst, (void *)(((uintptr_t)(s_ReadProxyBuffer + 0x1F) & ~0x1F) | lead), chunk);
        remaining -= chunk;
        pos += chunk;
        dst += chunk;
    }
}

// 0x8000B538 (size 0x0F8): Path normalization to uppercase and forward-slash root
x_std::string ProcessFilename(const char *pFilename)
{
    x_std::string s(pFilename);
    s.x_to_upper();
    for (u32 i = 0; i < s.size(); ++i)
    {
        if (s[i] == '\\')
        {
            s[i] = '/';
        }
    }
    if (s[0] != '/')
    {
        s = "/" + s;
    }
    return s;
}

// 0x8000B630 (size 0x1EC): File open handler
CBufferedFile *GAMECUBE_Open(const char *pFilename, const char *pMode)
{
    xbool bRead = 0;
    const char *m = pMode;
    xbool bWrite = 0;
    for (; *m != '\0'; ++m)
    {
        int c = x_toupper(*m);
        xbool read = (c == 'R');
        xbool write = (c == 'W' || c == 'A');
        bRead = bRead || read;
        bWrite = bWrite || write;
    }

    x_std::string filename = ProcessFilename(pFilename);
    DVDFileInfo fileInfo;
    if (!DVDOpen(filename.c_str(), &fileInfo))
    {
        return 0;
    }

    register u32 fileSize = fileInfo.length;
    x_std::owner_ptr<CBufferedFile> file(new CBufferedFile(fileInfo, fileSize));
    file->m_bEOF = 0;
    s_pFileList->push_back(file);
    return *static_cast<CBufferedFile **>(ValueOf(s_pFileList->rbegin().position));
}

// 0x8000B81C (size 0x114): Async file read request queueing
void GAMECUBE_AsyncLoad(const char *pFilename, AsyncLoadCallback pCallback, void *pUserData, int offset, int size)
{
    x_std::string filename = ProcessFilename(pFilename);
    {
        x_std::list<CAsyncRequest, x_std::allocator<CAsyncRequest> > *pList = s_pAsyncRequestList;
        CAsyncRequest req(filename, pCallback, pUserData, offset, size);
        pList->push_back(req);
    }

    if (!s_bAsyncBusy)
    {
        if (InitAsyncLoad(static_cast<CAsyncRequest *>(ValueOf(s_pAsyncRequestList->begin().position))) != 1)
        {
            s_pAsyncRequestList->erase(s_pAsyncRequestList->begin());
        }
    }
}

// 0x8000B930 (size 0x1D8): Async poll and synchronous wait pump
void GAMECUBE_Synchronize(void)
{
    s32 status;
    do
    {
        GC_CheckForReset();
        status = DVDGetDriveStatus();
        if ((u32)status > 3)
            s_SyncReadCallback(status);
    } while ((u32)status > 3);

    if (s_bAsyncComplete)
    {
        s_pActiveRequest->m_Callback(s_pAsyncAlignedBuf, s_AsyncLength, s_pActiveRequest->m_UserData);

        if (s_pAsyncBuffer)
        {
            __builtin_vec_delete(s_pAsyncBuffer);
        }
        s_pAsyncBuffer = 0;

        DVDClose(&s_AsyncFileInfo);
        s_bAsyncBusy = 0;
        s_bAsyncComplete = 0;

        for (x_std::list<CAsyncRequest, x_std::allocator<CAsyncRequest> >::iterator it = s_pAsyncRequestList->begin();
             it.position != s_pAsyncRequestList->end().position;
             it.position = *(void **)it.position)
        {
            if (static_cast<CAsyncRequest *>(ValueOf(it.position)) == s_pActiveRequest)
            {
                s_pAsyncRequestList->erase(it);
                s_pActiveRequest = 0;
                break;
            }
        }
    }

    if (!s_bAsyncBusy)
    {
        if (!s_pAsyncRequestList->empty())
        {
            while (!s_pAsyncRequestList->empty())
            {
                if (InitAsyncLoad(static_cast<CAsyncRequest *>(ValueOf(s_pAsyncRequestList->begin().position))) == 1)
                    return;
                s_pAsyncRequestList->erase(s_pAsyncRequestList->begin());
            }
        }
    }
}

// 0x8000BB08 (size 0x110): Internal worker initiating asynchronous read for request
s32 InitAsyncLoad(CAsyncRequest *pReq)
{
    s32 opened = DVDOpen((const char *)pReq->m_Filename.c_str(), &s_AsyncFileInfo);
    if (!opened || s_AsyncFileInfo.length == 0)
    {
        pReq->m_Callback(0, 0, pReq->m_UserData);
        if (opened == 1)
        {
            DVDClose(&s_AsyncFileInfo);
        }
        return 0;
    }

    s_bAsyncBusy = 1;
    if (pReq->m_Bytes < 0)
    {
        pReq->m_Bytes = s_AsyncFileInfo.length - pReq->m_Offset;
    }

    void **pAsyncBuffer = &s_pAsyncBuffer;
    s_AsyncLength = pReq->m_Bytes;
    void *buf = __nwa__FUi(s_AsyncLength + 68);
    register u32 offset = pReq->m_Offset;
    uintptr_t alignedAddress = (uintptr_t)buf + 0x1F;
    u32 readLength = s_AsyncLength;
    CAsyncRequest **pActiveRequest = &s_pActiveRequest;
    u32 readOffset = offset & ~3;
    *pAsyncBuffer = buf;
    u32 lead = offset & 3;
    lead += 0x1F;
    readLength += lead;
    *pActiveRequest = pReq;
    alignedAddress &= ~0x1F;
    readLength &= ~0x1F;

    s32 readRes = DVDReadAsyncPrio(&s_AsyncFileInfo, (void *)alignedAddress, readLength, readOffset, GCDVD_AsyncCallback, 2);
    CheckDVDResult__FRCi(readRes);
    return 1;
}

void DVD_InitModule(GC_DVD_MsgFunc pMsgFunc)
{
    DVDInit();
    s_SyncReadCallback = pMsgFunc;
    if (!s_SyncReadCallback)
    {
        s_SyncReadCallback = GC_CheckDriveStatus;
    }

    // Allocate internal tracking lists
    typedef x_std::list<x_std::owner_ptr<CBufferedFile>, x_std::allocator<x_std::owner_ptr<CBufferedFile> > > FileList;
    typedef x_std::list<CAsyncRequest, x_std::allocator<CAsyncRequest> > RequestList;
    register FileList **pFileList;
    {
        x_std::owner_ptr<FileList> incoming(new FileList(x_std::allocator<x_std::owner_ptr<CBufferedFile> >()));
        FileList *replacement = incoming.release();
        pFileList = &s_pFileList;
        if (s_pFileList != replacement && s_pFileList)
            DVDDelete(s_pFileList);
        *pFileList = replacement;
    }
    {
        x_std::owner_ptr<RequestList> incoming(new RequestList(x_std::allocator<CAsyncRequest>()));
        RequestList *replacement = incoming.release();
        register RequestList **pRequestList = &s_pAsyncRequestList;
        if (s_pAsyncRequestList != replacement && s_pAsyncRequestList)
            DVDDelete(s_pAsyncRequestList);
        *pRequestList = replacement;
    }

    // Register engine IO dispatch handlers
    x_SetIOHandlers((void *)GAMECUBE_Open,
                    (void *)GAMECUBE_Close,
                    (void *)GAMECUBE_Read,
                    (void *)GAMECUBE_Write,
                    (void *)GAMECUBE_Flush,
                    (void *)GAMECUBE_Seek,
                    (void *)GAMECUBE_Tell,
                    (void *)GAMECUBE_EOF,
                    (void *)GAMECUBE_FileLength,
                    (void *)GAMECUBE_AsyncLoad,
                    (void *)GAMECUBE_Synchronize,
                    0, 0);
}

// 0x8000BD84 (size 0x07C): start-up code of the file, constructs and destroys the list of requests
void __sinit_GC_DVD_cpp(int param1, int param2)
{
    if (param2 == 0xFFFF)
    {
        if (param1 != 0)
        {
            s_pFileList = 0;
            s_pAsyncRequestList = 0;
        }
        else
        {
            if (s_pAsyncRequestList)
            {
                DVDDelete(s_pAsyncRequestList);
            }
            if (s_pFileList)
            {
                DVDDelete(s_pFileList);
            }
        }
    }
}

// 0x8000BE00 (size 0x108): Drive state error check and prompt messaging
void GC_CheckDriveStatus(s32 status)
{
    switch (status)
    {
    case -1:
        x_printf(lbl_80258490);
        x_printf(lbl_802584A0);
        x_printf(lbl_802584DC);
        break;
    case 4:
        x_printf(lbl_80258520);
        x_printf(lbl_8025852C);
        break;
    case 5:
        x_printf(lbl_80258554);
        x_printf(lbl_80258568);
        break;
    case 6:
        x_printf(lbl_80258588);
        x_printf(lbl_8025852C);
        break;
    case 11:
        x_printf(lbl_80258594);
        x_printf(lbl_802585A4);
        x_printf(lbl_802585D8);
        break;
    }
}

// 0x8000BF08 (size 0x0AC): File close handler
void GAMECUBE_Close(CBufferedFile *pFile)
{
    typedef x_std::list<x_std::owner_ptr<CBufferedFile>, x_std::allocator<x_std::owner_ptr<CBufferedFile> > > FileList;
    FileList::iterator it = s_pFileList->begin();
    while (it.position != s_pFileList->end().position)
    {
        if (*static_cast<CBufferedFile **>(ValueOf(it.position)) == pFile)
        {
            s_pFileList->erase(it);
            return;
        }
        it.position = *(void **)it.position;
    }
}

// 0x8000BFB4 (size 0x090): File read handler
s32 GAMECUBE_Read(CBufferedFile *pFile, void *pDest, s32 bytesToRead)
{
    return pFile->Read(pDest, bytesToRead);
}

}

#include "game/GC_DVD.hpp"

extern "C" {
extern void *s_pAsyncBuffer;
extern void *s_pAsyncAlignedBuf;
extern CAsyncRequest *s_pActiveRequest;
extern s32 s_bAsyncComplete;
#define s_pAsyncBuffer s_pAsyncBuffer
#define s_pAsyncAlignedBuf s_pAsyncAlignedBuf
#define s_pActiveRequest s_pActiveRequest
#define s_bAsyncComplete s_bAsyncComplete
void __sinit_GC_DVD_cpp(int param1, int param2);
// 0x8000C044 (size 0x008): Stubbed file write handler (returns 0)
s32 GAMECUBE_Write(CBufferedFile *pFile, const void *pSrc, u32 bytes)
{
    return 0;
}

// 0x8000C04C (size 0x008): Stubbed file flush handler (returns 0)
s32 GAMECUBE_Flush(CBufferedFile *pFile)
{
    return 0;
}

// 0x8000C054 (size 0x04C): File seek handler
s32 GAMECUBE_Seek(CBufferedFile *pFile, s32 offset, s32 origin)
{
    pFile->m_bEOF = 0;
    s32 base;
    if (origin != 0)
    {
        if (origin == 1)
        {
            base = pFile->m_Filepos;
        }
        else if (origin == 2)
        {
            base = pFile->m_Filesize;
        }
        else
        {
            base = -1;
        }
    }
    else
    {
        base = 0;
    }

    s32 newPos = base + offset;
    pFile->m_Filepos = (u32)newPos;
    return (newPos < 0) ? 1 : 0;
}

// 0x8000C0A0 (size 0x008): File tell handler
s32 GAMECUBE_Tell(CBufferedFile *pFile)
{
    return (s32)pFile->m_Filepos;
}

// 0x8000C0A8 (size 0x008): File EOF check handler
xbool GAMECUBE_EOF(CBufferedFile *pFile)
{
    return (xbool)pFile->m_bEOF;
}

// 0x8000C0B0 (size 0x008): File length handler
u32 GAMECUBE_FileLength(CBufferedFile *pFile)
{
    return pFile->m_Filesize;
}

// 0x8000C0B8 (size 0x03C): Internal DVD interrupt completion callback
void GCDVD_AsyncCallback(s32 result, DVDFileInfo *pFileInfo)
{
    s_pAsyncAlignedBuf = (void *)((((u32)s_pAsyncBuffer + 0x1F) & ~0x1F) + (s_pActiveRequest->m_Offset & 3));
    s_bAsyncComplete = 1;
}

// 0x8000C0F4 (size 0x02C): High-level cleanup wrapper (mode 1)
void _GLOBAL__I_GC_DVD_cpp(void)
{
    __sinit_GC_DVD_cpp(1, 0xFFFF);
}

// 0x8000C120 (size 0x02C): High-level cleanup wrapper (mode 0)
void _GLOBAL__D_GC_DVD_cpp(void)
{
    __sinit_GC_DVD_cpp(0, 0xFFFF);
}

}
