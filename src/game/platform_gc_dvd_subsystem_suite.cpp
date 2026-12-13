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
extern const char lbl_80258618[];
void  GC_CheckForReset(void);
void  fn_80220E60(const s32 &);
s32   DVDGetDriveStatus(void);
void  DVDInit(void) __asm__("fn_80021CF4");
xbool fn_800219BC(DVDFileInfo *pFileInfo);
s32   fn_80021C04(DVDFileInfo *pFileInfo, void *addr, s32 length, s32 offset, DVDCallback callback, s32 prio);
xbool fn_800218F4(const char *fileName, DVDFileInfo *fileInfo);
u32   DVDGetLength(DVDFileInfo *fileInfo);
int   x_printf(const char *format, ...);
void  x_SetIOHandlers(void *openFn, void *closeFn, void *readFn, void *writeFn,
                      void *flushFn, void *seekFn, void *tellFn, void *eofFn,
                      void *lenFn, void *asyncLoadFn, void *syncFn,
                      void *p12, void *p13);
}


// Global state lives in the retail .data/.bss splits; this unit only
// references it, under the retail labels.
extern QSyncReadCallback s_SyncReadCallback __asm__("lbl_8029CA50");
extern s32               s_bAsyncComplete   __asm__("lbl_8029CA54");
extern s32               s_bAsyncBusy       __asm__("lbl_8029CA58");
extern u32               s_AsyncLength      __asm__("lbl_8029CA5C");
extern void*             s_pAsyncBuffer     __asm__("lbl_8029CA60");
extern void*             s_pAsyncAlignedBuf __asm__("lbl_8029CA64");
extern CAsyncRequest*    s_pActiveRequest   __asm__("lbl_8029CA68");

// 64 KB bounce buffer; retail labels its 32-byte alignment base (+0x1F).
extern u8 s_ReadProxyBufferAlign[] __asm__("lbl_802D649B");

// Tracked active file and async request collections
extern x_std::list<x_std::owner_ptr<CBufferedFile>, x_std::allocator<x_std::owner_ptr<CBufferedFile> > >* s_pFileList __asm__("lbl_802E64C0");
extern x_std::list<CAsyncRequest, x_std::allocator<CAsyncRequest> >* s_pAsyncRequestList __asm__("lbl_802E64C4");
extern DVDFileInfo s_AsyncFileInfo __asm__("lbl_802E64C8");

// Drive-status prompt strings (retail .rodata labels)
extern "C" {
extern const char lbl_80258490[]; // "FATAL ERROR\n"
extern const char lbl_802584A0[]; // "An error has occurred. Turn the power off and refer to the\n"
extern const char lbl_802584DC[]; // "Nintendo GameCube TM Instruction Booklet for further instructions.\n"
extern const char lbl_80258520[]; // "NO DISC\n"
extern const char lbl_8025852C[]; // "Please insert the correct Game Disc.\n"
extern const char lbl_80258554[]; // "DISC COVER OPEN\n"
extern const char lbl_80258568[]; // "Please close the Disc Cover.\n"
extern const char lbl_80258588[]; // "WRONG DISC\n"
extern const char lbl_80258594[]; // "RETRY ERROR\n"
extern const char lbl_802585A4[]; // "The Game Disc could not be read. Please read the\n"
extern const char lbl_802585D8[]; // "Nintendo GameCube TM Instruction Booklet for more information.\n"
}

