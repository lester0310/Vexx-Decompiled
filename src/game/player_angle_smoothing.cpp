// Smooth a scalar with at least one step and snap to the target when the
// remaining difference is smaller than the DOL threshold.
extern "C" void fn_80117414(float* result, int steps, float current,
                            float target, float fraction)
{
    if (steps < 1) steps = 1;
    while (steps-- > 0)
    {
        float difference = target - current;
        float distance = difference < 0.0f ? -difference : difference;
        if (distance < 0.001f)
        {
            current = target;
            break;
        }
        current += difference * fraction;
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
