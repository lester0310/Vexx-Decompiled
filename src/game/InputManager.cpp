// Retail text 0x80085F78..0x800865E4.
// INFERRED: the file name, from the class.
#include "game/input_event.h"

#include "game/input_manager.hpp"

InputDevice CInputManager::m_joystick[8];
int CInputManager::m_numberOfJoysticks;
InputUpdateCallback CInputManager::m_pUpdateCallback;
int CInputManager::m_JoystickEmulatedByKeyboardButtonsDown;
int CInputManager::m_JoystickEmulatedByKeyboardButtonsUp;
int CInputManager::m_JoystickEmulatedByKeyboardButtonsJustDown;
int CInputManager::m_JoystickEmulatedByKeyboardButtonsJustUp;
void* CInputManager::m_pKybdHandler;
InputDeviceConnCallback CInputManager::m_pDeviceConnectionCallback;
int CInputManager::m_unread[4];

extern "C" {
// In input_manager_tables.cpp
extern const float lbl_80262FC4;  // 0.6f
extern const float lbl_80262FC8;  // -0.6f
extern const float lbl_80263018;  // 0.0f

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
void SetDeviceConnectionCallback__13CInputManagerFPFii_v(InputDeviceConnCallback);
void SetUpdateCallback__13CInputManagerFPFv_v(InputUpdateCallback);

void CInputManager_ProcessInputEvents(void) {
    input_event ev;
    while (INPUT_GetNextEvent__FR11input_event(ev) != 0) {
        if (((signed char*)&ev)[6] == 6) {
            if (((signed char*)&ev)[7] == 0) {
                short devIdx = ((short*)&ev)[0];
                if ((unsigned short)devIdx <= 7) {
                    InputDevice* dev = &CInputManager::m_joystick[devIdx];
                    if (((short*)&ev)[1] == 384) {
                        x_memset__FPvii(dev, 0, sizeof(InputDevice));
                        CInputManager::m_numberOfJoysticks++;
                        dev->connected = 1;
                        dev->buttonMap = CInputManager::m_buttonLookupTable1;
                        dev->stickMap = CInputManager::m_axisLookupTable1;
                        dev->analogMap = CInputManager::m_analogButtonLookupTable1;
                        dev->deviceType = ((signed char*)&ev)[6];
                        dev->deviceNum = ((short*)&ev)[0];
                        CInputManager_HandleDeviceConnection(devIdx, 1);
                    } else if (((short*)&ev)[1] == 383) {
                        x_memset__FPvii(dev, 0, sizeof(InputDevice));
                        dev->connected = 0;
                        CInputManager::m_numberOfJoysticks--;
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
        InputDevice* dev = &CInputManager::m_joystick[i];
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
    if (CInputManager::m_pUpdateCallback != 0)
        CInputManager::m_pUpdateCallback();
}

void Install__13CInputManagerFv(void) {
    CInputManager_Reset();
}

void Remove__13CInputManagerFv(void) {
    CInputManager_Reset();
}

void CInputManager_Reset(void) {
    x_memset__FPvii(CInputManager::m_joystick, 0, sizeof(CInputManager::m_joystick));
    CInputManager::m_numberOfJoysticks = 0;
    CInputManager::m_JoystickEmulatedByKeyboardButtonsDown = 0;
    CInputManager::m_JoystickEmulatedByKeyboardButtonsUp = 0;
    CInputManager::m_JoystickEmulatedByKeyboardButtonsJustDown = 0;
    CInputManager::m_JoystickEmulatedByKeyboardButtonsJustUp = 0;
    CInputManager::m_pKybdHandler = 0;
    SetUpdateCallback__13CInputManagerFPFv_v(0);
    SetDeviceConnectionCallback__13CInputManagerFPFii_v(0);
}

void CInputManager_HandleDeviceConnection(int deviceId, int connected) {
    if (CInputManager::m_pDeviceConnectionCallback != 0)
        CInputManager::m_pDeviceConnectionCallback(deviceId, connected);
}

// Name INFERRED (not recovered): describes what the code does.
float JoystickButtonValue__13CInputManagerFiUi(int devIdx, unsigned int mask) {
    float val = lbl_80263018;
    if (CInputManager::m_joystick[devIdx].connected != 0) {
        const AnalogMapEntry* map = CInputManager::m_joystick[devIdx].analogMap;
        int found = 0;
        for (int i = 0; i < 8 && !found; ++i) {
            if (map[i].mask == mask) {
                found = 1;
                val = CInputManager::m_joystick[devIdx].triggers[map[i].triggerIdx];
            }
        }
        if (!found) {
            int pressed = (CInputManager::m_joystick[devIdx].buttonsDown & mask) != 0;
            val = (float)pressed;
        }
    }
    return val;
}

// Name INFERRED (not recovered): describes what the code does.
void RumblePlay__13CInputManagerFiiff(int devIdx, int motor, float intensity, float duration) {
    if ((unsigned int)devIdx <= 3 && (unsigned int)motor <= 1) {
        // Retail checks >= 0.0f || <= 1.0f verbatim.
        if (intensity >= 0.0f || intensity <= 1.0f) {
            short devNum = CInputManager::m_joystick[devIdx].deviceNum;
            if (intensity >= INPUT_GetRumbleIntensity__Fi(devNum))
                INPUT_RumblePlay__Fiff(devNum, intensity, duration);
        }
    }
}

// Name INFERRED (not recovered): describes what the code does.
void RumbleStop__13CInputManagerFi(int devIdx) {
    if ((unsigned int)devIdx <= 3)
        INPUT_RumbleStop__Fi(CInputManager::m_joystick[devIdx].deviceNum);
}

// Name INFERRED (not recovered): describes what the code does.
void RumblePause__13CInputManagerFi(int devIdx) {
    if ((unsigned int)devIdx <= 3)
        INPUT_RumblePause__Fi(CInputManager::m_joystick[devIdx].deviceNum);
}

// Name INFERRED (not recovered): describes what the code does.
void RumbleResume__13CInputManagerFi(int devIdx) {
    if ((unsigned int)devIdx <= 3)
        INPUT_RumbleResume__Fi(CInputManager::m_joystick[devIdx].deviceNum);
}

// Name INFERRED (not recovered): describes what the code does.
void SetDeviceConnectionCallback__13CInputManagerFPFii_v(InputDeviceConnCallback cb) {
    CInputManager::m_pDeviceConnectionCallback = cb;
}

void SetUpdateCallback__13CInputManagerFPFv_v(InputUpdateCallback cb) {
    CInputManager::m_pUpdateCallback = cb;
}

}

