// GameCube controllers: polls the pads, queues input events and drives the rumble motors (0x80006DD4 - 0x800084BC)

#include "INPUTQ.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80257FD8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80258004[] = "OS HALTED in DebugHalt()\n";
}

typedef int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef float f32;
typedef double f64;
typedef int xbool;

#define MAX_PADS 4

enum input_gadget {
    INPUT_MSG_DISCONNECT = 0x17F,
    INPUT_MSG_CONNECT = 0x180,
    INPUT_GCN_BTN_BEGIN = 0x185,
    INPUT_GCN_BUTTONS = 0x186,          // the 14 button gadgets follow in the order of PADStatus::button
    INPUT_GCN_BTN_LAST = 0x193,
    INPUT_GCN_LEFT = 0x186,
    INPUT_GCN_Z = 0x18A,
    INPUT_GCN_R = 0x18B,
    INPUT_GCN_L = 0x18C,
    INPUT_GCN_A = 0x18E,
    INPUT_GCN_B = 0x18F,
    INPUT_GCN_X = 0x190,
    INPUT_GCN_Y = 0x191,
    INPUT_GCN_STICK = 0x196,
    INPUT_GCN_CSTICK = 0x197,
    INPUT_GCN_ANALOG_Z = 0x198,         // button state as an analog value
    INPUT_GCN_ANALOG_R = 0x199,
    INPUT_GCN_ANALOG_L = 0x19A,
    INPUT_GCN_ANALOG_A = 0x19B,
    INPUT_GCN_ANALOG_B = 0x19C,
    INPUT_GCN_ANALOG_X = 0x19D,
    INPUT_GCN_ANALOG_Y = 0x19E
};

enum event_type { EVENT_MESSAGE, EVENT_DIGITAL, EVENT_ANALOG, EVENT_ANALOG2 };

#define DEVICE_GCN_PAD 6

struct PADStatus {
    u16 button;
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerL;
    u8 triggerR;
    u8 analogA;
    u8 analogB;
    s8 err;
};

struct analog_value {
    f32 Current;
    f32 Previous;
};

struct pad_state {
    analog_value StickX;        // 0x00
    analog_value StickY;        // 0x08
    analog_value CStickX;       // 0x10
    analog_value CStickY;       // 0x18
    analog_value TriggerL;      // 0x20
    analog_value TriggerR;      // 0x28
    u16 Buttons;                // 0x30
    u16 PreviousButtons;        // 0x32
    xbool Connected;            // 0x34
    s32 Error;                  // 0x38
    f32 EventStickX;            // 0x3C: from here to 0x57, the state of the last event taken from the queue
    f32 EventStickY;            // 0x40
    f32 EventCStickX;           // 0x44
    f32 EventCStickY;           // 0x48
    f32 EventTriggerL;          // 0x4C
    f32 EventTriggerR;          // 0x50
    u16 EventButtons;           // 0x54
    u16 Debounce;               // 0x56
    f32 RumbleIntensity;        // 0x58
    f64 RumbleStart;            // 0x60
    f64 RumbleDuration;         // 0x68
    f64 RumbleCharge;           // 0x70
    xbool RumbleActive;         // 0x78
    xbool RumblePaused;         // 0x7C
    xbool RumbleMotorOn;        // 0x80
    f32 AnalogZ;                // 0x84
    f32 AnalogR;                // 0x88
    f32 AnalogL;                // 0x8C
    f32 AnalogA;                // 0x90
    f32 AnalogB;                // 0x94
    f32 AnalogX;                // 0x98
    f32 AnalogY;                // 0x9C
    s32 unknownA0[6];
};

