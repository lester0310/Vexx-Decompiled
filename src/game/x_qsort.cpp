// x_files: sorting (0x80138938-0x80138D84). The functions have the shape of the qsort of 4.2BSD: quicksort down to
// four elements, then one insertion sort.

extern "C" {
extern void (*PTR_x_free_00384f48)(void* memory);

typedef int (*Compare)(const void* a, const void* b);

int QRecSize;      // size of an element
int QThresh;      // 4 elements: the smallest part to partition
int QMThresh;      // 6 elements: the smallest part with a median of three
Compare QCompare;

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
    QRecSize = size;
    QCompare = compare;
    QThresh = QRecSize * 4;
    QMThresh = QRecSize * 6;
    max = base + count * QRecSize;
    if (count >= 4) {
        PseudoQuickSort__FPUcPUc(base, max);
        hi = base + QThresh;
    } else {
        hi = max;
    }
    // The smallest element goes first, as a guard for the insertion sort.
    for (j = lo = base; (lo += QRecSize) < hi;)
        if (QCompare(j, lo) > 0)
            j = lo;
    if (j != base) {
        for (i = base, hi = base + QRecSize; i < hi;) {
            c = *j;
            *j++ = *i;
            *i++ = c;
        }
    }
    for (min = base; (hi = min += QRecSize) < max;) {
        do {
            hi -= QRecSize;
        } while (QCompare(hi, min) > 0);
        if ((hi += QRecSize) != min) {
            for (lo = min + QRecSize; --lo >= min;) {
                c = *lo;
                for (i = j = lo; (j -= QRecSize) >= hi; i = j)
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
        mid = i = base + QRecSize * (static_cast<unsigned int>(lo / QRecSize) >> 1);
        if (lo >= QMThresh) {
            j = QCompare((jj = base), i) > 0 ? jj : i;
            if (QCompare(j, (tmp = max - QRecSize)) > 0) {
                j = j == jj ? i : jj;
                if (QCompare(j, tmp) < 0)
                    j = tmp;
            }
            if (j != i) {
                ii = QRecSize;
                do {
                    c = *i;
                    *i++ = *j;
                    *j++ = c;
                } while (--ii);
            }
        }
        for (i = base, j = max - QRecSize;;) {
            while (i < mid && QCompare(i, mid) <= 0)
                i += QRecSize;
            while (j > mid) {
                if (QCompare(mid, j) <= 0) {
                    j -= QRecSize;
                    continue;
                }
                tmp = i + QRecSize;
                if (i == mid) {
                    mid = jj = j;
                } else {
                    jj = j;
                    j -= QRecSize;
                }
                goto swap;
            }
            if (i == mid) {
                break;
            } else {
                jj = mid;
                tmp = mid = i;
                j -= QRecSize;
            }
        swap:
            ii = QRecSize;
            do {
                c = *i;
                *i++ = *jj;
                *jj++ = c;
            } while (--ii);
            i = tmp;
        }
        i = (j = mid) + QRecSize;
        if ((lo = j - base) <= (hi = max - i)) {
            if (lo >= QThresh)
                PseudoQuickSort__FPUcPUc(base, j);
            base = i;
            lo = hi;
        } else {
            if (hi >= QThresh)
                PseudoQuickSort__FPUcPUc(i, max);
            max = j;
        }
    } while (lo >= QThresh);
}
}
