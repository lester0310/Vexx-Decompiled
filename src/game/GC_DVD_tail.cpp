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