extern "C" {
extern xbool _Initialized;
extern s32 s_EventSequence __asm__("lbl_8029CA24");
extern f32 s_DeadZone __asm__("lbl_8029CA28");
extern f32 s_Saturation __asm__("lbl_8029CA2C");
extern PADStatus s_PadStatus[MAX_PADS] __asm__("lbl_802D6168");
extern pad_state s_PadState[MAX_PADS] __asm__("lbl_802D6198");

int PADReset(u32 mask) __asm__("PADReset");
int PADRecalibrate(u32 mask) __asm__("PADRecalibrate");
int PADInit(void) __asm__("PADInit");
u32 PADRead(PADStatus*) __asm__("PADRead");
void PADControlMotor(int channel, u32 command) __asm__("PADControlMotor");
void PADSetSpec(u32 spec) __asm__("PADSetAnalogMode");

#define PAD_MOTOR_STOP 0
#define PAD_MOTOR_RUMBLE 1
#define PAD_MOTOR_STOP_HARD 2

void INPUT_UpdateConnections__Fv(void);                                 // CheckConnections
void INPUT_ReadPad__Fi(s32 port);                             // ReadPad
void INPUT_UpdateRumble__Fid(s32 port, f64 now);                    // UpdateRumble
void INPUT_ApplyEvent__FP11input_event(input_event* event);                   // UpdateState
f32 INPUT_GetLocatorX__Fss(s16 port, s16 gadget);                  // INPUT_GetLocatorX
void INPUT_CheckDevices__Fv(void);                                 // INPUT_Update
void INPUT_ClearDebounce__Fv(void);                                 // INPUT_ClearDebounce
int INPUT_GetButton__Fss(s16 port, s16 gadget);                  // INPUT_GetButton
f32 INPUT_GetLocatorY__Fss(s16 port, s16 gadget);                  // INPUT_GetLocatorY
void INPUT_RumblePlay__Fiff(s32 port, f32 intensity, f32 duration);    // RumbleStart
void INPUT_RumbleStop__Fi(s32 port);                             // RumbleStop
void INPUT_RumblePause__Fi(s32 port);                             // RumblePause
void INPUT_RumbleResume__Fi(s32 port);                             // RumbleResume
f32 INPUT_GetRumbleIntensity__Fi(s32 port);                              // RumbleGetIntensity
void INPUT_QueueButtonEvent__Fsii(s16 port, s32 button, xbool down);     // QueueButton
void INPUT_QueueStickEvent__Fssff(s16 port, s16 gadget, f32 x, f32 y);   // QueueStick
void INPUT_QueueAnalogEvent__Fssf(s16 port, s16 gadget, f32 value);      // QueueAnalog
void INPUT_QueueConnectEvent__Fs(s16 port);                             // QueueConnect
void INPUT_QueueDisconnectEvent__Fs(s16 port);                             // QueueDisconnect
}

f64 x_GetTime(void);
int x_printf(const char* format, ...);
void* x_memset(void*, int, int);
int INPUT_InitModule(void);
void INPUT_KillModule(void);
int INPUT_GetNextEvent(input_event& event);

// Stand-in, approved by the project owner on 2026-12-22. Retail keeps the trace of a removed call for one other
// pad error in INPUT_UpdateConnections__Fv. Most likely it was a debug message that the release build emptied. The name, and the
// choice of -2 (not ready) over -3 (transfer), are guesses: both give the same code.
static inline void ReportPadError(s32 port, s32 err)
{
}

// 0x80006DD4
// Name INFERRED (not recovered): describes what the code does.
void INPUT_UpdateConnections__Fv(void)
{
    u32 resetMask = 0;
    for (s32 i = 0; i < MAX_PADS; i++)
    {
        u32 bit = 0x80000000 >> i;
        if (s_PadStatus[i].err == 0)
        {
            if (!s_PadState[i].Connected)
            {
                x_printf("PAD CONNECT: %d\n", i);
                s_PadState[i].Connected = 1;
                INPUT_QueueConnectEvent__Fs(i);
            }
        }
        else if (s_PadStatus[i].err == -1)
        {
            resetMask |= bit;
            if (s_PadState[i].Connected)
            {
                x_printf("PAD DISCONNECT: %d\n", i);
                x_memset(&s_PadState[i], 0, sizeof(pad_state));
                s_PadState[i].Connected = 0;
                INPUT_QueueDisconnectEvent__Fs(i);
            }
        }
        else if (s_PadStatus[i].err == -2)
        {
            ReportPadError(i, s_PadStatus[i].err);
        }
        s_PadState[i].Error = s_PadStatus[i].err;
    }
    if (resetMask)
        PADReset(resetMask);
}

// Removes the dead zone and scales the rest to 0..1, keeping the sign.
static inline f32 ApplyDeadZone(f32 value)
{
    f32 size = value;
    if (value <= s_DeadZone && value >= -s_DeadZone)
        return 0.0f;
    if (value >= s_Saturation)
        return 1.0f;
    if (value <= -s_Saturation)
        return -1.0f;
    f32 sign = value >= 0.0f ? 1.0f : -1.0f;
    if (value < 0.0f)
        size = -value;
    return sign * (size - s_DeadZone) / (s_Saturation - s_DeadZone);
}

