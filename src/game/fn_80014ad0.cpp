// Start of the source file that follows snapshot_effect.cpp: retail places
// these functions after that file's static initializer.
struct x_std_PlacementNewDummy {};

void* operator new(unsigned int size, x_std_PlacementNewDummy* p)
{
    return p;
}

void (*lbl_802E7E8C)(const char*);

extern "C" {

void fn_80014AD0(void (*fn)(const char*))
{
    lbl_802E7E8C = fn;
}

void (*fn_80014ADC(void))(const char*)
{
    return lbl_802E7E8C;
}

}
