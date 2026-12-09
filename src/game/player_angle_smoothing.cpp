extern "C" float lbl_8026D788;
extern "C" float lbl_8026D78C;
extern "C" const float lbl_8026D7A0;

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
// negative requested step count. The float arguments come first in the
// parameter list: their incoming-register copies then precede the pointer
// copy, which gives the retail prologue order. The local copy of `current`
// and the nested accumulate scope set the retail f30/f29 allocation of
// `fraction` and the comparison constant.
extern "C" void fn_80117474(float current, float target, float fraction, float* result, int steps)
{
    volatile char pad[32];
    int count = 1;
    float value = current;
    if (count < steps)
        count = steps;
    steps = count;
    if (steps > 0)
    {
        do
        {
            float difference = x_ModAngle2__Ff(target - value);
            if (difference == lbl_8026D7A0)
                break;
            do { value += difference * fraction; } while (0);
        } while (--steps > 0);
    }
    *result = value;
}
