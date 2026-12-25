// Memory buckets: heading and legend of the statistics (0x80208410-0x8020858C).
#include "bucket_stats.hpp"

extern "C" {
extern const char lbl_80289754[];  // "\n"
extern const char lbl_8028979C[];  // "+-...-+\n"
extern const char lbl_802897D4[];  // "| Detailed statistics for memory bucket allocations |\n"
extern const char lbl_8028980C[];  // "+----------------+\n"
extern const char lbl_80289820[];  // "| Memory buckets |\n"
extern const char lbl_80289834[];  // " Each item represents a single allocation, such as x_new CLink\n"
extern const char lbl_80289874[];  // " Each chunk is a contiguous set of items with %i bytes of overhead at the beginning.\n"
extern const char lbl_802898CC[];  // " Each bucket is a collection of chunks with %i bytes of overhead.\n"
extern const char lbl_80289910[];  // "Legend:\n"
extern const char lbl_8028991C[];  // " . Chunk is completely free\n"
extern const char lbl_8028993C[];  // " - Chunk is 50-99 percent free\n"
extern const char lbl_8028995C[];  // " / Chunk is 1-49 percent free\n"
extern const char lbl_8028997C[];  // " @ Chunk is completely used\n"
extern const char lbl_8028999C[];  // three lines with the names of the columns
extern const char lbl_802899E4[];
extern const char lbl_80289A2C[];

void ShowIntro__13CMemoryBucketFiPFPCc_v(int detailed, PrintFunction print) {
    print_function = print;
    if (detailed) {
        Print__FPCce(lbl_8028979C);
        Print__FPCce(lbl_802897D4);
        Print__FPCce(lbl_8028979C);
    } else {
        Print__FPCce(lbl_8028980C);
        Print__FPCce(lbl_80289820);
        Print__FPCce(lbl_8028980C);
        Print__FPCce(lbl_80289754);
        Print__FPCce(lbl_80289834);
        Print__FPCce(lbl_80289874, sizeof(BucketPage));
        Print__FPCce(lbl_802898CC, sizeof(MemoryBucket));
        Print__FPCce(lbl_80289754);
        Print__FPCce(lbl_80289910);
        Print__FPCce(lbl_8028991C);
        Print__FPCce(lbl_8028993C);
        Print__FPCce(lbl_8028995C);
        Print__FPCce(lbl_8028997C);
        Print__FPCce(lbl_80289754);
        Print__FPCce(lbl_8028999C);
        Print__FPCce(lbl_802899E4);
        Print__FPCce(lbl_80289A2C);
    }
    print_function = 0;
}
}
