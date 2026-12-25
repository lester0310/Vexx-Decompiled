extern "C" {
void SetCurrentWalkAnim__13CPlayerObjectF13eMascotAIModei(void*, int);

void fn_80195FBC(void* self)
{
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x8AC) = 1;
    SetCurrentWalkAnim__13CPlayerObjectF13eMascotAIModei(self, 1);
}
}
