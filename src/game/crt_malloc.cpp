// Vexx (GJXP51) - C runtime: atexit and the heap allocator
// Range: 0x80152B44 - 0x80153704 (3008 bytes, 9 functions)
// newlib's atexit, sbrk and malloc (mallocr.c), built with the stock compiler. The allocator is Doug Lea's public
// domain malloc 2.6.4; the macro and variable names below are his. SN's library was built with small data; the section
// attributes give the same addressing under -G0.

#define SDATA __attribute__((section(".sdata")))
#define SBSS __attribute__((section(".sbss")))
extern "C" {
typedef unsigned int INTERNAL_SIZE_T;
typedef unsigned long POINTER_UINT;
struct _atexit { struct _atexit* _next; int _ind; void (*_fns[32])(void); };
struct _reent { int _errno; char unknown4[324]; struct _atexit* _atexit; struct _atexit _atexit0; };
struct malloc_chunk { INTERNAL_SIZE_T prev_size; INTERNAL_SIZE_T size; struct malloc_chunk* fd; struct malloc_chunk* bk; };
typedef struct malloc_chunk* mchunkptr;
typedef struct malloc_chunk* mbinptr;
struct mallinfo { int arena, ordblks, smblks, hblks, hblkhd, usmblks, fsmblks, uordblks, fordblks, keepcost; };
extern _reent* _impure_ptr SDATA;  // _impure_ptr
extern mbinptr __malloc_av_[];  // __malloc_av_
unsigned long __malloc_trim_threshold SDATA = 0x20000;  // __malloc_trim_threshold
unsigned long __malloc_top_pad SDATA = 0;  // __malloc_top_pad
char* __malloc_sbrk_base SDATA = (char*)-1;  // __malloc_sbrk_base
unsigned long __malloc_max_sbrked_mem SDATA = 0;  // __malloc_max_sbrked_mem
unsigned long __malloc_max_total_mem SDATA = 0;  // __malloc_max_total_mem
extern int errno SBSS;  // errno
void* malloc(unsigned int);
void* _malloc_r(_reent*, unsigned int);
void malloc_extend_top(_reent*, INTERNAL_SIZE_T);
char* _sbrk_r(_reent*, int);
void _free_r(_reent*, void*);
int _malloc_trim_r(_reent*, unsigned int);
void __malloc_lock(_reent*);
void __malloc_unlock(_reent*);
char* sbrk(int);  // _sbrk

#define av_ __malloc_av_
#define SIZE_SZ 4
#define MALLOC_ALIGNMENT 8
#define MALLOC_ALIGN_MASK 7
#define MINSIZE 16
#define PREV_INUSE 1
#define IS_MMAPPED 2
#define SIZE_BITS 3
#define chunk_at_offset(p, s) ((mchunkptr)(((char*)(p)) + (s)))
#define chunk2mem(p) ((void*)&(p)->fd)
#define mem2chunk(m) chunk_at_offset(m, -2*SIZE_SZ)
#define request2size(req) (((long)((req) + (SIZE_SZ + MALLOC_ALIGN_MASK)) < (long)(MINSIZE + MALLOC_ALIGN_MASK)) ? MINSIZE : (((req) + (SIZE_SZ + MALLOC_ALIGN_MASK)) & ~(MALLOC_ALIGN_MASK)))
#define prev_chunk(p) ((mchunkptr)(((char*)(p)) - ((p)->prev_size)))
#define prev_inuse(p) ((p)->size & PREV_INUSE)
#define inuse_bit_at_offset(p, s) (((mchunkptr)(((char*)(p)) + (s)))->size & PREV_INUSE)
#define set_inuse_bit_at_offset(p, s) (((mchunkptr)(((char*)(p)) + (s)))->size |= PREV_INUSE)
#define chunksize(p) ((p)->size & ~(SIZE_BITS))
#define set_head_size(p, s) ((p)->size = (((p)->size & PREV_INUSE) | (s)))
#define set_head(p, s) ((p)->size = (s))
#define set_foot(p, s) (((mchunkptr)((char*)(p) + (s)))->prev_size = (s))
#define bin_at(i) ((mbinptr)((char*)&(av_[2*(i) + 2]) - 2*SIZE_SZ))
// Every bin is empty at the start: it points to itself.
#define IAV(i) bin_at(i), bin_at(i)
#define IAV8(i) IAV(i), IAV(i + 1), IAV(i + 2), IAV(i + 3), IAV(i + 4), IAV(i + 5), IAV(i + 6), IAV(i + 7)
#define IAV32(i) IAV8(i), IAV8(i + 8), IAV8(i + 16), IAV8(i + 24)
mbinptr av_[258] = {0, 0, IAV32(0), IAV32(32), IAV32(64), IAV32(96)};
struct mallinfo __malloc_current_mallinfo = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};  // __malloc_current_mallinfo
#define next_bin(b) chunk_at_offset(b, 2*SIZE_SZ)
#define prev_bin(b) chunk_at_offset(b, -2*SIZE_SZ)
#define top (bin_at(0)->fd)
#define last_remainder (bin_at(1))
#define initial_top ((mchunkptr)(bin_at(0)))
#define first(b) ((b)->fd)
#define last(b) ((b)->bk)
#define bin_index(sz) \
(((((unsigned long)(sz)) >> 9) == 0) ? (((unsigned long)(sz)) >> 3) : \
 ((((unsigned long)(sz)) >> 9) <= 4) ? 56 + (((unsigned long)(sz)) >> 6) : \
 ((((unsigned long)(sz)) >> 9) <= 20) ? 91 + (((unsigned long)(sz)) >> 9) : \
 ((((unsigned long)(sz)) >> 9) <= 84) ? 110 + (((unsigned long)(sz)) >> 12) : \
 ((((unsigned long)(sz)) >> 9) <= 340) ? 119 + (((unsigned long)(sz)) >> 15) : \
 ((((unsigned long)(sz)) >> 9) <= 1364) ? 124 + (((unsigned long)(sz)) >> 18) : 126)
