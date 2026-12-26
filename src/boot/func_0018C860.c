/* func_0018C860 -- 1840 bytes.
 *
 * A function of the boot executable at 0x0018C860; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates a block of memory for a reentrancy context and returns its
 * address, or 0 when the heap cannot grow. The request is rounded to 16
 * bytes; an exactly fitting free chunk is taken first, then the last
 * remainder or a larger free chunk is split, and otherwise the block is cut
 * from the top chunk, which is extended when needed. The algorithm is that of
 * Doug Lea malloc 2.6.4 as in newlib libc/stdlib/mallocr.c, a version
 * released to the public domain.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/_malloc_r.c.
 */
typedef unsigned int u32;
typedef unsigned long u64;
typedef int s32;

typedef struct mc {
    u32 prev_size;
    u32 size;
    struct mc *fd;
    struct mc *bk;
} *mchunkptr;

extern void __malloc_lock(s32);
extern void __malloc_unlock(s32);
extern void func_0018C5F8(s32 reent_ptr, u32 size);
extern mchunkptr D_001CFC88[];

#define MINSIZE 16
#define BLOCKWIDTH 4
#define MAX_SMALLBIN 63
#define av_ D_001CFC88
#define bin_at(i) ((mchunkptr)((char *)&av_[2 * (i) + 2] - 8))
#define next_bin(b) ((mchunkptr)((char *)(b) + 8))
#define prev_bin(b) ((mchunkptr)((char *)(b) - 8))
#define top (bin_at(0)->fd)
#define last_remainder (bin_at(1))
#define binblocks (bin_at(0)->size)
#define chunksize(p) ((p)->size & ~3)
#define chunk_at_offset(p, s) ((mchunkptr)((char *)(p) + (s)))
#define set_inuse_bit_at_offset(p, s) (((mchunkptr)((char *)(p) + (s)))->size |= 1)
#define set_head(p, s) ((p)->size = (s))
#define set_foot(p, s) (((mchunkptr)((char *)(p) + (s)))->prev_size = (s))
#define size_difference(x, y) (((x) < (y)) ? -(long)((y) - (x)) : (long)((x) - (y)))
#define request2size(req) (((req) + 19 < 31) ? MINSIZE : (((req) + 19) & ~15))
#define unlink(P, BK, FD) \
    { \
        BK = P->bk; \
        FD = P->fd; \
        FD->bk = BK; \
        BK->fd = FD; \
    }
#define link_last_remainder(P) \
    { \
        last_remainder->fd = last_remainder->bk = P; \
        P->fd = P->bk = last_remainder; \
    }
#define clear_last_remainder (last_remainder->fd = last_remainder->bk = last_remainder)
#define smallbin_index(sz) (((u32)(sz)) >> 3)
#define bin_index(sz) \
    (((((u32)(sz)) >> 9) == 0) ? (((u32)(sz)) >> 3) : \
     ((((u32)(sz)) >> 9) <= 4) ? 56 + (((u32)(sz)) >> 6) : \
     ((((u32)(sz)) >> 9) <= 20) ? 91 + (((u32)(sz)) >> 9) : \
     ((((u32)(sz)) >> 9) <= 84) ? 110 + (((u32)(sz)) >> 12) : \
     ((((u32)(sz)) >> 9) <= 340) ? 119 + (((u32)(sz)) >> 15) : \
     ((((u32)(sz)) >> 9) <= 1364) ? 124 + (((u32)(sz)) >> 18) : 126)
#define idx2binblock(ii) ((long)1 << ((ii) / BLOCKWIDTH))
#define mark_binblock(ii) (binblocks |= idx2binblock(ii))
#define frontlink(P, S, IDX, BK, FD) \
    { \
        if (S < 512) { \
            IDX = smallbin_index(S); \
            mark_binblock(IDX); \
            BK = bin_at(IDX); \
            FD = BK->fd; \
            P->bk = BK; \
            P->fd = FD; \
            FD->bk = BK->fd = P; \
        } else { \
            IDX = bin_index(S); \
            BK = bin_at(IDX); \
            FD = BK->fd; \
            if (FD == BK) { \
                mark_binblock(IDX); \
            } else { \
                while (FD != BK && S < chunksize(FD)) { \
                    FD = FD->fd; \
                } \
                BK = FD->bk; \
            } \
            P->bk = BK; \
            P->fd = FD; \
            FD->bk = BK->fd = P; \
        } \
    }

