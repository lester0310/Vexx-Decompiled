#ifndef GAME_GC_DVD_HPP
#define GAME_GC_DVD_HPP

typedef int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned char byte;
typedef int xbool;
typedef int err;

#define READ_CACHE_SIZE         (1024 * 64)
#define ASYNC_BUF_SIZE          (1024 * 64)

#define READ_PRIORITY_SYNC      2
#define READ_PRIORITY_ASYNC     3

#define MAX_GC_FILES            8
#define MAX_ASYNC_READ_TASKS    12
#define INVALID_TASK_ID         (-99)

#define X_STATUS_NOTFOUND       (-1)
#define X_STATUS_PENDING        0
#define X_STATUS_COMPLETE       1
#define X_PRIORITY_LOW          0

#define DVD_STATE_FATAL_ERROR   (-1)
#define DVD_STATE_END           0
#define DVD_STATE_BUSY          1
#define DVD_STATE_WAITING       2
#define DVD_STATE_COVER_CLOSED  3
#define DVD_STATE_NO_DISK       4
#define DVD_STATE_COVER_OPEN    5
#define DVD_STATE_WRONG_DISK    6
#define DVD_STATE_MOTOR_STOPPED 7
#define DVD_STATE_PAUSING       8
#define DVD_STATE_IGNORED       9
#define DVD_STATE_CANCELED      10
#define DVD_STATE_RETRY         11

#define ERR_SUCCESS             0

typedef void (*GC_DVD_MsgFunc)(s32 Message);
typedef void (*QSyncReadCallback)(void);

enum eGC_DVD_Messages
{
    GC_DVD_MSG_NODISK,
    GC_DVD_MSG_COVEROPEN,
    GC_DVD_MSG_WRONGDISK,
    GC_DVD_MSG_RETRYERROR,
    GC_DVD_MSG_FATALERROR,
    GC_DVD_MSG_DONE,
    GC_DVD_MSG_COUNT,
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

struct X_FILE;

struct GC_FILE
{
    DVDFileInfo m_FileInfo;
    xbool       m_bOpen;
    u32         m_Filepos;
    u32         m_Filesize;

    void Reset(void);
};

struct GC_AsyncTask
{
    X_FILE*         m_pFile;
    s32             m_TaskID;
    void*           m_pUserBuffer;
    u32             m_FileOffset;
    u32             m_SlackAmount;
    u32             m_BytesToRead;
    u32             m_TotalBytesRead;
    s32             m_Status;
    s32             m_Priority;
    GC_AsyncTask*   m_pNext;

    xbool IsValid(void);
    void  Reset(void);
};

class GC_AsyncTaskList
{
public:
    void          Reset(void);
    xbool         Add(const GC_AsyncTask& NewNode);
    xbool         Remove(s32 TaskID);
    GC_AsyncTask* Find(s32 TaskID);
    GC_AsyncTask* GetHead(void);

protected:
    GC_AsyncTask*  m_pListStart;
    GC_AsyncTask   m_pNodes[MAX_ASYNC_READ_TASKS];
};

struct GC_ReadCache
{
    GC_FILE*    m_pFile;
    u32         m_Start;
    u32         m_End;
    byte*       m_CacheBuffer;

    void Reset(void);
};

extern "C" {
err  DVD_InitModule(void);
void DVD_KillModule(void);
void GC_SetMessageFunction(GC_DVD_MsgFunc MsgFunc);
void GC_CheckDriveStatus(void);
void GCDVD_SetReadCallback(QSyncReadCallback CallbackFunc);
}

#endif // GAME_GC_DVD_HPP