static inline f32 NormalizeStick(const s8& value)
{
    f32 result;
    if (value >= 0)
        result = (f32)value / 85.0f;
    else
        result = -(f32)value / -85.0f;
    return ApplyDeadZone(result);
}

static inline f32 NormalizeCStick(const s8& value)
{
    f32 result;
    if (value >= 0)
        result = (f32)value / 75.0f;
    else
        result = -(f32)value / -75.0f;
    return ApplyDeadZone(result);
}

// 0x80006EF4: read one pad and queue an event for each change
// Name INFERRED (not recovered): describes what the code does.
void INPUT_ReadPad__Fi(s32 port)
{
    pad_state& state = s_PadState[port];
    PADStatus& status = s_PadStatus[port];
    if (!state.Connected)
        return;

    state.Buttons = status.button;
    if (state.Buttons != state.PreviousButtons)
    {
        u16 changed = state.PreviousButtons ^ state.Buttons;
        s32 i = 0;
        while (changed)
        {
            if (changed & 1)
            {
                s32 gadget = i + INPUT_GCN_BUTTONS;
                switch (gadget)
                {
                case INPUT_GCN_R:
                case INPUT_GCN_L:
                    break;      // the analog values of the triggers decide these, see below
                default:
                    INPUT_QueueButtonEvent__Fsii(port, i, (state.Buttons >> i) & 1);
                    break;
                }
                switch (gadget)
                {
                case INPUT_GCN_Z:
                    state.AnalogZ = (state.Buttons >> i) & 1;
                    INPUT_QueueAnalogEvent__Fssf(port, INPUT_GCN_ANALOG_Z, state.AnalogZ);
                    break;
                case INPUT_GCN_R:
                    state.AnalogR = (state.Buttons >> i) & 1;
                    INPUT_QueueAnalogEvent__Fssf(port, INPUT_GCN_ANALOG_R, state.AnalogR);
                    break;
                case INPUT_GCN_L:
                    state.AnalogL = (state.Buttons >> i) & 1;
                    INPUT_QueueAnalogEvent__Fssf(port, INPUT_GCN_ANALOG_L, state.AnalogL);
                    break;
                case INPUT_GCN_A:
                    state.AnalogA = (state.Buttons >> i) & 1;
                    INPUT_QueueAnalogEvent__Fssf(port, INPUT_GCN_ANALOG_A, state.AnalogA);
                    break;
                case INPUT_GCN_B:
                    state.AnalogB = (state.Buttons >> i) & 1;
                    INPUT_QueueAnalogEvent__Fssf(port, INPUT_GCN_ANALOG_B, state.AnalogB);
                    break;
                case INPUT_GCN_X:
                    state.AnalogX = (state.Buttons >> i) & 1;
                    INPUT_QueueAnalogEvent__Fssf(port, INPUT_GCN_ANALOG_X, state.AnalogX);
                    break;
                case INPUT_GCN_Y:
                    state.AnalogY = (state.Buttons >> i) & 1;
                    INPUT_QueueAnalogEvent__Fssf(port, INPUT_GCN_ANALOG_Y, state.AnalogY);
                    break;
                }
            }
            i++;
            changed >>= 1;
        }
    }

    state.StickX.Current = NormalizeStick(status.stickX);
    state.StickY.Current = NormalizeStick(status.stickY);
    state.CStickX.Current = NormalizeCStick(status.substickX);
    state.CStickY.Current = NormalizeCStick(status.substickY);
    state.TriggerL.Current = ApplyDeadZone((f32)status.triggerL / 215.0f);
    state.TriggerR.Current = ApplyDeadZone((f32)status.triggerR / 223.0f);

    if (state.StickX.Previous != state.StickX.Current || state.StickY.Previous != state.StickY.Current)
        INPUT_QueueStickEvent__Fssff(port, INPUT_GCN_STICK, state.StickX.Current, state.StickY.Current);
    if (state.CStickX.Previous != state.CStickX.Current || state.CStickY.Previous != state.CStickY.Current)
        INPUT_QueueStickEvent__Fssff(port, INPUT_GCN_CSTICK, state.CStickX.Current, state.CStickY.Current);

    if (state.TriggerL.Previous != state.TriggerL.Current)
    {
        INPUT_QueueAnalogEvent__Fssf(port, INPUT_GCN_L, state.TriggerL.Current);
        if (state.TriggerL.Previous < 0.08f && state.TriggerL.Current >= 0.08f)
            INPUT_QueueButtonEvent__Fsii(port, INPUT_GCN_L - INPUT_GCN_BUTTONS, 1);
        else if (state.TriggerL.Previous >= 0.08f && state.TriggerL.Current < 0.08f)
            INPUT_QueueButtonEvent__Fsii(port, INPUT_GCN_L - INPUT_GCN_BUTTONS, 0);
    }
    if (state.TriggerR.Previous != state.TriggerR.Current)
    {
        INPUT_QueueAnalogEvent__Fssf(port, INPUT_GCN_R, state.TriggerR.Current);
        if (state.TriggerR.Previous < 0.08f && state.TriggerR.Current >= 0.08f)
            INPUT_QueueButtonEvent__Fsii(port, INPUT_GCN_R - INPUT_GCN_BUTTONS, 1);
        else if (state.TriggerR.Previous >= 0.08f && state.TriggerR.Current < 0.08f)
            INPUT_QueueButtonEvent__Fsii(port, INPUT_GCN_R - INPUT_GCN_BUTTONS, 0);
    }

    state.StickX.Previous = state.StickX.Current;
    state.StickY.Previous = state.StickY.Current;
    state.CStickX.Previous = state.CStickX.Current;
    state.CStickY.Previous = state.CStickY.Current;
    state.TriggerL.Previous = state.TriggerL.Current;
    state.TriggerR.Previous = state.TriggerR.Current;
    state.PreviousButtons = state.Buttons;
}

