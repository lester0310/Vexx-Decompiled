#ifndef GAME_X_STRING_HPP
#define GAME_X_STRING_HPP
int x_strlen(const char *text);
char *x_strcpy(char *destination, const char *source);
char *x_strncpy(char *destination, const char *source, unsigned int count);
char *x_strcat(char *destination, const char *source);
int x_strcmp(const char *left, const char *right);
int x_strncmp(const char *left, const char *right, int count);
int x_stricmp(const char *left, const char *right);
int x_strnicmp(const char *left, const char *right, int count);
#ifdef TARGET_GC
extern const unsigned char quickUpper[];
extern const unsigned char quickLower[];
#else
extern const unsigned char *quickUpper;
extern const unsigned char *quickLower;
#endif
const char *x_strstr(const char *text, const char *pattern);
#endif
