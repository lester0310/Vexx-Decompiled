// GameCube engine layer: start and stop of the modules, page flip, view, viewport and program entry (0x800049F8 - 0x800063A8)

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80257110[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8025713C[] = "OS HALTED in DebugHalt()\n";

typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef float f32;
typedef double f64;
typedef int xbool;

#define ENG_XRES 640
#define ENG_YRES 480
#define ENG_SCRATCH_SIZE (256 * 1024)
#define ENG_MAX_MESSAGE 1024
#define ENG_MAX_LINE 256

enum language { LANGUAGE_ENGLISH, LANGUAGE_FRENCH, LANGUAGE_SPANISH, LANGUAGE_ITALIAN, LANGUAGE_GERMAN };

// The first five messages are the disc errors
enum message { MESSAGE_DISC_COVER, MESSAGE_WRONG_DISC, MESSAGE_NO_DISC, MESSAGE_READ_ERROR, MESSAGE_FATAL_ERROR, ENG_MESSAGE_COUNT = 10 };

enum clear_area { CLEAR_SCREEN, CLEAR_CLIP_AREA, CLEAR_VIEW };

struct x_bitmap {
    s32 words[8];

    x_bitmap() { Reset(); }
    ~x_bitmap();
    void Reset() __asm__("Reset__8x_bitmapFv");
};

struct xcolor {
    u8 R, G, B, A;

    xcolor() {}
    xcolor(u8 r, u8 g, u8 b, u8 a)
    {
        A = a;
        R = r;
        G = g;
        B = b;
    }
};

struct GXColor {
    u8 r, g, b, a;
};

struct matrix4 {
    f32 M[4][4];

    void Identity()
    {
        M[0][1] = M[0][2] = M[0][3] = M[1][0] = M[1][2] = M[1][3] = M[2][0] = M[2][1] = M[2][3] = M[3][0] = M[3][1] = M[3][2] = 0.0f;
        M[0][0] = M[1][1] = M[2][2] = M[3][3] = 1.0f;
    }
};

struct accum_timer {
    s32 m_Index;
    s32 m_Count;
    s64 m_History[8];
    s64 m_StartTick;

    accum_timer();
    ~accum_timer();
    void Clear() __asm__("Clear__11accum_timerFv");
    void StartTiming() __asm__("StartTiming__11accum_timerFv");
    void EndTiming() __asm__("EndTiming__11accum_timerFv");
};

struct view {
    s32 words[110];

    view() __asm__("__ct__4viewFv");
    ~view();
    void GetViewport(s32& left, s32& top, s32& right, s32& bottom) const __asm__("GetViewport__C4viewRiN31");
    void GetZLimits(f32& nearest, f32& farthest) const __asm__("GetZLimits__C4viewRfT1");
    void GetXFOV(f32& angle) const __asm__("GetXFOV__C4viewRf");
    void GetYFOV(f32& angle) const __asm__("GetYFOV__C4viewRf");
};

// Three objects that no function here uses; only the empty loop of their constructor is left.
struct UnusedEntry {
    s32 unknown[11];

    UnusedEntry() {}
};

struct GCNMemoryUnitManager;

extern "C" {
extern GCNMemoryUnitManager* _gpGCNMemoryUnitManager;

xbool MemoryUnitIsBusy(GCNMemoryUnitManager*) __asm__("MC_IsCardMounted__FPv");
void MEMORY_UNIT_Init(const char* appName) __asm__("MEMORY_UNIT_Create__FPc");
void MEMORY_UNIT_Destroy__Fv(void);
void MEMORY_UNIT_Update__Fv(void);
void INPUT_InitModule__Fv(void);
void INPUT_KillModule__Fv(void);
void INPUT_Update(void) __asm__("INPUT_CheckDevices__Fv");
void DVD_InitModule(void (*errorCallback)(s32 status));
void VIDEO_InitModule(void) __asm__("VIDEO_InitModule__Fv");
void VIDEO_KillModule(void);
xbool VIDEO_IsFieldMode(void);
void VIDEO_PageFlip(void) __asm__("VIDEO_PageFlip__Fi");
void DRAW_Init(void) __asm__("DRAW_Init__Fv");
void DRAW_Kill(void) __asm__("DRAW_Kill__Fv");
void SMEM_InitModule__Fi(s32 bytes);
void SMEM_Toggle__Fv(void);
void SMEM_Kill(void) __asm__("SMEM_KillModule__Fv");
void VRAM_Init(void) __asm__("VRAM_Init__Fv");
void VRAM_Kill(void) __asm__("VRAM_KillModule__Fv");
xbool FONT_Init(void) __asm__("FONT_InitModule__Fv");
void FONT_Kill(void) __asm__("FONT_KillModule__Fv");
void FONT_Begin(void) __asm__("FONT_BeginRender__Fv");
void FONT_End(void) __asm__("FONT_EndRender__Fv");
s32 FONT_Width(const char*) __asm__("FONT_GetTextWidth__FPCc");
void FONT_Draw(const char*, s32 x, s32 y, xcolor color) __asm__("FONT_Render__FPCcii5color");
void FONT_DrawShadowed(s32 x, s32 y, const char*) __asm__("FONT_RenderText__FiiPCc");
void TEXT_Init(s32 xRes, s32 yRes, s32, s32, s32, s32, void (*draw)(s32 x, s32 y, const char*)) __asm__("TEXT_InitModule__FiiiiiiPFiiPCci_v");
void TEXT_Render(void) __asm__("TEXT_Render");
void TEXT_Update(void) __asm__("TEXT_SwitchBuffers__Fv");
void TEXT_PrintStringAt__FPCcii(const char*, s32 x, s32 y);

void GXClearVtxDesc(void) __asm__("GXClearVtxDesc");
void GXSetVtxDesc(int attribute, int type) __asm__("GXSetVtxDesc");
void GXSetVtxAttrFmt(int format, int attribute, int count, int type, u8 fraction) __asm__("GXSetVtxAttrFmt");
void GXSetNumTexGens(u8) __asm__("GXSetNumTexGens");
void AXQuit(void) __asm__("AXQuit");
void GXAbortFrame(void) __asm__("GXAbortFrame");
void GXBegin(int primitive, int format, u16 count) __asm__("GXBegin");
void GXSetCullMode(int) __asm__("GXSetCullMode");
void GXSetCopyClear(GXColor color, u32 depth) __asm__("GXSetCopyClear");
void GXSetNumChans(u8) __asm__("GXSetNumChans");
void GXSetChanCtrl(int, u8, int, int, u32, int, int) __asm__("GXSetChanCtrl");
void GXSetTevColorIn(int stage, int a, int b, int c, int d) __asm__("GXSetTevColorIn");
void GXSetTevAlphaIn(int stage, int a, int b, int c, int d) __asm__("GXSetTevAlphaIn");
void GXSetTevColorOp(int stage, int operation, int bias, int scale, u8 clamps, int target) __asm__("GXSetTevColorOp");
void GXSetTevAlphaOp(int stage, int operation, int bias, int scale, u8 clamps, int target) __asm__("GXSetTevAlphaOp");
void GXSetTevColor(int id, GXColor color) __asm__("GXSetTevColor");
void GXSetAlphaCompare(int, u8, int, int, u8) __asm__("GXSetAlphaCompare");
void GXSetTevOrder(int stage, int coordinate, int map, int color) __asm__("GXSetTevOrder");
void GXSetNumTevStages(u8) __asm__("GXSetNumTevStages");
void GXSetColorUpdate(u8) __asm__("GXSetColorUpdate");
void GXSetAlphaUpdate(u8) __asm__("GXSetAlphaUpdate");
void GXSetZMode(u8, int, u8) __asm__("GXSetZMode");
void GXSetZCompLoc(u8) __asm__("GXSetZCompLoc");
void GXSetProjection(const matrix4*, int type) __asm__("GXSetProjection");
void GXGetProjectionv(f32*) __asm__("GXGetProjectionv");
void GXLoadPosMtxImm(f32 m[3][4], u32 id) __asm__("GXLoadPosMtxImm");
void GXLoadNrmMtxImm(f32 m[3][4], u32 id) __asm__("GXLoadNrmMtxImm");
void GXSetCurrentMtx(u32 id) __asm__("GXSetCurrentMtx");
void GXSetViewportJitter(f32, f32, f32, f32, f32, f32, u32 field) __asm__("GXSetViewportJitter");
void GXSetViewport(f32, f32, f32, f32, f32, f32) __asm__("GXSetViewport");
void GXSetScissor(u32 left, u32 top, u32 width, u32 height) __asm__("GXSetScissor");
void PSMTXIdentity(f32 m[3][4]) __asm__("PSMTXIdentity");
void C_MTXOrtho(matrix4*, f32 top, f32 bottom, f32 left, f32 right, f32 nearZ, f32 farZ) __asm__("C_MTXOrtho");

void OSInit(void) __asm__("OSInit");
void DVDInit(void) __asm__("DVDInit");
u32 OSGetLanguage(void) __asm__("OSGetLanguage");
xbool OSGetResetSwitchState(void) __asm__("OSGetResetSwitchState");
void OSResetSystem(int reset, u32 code, int menu) __asm__("OSResetSystem");
void OSReport(const char* format, ...) __asm__("OSReport");
void* OSGetArenaLo(void) __asm__("OSGetArenaLo");
void* OSGetArenaHi(void) __asm__("OSGetArenaHi");
void OSSetArenaLo(void*) __asm__("OSSetArenaLo");
void* OSInitAlloc(void* arenaStart, void* arenaEnd, int maxHeaps) __asm__("OSInitAlloc");
int OSCreateHeap(void* start, void* end) __asm__("OSCreateHeap");
int OSSetCurrentHeap(int heap) __asm__("OSSetCurrentHeap");
void PADControlAllMotors(const u32* commands) __asm__("PADControlAllMotors");
void PADInit(void) __asm__("InstallGameAllocator__Fv");
void VISetBlack(int) __asm__("VISetBlack");
void VIFlush(void) __asm__("VIFlush");
void VIWaitForRetrace(void) __asm__("VIWaitForRetrace");
u32 VIGetNextField(void) __asm__("VIGetNextField");

void x_Init(void);
void x_Kill(void);
void x_SmallBlockKill(void);
void x_SetPrintHandlers__FPFPCc_vPFPCcii_v(void (*print)(const char*), void (*printAt)(const char*, s32, s32));
s64 OSGetTime(void);
void x_sincos__FfRfRf(f32 angle, f32& sine, f32& cosine);
void* x_memcpy(void*, const void*, s32) __asm__("x_memcpy_pointer");
s32 QuagMain__FiPPc(s32 argc, char** argv);

void ENG_GetResolution__FRiRi(s32& width, s32& height);
void ENG_Set2DClipArea__Fiiii(s32 left, s32 top, s32 right, s32 bottom);     // ENG_Set2DClipArea
void ENG_SetViewport__Fiiii(s32 left, s32 top, s32 width, s32 height);     // ENG_SetViewport
void ENG_BeginRenderMode__Fv(void);
void ENG_EndRenderMode__Fv(void);
void ENG_SetRenderFlags(s32 flags, s32 mask);
void safe_eng_set_render_mode(s32 mode);                        // ENG_SetRenderMode
}

int x_printf(const char* format, ...);
s32 x_sprintf(char* buffer, const char* format, ...);
s32 x_strlen(const char*);
void* x_memset(void*, int, int);

// Hardware write-gather pipe at 0xCC008000 (provided by ldscript.ld).
union PPCWGPipe {
    unsigned char u8;
    float f32;
};
extern volatile PPCWGPipe GXWGFifo;

static inline void GXPosition3f32(f32 x, f32 y, f32 z)
{
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static xbool s_Initialized = 0;
static s32 s_ScratchSize = -1;
static s32 s_FirstFrame = 1;
static xbool s_ResetPressed = 0;
static x_bitmap* s_pCurrentRenderTarget = 0;
static const char* s_pGameName = "Vexx";

// English
static const char* s_EnglishDiscCover =
    "The Disc Cover is open.\n"
    "If you want to continue the game,\n"
    "please close the Disc Cover.";
static const char* s_EnglishWrongDisc = "Please insert the %s Game Disc.";
static const char* s_EnglishNoDisc = "Please insert the %s Game Disc.";
static const char* s_EnglishReadError =
    "The Game Disc could not be read.\n"
    "Please read the Nintendo GameCube\n"
    "Instruction Booklet for more information.";
static const char* s_EnglishFatalError =
    "An error has occurred.\n"
    "Turn the power off and refer to the\n"
    "Nintendo GameCube Instruction Booklet\n"
    "for further instructions.";
static const char* s_EnglishYes = "Yes";
static const char* s_EnglishNo = "No";
static const char* s_EnglishProgressiveAsk = "Would you like to display in progressive scan mode?";
static const char* s_EnglishProgressiveOn = "Progressive scan mode has been turned on.";
static const char* s_EnglishProgressiveOff = "Progressive scan mode has been turned off.";
// French
static const char* s_FrenchDiscCover =
    "Le couvercle est ouvert.\n"
    "Pour continuer \340 jouer,\n"
    "veuillez fermer le couvercle.";
static const char* s_FrenchWrongDisc = "Veuillez ins\351rer le disque %s.";
static const char* s_FrenchNoDisc = "Veuillez ins\351rer le disque %s.";
static const char* s_FrenchReadError =
    "La lecture du disque a \351chou\351.\n"
    "Veuillez vous r\351f\351rer au manuel\n"
    "d'instructions NINTENDO GAMECUBE\n"
    "pour de plus amples informations.";
static const char* s_FrenchFatalError =
    "Une erreur est survenue.\n"
    "Eteignez la console et r\351f\351rez-vous\n"
    "au manuel d'instructions NINTENDO\n"
    "GAMECUBE pour de plus amples informations.";
static const char* s_FrenchYes = "Ou\355";
static const char* s_FrenchNo = "Non";
static const char* s_FrenchProgressiveAsk = "Voulez-vous afficher l'image en mode progressif?";
static const char* s_FrenchProgressiveOn = "Le mode progressif est activ\351.";
static const char* s_FrenchProgressiveOff = "Le mode progressif est d\351sactiv\351.";
// Spanish
static const char* s_SpanishDiscCover =
    "La tapa est\341 abierta.\n"
    "Si quieres seguir jugando,\n"
    "debes cerrar la tapa.";
static const char* s_SpanishWrongDisc = "Coloca el disco de %s.";
static const char* s_SpanishNoDisc = "Coloca el disco de %s.";
static const char* s_SpanishReadError =
    "No se puede leer el disco.\n"
    "Consulta el manual de instrucciones\n"
    "de NINTENDO GAMECUBE para obtener\n"
    "m\341s informaci\363n.";
static const char* s_SpanishFatalError =
    "Se ha producido un error.\n"
    "Apaga la consola y consulta el\n"
    "manual de instrucciones\n"
    "de NINTENDO GAMECUBE para\n"
    "obtener m\341s informaci\363n.";
static const char* s_SpanishYes = "S\355";
static const char* s_SpanishNo = "No";
static const char* s_SpanishProgressiveAsk = "\277Deseas activar el modo de escaneo progresivo?";
static const char* s_SpanishProgressiveOn = "Se ha activado el modo de escaneo progresivo.";
static const char* s_SpanishProgressiveOff = "Se ha desactivado el modo de escaneo progresivo.";
// Italian
static const char* s_ItalianDiscCover =
    "Il coperchio del disco \350 aperto.\n"
    "Se vuoi proseguire nel gioco,\n"
    "chiudi il coperchio del disco.";
static const char* s_ItalianWrongDisc = "Inserisci il disco di gioco %s.";
static const char* s_ItalianNoDisc = "Inserisci il disco di gioco %s.";
static const char* s_ItalianReadError =
    "Impossibile leggere il disco di gioco.\n"
    "Consulta il manuale d'istruzioni\n"
    "del NINTENDO GAMECUBE per\n"
    "ulteriori indicazioni.";
static const char* s_ItalianFatalError =
    "Si \350 verificato un errore.\n"
    "Spegni (OFF) e controlla il manuale\n"
    "d'istruzioni del NINTENDO GAMECUBE\n"
    "per ulteriori indicazioni.";
static const char* s_ItalianYes = "S\355";
static const char* s_ItalianNo = "No";
static const char* s_ItalianProgressiveAsk = "Visualizzare in modalit\340 scansione progressiva?";
static const char* s_ItalianProgressiveOn = "La modalit\340 a scansione progressiva \350 stata attivata.";
static const char* s_ItalianProgressiveOff = "La modalit\340 a scansione progressiva \350 stata disattivata.";
// German
static const char* s_GermanDiscCover =
    "Der Disc-Deckel ist ge\366ffnet.\n"
    "Bitte den Disc-Deckel schlie\337en,\n"
    "um mit dem Spiel fortzufahren.";
static const char* s_GermanWrongDisc = "Bitte legen Sie die %s Game Disc ein.";
static const char* s_GermanNoDisc = "Bitte legen Sie die %s Game Disc ein.";
static const char* s_GermanReadError =
    "Diese Game Disc kann nicht gelesen werden.\n"
    "Bitte lesen Sie die Bedienungsanleitung,\n"
    "um weitere Informationen zu erhalten.";
static const char* s_GermanFatalError =
    "Ein Fehler ist aufgetreten.\n"
    "Bitte schalten Sie den NINTENDO GAMECUBE\n"
    "aus und lesen Sie die Bedienungsanleitung,\n"
    "um weitere Informationen zu erhalten.";
static const char* s_GermanYes = "Ja";
static const char* s_GermanNo = "Nein";
static const char* s_GermanProgressiveAsk = "Soll die Darstellung auf Progressive Scan (Vollbild) umgeschaltet werden?";
static const char* s_GermanProgressiveOn = "Der Progressive Scan (Vollbild)-Modus wurde eingeschaltet.";
static const char* s_GermanProgressiveOff = "Der Progressive Scan (Vollbild)-Modus wurde ausgeschaltet.";

view s_View;
static accum_timer s_CPUTimer;
static accum_timer s_FrameTimer;
static xcolor s_BackColor(0, 0, 0, 255);
static UnusedEntry s_Unused[3];
static xcolor s_UnusedColor;
static x_bitmap s_FrameBuffer;
static const char* s_English[ENG_MESSAGE_COUNT] = {
    s_EnglishDiscCover, s_EnglishWrongDisc, s_EnglishNoDisc,
    s_EnglishReadError, s_EnglishFatalError, s_EnglishYes,
    s_EnglishNo, s_EnglishProgressiveAsk, s_EnglishProgressiveOn,
    s_EnglishProgressiveOff
};
static const char* s_French[ENG_MESSAGE_COUNT] = {
    s_FrenchDiscCover, s_FrenchWrongDisc, s_FrenchNoDisc,
    s_FrenchReadError, s_FrenchFatalError, s_FrenchYes,
    s_FrenchNo, s_FrenchProgressiveAsk, s_FrenchProgressiveOn,
    s_FrenchProgressiveOff
};
static const char* s_Spanish[ENG_MESSAGE_COUNT] = {
    s_SpanishDiscCover, s_SpanishWrongDisc, s_SpanishNoDisc,
    s_SpanishReadError, s_SpanishFatalError, s_SpanishYes,
    s_SpanishNo, s_SpanishProgressiveAsk, s_SpanishProgressiveOn,
    s_SpanishProgressiveOff
};
static const char* s_Italian[ENG_MESSAGE_COUNT] = {
    s_ItalianDiscCover, s_ItalianWrongDisc, s_ItalianNoDisc,
    s_ItalianReadError, s_ItalianFatalError, s_ItalianYes,
    s_ItalianNo, s_ItalianProgressiveAsk, s_ItalianProgressiveOn,
    s_ItalianProgressiveOff
};
static const char* s_German[ENG_MESSAGE_COUNT] = {
    s_GermanDiscCover, s_GermanWrongDisc, s_GermanNoDisc,
    s_GermanReadError, s_GermanFatalError, s_GermanYes,
    s_GermanNo, s_GermanProgressiveAsk, s_GermanProgressiveOn,
    s_GermanProgressiveOff
};
static s32 s_XRes, s_YRes;
static s32 s_Mode;
static s32 s_ClipL, s_ClipT, s_ClipR, s_ClipB;
static s32 s_ViewportL, s_ViewportT, s_ViewportW, s_ViewportH;
static xbool s_InTask;
static f64 s_StartTime;
static s32 s_FrameCount;
static s32 s_Unknown5FC4, s_Unknown5FC8, s_Unknown5FCC;
static char s_Line[ENG_MAX_LINE];

static void (*s_pErrorCallback)(s32 language, s32 message) = 0;
extern "C" {
extern s32 lbl_8028B4C4 = 0x3000;
extern f32 lbl_8028B4C8 = 1.0f;
extern f32 lbl_8028B4CC = 1.0f;
}
static s32 s_FlipCount = 0;
static xbool s_ShowLogo = 1;

static inline s32 CountLines(const char* pText)
{
    s32 nLines = 0;
    for (s32 i = 0; i < x_strlen(pText); i++)
    {
        if (pText[i] == '\n')
            nLines++;
    }
    return nLines + 1;
}

static inline const char* GetLine(const char* pText, s32 line)
{
    x_memset(s_Line, 0, sizeof(s_Line));

    s32 from = 0;
    s32 to = 0;
    while (line)
    {
        if (pText[from] == '\n')
            line--;
        from++;
    }

    xbool done = 0;
    while (!done)
    {
        s_Line[to] = pText[from];
        if (s_Line[to] == '\n' || s_Line[to] == 0)
            done = 1;
        to++;
        from++;
    }
    return s_Line;
}

extern "C" {

// 0x800049F8: draw a message in the middle of the screen
// Name INFERRED (not recovered): describes what the code does.
void ENG_DrawMessage__Fii(s32 language, s32 message)
{
    char buffer[ENG_MAX_MESSAGE];
    xcolor color(235, 235, 235, 255);
    const char** pMessages;

    switch (language)
    {
    case LANGUAGE_FRENCH:
        pMessages = s_French;
        break;
    case LANGUAGE_SPANISH:
        pMessages = s_Spanish;
        break;
    case LANGUAGE_ITALIAN:
        pMessages = s_Italian;
        break;
    case LANGUAGE_GERMAN:
        pMessages = s_German;
        break;
    case LANGUAGE_ENGLISH:
    default:
        pMessages = s_English;
        break;
    }

    f32 width = 640.0f;
    f32 height = 480.0f;
    if (message > MESSAGE_FATAL_ERROR)
        return;

    x_sprintf(buffer, pMessages[message], s_pGameName, s_pGameName, s_pGameName, s_pGameName);
    s32 nLines = CountLines(buffer);
    FONT_Begin();
    for (s32 line = 0; line < nLines; line++)
    {
        const char* pLine = GetLine(buffer, line);
        FONT_Draw(pLine, (s32)(width * 0.5f - FONT_Width(pLine) * 0.5f),
                  (s32)(height * 0.5f - nLines * 8.0f + line * 16.0f), color);
    }
    FONT_End();
}

// 0x80004CC0: report an error of the disc drive, to the game if it asked for it
// Name INFERRED (not recovered): describes what the code does.
void ENG_HandleDiscError__Fi(s32 status)
{
    s32 language, message;
    xbool flip = 1;

    if (s_pErrorCallback)
    {
        language = LANGUAGE_ENGLISH;
        message = MESSAGE_DISC_COVER;
        switch (OSGetLanguage())
        {
        case 0:
        case 5:
            language = LANGUAGE_ENGLISH;
            break;
        case 1:
            language = LANGUAGE_GERMAN;
            break;
        case 2:
            language = LANGUAGE_FRENCH;
            break;
        case 4:
            language = LANGUAGE_ITALIAN;
            break;
        case 3:
            language = LANGUAGE_SPANISH;
            break;
        }
        switch (status)
        {
        case 5:
            message = MESSAGE_DISC_COVER;
            break;
        case 4:
            message = MESSAGE_WRONG_DISC;
            break;
        case 6:
            message = MESSAGE_NO_DISC;
            break;
        case 11:
            message = MESSAGE_READ_ERROR;
            break;
        case -1:
            message = MESSAGE_FATAL_ERROR;
            break;
        }
        s_pErrorCallback(language, message);
    }
    else
    {
        language = LANGUAGE_ENGLISH;
        message = MESSAGE_DISC_COVER;
        switch (OSGetLanguage())
        {
        case 0:
        case 5:
            language = LANGUAGE_ENGLISH;
            break;
        case 1:
            language = LANGUAGE_GERMAN;
            break;
        case 2:
            language = LANGUAGE_FRENCH;
            break;
        case 4:
            language = LANGUAGE_ITALIAN;
            break;
        case 3:
            language = LANGUAGE_SPANISH;
            break;
        }
        switch (status)
        {
        case 5:
            message = MESSAGE_DISC_COVER;
            break;
        case 4:
            message = MESSAGE_WRONG_DISC;
            break;
        case 6:
            message = MESSAGE_NO_DISC;
            break;
        case 11:
            message = MESSAGE_READ_ERROR;
            break;
        case -1:
            message = MESSAGE_FATAL_ERROR;
            break;
        }
        ENG_DrawMessage__Fii(language, message);
    }

    u32 commands[4] = { 2, 2, 2, 2 };
    PADControlAllMotors(commands);
    if (flip)
        VIDEO_PageFlip();
}

// 0x80004EEC
xbool ENG_Activate__Fiiii(s32, s32, s32 mode, s32)
{
    s_XRes = ENG_XRES;
    s_YRes = ENG_YRES;
    s_pCurrentRenderTarget = &s_FrameBuffer;
    s_Mode = mode;
    s_FrameCount = 0;
    s_CPUTimer.Clear();
    s_FrameTimer.Clear();

    x_printf("---------------------------------------\n");
    x_printf("ENGINE: Initializing render environment.\n");
    VIDEO_InitModule();
    x_printf("ENGINE: Initializing filesystem.\n");
    DVD_InitModule(ENG_HandleDiscError__Fi);
    x_printf("ENGINE: Initializing draw.\n");
    DRAW_Init();
    x_printf("ENGINE: Initializing scratch memory.\n");
    s_ScratchSize = ENG_SCRATCH_SIZE;
    SMEM_InitModule__Fi(ENG_SCRATCH_SIZE);
    x_printf("ENGINE: Initializing vram manager.\n");
    VRAM_Init();
    x_printf("ENGINE: Initializing font.\n");
    FONT_Init();
    x_printf("ENGINE: Initializing text manager.\n");
    TEXT_Init(s_XRes, s_YRes, 16, 16, 16, 16, FONT_DrawShadowed);
    x_printf("ENGINE: Initializing controllers.\n");
    INPUT_InitModule__Fv();
    x_printf("ENGINE: Initializing Memory Unit Support.\n");
    MEMORY_UNIT_Init("Quagmire");
    x_printf("ENGINE: Initialized.\n");
    x_printf("---------------------------------------\n");

    s_Initialized = 1;
    s_StartTime = OSGetTime();
    ENG_Set2DClipArea__Fiiii(0, 0, ENG_XRES - 1, ENG_YRES - 1);
    ENG_SetViewport__Fiiii(0, 0, ENG_XRES, ENG_YRES);
    s_FirstFrame = 1;
    s_Unknown5FC4 = 0;
    s_Unknown5FC8 = 0;
    s_Unknown5FCC = 0;
    s_InTask = 0;
    ENG_BeginRenderMode__Fv();
    safe_eng_set_render_mode(165);
    ENG_SetRenderFlags(1, 0);
    ENG_EndRenderMode__Fv();
    GXSetCullMode(0);
    return 1;
}

// 0x80005EE8: stop every module
void ENG_Deactivate__Fv(void)
{
    x_printf("---------------------------------------\n");
    x_printf("ENGINE: Closing...\n");
    x_printf("[memory unit]\n");
    MEMORY_UNIT_Destroy__Fv();
    x_printf("[input]\n");
    INPUT_KillModule__Fv();
    x_printf("[draw]\n");
    DRAW_Kill();
    x_printf("[font]\n");
    FONT_Kill();
    x_printf("[vram]\n");
    VRAM_Kill();
    x_printf("[smem]\n");
    SMEM_Kill();
    x_printf("[video]\n");
    VIDEO_KillModule();
    x_printf("[dvd]\n");
    s_Initialized = 0;
    x_printf("ENGINE: Closed.\n");
}

// 0x8000511C: restart the console when the reset button is released and no save is running
// Name INFERRED (not recovered): describes what the code does.
void ENG_CheckResetButton__Fv(void)
{
    xbool idle = !MemoryUnitIsBusy(_gpGCNMemoryUnitManager);
    xbool pressed = OSGetResetSwitchState();
    if (s_ResetPressed && !pressed && idle)
    {
        AXQuit();
        GXAbortFrame();
        ENG_Deactivate__Fv();
        VISetBlack(1);
        VIFlush();
        VIWaitForRetrace();
        OSResetSystem(0, 0, 0);
    }
    if (pressed)
        s_ResetPressed = pressed;
}

// 0x80005288: finish the frame and show it
void ENG_PageFlip__Fv(void)
{
    s_FlipCount++;
    if (s_FlipCount > 10)
        s_ShowLogo = 0;

    s_FrameTimer.EndTiming();
    ENG_CheckResetButton__Fv();
    ENG_BeginRenderMode__Fv();
    FONT_Begin();
    TEXT_Render();
    FONT_End();
    ENG_EndRenderMode__Fv();

    GXColor color = { s_BackColor.R, s_BackColor.G, s_BackColor.B, s_BackColor.A };
    GXSetCopyClear(color, 0xFFFFFF);
    ENG_CheckResetButton__Fv();
    VIDEO_PageFlip();
    ENG_CheckResetButton__Fv();
    s_CPUTimer.EndTiming();
    s_CPUTimer.StartTiming();
    s_FrameCount++;
    SMEM_Toggle__Fv();
    TEXT_Update();
    INPUT_Update();
    MEMORY_UNIT_Update__Fv();
    s_FrameTimer.StartTiming();
}

}

// Constants of functions that the original linker dropped as unused.
extern const char lbl_80257E10[] = "< %s >";
extern const char lbl_80257E18[] = "%s";
extern const f32 lbl_80257E1C[7] = { 0.05f, 1.6f, 1.0f, 640.0f, 480.0f, 0.5f, 0.0f };
extern const f64 lbl_80257E38 = 4503601774854144.0;
extern const f32 lbl_80257E40[10] = { 1.2f, 8.0f, 16.0f, 10.0f, 300.0f, 330.0f, 640.0f, 480.0f, 0.5f, 0.0f };
extern const f64 lbl_80257E68 = 4503601774854144.0;
extern const f32 lbl_80257E70[7] = { 1.2f, 8.0f, 16.0f, 0.0f, 0.5f, 0.25f, 15.0f };

extern "C" {

// 0x80005388: make a view active
void ENG_SetActiveView__FRC4view(const view* pView)
{
    matrix4 projection;
    s32 left, top, right, bottom;
    f32 nearest, farthest;
    f32 xFOV, yFOV;
    f32 sine, cosine;

    x_memcpy(&s_View, pView, sizeof(view));
    s_View.GetViewport(left, top, right, bottom);
    s_View.GetZLimits(nearest, farthest);
    s_View.GetXFOV(xFOV);
    s_View.GetYFOV(yFOV);
    ENG_Set2DClipArea__Fiiii(left, top, right, bottom);
    ENG_SetViewport__Fiiii(left, top, right - left, bottom - top);

    projection.Identity();
    x_sincos__FfRfRf(xFOV * 0.5f, sine, cosine);
    f32 scaleX = cosine / sine;
    x_sincos__FfRfRf(yFOV * 0.5f, sine, cosine);
    f32 scaleY = cosine / sine;
    projection.M[0][0] = scaleX;
    projection.M[1][1] = scaleY;
    projection.M[2][2] = -nearest / (farthest - nearest);
    projection.M[2][3] = -(farthest * nearest) / (farthest - nearest);
    projection.M[3][2] = -1.0f;
    projection.M[3][3] = 0.0f;
    GXSetProjection(&projection, 0);
}

// 0x80005FDC
view* ENG_GetActiveView__Fv(void)
{
    return &s_View;
}

// 0x80005538: set the viewport
// Name INFERRED (not recovered): describes what the code does.
void ENG_SetViewport__Fiiii(s32 left, s32 top, s32 width, s32 height)
{
    if (width <= 0)
        width = 1;
    if (height <= 0)
        height = 1;
    if (VIDEO_IsFieldMode())
        GXSetViewportJitter(left, top, width, height, 0.0f, 1.0f, VIGetNextField());
    else
        GXSetViewport(left, top, width, height, 0.0f, 1.0f);
    s_ViewportL = left;
    s_ViewportT = top;
    s_ViewportW = width;
    s_ViewportH = height;
}

// 0x80005FE8
// Name INFERRED (not recovered): describes what the code does.
void ENG_GetViewport__FRiRiRiRi(s32& left, s32& top, s32& width, s32& height)
{
    left = s_ViewportL;
    top = s_ViewportT;
    width = s_ViewportW;
    height = s_ViewportH;
}

// 0x8000601C: set the area that is drawn, clamped to the screen
void ENG_Set2DClipArea__Fiiii(s32 left, s32 top, s32 right, s32 bottom)
{
    if (left < 0)
        left = 0;
    if (top < 0)
        top = 0;
    if (left > s_XRes)
        left = s_XRes;
    if (top > s_YRes)
        top = s_YRes;
    if (right < left)
        right = left;
    if (bottom < top)
        bottom = top;
    if (right > s_XRes)
        right = s_XRes;
    if (bottom > s_YRes)
        bottom = s_YRes;
    if (s_ClipL != left || s_ClipT != top || s_ClipR != right || s_ClipB != bottom)
    {
        s_ClipL = left;
        s_ClipT = top;
        s_ClipR = right;
        s_ClipB = bottom;
        GXSetScissor(left, top, right - left, bottom - top);
    }
}

// 0x80006130
void ENG_Get2DClipArea(s32& left, s32& top, s32& right, s32& bottom)
{
    left = s_ClipL;
    top = s_ClipT;
    right = s_ClipR;
    bottom = s_ClipB;
}

// 0x80006164
void ENG_BeginRenderMode__Fv(void)
{
    s_InTask = 1;
}

// 0x80006174
void ENG_EndRenderMode__Fv(void)
{
    s_InTask = 0;
}

// 0x80006184
void ENG_SetRenderFlags(s32, s32)
{
}

// 0x80006188
void safe_eng_set_render_mode(s32)
{
}

// 0x8000618C
void ENG_SetGlobalAlpha__Ff(f32)
{
}

// 0x80006190: read the projection matrix back
// Name INFERRED (not recovered): describes what the code does.
void ENG_GetProjection__FR7matrix4(matrix4& projection)
{
    f32 values[7];
    GXGetProjectionv(values);
    projection.M[0][0] = values[1];
    projection.M[0][1] = 0.0f;
    projection.M[0][2] = values[2];
    projection.M[0][3] = 0.0f;
    projection.M[1][0] = 0.0f;
    projection.M[1][1] = values[3];
    projection.M[1][2] = values[4];
    projection.M[1][3] = 0.0f;
    projection.M[2][0] = 0.0f;
    projection.M[2][1] = 0.0f;
    projection.M[2][2] = values[5];
    projection.M[2][3] = values[6];
    projection.M[3][0] = 0.0f;
    projection.M[3][1] = 0.0f;
    projection.M[3][2] = -1.0f;
    projection.M[3][3] = 0.0f;
}

// 0x800056FC: write a depth to an area of the screen
void ENG_FillZBufferArea__Fif(s32 area, f32 depth)
{
    matrix4 ortho;
    matrix4 projection;
    s32 width, height;
    s32 left, top, right, bottom;

    ENG_GetResolution__FRiRi(width, height);
    switch (area)
    {
    case CLEAR_SCREEN:
        left = 0;
        top = 0;
        right = width - 1;
        bottom = height - 1;
        break;
    case CLEAR_CLIP_AREA:
        ENG_Get2DClipArea(left, top, right, bottom);
        break;
    case CLEAR_VIEW:
        s_View.GetViewport(left, top, right, bottom);
        break;
    }

    s32 viewportL, viewportT, viewportW, viewportH;
    ENG_GetViewport__FRiRiRiRi(viewportL, viewportT, viewportW, viewportH);
    ENG_SetViewport__Fiiii(0, 0, width, height);

    GXColor black = { 0, 0, 0, 0 };
    GXSetZMode(1, 7, 1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZCompLoc(1);
    GXSetColorUpdate(0);
    GXSetAlphaUpdate(0);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    ENG_GetProjection__FR7matrix4(projection);
    C_MTXOrtho(&ortho, 0.0f, height - 1, 0.0f, width - 1, 0.0f, 1.0f);
    GXSetProjection(&ortho, 1);
    f32 identity[3][4];
    PSMTXIdentity(identity);
    GXLoadPosMtxImm(identity, 15);
    GXLoadNrmMtxImm(identity, 15);
    GXSetCurrentMtx(15);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetCullMode(0);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(0, 255, 255, 4);
    GXSetTevColor(1, black);
    GXSetTevColorIn(0, 15, 15, 15, 2);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(0, 7, 7, 7, 1);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);

    if (depth < 0.0f)
        depth = 0.0f;
    if (depth > 1.0f)
        depth = 1.0f;
    depth *= -0.9999995f;
    GXBegin(128, 0, 4);
    GXPosition3f32(left, top, depth);
    GXPosition3f32(right, top, depth);
    GXPosition3f32(right, bottom, depth);
    GXPosition3f32(left, bottom, depth);
    GXSetProjection(&projection, 0);
    ENG_SetViewport__Fiiii(viewportL, viewportT, viewportW, viewportH);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
}

}

// Strings of a function that the original linker dropped as unused.
extern const char lbl_80257EC8[] = "FPS:  %3.1f";
extern const char lbl_80257ED4[] = "CPU:  %4.2f";
extern const char lbl_80257EE0[] = "TOT:  %4.2f";

extern "C" {

// 0x80006228
void ENG_GetResolution__FRiRi(s32& width, s32& height)
{
    width = s_XRes;
    height = s_YRes;
}

// 0x80006244
s32 ENG_GetPageFlipCount(void)
{
    return s_FrameCount;
}

void ENG_Print__FPCc(const char*);

// 0x80006250
s32 main(s32 argc, char** argv)
{
    OSInit();
    DVDInit();
    s_ResetPressed = 0;

    u32 low = (u32)OSGetArenaLo();
    u32 high = (u32)OSGetArenaHi();
    high = (high - 1024) & ~31;
    low = (u32)OSInitAlloc((void*)((low + 1024 + 31) & ~31), (void*)high, 1);
    OSSetArenaLo((void*)low);
    OSSetCurrentHeap(OSCreateHeap((void*)low, (void*)high));

    x_Init();
    PADInit();
    x_SetPrintHandlers__FPFPCc_vPFPCcii_v(ENG_Print__FPCc, TEXT_PrintStringAt__FPCcii);
    s32 result = QuagMain__FiPPc(argc, argv);
    x_SmallBlockKill();
    x_Kill();
    return result;
}

// 0x8000630C
x_bitmap* ENG_GetRenderTarget__Fv(void)
{
    return s_pCurrentRenderTarget;
}

// 0x80006318
void ENG_ClearRenderTarget__Fii(s32, s32)
{
}

// 0x8000631C
void ENG_SetRenderTarget__FP8x_bitmap(x_bitmap* pBitmap)
{
    s_pCurrentRenderTarget = pBitmap;
}

// 0x80006328
void ENG_SetClearBufferAtBeginRenderMode__Fiii(void)
{
}

// 0x8000632C: print handler
// Name INFERRED (not recovered): describes what the code does.
void ENG_Print__FPCc(const char* pText)
{
    OSReport(pText);
}

}

#ifdef MATCHING_BUILD
// STAND-INS, NOT RECOVERED CODE.
//
// Why they are here: the original file ended with small functions that nothing called. The original linker removed their
// code, but it kept their constants (1.0, 1.0 and 1000.0 at 0x80257EF4). The compiler writes the constants of these late
// functions after all named data, so an array cannot put them in the right place. Only functions can.
//
// The bodies are guesses: only the three constants are known from the retail game. Nothing calls these functions.
// tools/symfix.py removes the section with their code after compiling, so the game contains only the constants.
// A port does not need them: leave MATCHING_BUILD undefined.
#define STRIPPED_BY_LINKER __attribute__((section(".stripped")))

extern "C" {
f32 GC_Engine_StandIn1(f32 x) STRIPPED_BY_LINKER;
f32 GC_Engine_StandIn2(f32 x) STRIPPED_BY_LINKER;

f32 GC_Engine_StandIn1(f32 x)
{
    return 1.0f / x;
}

f32 GC_Engine_StandIn2(f32 x)
{
    return 1.0f / x * 1000.0f;
}
}
#endif