// 0x80007A64: the motor is only on or off, so weaker rumbles switch it on for a part of the time
// Name INFERRED (not recovered): describes what the code does.
void INPUT_UpdateRumble__Fid(s32 port, f64 now)
{
    pad_state& state = s_PadState[port];
    if (!state.Connected)
        return;

    xbool stop = 0;
    if (state.RumbleIntensity > 0.0f)
    {
        const f32 updateTime = 0.04f;       // seconds between two calls
        if (state.RumblePaused)
            stop = 1;
        else if (!state.RumbleMotorOn)
        {
            if (state.RumbleCharge <= 0.0)
            {
                PADControlMotor(port, PAD_MOTOR_RUMBLE);
                state.RumbleMotorOn = 1;
                state.RumbleCharge = updateTime;
            }
            else
                state.RumbleCharge -= state.RumbleIntensity * updateTime;
        }
        else if (now - state.RumbleStart >= state.RumbleDuration)
        {
            state.RumbleIntensity = 0.0f;
            stop = 1;
            state.RumbleCharge = 0.0;
            state.RumblePaused = 0;
            state.RumbleActive = 0;
        }
        else if (state.RumbleCharge <= 0.0)
        {
            state.RumbleCharge = updateTime;
            stop = 1;
        }
        else
            state.RumbleCharge -= (1.0 - state.RumbleIntensity) * updateTime;
    }
    else if (state.RumbleMotorOn)
        stop = 1;

    if (stop)
    {
        if (state.RumbleActive)
            PADControlMotor(port, PAD_MOTOR_STOP);
        else
            PADControlMotor(port, PAD_MOTOR_STOP_HARD);
        state.RumbleMotorOn = 0;
    }
}

// 0x80007C00: apply a queued event to the state that the game reads
// Name INFERRED (not recovered): describes what the code does.
void INPUT_ApplyEvent__FP11input_event(input_event* event)
{
    pad_state& state = s_PadState[event->port];
    if (event->type == EVENT_DIGITAL)
    {
        u16 mask = 1 << (event->gadget - INPUT_GCN_BUTTONS);
        if (event->state == 1)
        {
            if (state.EventButtons & mask)
                state.Debounce &= ~mask;
            else
                state.Debounce |= mask;
            state.EventButtons |= mask;
        }
        else
        {
            state.Debounce &= ~mask;
            state.EventButtons &= ~mask;
        }
    }
    else if (event->type == EVENT_ANALOG2)
    {
        if (event->gadget == INPUT_GCN_STICK)
        {
            state.EventStickX = event->x;
            state.EventStickY = event->y;
        }
        else if (event->gadget == INPUT_GCN_CSTICK)
        {
            state.EventCStickX = event->x;
            state.EventCStickY = event->y;
        }
    }
    else if (event->type == EVENT_ANALOG)
    {
        if (event->gadget == INPUT_GCN_L)
            state.EventTriggerL = event->x;
        else if (event->gadget == INPUT_GCN_R)
            state.EventTriggerR = event->x;
    }
}

