// The C interface of the audio library (AAA, 0x8013B0B8-0x8013B9A8). Every call returns -2 while there is no driver.
// The names of the functions without a symbol and the meaning of their arguments are unknown.

// Strings of the inline functions in x_debug.hpp, not used in this build. The first two come from another source file, which has no code
extern const char lbl_802722F8[] = "../x_files/x_debug.hpp";
extern const char lbl_80272310[] = "OS HALTED in DebugHalt()\n";

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8027232C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80272358[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_80272374 = 0.0f;
}

struct VECTORBehavior;
struct AAA_OBJECTSTATUS;
struct AAA_THREE_D_LISTENER;

class AudioInstance {
public:
    int GetObjectStatus(AAA_OBJECTSTATUS* status) __asm__("GetObjectStauts__13AudioInstanceFP16AAA_OBJECTSTATUS");
    int Play(int count, bool flag) __asm__("Play__13AudioInstanceFib");
    int PausePlayback() __asm__("PausePlayback__13AudioInstanceFv");
    int ResumePlayback() __asm__("ResumePlayback__13AudioInstanceFv");
    int StopPlayback(float time, bool flag) __asm__("StopPlayback__13AudioInstanceFfb");
    int Destroy(bool flag) __asm__("Destroy__13AudioInstanceFb");
    int SetVariance(int name, int value, void* data, bool flag) __asm__("SetVariance__13AudioInstanceFiiPib");
    int SetModulatorValue(int name, float value, bool flag) __asm__("SetModulatorValue__13AudioInstanceF13AAA_PARM_NAMEfb");
    int RampModulatorValue(int name, float value, float time, bool flag) __asm__("RampModulatorValue__13AudioInstanceF13AAA_PARM_NAMEffb");
    int GetModulatorValue(int name, float* value) __asm__("GetModulatorValue__13AudioInstanceF13AAA_PARM_NAMEPf");
    int Set3DParameterModulatorValue(int name, void* value, bool flag) __asm__("Set3DParameterModulatorValue__13AudioInstanceF15AAA_3DPARM_NAMEPvb");
    int Get3DParameterModulatorValue(int name, void* value) __asm__("Get3DParameterModulatorValue__13AudioInstanceF15AAA_3DPARM_NAMEPv");
    int GetStreamPosition() __asm__("GetStreamPosition__13AudioInstanceFPv");
};

class ItemInstancePairManager {
public:
    AudioInstance* FindInstancePtrByID(int id) __asm__("FindInstancePtrByID__23ItemInstancePairManagerFi");
};

class AudioDriver {
public:
    char field0[28];
    int field28;
    char field32[4];
    int status;  // 36, INFERRED
    char field40[64];
    ItemInstancePairManager instances;  // 104