#define MAX_SMALLBIN_SIZE 512
#define SMALLBIN_WIDTH 8
#define smallbin_index(sz) (((unsigned long)(sz)) >> 3)
#define is_small_request(nb) (nb < MAX_SMALLBIN_SIZE - SMALLBIN_WIDTH)
#define BINBLOCKWIDTH 4
#define binblocks (bin_at(0)->size)
#define idx2binblock(ix) ((unsigned long)1 << (ix / BINBLOCKWIDTH))
#define mark_binblock(ii) (binblocks |= idx2binblock(ii))
#define clear_binblock(ii) (binblocks &= ~(idx2binblock(ii)))
#define frontlink(P, S, IDX, BK, FD) { \
  if (S < MAX_SMALLBIN_SIZE) { \
    IDX = smallbin_index(S); mark_binblock(IDX); BK = bin_at(IDX); FD = BK->fd; \
    P->bk = BK; P->fd = FD; FD->bk = BK->fd = P; \
  } else { \
    IDX = bin_index(S); BK = bin_at(IDX); FD = BK->fd; \
    if (FD == BK) mark_binblock(IDX); \
    else { while (FD != BK && S < chunksize(FD)) FD = FD->fd; BK = FD->bk; } \
    P->bk = BK; P->fd = FD; FD->bk = BK->fd = P; \
  } }
#define unlink(P, BK, FD) { BK = P->bk; FD = P->fd; FD->bk = BK; BK->fd = FD; }
#define link_last_remainder(P) { last_remainder->fd = last_remainder->bk = P; P->fd = P->bk = last_remainder; }
#define clear_last_remainder (last_remainder->fd = last_remainder->bk = last_remainder)
#define sbrked_mem (__malloc_current_mallinfo.arena)
#define MALLOC_LOCK __malloc_lock(reent_ptr)
#define MALLOC_UNLOCK __malloc_unlock(reent_ptr)
#define trim_threshold __malloc_trim_threshold
#define top_pad __malloc_top_pad
#define sbrk_base __malloc_sbrk_base
#define max_sbrked_mem __malloc_max_sbrked_mem
#define max_total_mem __malloc_max_total_mem
#define MORECORE(s) _sbrk_r(reent_ptr, (s))
#define malloc_getpagesize 4096

