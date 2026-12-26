// Vexx (GJXP51) - C runtime: the data of the "C" locale (newlib's locale.c)
// Owns .rodata 0x80258EA0-0x80258EDC and .sdata 0x8031FFD8-0x8031FFEC. The file name is INFERRED from newlib. Its functions,
// localeconv and _localeconv_r, are in crt_format.cpp. The game reads only __mb_cur_max and lconv.
struct LocaleConventions {
    const char* text[10];
    char numbers[8];
};
extern const char lbl_80258ED0[];
extern const char lbl_80258ED4[];
const struct LocaleConventions lconv = {
    {lbl_80258ED4, lbl_80258ED0, lbl_80258ED0, lbl_80258ED0, lbl_80258ED0, lbl_80258ED0, lbl_80258ED0, lbl_80258ED0, lbl_80258ED0, lbl_80258ED0},
    {-1, -1, -1, -1, -1, -1, -1, -1},
};
const char lbl_80258ED0[] = "";
const char lbl_80258ED4[] = ".";
const char lbl_80258ED8[] = "C";
#define SMALL_DATA __attribute__((section(".sdata")))
int __mb_cur_max SMALL_DATA = 1;       // __mb_cur_max
char lbl_8031FFDC[8] SMALL_DATA = "C"; // the locale of the characters, now and before (INFERRED, from newlib)
char lbl_8031FFE4[8] SMALL_DATA = "C";
