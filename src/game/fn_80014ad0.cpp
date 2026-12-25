// Start of the source file that follows snapshot_effect.cpp: retail places
// these functions after that file's static initializer.
struct x_std_PlacementNewDummy {};

void* operator new(unsigned int size, x_std_PlacementNewDummy* p)
{
    return p;
}

void (*the_print_function__13x_std_private)(const char*);

extern "C" {

void set_print_function__13x_std_privateFPFPCc_v(void (*fn)(const char*))
{
    the_print_function__13x_std_private = fn;
}

void (*print_function__13x_std_privateFv(void))(const char*)
{
    return the_print_function__13x_std_private;
}

}