// 0x80152B44 (152 bytes): atexit
// Name from the official library, identified by use; not in the PS2 symbols.
int atexit(void (*fn)(void)) {
    register struct _atexit* p;
    if ((p = _impure_ptr->_atexit) == 0) _impure_ptr->_atexit = p = &_impure_ptr->_atexit0;
    if (p->_ind >= 32) {
        if ((p = (struct _atexit*)malloc(sizeof *p)) == 0) return -1;
        p->_ind = 0;
        p->_next = _impure_ptr->_atexit;
        _impure_ptr->_atexit = p;
    }
    p->_fns[p->_ind++] = fn;
    return 0;
}

// 0x80152BDC (40 bytes): malloc
void* malloc(unsigned int nbytes) { return _malloc_r(_impure_ptr, nbytes); }

// 0x80152C04 (456 bytes): malloc_extend_top
void malloc_extend_top(_reent* reent_ptr, INTERNAL_SIZE_T nb) {
    char* brk;
    INTERNAL_SIZE_T front_misalign;
    INTERNAL_SIZE_T correction;
    char* new_brk;
    INTERNAL_SIZE_T top_size;
    mchunkptr old_top = top;
    INTERNAL_SIZE_T old_top_size = chunksize(old_top);
    char* old_end = (char*)(chunk_at_offset(old_top, old_top_size));
    INTERNAL_SIZE_T sbrk_size = nb + top_pad + MINSIZE;
    unsigned long pagesz = malloc_getpagesize;
    if (sbrk_base != (char*)(-1)) sbrk_size = (sbrk_size + (pagesz - 1)) & ~(pagesz - 1);
    brk = (char*)(MORECORE(sbrk_size));
    if (brk == (char*)(-1) || (brk < old_end && old_top != initial_top)) return;
    sbrked_mem += sbrk_size;
    if (brk == old_end) {
        top_size = sbrk_size + old_top_size;
        set_head(top, top_size | PREV_INUSE);
    } else {
        if (sbrk_base == (char*)(-1)) sbrk_base = brk;
        else sbrked_mem += brk - (char*)old_end;
        front_misalign = (POINTER_UINT)chunk2mem((mchunkptr)brk) & MALLOC_ALIGN_MASK;
        if (front_misalign > 0) {
            correction = (MALLOC_ALIGNMENT) - front_misalign;
            brk += correction;
        } else correction = 0;
        correction += pagesz - ((POINTER_UINT)(brk + sbrk_size) & (pagesz - 1));
        new_brk = (char*)(MORECORE(correction));
        if (new_brk == (char*)(-1)) return;
        sbrked_mem += correction;
        top = (mchunkptr)brk;
        top_size = new_brk - brk + correction;
        set_head(top, top_size | PREV_INUSE);
        if (old_top != initial_top) {
            if (old_top_size < MINSIZE) {
                set_head(top, PREV_INUSE);
                return;
            }
            old_top_size = (old_top_size - 3 * SIZE_SZ) & ~MALLOC_ALIGN_MASK;
            set_head_size(old_top, old_top_size);
            chunk_at_offset(old_top, old_top_size)->size = SIZE_SZ | PREV_INUSE;
            chunk_at_offset(old_top, old_top_size + SIZE_SZ)->size = SIZE_SZ | PREV_INUSE;
            if (old_top_size >= MINSIZE) _free_r(reent_ptr, chunk2mem(old_top));
        }
    }
    if ((unsigned long)sbrked_mem > (unsigned long)max_sbrked_mem) max_sbrked_mem = sbrked_mem;
    if ((unsigned long)sbrked_mem > (unsigned long)max_total_mem) max_total_mem = sbrked_mem;
}

