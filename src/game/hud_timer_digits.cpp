extern "C" void fn_8015A4EC(float totalSeconds, int* outMin, int* outSec)
{
    if (outMin != 0 && outSec != 0)
    {
        int sec = static_cast<int>(totalSeconds);
        *outMin = sec / 60;
        *outSec = sec % 60;
    }
}
