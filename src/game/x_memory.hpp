#ifndef GAME_X_MEMORY_HPP
#define GAME_X_MEMORY_HPP
void *x_memcpy(void *destination, const void *source, int count);
extern "C" void *x_memcpy_pointer(void *destination, const void *source, int count);
void *x_memset(void *destination, int value, int count);
int x_memcmp(const void *left, const void *right, int count);
const char *x_strchr(const char *text, char value);
const char *x_strrchr(const char *text, int value);
char *x_strupr(char *text);
int x_toupper(int value);
int x_tolower(int value);
#endif