    static void Initialize(char* path, int a, float b, unsigned int c, VECTORBehavior* behavior)
        __asm__("Initialize__11AudioDriverFPcifUiP14VECTORBehavior");
    int LoadAudioObject(unsigned int id, AudioInstance** instance, AudioInstance* parent)
        __asm__("LoadAudioObject__11AudioDriverFUiPP13AudioInstanceP13AudioInstance");
    void DiskInterface() __asm__("DiskInterface__11AudioDriverFv");
    void ManageSound() __asm__("ManageSound__11AudioDriverFv");
    void DebugValidateObject(void* object) __asm__("DebugValidateObject__11AudioDriverFPv");
    void RemoveInstanceFromGlobalList(void* object) __asm__("RemoveInstanceFromGlobalList__11AudioDriverFPv");
    int Get3dListenerValue(AAA_THREE_D_LISTENER* listener) __asm__("Get3dListenerValue__11AudioDriverFP20AAA_THREE_D_LISTENER");
    int SpeakerConfig(int config, bool flag) __asm__("SpeakerConfig__11AudioDriverF13SPEAKERCONFIGb");
    int IsNOTPrecacheCandidate(int id) __asm__("IsNOTPrecacheCandidate__11AudioDriverFi");
    int AbortAtOnce__11AudioDriverFv() __asm__("AbortAtOnce__11AudioDriverFv");
    void PauseAll() __asm__("PauseAll__11AudioDriverFv");
    void ResumeAll() __asm__("ResumeAll__11AudioDriverFv");
    int GIL_PreInsert__11AudioDriverFv() __asm__("GIL_PreInsert__11AudioDriverFv");
    void AddInstanceToGlobalList__11AudioDriverFPv(AudioInstance* instance) __asm__("AddInstanceToGlobalList__11AudioDriverFPv");
    int CategorySetModulatorValue__11AudioDriverFi13AAA_PARM_NAMEf(int a, int b) __asm__("CategorySetModulatorValue__11AudioDriverFi13AAA_PARM_NAMEf");
    int CategoryGetModulatorValue__11AudioDriverFi13AAA_PARM_NAMEPf(int a, int b, int c) __asm__("CategoryGetModulatorValue__11AudioDriverFi13AAA_PARM_NAMEPf");
    int Set3dListenerValue__11AudioDriverFUiP20AAA_THREE_D_LISTENER(int a, int b) __asm__("Set3dListenerValue__11AudioDriverFUiP20AAA_THREE_D_LISTENER");
    int InitializePS2Treefile(char* path) __asm__("InitializePS2Treefile__11AudioDriverFPc");
    int CheckStream__11AudioDriverFi(int a) __asm__("CheckStream__11AudioDriverFi");
};

extern AudioDriver* DriverPointer __asm__("DriverPointer__11AudioDriver");
extern "C" char m_IRXPath__11AudioDriver[];
extern "C" void MyExtractPath__FPCUcPUc(const char* path, char* result);

static inline bool HasDriver() { return DriverPointer != 0; }

