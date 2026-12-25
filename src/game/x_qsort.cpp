// x_files: sorting (0x80138938-0x80138D84). The functions have the shape of the qsort of 4.2BSD: quicksort down to
// four elements, then one insertion sort.

extern "C" {
extern void (*PTR_x_free_00384f48)(void* memory);

typedef int (*Compare)(const void* a, const void* b);

int lbl_8030AEE0;      // size of an element
int lbl_8030AEE4;      // 4 elements: the smallest part to partition
int lbl_8030AEE8;      // 6 elements: the smallest part with a median of three
Compare lbl_8030AEEC;

void PseudoQuickSort__FPUcPUc(char* base, char* max);
}

void operator delete[](void* memory) {
    PTR_x_free_00384f48(memory);
}

extern "C" {
// x_qsort
void x_qsort__FPCviiPFPCvPCv_i(void* data, int count, int size, Compare compare) {
    char* base = static_cast<char*>(data);
    unsigned char c;
    char *i, *j, *lo, *hi;
    char *min, *max;

    if (count <= 1)
        return;
    lbl_8030AEE0 = size;
    lbl_8030AEEC = compare;
    lbl_8030AEE4 = lbl_8030AEE0 * 4;
    lbl_8030AEE8 = lbl_8030AEE0 * 6;
    max = base + count * lbl_8030AEE0;
    if (count >= 4) {
        PseudoQuickSort__FPUcPUc(base, max);
        hi = base + lbl_8030AEE4;
    } else {
        hi = max;
    }
    // The smallest element goes first, as a guard for the insertion sort.
    for (j = lo = base; (lo += lbl_8030AEE0) < hi;)
        if (lbl_8030AEEC(j, lo) > 0)
            j = lo;
    if (j != base) {
        for (i = base, hi = base + lbl_8030AEE0; i < hi;) {
            c = *j;
            *j++ = *i;
            *i++ = c;
        }
    }
    for (min = base; (hi = min += lbl_8030AEE0) < max;) {
        do {
            hi -= lbl_8030AEE0;
        } while (lbl_8030AEEC(hi, min) > 0);
        if ((hi += lbl_8030AEE0) != min) {
            for (lo = min + lbl_8030AEE0; --lo >= min;) {
                c = *lo;
                for (i = j = lo; (j -= lbl_8030AEE0) >= hi; i = j)
                    *i = *j;
                *i = c;
            }
        }
    }
}

// Sorts [base, max) down to parts of less than four elements.
void PseudoQuickSort__FPUcPUc(char* base, char* max) {
    char c, *i, *j, *jj;
    int ii;
    char *mid, *tmp;
    int lo, hi;

    lo = max - base;
    do {
        mid = i = base + lbl_8030AEE0 * (static_cast<unsigned int>(lo / lbl_8030AEE0) >> 1);
        if (lo >= lbl_8030AEE8) {
            j = lbl_8030AEEC((jj = base), i) > 0 ? jj : i;
            if (lbl_8030AEEC(j, (tmp = max - lbl_8030AEE0)) > 0) {
                j = j == jj ? i : jj;
                if (lbl_8030AEEC(j, tmp) < 0)
                    j = tmp;
            }
            if (j != i) {
                ii = lbl_8030AEE0;
                do {
                    c = *i;
                    *i++ = *j;
                    *j++ = c;
                } while (--ii);
            }
        }
        for (i = base, j = max - lbl_8030AEE0;;) {
            while (i < mid && lbl_8030AEEC(i, mid) <= 0)
                i += lbl_8030AEE0;
            while (j > mid) {
                if (lbl_8030AEEC(mid, j) <= 0) {
                    j -= lbl_8030AEE0;
                    continue;
                }
                tmp = i + lbl_8030AEE0;
                if (i == mid) {
                    mid = jj = j;
                } else {
                    jj = j;
                    j -= lbl_8030AEE0;
                }
                goto swap;
            }
            if (i == mid) {
                break;
            } else {
                jj = mid;
                tmp = mid = i;
                j -= lbl_8030AEE0;
            }
        swap:
            ii = lbl_8030AEE0;
            do {
                c = *i;
                *i++ = *jj;
                *jj++ = c;
            } while (--ii);
            i = tmp;
        }
        i = (j = mid) + lbl_8030AEE0;
        if ((lo = j - base) <= (hi = max - i)) {
            if (lo >= lbl_8030AEE4)
                PseudoQuickSort__FPUcPUc(base, j);
            base = i;
            lo = hi;
        } else {
            if (hi >= lbl_8030AEE4)
                PseudoQuickSort__FPUcPUc(i, max);
            max = j;
        }
    } while (lo >= lbl_8030AEE4);
}
}
