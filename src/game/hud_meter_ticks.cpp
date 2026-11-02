extern "C" void fn_8015A394(void* meterObj, int numTicks)
{
    if (meterObj != 0)
    {
        char* m = static_cast<char*>(meterObj);
        *reinterpret_cast<int*>(m + 0x34) = numTicks;
    }
}
