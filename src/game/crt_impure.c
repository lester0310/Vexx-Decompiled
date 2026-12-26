// Vexx (GJXP51) - C runtime: the state of the library (newlib's impure.c)
// Owns .rodata 0x80258EDC-0x80258EE0, .data 0x802A470C-0x802A4A10 and .sdata 0x8031FFEC-0x8031FFF0. The file name is INFERRED from newlib.
// The fields that the game never uses are only counted here.
struct FileRecord { int words[24]; };
struct Reent {
    int error;                    // 0x000
    struct FileRecord* files[3];  // 0x004: input, output, errors
    int counter;                  // 0x010
    char emergency[28];           // 0x014
    int category;                 // 0x030
    const char* locale;           // 0x034
    int unused38[8];              // 0x038
    unsigned int nextRandom;      // 0x058
    int unused5C[98];             // 0x05C: the text of times, the functions for the end of the program, signals
    struct FileRecord records[3]; // 0x1E4
};
extern const char lbl_80258EDC[];
struct Reent impure_data = {0, {&impure_data.records[0], &impure_data.records[1], &impure_data.records[2]}, 0, "", 0, lbl_80258EDC, {0}, 1};
struct Reent* _impure_ptr __attribute__((section(".sdata"))) = &impure_data;
const char lbl_80258EDC[] = "C";
