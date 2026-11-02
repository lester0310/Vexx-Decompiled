// 0x80187A78: Record checkpoint anchor coordinates for respawn
extern "C" void fn_80187A78(void* player, const float* checkpointPos)
{
    char* p = static_cast<char*>(player);
    if (checkpointPos != 0)
    {
        *reinterpret_cast<float*>(p + 0x8E8) = checkpointPos[0];
        *reinterpret_cast<float*>(p + 0x8EC) = checkpointPos[1];
        *reinterpret_cast<float*>(p + 0x8F0) = checkpointPos[2];
    }
}