// 0x80007D0C
f32 INPUT_GetLocatorX__Fss(s16 port, s16 gadget)
{
    if (port < 0 || port >= MAX_PADS)
        return 0.0f;
    pad_state& state = s_PadState[port];
    switch (gadget)
    {
    case INPUT_GCN_STICK: return state.EventStickX;
    case INPUT_GCN_CSTICK: return state.EventCStickX;
    case INPUT_GCN_L: return state.EventTriggerL;
    case INPUT_GCN_R: return state.EventTriggerR;
    case INPUT_GCN_ANALOG_Z: return state.AnalogZ;
    case INPUT_GCN_ANALOG_R: return state.AnalogR;
    case INPUT_GCN_ANALOG_L: return state.AnalogL;
    case INPUT_GCN_ANALOG_A: return state.AnalogA;
    case INPUT_GCN_ANALOG_B: return state.AnalogB;
    case INPUT_GCN_ANALOG_X: return state.AnalogX;
    case INPUT_GCN_ANALOG_Y: return state.AnalogY;
    }
    return 0.0f;
}

// 0x80007E0C
int INPUT_InitModule(void)
{
    _Initialized = 1;
    INPUTQ_InitModule();
    PADSetSpec(3);
    PADInit();
    PADRecalibrate(0xF0000000);
    x_memset(s_PadState, 0, sizeof(s_PadState));
    return 1;
}

// 0x80007E64
void INPUT_KillModule(void)
{
    _Initialized = 0;
    INPUTQ_KillModule();
}

// 0x80007E90
void INPUT_CheckDevices__Fv(void)
{
    PADRead(s_PadStatus);
    f64 now = x_GetTime();
    for (s32 i = 0; i < MAX_PADS; i++)
    {
        INPUT_ReadPad__Fi(i);
        INPUT_UpdateRumble__Fid(i, now);
    }
    INPUT_UpdateConnections__Fv();
}

// 0x80007EF8
int INPUT_GetNextEvent(input_event& event)
{
    if (INPUTQ_GetNEvents() == 0)
        return 0;
    int result = INPUTQ_DeQueue(event);
    INPUT_ApplyEvent__FP11input_event(&event);
    return result;
}

// 0x80007F48
void INPUT_ClearDebounce__Fv(void)
{
    for (s32 i = 0; i < MAX_PADS; i++)
        s_PadState[i].Debounce = 0;
}

// 0x80007F70
int INPUT_GetButton__Fss(s16 port, s16 gadget)
{
    if (port < 0 || port >= MAX_PADS)
        return 0;
    if (gadget <= INPUT_GCN_BTN_BEGIN)
        return 0;
    if (gadget > INPUT_GCN_BTN_LAST)
        return 0;
    return (s_PadState[port].EventButtons >> (gadget - INPUT_GCN_BUTTONS)) & 1;
}

// Constants of two functions that the original linker dropped as unused (a button as an analog value: 1 or 0?).
extern const f32 lbl_802580AC = 0.0f;
extern const f32 lbl_802580B0 = 1.0f;
extern const f32 lbl_802580B4 = 0.0f;
extern const f32 lbl_802580B8 = 1.0f;

// 0x80007FC0
f32 INPUT_GetLocatorY__Fss(s16 port, s16 gadget)
{
    if (port < 0 || port >= MAX_PADS)
        return 0.0f;
    pad_state& state = s_PadState[port];
    switch (gadget)
    {
    case INPUT_GCN_STICK: return state.EventStickY;
    case INPUT_GCN_CSTICK: return state.EventCStickY;
    }
    return 0.0f;
}

// Constant of a function that the original linker dropped as unused.
extern const f32 lbl_802580C0 = 0.0f;

// 0x80008018
void INPUT_RumblePlay__Fiff(s32 port, f32 intensity, f32 duration)
{
    if (port < 0 || port >= MAX_PADS)
        return;
    pad_state& state = s_PadState[port];
    if (intensity < 0.0f)
        intensity = 0.0f;
    else if (intensity > 1.0f)
        intensity = 1.0f;
    if (duration < 0.0f)
        duration = 0.0f;
    if (!state.RumbleActive)
        state.RumbleCharge = 0.0;
    state.RumbleIntensity = intensity;
    state.RumblePaused = 0;
    const f32 startupTime = 0.07f;
    state.RumbleStart = x_GetTime();
    state.RumbleDuration = duration + startupTime;
    state.RumbleActive = 1;
    if (intensity <= 0.0f)
        state.RumbleMotorOn = 1;
    else
        state.RumbleMotorOn = 0;
}