void *func_0018C860(s32 reent_ptr, u32 bytes)
{
    mchunkptr victim;
    u32 victim_size;
    s32 idx;
    mchunkptr bin;
    mchunkptr remainder;
    long remainder_size;
    s32 remainder_index;
    u64 block;
    s32 startidx;
    mchunkptr fwd;
    mchunkptr bck;
    mchunkptr q;
    u32 nb = request2size(bytes);

    __malloc_lock(reent_ptr);

    if (nb < 504) {
        idx = smallbin_index(nb);
        q = bin_at(idx);
        victim = q->bk;
        if (victim != q) {
            victim_size = chunksize(victim);
            unlink(victim, bck, fwd);
            set_inuse_bit_at_offset(victim, victim_size);
            __malloc_unlock(reent_ptr);
            return (char *)victim + 8;
        }
        idx += 2;
    } else {
        idx = bin_index(nb);
        bin = bin_at(idx);
        for (victim = bin->bk; victim != bin; victim = victim->bk) {
            victim_size = chunksize(victim);
            remainder_size = size_difference(victim_size, nb);
            if (remainder_size >= MINSIZE) {
                --idx;
                break;
            } else if (remainder_size >= 0) {
                unlink(victim, bck, fwd);
                set_inuse_bit_at_offset(victim, victim_size);
                __malloc_unlock(reent_ptr);
                return (char *)victim + 8;
            }
        }
        ++idx;
    }

    if ((victim = last_remainder->fd) != last_remainder) {
        victim_size = chunksize(victim);
        remainder_size = size_difference(victim_size, nb);
        if (remainder_size >= MINSIZE) {
            remainder = chunk_at_offset(victim, nb);
            set_head(victim, nb | 1);
            link_last_remainder(remainder);
            set_head(remainder, remainder_size | 1);
            set_foot(remainder, remainder_size);
            __malloc_unlock(reent_ptr);
            return (char *)victim + 8;
        }
        clear_last_remainder;
        if (remainder_size >= 0) {
            set_inuse_bit_at_offset(victim, victim_size);
            __malloc_unlock(reent_ptr);
            return (char *)victim + 8;
        }
        frontlink(victim, victim_size, remainder_index, bck, fwd);
    }

    if ((block = idx2binblock(idx)) <= binblocks) {
        if ((block & binblocks) == 0) {
            idx = (idx & ~(BLOCKWIDTH - 1)) + BLOCKWIDTH;
            block <<= 1;
            while ((block & binblocks) == 0) {
                idx += BLOCKWIDTH;
                block <<= 1;
            }
        }
        for (;;) {
            startidx = idx;
            q = bin = bin_at(idx);
            do {
                for (victim = bin->bk; victim != bin; victim = victim->bk) {
                    victim_size = chunksize(victim);
                    remainder_size = size_difference(victim_size, nb);
                    if (remainder_size >= MINSIZE) {
                        remainder = chunk_at_offset(victim, nb);
                        set_head(victim, nb | 1);
                        unlink(victim, bck, fwd);
                        link_last_remainder(remainder);
                        set_head(remainder, remainder_size | 1);
                        set_foot(remainder, remainder_size);
                        __malloc_unlock(reent_ptr);
                        return (char *)victim + 8;
                    } else if (remainder_size >= 0) {
                        set_inuse_bit_at_offset(victim, victim_size);
                        unlink(victim, bck, fwd);
                        __malloc_unlock(reent_ptr);
                        return (char *)victim + 8;
                    }
                }
                bin = next_bin(bin);
                if (idx < MAX_SMALLBIN) {
                    bin = next_bin(bin);
                    ++idx;
                }
            } while ((++idx & (BLOCKWIDTH - 1)) != 0);
            do {
                if ((startidx & (BLOCKWIDTH - 1)) == 0) {
                    binblocks &= ~block;
                    break;
                }
                --startidx;
                q = prev_bin(q);
            } while (q->fd == q);
            if ((block <<= 1) <= binblocks && block != 0) {
                while ((block & binblocks) == 0) {
                    idx += BLOCKWIDTH;
                    block <<= 1;
                }
            } else
                break;
        }
    }

    remainder_size = size_difference(chunksize(top), nb);
    if (chunksize(top) < nb || remainder_size < MINSIZE) {
        func_0018C5F8(reent_ptr, nb);
        remainder_size = size_difference(chunksize(top), nb);
        if (chunksize(top) < nb || remainder_size < MINSIZE) {
            __malloc_unlock(reent_ptr);
            return 0;
        }
    }
    victim = top;
    set_head(victim, nb | 1);
    top = chunk_at_offset(victim, nb);
    set_head(top, remainder_size | 1);
    __malloc_unlock(reent_ptr);
    return (char *)victim + 8;
}
