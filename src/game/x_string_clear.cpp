extern "C" void clear__Q25x_std6stringFv(void *object)
{
    (*static_cast<char **>(object))[0] = 0;
    *reinterpret_cast<unsigned int *>(*static_cast<char **>(object) - 8) = 0;
}