// 0x80008108
void INPUT_RumbleStop__Fi(s32 port)
{
    if (port < 0 || port >= MAX_PADS)
        return;
    pad_state& state = s_PadState[port];
    state.RumbleIntensity = 0.0f;
    state.RumblePaused = 0;
    state.RumbleStart = 0.0;
    state.RumbleDuration = 0.0;
    state.RumbleCharge = 0.0;
    state.RumbleActive = 0;
    state.RumbleMotorOn = 1;
}

// 0x80008158
void INPUT_RumblePause__Fi(s32 port)
{
    if (port < 0 || port >= MAX_PADS)
        return;
    pad_state& state = s_PadState[port];
    if (state.RumbleIntensity > 0.0f && !state.RumblePaused)
    {
        state.RumblePaused = 1;
        state.RumbleDuration = state.RumbleDuration - (x_GetTime() - state.RumbleStart);
    }
}

// 0x800081D4
void INPUT_RumbleResume__Fi(s32 port)
{
    if (port < 0 || port >= MAX_PADS)
        return;
    pad_state& state = s_PadState[port];
    if (state.RumbleIntensity > 0.0f && state.RumblePaused)
    {
        state.RumblePaused = 0;
        state.RumbleMotorOn = 0;
        state.RumbleStart = x_GetTime();
        state.RumbleCharge = 0.0;
    }
}

// 0x80008250
// Name INFERRED (not recovered): describes what the code does.
f32 INPUT_GetRumbleIntensity__Fi(s32 port)
{
    return s_PadState[port].RumbleIntensity;
}

// 0x80008268
// Name INFERRED (not recovered): describes what the code does.
void INPUT_QueueButtonEvent__Fsii(s16 port, s32 button, xbool down)
{
    input_event event;
    event.device = DEVICE_GCN_PAD;
    event.port = port;
    event.type = EVENT_DIGITAL;
    event.gadget = button + INPUT_GCN_BUTTONS;
    event.sort_key = s_EventSequence;
    event.state = down ? 1 : 0;
    event.x = 0.0f;
    event.y = 0.0f;
    INPUTQ_EnQueue(event);
    s_EventSequence++;
}

// 0x800082EC
// Name INFERRED (not recovered): describes what the code does.
void INPUT_QueueStickEvent__Fssff(s16 port, s16 gadget, f32 x, f32 y)
{
    input_event event;
    event.device = DEVICE_GCN_PAD;
    event.type = EVENT_ANALOG2;
    event.gadget = gadget;
    event.port = port;
    event.sort_key = s_EventSequence;
    event.state = 0;
    event.x = x;
    event.y = y;
    INPUTQ_EnQueue(event);
    s_EventSequence++;
}

// 0x80008358
// Name INFERRED (not recovered): describes what the code does.
void INPUT_QueueAnalogEvent__Fssf(s16 port, s16 gadget, f32 value)
{
    input_event event;
    event.device = DEVICE_GCN_PAD;
    event.type = EVENT_ANALOG;
    event.gadget = gadget;
    event.port = port;
    event.sort_key = s_EventSequence;
    event.state = 0;
    event.x = value;
    event.y = 0.0f;
    INPUTQ_EnQueue(event);
    s_EventSequence++;
}

// 0x800083CC
// Name INFERRED (not recovered): describes what the code does.
void INPUT_QueueConnectEvent__Fs(s16 port)
{
    input_event event;
    event.device = DEVICE_GCN_PAD;
    event.type = EVENT_MESSAGE;
    event.sort_key = s_EventSequence;
    event.gadget = INPUT_MSG_CONNECT;
    event.port = port;
    event.state = 0x184;
    event.x = 0.0f;
    event.y = 0.0f;
    INPUTQ_EnQueue(event);
    s_EventSequence++;
}

// 0x80008444
// Name INFERRED (not recovered): describes what the code does.
void INPUT_QueueDisconnectEvent__Fs(s16 port)
{
    input_event event;
    event.device = DEVICE_GCN_PAD;
    event.type = EVENT_MESSAGE;
    event.sort_key = s_EventSequence;
    event.gadget = INPUT_MSG_DISCONNECT;
    event.port = port;
    event.state = 0;
    event.x = 0.0f;
    event.y = 0.0f;
    INPUTQ_EnQueue(event);
    s_EventSequence++;
}
