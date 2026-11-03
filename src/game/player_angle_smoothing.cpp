// Smooth a scalar with at least one step and snap to the target when the
// remaining difference is smaller than the DOL threshold.
extern "C" float lbl_8026D788;
extern "C" float lbl_8026D78C;

extern "C" void fn_80117414(float* result, int steps, float current,
                            float target, float fraction)
{
    int count = 1;
    if (steps > count)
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
    if (steps < 1)
        steps = 1;
    while (steps-- > 0)
    {
        float difference = x_ModAngle2__Ff(target - current);
        if (difference == 0.0f)
            break;
        current += difference * fraction;
    }
    *result = current;
}
