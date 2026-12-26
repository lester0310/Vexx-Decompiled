// Vexx (GJXP51) - SMEM: per-frame scratch memory, two buffers with a marker stack
// Range: 0x8000D6E4 - 0x8000DC6C (1416 bytes, 7 functions)

// A statistic shown in the debug overlay: current value and the range it has had.

// Strings of the inline functions in x_debug.hpp, not used in this build

// No code of the game reads these
extern "C" {
extern const char lbl_802587C0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802587EC[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_80258808 = 0.016666f;
extern const float lbl_8025880C = 0.016666f;
extern const char lbl_80258810[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8025883C[] = "OS HALTED in DebugHalt()\n";
}
extern "C" {
extern const char lbl_80258858[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80258884[] = "OS HALTED in DebugHalt()\n";
}
struct Statistic {
    float value, lowest, highest;

    void Set(float amount) {
        value = amount;
        if (value < -100000000.0f)
            value = -100000000.0f;
        if (value > 100000000.0f)
            value = 100000000.0f;
        if (value < lowest)
            lowest = value;
        if (value > highest)
            highest = value;
    }
    void Add(float amount) { Set(value + amount); }
};

int lbl_8029CAF8 = 0;            // set once the module is ready
char* s_Storage[2] = {0, 0};       // the two buffers
Statistic StatSMemAvailable = {0.0f, 100000000.0f, -100000000.0f};
Statistic StatSMemStackUsed = {0.0f, 100000000.0f, -100000000.0f};
Statistic StatSMemBufferUsed = {0.0f, 100000000.0f, -100000000.0f};
int _s_ActiveSection;
int s_StorageSize;            // size of each buffer
int s_DesiredStorageSize;            // size wanted from the next toggle on
char* s_Marker[16];
int _s_TopMarker;
char* s_BufferPoint;         // end of the active buffer
char* _s_StackTop;

extern "C" {
void* x_fn_malloc__FiPCci(unsigned int size, const char* file, int line);  // operator new[]
void x_free__FPv(void* memory);                              // operator delete[]
void ENG_WaitForGraphicsSynch();
}

void InitializeSection() {
    _s_StackTop = s_Storage[_s_ActiveSection];
    s_BufferPoint = _s_StackTop + s_StorageSize;
    _s_TopMarker = 0;
    s_Marker[0] = _s_StackTop;
    StatSMemAvailable.Set(s_StorageSize);
    StatSMemStackUsed.Set(0.0f);
    StatSMemBufferUsed.Set(0.0f);
}

static inline char* allocate(int size) { return static_cast<char*>(x_fn_malloc__FiPCci(size, "", 0)); }

void* SMEM_StackAlloc(int size) {
    size = (size + 31) & ~31;
    char* block = _s_StackTop;
    _s_StackTop += size;
    if (_s_StackTop >= s_BufferPoint)
        return 0;
    StatSMemStackUsed.Add(size);
    StatSMemAvailable.Add(-size);
    return block;
}

void SMEM_StackPopToMarker() {
    char* marker = s_Marker[_s_TopMarker];
    int released = marker - _s_StackTop;
    _s_StackTop = marker;
    _s_TopMarker--;
    StatSMemStackUsed.Add(-released);
    StatSMemAvailable.Add(released);
}

void SMEM_InitModule(int size) {
    size = (size + 15) & ~15;
    s_Storage[0] = allocate(size);
    s_Storage[1] = allocate(size);
    s_StorageSize = size;
    s_DesiredStorageSize = size;
    _s_ActiveSection = 0;
    InitializeSection();
    lbl_8029CAF8 = 1;
}

extern "C" void SMEM_KillModule__Fv() {
    if (lbl_8029CAF8) {
        x_free__FPv(s_Storage[0]);
        x_free__FPv(s_Storage[1]);
        s_Storage[0] = 0;
        s_Storage[1] = 0;
        lbl_8029CAF8 = 0;
    }
}

void SMEM_Toggle() {
    if (s_DesiredStorageSize != s_StorageSize) {
        ENG_WaitForGraphicsSynch();
        ENG_WaitForGraphicsSynch();
        x_free__FPv(s_Storage[0]);
        x_free__FPv(s_Storage[1]);
        s_Storage[0] = allocate(s_DesiredStorageSize);
        s_Storage[1] = allocate(s_DesiredStorageSize);
        s_StorageSize = s_DesiredStorageSize;
    }
    _s_ActiveSection = 1 - _s_ActiveSection;
    InitializeSection();
}

int SMEM_StackPushMarker() {
    int left = s_BufferPoint - _s_StackTop;
    _s_TopMarker++;
    s_Marker[_s_TopMarker] = _s_StackTop;
    return left;
}

// The constants of one more function that sets a statistic. The original linker removed the function; nothing reads them.
extern "C" {
extern const double lbl_802588D8 = 4503601774854144.0;
extern const float lbl_802588E0 = -1e+08f;
extern const float lbl_802588E4 = 1e+08f;
}
