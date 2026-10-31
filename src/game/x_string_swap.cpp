extern "C" void swap__Q25x_std6stringFRQ25x_std6string(void *object, void *other)
{
    char *rhs = *static_cast<char **>(other);
    char *lhs = *static_cast<char **>(object);
    *static_cast<char **>(object) = rhs;
    *static_cast<char **>(other) = lhs;
}