extern "C" {

// 0x8000B318 (size 0x220): Synchronous block reader with 32B cache alignment & bounce buffer
void fn_8000B318(void *pDest, u32 fileOffset, u32 bytesToRead, DVDFileInfo *pFileInfo)
{
    if (((uintptr_t)pDest & 0x1F) != 0)
        goto unaligned;
    if ((fileOffset & 0x03) != 0)
        goto unaligned;
    if ((bytesToRead & 0x1F) != 0)
        goto unaligned;

    {
        s32 res = fn_80021C04(pFileInfo, pDest, bytesToRead, fileOffset, 0, 2);
        fn_80220E60(res);
        register GC_DVD_MsgFunc *pSyncReadCallback = &s_SyncReadCallback;
        for (;;)
        {
            GC_CheckForReset();
            s32 status = DVDGetDriveStatus();
            if ((u32)status > 3)
            {
                (*pSyncReadCallback)(status);
                continue;
            }
            if (DVDGetDriveStatus() == 0)
                break;
        }
        return;
    }

unaligned:
    // Unaligned transfer: bounce through 64KB staging buffer
    if (bytesToRead <= 0x10000)
    {
        u32 lead = fileOffset & 0x03;
        u8 *bounce = (u8 *)(((uintptr_t)s_ReadProxyBufferAlign) & ~0x1F);
        u32 readOffset = fileOffset & ~0x03;
        u32 readLength = (bytesToRead + (lead + 0x1F)) & ~0x1F;

        s32 res = fn_80021C04(pFileInfo, bounce, readLength, readOffset, 0, 2);
        fn_80220E60(res);
        register GC_DVD_MsgFunc *pSyncReadCallback = &s_SyncReadCallback;
        for (;;)
        {
            GC_CheckForReset();
            s32 status = DVDGetDriveStatus();
            if ((u32)status > 3)
            {
                (*pSyncReadCallback)(status);
                continue;
            }
            if (DVDGetDriveStatus() == 0)
                break;
        }
        x_memcpy_pointer(pDest, (void *)((uintptr_t)bounce | lead), bytesToRead);
        return;
    }

    // Large chunked unaligned streaming loop
    if ((s32)bytesToRead > 0)
    {
        u8 *bounce = (u8 *)(((uintptr_t)s_ReadProxyBufferAlign) & ~0x1F);
        do
        {
            u32 lead = fileOffset & 0x03;
            u32 chunk = bytesToRead;
            u32 readOffset = fileOffset - lead;
            if (chunk > 0x10000)
                chunk = 0x10000;

            // Target adds this low-five-bit correction before clamping again.
            chunk += (chunk + lead + 0x1F) & 0x1F;
            if (chunk > bytesToRead)
                chunk = bytesToRead;
            u32 readLength = (chunk + lead + 0x1F) & ~0x1F;

            fn_80220E60(fn_80021C04(pFileInfo, bounce, readLength, readOffset, 0, 2));
            register GC_DVD_MsgFunc *pSyncReadCallback = &s_SyncReadCallback;
            for (;;)
            {
                GC_CheckForReset();
                s32 status = DVDGetDriveStatus();
                if ((u32)status > 3)
                {
                    (*pSyncReadCallback)(status);
                    continue;
                }
                if (DVDGetDriveStatus() == 0)
                    break;
            }
            x_memcpy_pointer(pDest, (void *)((uintptr_t)bounce | lead), chunk);

            pDest = (void *)((u8 *)pDest + chunk);
            fileOffset += chunk;
            bytesToRead -= chunk;
        } while ((s32)bytesToRead > 0);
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
        s = lbl_80258618 + s;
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
    if (!fn_800218F4(filename.c_str(), &fileInfo))
    {
        return 0;
    }

    register u32 fileSize = fileInfo.length;
    x_std::owner_ptr<CBufferedFile> file(new CBufferedFile(fileInfo, fileSize));
    file->m_bEOF = 0;
    s_pFileList->push_back(file);
    return *(CBufferedFile **)((char *)s_pFileList->rbegin().position + 8);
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
        if (InitAsyncLoad((CAsyncRequest *)((char *)s_pAsyncRequestList->begin().position + 8)) != 1)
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

        fn_800219BC(&s_AsyncFileInfo);
        s_bAsyncBusy = 0;
        s_bAsyncComplete = 0;

        for (x_std::list<CAsyncRequest, x_std::allocator<CAsyncRequest> >::iterator it = s_pAsyncRequestList->begin();
             it.position != s_pAsyncRequestList->end().position;
             it.position = *(void **)it.position)
        {
            if ((CAsyncRequest *)((char *)it.position + 8) == s_pActiveRequest)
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
            do
            {
                if (InitAsyncLoad((CAsyncRequest *)((char *)s_pAsyncRequestList->begin().position + 8)) == 1)
                    break;
                s_pAsyncRequestList->erase(s_pAsyncRequestList->begin());
            } while (!s_pAsyncRequestList->empty());
        }
    }
}

// 0x8000BB08 (size 0x110): Internal worker initiating asynchronous read for request
s32 InitAsyncLoad(CAsyncRequest *pReq)
{
    s32 opened = fn_800218F4((const char *)pReq->m_Filename.c_str(), &s_AsyncFileInfo);
    if (!opened || s_AsyncFileInfo.length == 0)
    {
        pReq->m_Callback(0, 0, pReq->m_UserData);
        if (opened == 1)
        {
            fn_800219BC(&s_AsyncFileInfo);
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
    void *buf = __nwa__FUiPCci(s_AsyncLength + 68);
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

    s32 readRes = fn_80021C04(&s_AsyncFileInfo, (void *)alignedAddress, readLength, readOffset, GCDVD_AsyncCallback, 2);
    fn_80220E60(readRes);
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

// 0x8000BD84 (size 0x07C): Module cleanup and list tear-down
void DVD_KillModule(int param1, int param2)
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
    register FileList **pFileList = &s_pFileList;
    register CBufferedFile *targetFile = pFile;
    FileList::iterator it = s_pFileList->begin();
    FileList::iterator end;
    xbool hasNext;
    goto check;
loop:
    if (*(CBufferedFile **)((char *)it.position + 8) == targetFile)
    {
        (*pFileList)->erase(it);
        goto done;
    }
    it.position = *(void **)it.position;
check:
    end = s_pFileList->end();
    hasNext = it.position != end.position;
    if (hasNext)
        goto loop;
done:
    ;
}

// 0x8000BFB4 (size 0x090): File read handler
s32 GAMECUBE_Read(CBufferedFile *pFile, void *pDest, s32 bytesToRead)
{
    register s32 pos = pFile->m_Filepos;
    register s32 requestedEnd = bytesToRead + pos;
    register s32 actualBytes = pFile->m_Filesize;
    if (actualBytes > requestedEnd)
        actualBytes = requestedEnd;
    actualBytes -= pos;
    pFile->m_bEOF = (actualBytes != bytesToRead) ? 1 : 0;

    if (actualBytes > 0)
    {
        fn_8000B318(pDest, pos, actualBytes, &pFile->m_FileInfo);
        pFile->m_Filepos += actualBytes;
        return actualBytes;
    }
    return 0;
}

}

#include "game/GC_DVD.hpp"

extern "C" {
extern void *lbl_8029CA60;
extern void *lbl_8029CA64;
extern CAsyncRequest *lbl_8029CA68;
extern s32 lbl_8029CA54;
#define s_pAsyncBuffer lbl_8029CA60
#define s_pAsyncAlignedBuf lbl_8029CA64
#define s_pActiveRequest lbl_8029CA68
#define s_bAsyncComplete lbl_8029CA54
void DVD_KillModule(int param1, int param2);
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
void GCDVD_KillModule1(void)
{
    DVD_KillModule(1, 0xFFFF);
}

// 0x8000C120 (size 0x02C): High-level cleanup wrapper (mode 0)
void GCDVD_KillModule0(void)
{
    DVD_KillModule(0, 0xFFFF);
}

}
