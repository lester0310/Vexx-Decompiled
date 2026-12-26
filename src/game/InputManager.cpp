// Retail text 0x80085F78..0x800865E4.
// INFERRED: the file name, from the class.
#include "game/input_event.h"


struct ButtonMapEntry {
    short gadgetId;    // 0x00
    short pad02;       // 0x02
    unsigned int mask; // 0x04 -> sizeof == 0x08
};

struct StickMapEntry {
    short gadgetId;                // 0x00
    short pad02;                   // 0x02
    float (*pollFn)(short, short); // 0x04 -> sizeof == 0x08
};

struct AnalogMapEntry {
    short gadgetId;                // 0x00
    short pad02;                   // 0x02
    float (*pollFn)(short, short); // 0x04
    unsigned int mask;             // 0x08
    int triggerIdx;                // 0x0C -> sizeof == 0x10
};

struct InputDevice {
    int connected;                   // 0x00
    short deviceType;                // 0x04
    short deviceNum;                 // 0x06
    float sticks[4];                 // 0x08..0x17
    unsigned int buttonsDown;        // 0x18
    unsigned int buttonsUp;          // 0x1C
    unsigned int buttonsPressed;     // 0x20
    unsigned int buttonsReleased;    // 0x24
    float triggers[8];               // 0x28..0x47
    const ButtonMapEntry* buttonMap; // 0x48
    const StickMapEntry* stickMap;   // 0x4C
    const AnalogMapEntry* analogMap; // 0x50 -> sizeof == 0x54 (84)
};

typedef void (*InputUpdateCallback)(void);
typedef void (*InputDeviceConnCallback)(int, int);

