// NONMATCHING: 148/152 instructions (+16 bytes)
// BLOCKER: frame-size
// NOTES: `player_angle_smoothing` | `fn_80117414` OK; `fn_80117474` 148/152 | Target reserves 32 B of locals (frame 0x5

extern "C" float lbl_8026D788;
extern "C" float lbl_8026D78C;

extern "C" void fn_80117414(float* result, int steps, float current,
                            float target, float fraction)
{
    int count = 1;
    if (count < steps)
        count = steps;
    steps = count;
    while (steps > 0)
    {
        float difference = target - current;
        float distance = difference < lbl_8026D78C ? -difference : difference;
        if (distance < lbl_8026D788)
        {
            current = target;
            break;
        }
        current += difference * fraction;
        --steps;
    }
    *result = current;
}

extern "C" float x_ModAngle2__Ff(float angle);

// Smooth the shortest angular difference at least once, even for a zero or
// negative requested step count. The destination is the first argument.
extern "C" void fn_80117474(float* result, int steps, float current,
                            float target, float fraction)
{
    int count = 1;
    if (count < steps)
        count = steps;
    steps = count;
    do
    {
        float difference = x_ModAngle2__Ff(target - current);
        if (difference == 0.0f)
            break;
        current += difference * fraction;
    } while (--steps > 0);
    *result = current;
}
