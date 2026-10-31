extern "C" void x_to_lower__Q25x_std6stringFv(void *object)
{
    char *data = *static_cast<char **>(object);
    if (!data) return;
    char *cursor = data;
    unsigned char character = static_cast<unsigned char>(*cursor);
    if (!character) return;
    do {
        if (character >= 'A' && character <= 'Z')
            *cursor = static_cast<char>(character + 32);
        character = static_cast<unsigned char>(*++cursor);
    } while (character);
}
