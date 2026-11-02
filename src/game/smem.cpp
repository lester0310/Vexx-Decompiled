#define MAX_MARKERS 16
#define ALIGN_16(x) (((x) + 15) & ~15)
#define ALIGN_32(x) (((x) + 31) & ~31)

extern "C" {
    void ENG_WaitForGraphicsSynch(void);
}

static int s_SMEMInitialized = 0;
static void* s_pSMEMBuffers[2] = { 0, 0 };
static float StatSMemAvailable[3];
static float StatSMemStackUsed[3];

static int s_SMEMCurrentBufferIndex = 0;
static int s_SMEMBufferSize = 0;
static int s_SMEMTotalSize = 0;
static void* s_SMEMMarkers[MAX_MARKERS];
static int s_SMEMTopMarker = 0;
static char* s_pSMEMStackTop = 0;
static char* s_pSMEMStackCur = 0;

void InitializeSection(void)
{
    s_pSMEMStackCur = (char*)s_pSMEMBuffers[s_SMEMCurrentBufferIndex];
    s_pSMEMStackTop = s_pSMEMStackCur + s_SMEMBufferSize;

    s_SMEMTopMarker = 0;
    s_SMEMMarkers[0] = s_pSMEMStackCur;

    StatSMemAvailable[0] = (float)s_SMEMBufferSize;
    StatSMemStackUsed[0] = 0.0f;
}

void* SMEM_StackAlloc(int nBytes)
{
    if (nBytes <= 0) {
        return 0;
    }

    nBytes = ALIGN_32(nBytes);

    char* result = s_pSMEMStackCur;
    char* next = s_pSMEMStackCur + nBytes;

    if (next >= s_pSMEMStackTop) {
        return 0;
    }

    s_pSMEMStackCur = next;

    StatSMemStackUsed[0] += (float)nBytes;
    StatSMemAvailable[0] -= (float)nBytes;

    return result;
}

void SMEM_StackPopToMarker(void)
{
    if (s_SMEMTopMarker <= 0) {
        return;
    }

    char* target = (char*)s_SMEMMarkers[s_SMEMTopMarker];
    int delta = (int)(s_pSMEMStackCur - target);

    s_pSMEMStackCur = target;
    s_SMEMTopMarker--;

    StatSMemStackUsed[0] -= (float)delta;
    StatSMemAvailable[0] += (float)delta;
}

void SMEM_InitModule(int totalBytes)
{
    if (s_SMEMInitialized) {
        return;
    }

    totalBytes = ALIGN_16(totalBytes);

    s_pSMEMBuffers[0] = operator new[](totalBytes);
    s_pSMEMBuffers[1] = operator new[](totalBytes);

    s_SMEMBufferSize = totalBytes;
    s_SMEMTotalSize = totalBytes;
    s_SMEMCurrentBufferIndex = 0;

    InitializeSection();
    s_SMEMInitialized = 1;
}

void fn_8000DB34(void)
{
    if (!s_SMEMInitialized) {
        return;
    }

    if (s_pSMEMBuffers[0]) {
        operator delete(s_pSMEMBuffers[0]);
        s_pSMEMBuffers[0] = 0;
    }
    if (s_pSMEMBuffers[1]) {
        operator delete(s_pSMEMBuffers[1]);
        s_pSMEMBuffers[1] = 0;
    }

    s_SMEMInitialized = 0;
}

void SMEM_Toggle(void)
{
    if (s_SMEMTotalSize != s_SMEMBufferSize) {
        ENG_WaitForGraphicsSynch();
        ENG_WaitForGraphicsSynch();

        if (s_pSMEMBuffers[0]) operator delete(s_pSMEMBuffers[0]);
        if (s_pSMEMBuffers[1]) operator delete(s_pSMEMBuffers[1]);

        s_pSMEMBuffers[0] = operator new[](s_SMEMTotalSize);
        s_pSMEMBuffers[1] = operator new[](s_SMEMTotalSize);
        s_SMEMBufferSize = s_SMEMTotalSize;
    }

    s_SMEMCurrentBufferIndex = 1 - s_SMEMCurrentBufferIndex;
    InitializeSection();
}

int SMEM_StackPushMarker(void)
{
    if (s_SMEMTopMarker + 1 >= MAX_MARKERS) {
        return 0;
    }

    s_SMEMTopMarker++;
    s_SMEMMarkers[s_SMEMTopMarker] = s_pSMEMStackCur;
    return (int)(s_pSMEMStackTop - s_pSMEMStackCur);
}
