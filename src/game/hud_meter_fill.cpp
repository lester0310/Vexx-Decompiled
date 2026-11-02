extern "C" void fn_8015A23C(void* meterObj, float currentVal, float maxVal)
{
    if (meterObj != 0 && maxVal > 0.0f)
    {
        char* m = static_cast<char*>(meterObj);
        float fraction = currentVal / maxVal;
        if (fraction > 1.0f) fraction = 1.0f;
        if (fraction < 0.0f) fraction = 0.0f;
        *reinterpret_cast<float*>(m + 0x30) = fraction;
    }
}