extern "C" {
extern const ButtonMapEntry lbl_80262D7C[];
extern const StickMapEntry m_axisLookupTable1__13CInputManager[];
extern const AnalogMapEntry lbl_80262E20[];
extern const float lbl_80262FC4;  // 0.6f
extern const float lbl_80262FC8;  // -0.6f
extern const float lbl_80263018;  // 0.0f
extern const double lbl_80263020; // 4503601774854144.0 (0x4330000080000000)
extern const float lbl_80263028;  // 0.0f
extern const float lbl_8026302C;  // 1.0f

extern InputDevice lbl_8031FB30[8];
extern int m_numberOfJoysticks__13CInputManager;
extern InputUpdateCallback m_pUpdateCallback__13CInputManager;
extern int lbl_80320800;
extern int lbl_80320804;
extern int lbl_80320808;
extern int lbl_8032080C;
extern int lbl_80320810;
extern InputDeviceConnCallback lbl_80320814;

int INPUT_GetNextEvent__FR11input_event(input_event&);
void* x_memset__FPvii(void*, int, int);
int INPUT_GetButton__Fss(short, short);
void INPUT_ClearDebounce__Fv(void);
float INPUT_GetRumbleIntensity__Fi(short);
void INPUT_RumblePlay__Fiff(short, float, float);
void INPUT_RumbleStop__Fi(short);
void INPUT_RumblePause__Fi(short);
void INPUT_RumbleResume__Fi(short);

void CInputManager_Reset(void);
void CInputManager_HandleDeviceConnection(int, int);
void fn_800865CC(InputDeviceConnCallback);
void SetUpdateCallback__13CInputManagerFPFv_v(InputUpdateCallback);

void CInputManager_ProcessInputEvents(void) {
    input_event ev;
    while (INPUT_GetNextEvent__FR11input_event(ev) != 0) {
        if (((signed char*)&ev)[6] == 6) {
            if (((signed char*)&ev)[7] == 0) {
                short devIdx = ((short*)&ev)[0];
                if ((unsigned short)devIdx <= 7) {
                    InputDevice* dev = &lbl_8031FB30[devIdx];
                    if (((short*)&ev)[1] == 384) {
                        x_memset__FPvii(dev, 0, sizeof(InputDevice));
                        m_numberOfJoysticks__13CInputManager++;
                        dev->connected = 1;
                        dev->buttonMap = lbl_80262D7C;
                        dev->stickMap = m_axisLookupTable1__13CInputManager;
                        dev->analogMap = lbl_80262E20;
                        dev->deviceType = ((signed char*)&ev)[6];
                        dev->deviceNum = ((short*)&ev)[0];
                        CInputManager_HandleDeviceConnection(devIdx, 1);
                    } else if (((short*)&ev)[1] == 383) {
                        x_memset__FPvii(dev, 0, sizeof(InputDevice));
                        dev->connected = 0;
                        m_numberOfJoysticks__13CInputManager--;
                        CInputManager_HandleDeviceConnection(devIdx, 0);
                    }
                }
            }
        }
    }
}


void Update__13CInputManagerFv(void) {
    CInputManager_ProcessInputEvents();
    float negThresh = lbl_80262FC8;
    float posThresh = lbl_80262FC4;
    for (int i = 0; i < 8; ++i) {
        InputDevice* dev = &lbl_8031FB30[i];
        if (dev->connected != 0) {
            const ButtonMapEntry* btnMap = dev->buttonMap;
            const StickMapEntry* stkMap = dev->stickMap;
            const AnalogMapEntry* anaMap = dev->analogMap;

            for (int j = 0; j < 4; ++j) {
                dev->sticks[j] = stkMap[j].pollFn(dev->deviceNum, stkMap[j].gadgetId);
            }
            dev->sticks[1] = -dev->sticks[1];
            dev->sticks[3] = -dev->sticks[3];

            unsigned int buttons = 0;
            float axis = dev->sticks[0];
            if (axis <= negThresh)
                buttons |= 0x00010000;
            else if (axis >= posThresh)
                buttons |= 0x00020000;

            axis = dev->sticks[1];
            if (axis <= negThresh)
                buttons |= 0x00040000;
            else if (axis >= posThresh)
                buttons |= 0x00080000;

            axis = dev->sticks[2];
            if (axis <= negThresh)
                buttons |= 0x00100000;
            else if (axis >= posThresh)
                buttons |= 0x00200000;

            axis = dev->sticks[3];
            if (axis <= negThresh)
                buttons |= 0x00400000;
            else if (axis >= posThresh)
                buttons |= 0x00800000;

            for (int j = 0; j < 8; ++j) {
                dev->triggers[j] = anaMap[j].pollFn(dev->deviceNum, anaMap[j].gadgetId);
            }

            unsigned int prev = dev->buttonsDown;
            dev->buttonsPressed = 0;
            dev->buttonsReleased = 0;
            for (int j = 0; j < 16; ++j) {
                if (INPUT_GetButton__Fss((short)i, btnMap[j].gadgetId) != 0)
                    buttons |= btnMap[j].mask;
            }

            unsigned int up = buttons ^ 0x00FFFFFF;
            dev->buttonsPressed = buttons & ~prev;
            dev->buttonsDown = buttons;
            dev->buttonsUp = up;
            dev->buttonsReleased = up & prev;
        }
    }
    INPUT_ClearDebounce__Fv();
    if (m_pUpdateCallback__13CInputManager != 0)
        m_pUpdateCallback__13CInputManager();
}

void fn_800862C4(void) {
    CInputManager_Reset();
}

void fn_800862E4(void) {
    CInputManager_Reset();
}

void CInputManager_Reset(void) {
    x_memset__FPvii(lbl_8031FB30, 0, sizeof(lbl_8031FB30));
    m_numberOfJoysticks__13CInputManager = 0;
    lbl_80320800 = 0;
    lbl_80320804 = 0;
    lbl_80320808 = 0;
    lbl_8032080C = 0;
    lbl_80320810 = 0;
    SetUpdateCallback__13CInputManagerFPFv_v(0);
    fn_800865CC(0);
}

void CInputManager_HandleDeviceConnection(int deviceId, int connected) {
    if (lbl_80320814 != 0)
        lbl_80320814(deviceId, connected);
}

float fn_800863AC(int devIdx, unsigned int mask) {
    float val = lbl_80263018;
    if (lbl_8031FB30[devIdx].connected != 0) {
        const AnalogMapEntry* map = lbl_8031FB30[devIdx].analogMap;
        int found = 0;
        for (int i = 0; i < 8 && !found; ++i) {
            if (map[i].mask == mask) {
                found = 1;
                val = lbl_8031FB30[devIdx].triggers[map[i].triggerIdx];
            }
        }
        if (!found) {
            int pressed = (lbl_8031FB30[devIdx].buttonsDown & mask) != 0;
            val = (float)pressed;
        }
    }
    return val;
}

void fn_8008646C(int devIdx, int motor, float intensity, float duration) {
    if ((unsigned int)devIdx <= 3 && (unsigned int)motor <= 1) {
        // Retail checks >= 0.0f || <= 1.0f verbatim.
        if (intensity >= lbl_80263028 || intensity <= lbl_8026302C) {
            short devNum = lbl_8031FB30[devIdx].deviceNum;
            if (intensity >= INPUT_GetRumbleIntensity__Fi(devNum))
                INPUT_RumblePlay__Fiff(devNum, intensity, duration);
        }
    }
}

void fn_80086518(int devIdx) {
    if ((unsigned int)devIdx <= 3)
        INPUT_RumbleStop__Fi(lbl_8031FB30[devIdx].deviceNum);
}

void fn_80086554(int devIdx) {
    if ((unsigned int)devIdx <= 3)
        INPUT_RumblePause__Fi(lbl_8031FB30[devIdx].deviceNum);
}

void fn_80086590(int devIdx) {
    if ((unsigned int)devIdx <= 3)
        INPUT_RumbleResume__Fi(lbl_8031FB30[devIdx].deviceNum);
}

void fn_800865CC(InputDeviceConnCallback cb) {
    lbl_80320814 = cb;
}

void SetUpdateCallback__13CInputManagerFPFv_v(InputUpdateCallback cb) {
    m_pUpdateCallback__13CInputManager = cb;
}

}