// 0x80152DCC (1364 bytes): _malloc_r
void* _malloc_r(_reent* reent_ptr, unsigned int bytes) {
    mchunkptr victim;
    INTERNAL_SIZE_T victim_size;
    int idx;
    mbinptr bin;
    mchunkptr remainder;
    long remainder_size;
    int remainder_index;
    unsigned long block;
    int startidx;
    mchunkptr fwd;
    mchunkptr bck;
    mbinptr q;
    INTERNAL_SIZE_T nb = request2size(bytes);
    MALLOC_LOCK;
    if (is_small_request(nb)) {
        idx = smallbin_index(nb);
        q = bin_at(idx);
        victim = last(q);
        if (victim == q) {
            q = next_bin(q);
            victim = last(q);
        }
        if (victim != q) {
            victim_size = chunksize(victim);
            unlink(victim, bck, fwd);
            set_inuse_bit_at_offset(victim, victim_size);
            MALLOC_UNLOCK;
            return chunk2mem(victim);
        }
        idx += 2;
    } else {
        idx = bin_index(nb);
        bin = bin_at(idx);
        for (victim = last(bin); victim != bin; victim = victim->bk) {
            victim_size = chunksize(victim);
            remainder_size = victim_size - nb;
            if (remainder_size >= (long)MINSIZE) {
                --idx;
                break;
            } else if (remainder_size >= 0) {
                unlink(victim, bck, fwd);
                set_inuse_bit_at_offset(victim, victim_size);
                MALLOC_UNLOCK;
                return chunk2mem(victim);
            }
        }
        ++idx;
    }
    if ((victim = last_remainder->fd) != last_remainder) {
        victim_size = chunksize(victim);
        remainder_size = victim_size - nb;
        if (remainder_size >= (long)MINSIZE) {
            remainder = chunk_at_offset(victim, nb);
            set_head(victim, nb | PREV_INUSE);
            link_last_remainder(remainder);
            set_head(remainder, remainder_size | PREV_INUSE);
            set_foot(remainder, remainder_size);
            MALLOC_UNLOCK;
            return chunk2mem(victim);
        }
        clear_last_remainder;
        if (remainder_size >= 0) {
            set_inuse_bit_at_offset(victim, victim_size);
            MALLOC_UNLOCK;
            return chunk2mem(victim);
        }
        frontlink(victim, victim_size, remainder_index, bck, fwd);
    }
    if ((block = idx2binblock(idx)) <= binblocks) {
        if ((block & binblocks) == 0) {
            idx = (idx & ~(BINBLOCKWIDTH - 1)) + BINBLOCKWIDTH;
            block <<= 1;
            while ((block & binblocks) == 0) {
                idx += BINBLOCKWIDTH;
                block <<= 1;
            }
        }
        for (;;) {
            startidx = idx;
            q = bin = bin_at(idx);
            do {
                for (victim = last(bin); victim != bin; victim = victim->bk) {
                    victim_size = chunksize(victim);
                    remainder_size = victim_size - nb;
                    if (remainder_size >= (long)MINSIZE) {
                        remainder = chunk_at_offset(victim, nb);
                        set_head(victim, nb | PREV_INUSE);
                        unlink(victim, bck, fwd);
                        link_last_remainder(remainder);
                        set_head(remainder, remainder_size | PREV_INUSE);
                        set_foot(remainder, remainder_size);
                        MALLOC_UNLOCK;
                        return chunk2mem(victim);
                    } else if (remainder_size >= 0) {
                        set_inuse_bit_at_offset(victim, victim_size);
                        unlink(victim, bck, fwd);
                        MALLOC_UNLOCK;
                        return chunk2mem(victim);
                    }
                }
                bin = next_bin(bin);
            } while ((++idx & (BINBLOCKWIDTH - 1)) != 0);
            do {
                if ((startidx & (BINBLOCKWIDTH - 1)) == 0) {
                    binblocks &= ~block;
                    break;
                }
                --startidx;
                q = prev_bin(q);
            } while (first(q) == q);
            if ((block <<= 1) <= binblocks && (block != 0)) {
                while ((block & binblocks) == 0) {
                    idx += BINBLOCKWIDTH;
                    block <<= 1;
                }
            } else break;
        }
    }
    remainder_size = chunksize(top) - nb;
    if (chunksize(top) < nb || remainder_size < (long)MINSIZE) {
        malloc_extend_top(reent_ptr, nb);
        remainder_size = chunksize(top) - nb;
        if (chunksize(top) < nb || remainder_size < (long)MINSIZE) {
            MALLOC_UNLOCK;
            return 0;
        }
    }
    victim = top;
    set_head(victim, nb | PREV_INUSE);
    top = chunk_at_offset(victim, nb);
    set_head(top, remainder_size | PREV_INUSE);
    MALLOC_UNLOCK;
    return chunk2mem(victim);
}

