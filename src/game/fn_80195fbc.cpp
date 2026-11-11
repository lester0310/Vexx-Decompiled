extern "C" {
void fn_80181688(void*, int);

void fn_80195FBC(void* self)
{
    *reinterpret_cast<int*>(static_cast<char*>(self) + 0x8AC) = 1;
    fn_80181688(self, 1);
}
}
