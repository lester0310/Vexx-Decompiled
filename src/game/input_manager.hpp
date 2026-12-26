// Vexx (GJXP51) - CInputManager: the state of the controllers, and the tables that translate them
#ifndef GAME_INPUT_MANAGER_HPP
#define GAME_INPUT_MANAGER_HPP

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

struct CInputManager {
    static InputDevice m_joystick[8];
    static int m_numberOfJoysticks;
    static InputUpdateCallback m_pUpdateCallback;
    static int m_JoystickEmulatedByKeyboardButtonsDown;
    static int m_JoystickEmulatedByKeyboardButtonsUp;
    static int m_JoystickEmulatedByKeyboardButtonsJustDown;
    static int m_JoystickEmulatedByKeyboardButtonsJustUp;
    static void* m_pKybdHandler;
    static InputDeviceConnCallback m_pDeviceConnectionCallback;
    // The buttons, sticks and analog buttons of a controller, with the bits of the PS2 pad that the game uses. INFERRED: the names with
    // "Count", and all of the second set, which no code reads. In it the analog buttons stand in another place.
    static const ButtonMapEntry m_buttonLookupTable1[16];
    static const int m_buttonCount1;
    static const StickMapEntry m_axisLookupTable1[4];
    static const AnalogMapEntry m_analogButtonLookupTable1[8];
    static const ButtonMapEntry m_buttonLookupTable2[16];
    static const int m_buttonCount2;
    static const StickMapEntry m_axisLookupTable2[4];
    static const AnalogMapEntry m_analogButtonLookupTable2[8];
    static int m_unread[4];  // INFERRED: nothing reads these 16 bytes; retail leaves room for them here
};

#endif