// 0x80153320 (80 bytes): _sbrk_r
char* _sbrk_r(_reent* ptr, int incr) {
    char* ret;
    errno = 0;
    if ((ret = (char*)sbrk(incr)) == (void*)-1 && errno != 0) ptr->_errno = errno;
    return ret;
}

// 0x80153370 (656 bytes): _free_r
void _free_r(_reent* reent_ptr, void* mem) {
    mchunkptr p;
    INTERNAL_SIZE_T hd;
    INTERNAL_SIZE_T sz;
    int idx;
    mchunkptr next;
    INTERNAL_SIZE_T nextsz;
    INTERNAL_SIZE_T prevsz;
    mchunkptr bck;
    mchunkptr fwd;
    int islr;
    if (mem == 0) return;
    MALLOC_LOCK;
    p = mem2chunk(mem);
    hd = p->size;
    sz = hd & ~PREV_INUSE;
    next = chunk_at_offset(p, sz);
    nextsz = chunksize(next);
    if (next == top) {
        sz += nextsz;
        if ((hd & PREV_INUSE) == 0) {
            prevsz = p->prev_size;
            p = chunk_at_offset(p, -prevsz);
            sz += prevsz;
            unlink(p, bck, fwd);
        }
        set_head(p, sz | PREV_INUSE);
        top = p;
        if ((unsigned long)(sz) >= (unsigned long)trim_threshold) _malloc_trim_r(reent_ptr, top_pad);
        MALLOC_UNLOCK;
        return;
    }
    set_head(next, nextsz);
    islr = 0;
    if ((hd & PREV_INUSE) == 0) {
        prevsz = p->prev_size;
        p = chunk_at_offset(p, -prevsz);
        sz += prevsz;
        if (p->fd == last_remainder) islr = 1;
        else unlink(p, bck, fwd);
    }
    if ((inuse_bit_at_offset(next, nextsz)) == 0) {
        sz += nextsz;
        if (!islr && next->fd == last_remainder) {
            islr = 1;
            link_last_remainder(p);
        } else unlink(next, bck, fwd);
    }
    set_head(p, sz | PREV_INUSE);
    set_foot(p, sz);
    if (!islr) frontlink(p, sz, idx, bck, fwd);
    MALLOC_UNLOCK;
}

// 0x80153600 (252 bytes): _malloc_trim_r
int _malloc_trim_r(_reent* reent_ptr, unsigned int pad) {
    long top_size;
    long extra;
    char* current_brk;
    char* new_brk;
    unsigned long pagesz = malloc_getpagesize;
    MALLOC_LOCK;
    top_size = chunksize(top);
    extra = ((top_size - pad - MINSIZE + (pagesz - 1)) / pagesz - 1) * pagesz;
    if (extra < (long)pagesz) {
        MALLOC_UNLOCK;
        return 0;
    } else {
        current_brk = (char*)(MORECORE(0));
        if (current_brk != (char*)(top) + top_size) {
            MALLOC_UNLOCK;
            return 0;
        } else {
            new_brk = (char*)(MORECORE(-extra));
            if (new_brk == (char*)(-1)) {
                current_brk = (char*)(MORECORE(0));
                top_size = current_brk - (char*)top;
                if (top_size >= (long)MINSIZE) {
                    sbrked_mem = current_brk - sbrk_base;
                    set_head(top, top_size | PREV_INUSE);
                }
                MALLOC_UNLOCK;
                return 0;
            } else {
                set_head(top, (top_size - extra) | PREV_INUSE);
                sbrked_mem -= extra;
                MALLOC_UNLOCK;
                return 1;
            }
        }
    }
}

// 0x801536FC (4 bytes): __malloc_lock
void __malloc_lock(_reent*) {}

// 0x80153700 (4 bytes): __malloc_unlock
void __malloc_unlock(_reent*) {}
}
