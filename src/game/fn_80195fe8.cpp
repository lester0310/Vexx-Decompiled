extern "C" {
void fn_80181688(void*, int);

void fn_80195FE8(void* self)
{
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x8AC) = 2;
    fn_80181688(self, 2);
}
}
