extern "C" float fn_80159CFC(float alpha, float fadeRate)
{
    float res = alpha - fadeRate;
    return res > 0.0f ? res : 0.0f;
}