extern "C" {
int AAA_Initialize(char* path, int a, float b, unsigned int c, VECTORBehavior* behavior) {
    AudioDriver::Initialize(path, a, b, c, behavior);
    if (!DriverPointer)
        return -2;
    return DriverPointer->status;
}

int AAA_ShutDown() {
    int result = -2;
    if (DriverPointer)
        result = DriverPointer->AbortAtOnce__11AudioDriverFv();
    DriverPointer = 0;
    return result;
}

void AAA_PauseAll() {
    if (DriverPointer)
        DriverPointer->PauseAll();
}

void AAA_ResumeAll() {
    if (DriverPointer)
        DriverPointer->ResumeAll();
}

AudioInstance* AAA_LoadAudioObject(unsigned int id) {
    AudioInstance* instance = 0;
    if (!HasDriver())
        return 0;
    if (!DriverPointer->GIL_PreInsert__11AudioDriverFv())
        return 0;
    if (DriverPointer->LoadAudioObject(id, &instance, 0) == 0 && instance)
        DriverPointer->AddInstanceToGlobalList__11AudioDriverFPv(instance);
    return instance;
}

int AAA_GetAudioObjectStatus(AudioInstance* instance, AAA_OBJECTSTATUS* status) {
    if (!HasDriver())
        return -2;
    return instance->GetObjectStatus(status);
}

AudioInstance* AAA_GetDefaultAudioInstance(int id) {
    AudioInstance* instance = 0;
    if (DriverPointer)
        instance = DriverPointer->instances.FindInstancePtrByID(id);
    return instance;
}

void AAA_AudioDriverTick() {
    if (HasDriver()) {
        DriverPointer->DiskInterface();
        DriverPointer->ManageSound();
    }
}

int AAA_PlayAudioObject(AudioInstance* instance, int count) {
    if (!HasDriver())
        return -2;
    return instance->Play(count, false);
}

int AAA_PauseAudioObject(AudioInstance* instance) {
    if (!HasDriver())
        return -2;
    return instance->PausePlayback();
}

int AAA_ResumeAudioObject(AudioInstance* instance) {
    if (!HasDriver())
        return -2;
    return instance->ResumePlayback();
}

int AAA_StopAudioObject(AudioInstance* instance, float time) {
    if (!HasDriver())
        return -2;
    return instance->StopPlayback(time, false);
}

int AAA_FreeAudioObject(AudioInstance* instance) {
    if (!HasDriver())
        return -2;
    if (instance) {
        DriverPointer->DebugValidateObject(instance);
        DriverPointer->RemoveInstanceFromGlobalList(instance);
        return instance->Destroy(true);
    }
    return -300;
}

int AAA_SetInstanceVariance(AudioInstance* instance, int name, int value) {
    if (!HasDriver())
        return -2;
    return instance->SetVariance(name, value, 0, true);
}

int AAA_SetParameterModulatorValue(AudioInstance* instance, int name, float value, float time) {
    if (!HasDriver())
        return -2;
    if (time <= 0.0f)
        return instance->SetModulatorValue(name, value, true);
    return instance->RampModulatorValue(name, value, time, true);
}

int AAA_GetParameterModulatorValue(AudioInstance* instance, int name, float* value) {
    if (!HasDriver())
        return -2;
    return instance->GetModulatorValue(name, value);
}

int AAA_CategorySetModulatorValue(int a, int b) {
    if (!HasDriver())
        return -2;
    return DriverPointer->CategorySetModulatorValue__11AudioDriverFi13AAA_PARM_NAMEf(a, b);
}

int AAA_CategoryGetModulatorValue(int a, int b, int c) {
    if (!HasDriver())
        return -2;
    return DriverPointer->CategoryGetModulatorValue__11AudioDriverFi13AAA_PARM_NAMEPf(a, b, c);
}

int AAA_Set3DParameterModulatorValue(AudioInstance* instance, int name, void* value) {
    if (!HasDriver())
        return -2;
    return instance->Set3DParameterModulatorValue(name, value, false);
}

int AAA_Get3DParameterModulatorValue(AudioInstance* instance, int name, void* value) {
    if (!HasDriver())
        return -2;
    return instance->Get3DParameterModulatorValue(name, value);
}

int AAA_Set3dListenerValue(int a, int b) {
    if (!HasDriver())
        return -2;
    return DriverPointer->Set3dListenerValue__11AudioDriverFUiP20AAA_THREE_D_LISTENER(a, b);
}

int AAA_Get3dListenerValue(AAA_THREE_D_LISTENER* listener) {
    if (!HasDriver())
        return -2;
    return DriverPointer->Get3dListenerValue(listener);
}

void AAA_InitializeHelperAppPath(const char* path) {
    MyExtractPath__FPCUcPUc(path, m_IRXPath__11AudioDriver);
}

int AAA_InitializePS2Treefile(char* path) {
    if (!HasDriver())
        return -2;
    return DriverPointer->InitializePS2Treefile(path);
}

int AAA_SetDiskConfidence(int a) {
    if (!HasDriver())
        return -2;
    DriverPointer->field28 = a;
    return 0;
}

int AAA_SetSpeakerConfiguration(int config, bool flag) {
    if (!HasDriver())
        return -2;
    return DriverPointer->SpeakerConfig(config, flag);
}

int AAA_IsNotPrecacheCandidate(int id) {
    if (!HasDriver())
        return -2;
    return DriverPointer->IsNOTPrecacheCandidate(id);
}

// Name INFERRED (not recovered): describes what the code does.
int AAA_CheckStream__Fi(int a) {
    if (!HasDriver())
        return -2;
    return DriverPointer->CheckStream__11AudioDriverFi(a);
}

// Name INFERRED (not recovered): describes what the code does.
int AAA_GetStreamPosition__FP13AudioInstance(AudioInstance* instance) {
    if (!HasDriver())
        return -2;
    return instance->GetStreamPosition();
}
}

// No code of the game reads these
extern "C" {
extern const float lbl_8027237C = 0.0f;
}
