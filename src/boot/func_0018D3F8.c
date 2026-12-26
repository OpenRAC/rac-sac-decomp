/* func_0018D3F8 -- 1404 bytes.
 *
 * A function of the boot executable at 0x0018D3F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Changes the size of an allocated block for a reentrancy context and returns
 * its address, or 0 when no memory is left. A null block is simply allocated.
 * The chunk grows in place into a free chunk or the top chunk behind it, or
 * moves down into a free chunk in front of it; otherwise a new block is
 * allocated, the contents are copied and the old block is freed. Room left over
 * at the end is split off and freed. The algorithm is that of Doug Lea malloc
 * 2.6.4 as in newlib libc/stdlib/mallocr.c, a version released to the public
 * domain.
 */

typedef unsigned int u32;
typedef int s32;

typedef struct mc {
    u32 prev_size;
    u32 size;
    struct mc *fd;
    struct mc *bk;
} *mchunkptr;

extern void __malloc_lock(s32);
extern void __malloc_unlock(s32);
extern void *func_0018C860(s32 reent_ptr, u32 bytes);
extern void func_0018CF90(s32 reent_ptr, void *mem);
extern void *func_00184704(void *destination, const void *source, unsigned int size);
extern mchunkptr D_001CFC88[];

#define SIZE_SZ 4
#define MINSIZE 16
#define PREV_INUSE 1
#define av_ D_001CFC88
#define bin_at(i) ((mchunkptr)((char *)&av_[2 * (i) + 2] - 8))
#define top (bin_at(0)->fd)
#define chunk2mem(p) ((void *)((char *)(p) + 8))
#define mem2chunk(m) ((mchunkptr)((char *)(m) - 8))
#define chunksize(p) ((p)->size & ~3)
#define chunk_at_offset(p, s) ((mchunkptr)((char *)(p) + (s)))
#define next_chunk(p) ((mchunkptr)((char *)(p) + ((p)->size & ~PREV_INUSE)))
#define prev_chunk(p) ((mchunkptr)((char *)(p) - ((p)->prev_size)))
#define prev_inuse(p) ((p)->size & PREV_INUSE)
#define inuse(p) (next_chunk(p)->size & PREV_INUSE)
#define set_inuse_bit_at_offset(p, s) (chunk_at_offset(p, s)->size |= PREV_INUSE)
#define set_head(p, s) ((p)->size = (s))
#define set_head_size(p, s) ((p)->size = (((p)->size & PREV_INUSE) | (s)))
#define request2size(req) (((req) + 19 < 31) ? MINSIZE : (((req) + 19) & ~15))
#define unlink(P, BK, FD) \
    { \
        BK = P->bk; \
        FD = P->fd; \
        FD->bk = BK; \
        BK->fd = FD; \
    }
#define MALLOC_COPY(dest, src, nbytes) \
    do { \
        u32 mcsz = (nbytes); \
        if (mcsz <= 9 * sizeof(mcsz)) { \
            u32 *mcsrc = (u32 *)(src); \
            u32 *mcdst = (u32 *)(dest); \
            if (mcsz >= 5 * sizeof(mcsz)) { \
                *mcdst++ = *mcsrc++; \
                *mcdst++ = *mcsrc++; \
                if (mcsz >= 7 * sizeof(mcsz)) { \
                    *mcdst++ = *mcsrc++; \
                    *mcdst++ = *mcsrc++; \
                    if (mcsz >= 9 * sizeof(mcsz)) { \
                        *mcdst++ = *mcsrc++; \
                        *mcdst++ = *mcsrc++; \
                    } \
                } \
            } \
            *mcdst++ = *mcsrc++; \
            *mcdst++ = *mcsrc++; \
            *mcdst = *mcsrc; \
        } else \
            func_00184704(dest, src, mcsz); \
    } while (0)

void *func_0018D3F8(s32 reent_ptr, void *oldmem, u32 bytes)
{
    u32 nb;
    mchunkptr oldp;
    u32 oldsize;
    mchunkptr newp;
    u32 newsize;
    void *newmem;
    mchunkptr next;
    u32 nextsize;
    mchunkptr prev;
    u32 prevsize;
    mchunkptr remainder;
    u32 remainder_size;
    mchunkptr bck;
    mchunkptr fwd;

    if (oldmem == 0) {
        return func_0018C860(reent_ptr, bytes);
    }

    __malloc_lock(reent_ptr);

    newp = oldp = mem2chunk(oldmem);
    newsize = oldsize = chunksize(oldp);
    nb = request2size(bytes);

    if (oldsize < nb) {
        next = chunk_at_offset(oldp, oldsize);
        if (next == top || !inuse(next)) {
            nextsize = chunksize(next);
            if (next == top) {
                if (nextsize + newsize >= nb + MINSIZE) {
                    newsize += nextsize;
                    top = chunk_at_offset(oldp, nb);
                    set_head(top, (newsize - nb) | PREV_INUSE);
                    set_head_size(oldp, nb);
                    __malloc_unlock(reent_ptr);
                    return chunk2mem(oldp);
                }
            } else if (nextsize + newsize >= nb) {
                unlink(next, bck, fwd);
                newsize += nextsize;
                goto split;
            }
        } else {
            next = 0;
            nextsize = 0;
        }

        if (!prev_inuse(oldp)) {
            prev = prev_chunk(oldp);
            prevsize = chunksize(prev);
            if (next != 0) {
                if (next == top) {
                    if (nextsize + prevsize + newsize >= nb + MINSIZE) {
                        unlink(prev, bck, fwd);
                        newp = prev;
                        newsize += prevsize + nextsize;
                        newmem = chunk2mem(newp);
                        MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
                        top = chunk_at_offset(newp, nb);
                        set_head(top, (newsize - nb) | PREV_INUSE);
                        set_head_size(newp, nb);
                        __malloc_unlock(reent_ptr);
                        return newmem;
                    }
                } else if (nextsize + prevsize + newsize >= nb) {
                    unlink(next, bck, fwd);
                    unlink(prev, bck, fwd);
                    newp = prev;
                    newsize += nextsize + prevsize;
                    newmem = chunk2mem(newp);
                    MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
                    goto split;
                }
            }
            if (prev != 0 && prevsize + newsize >= nb) {
                unlink(prev, bck, fwd);
                newp = prev;
                newsize += prevsize;
                newmem = chunk2mem(newp);
                MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
                goto split;
            }
        }

        newmem = func_0018C860(reent_ptr, bytes);
        if (newmem == 0) {
            __malloc_unlock(reent_ptr);
            return 0;
        }
        newp = mem2chunk(newmem);
        if (newp == next_chunk(oldp)) {
            newsize += chunksize(newp);
            newp = oldp;
            goto split;
        }
        MALLOC_COPY(newmem, oldmem, oldsize - SIZE_SZ);
        func_0018CF90(reent_ptr, oldmem);
        __malloc_unlock(reent_ptr);
        return newmem;
    }

split:
    remainder_size = newsize - nb;
    if (remainder_size >= MINSIZE) {
        remainder = chunk_at_offset(newp, nb);
        set_head_size(newp, nb);
        set_head(remainder, remainder_size | PREV_INUSE);
        set_inuse_bit_at_offset(remainder, remainder_size);
        func_0018CF90(reent_ptr, chunk2mem(remainder));
    } else {
        set_head_size(newp, newsize);
        set_inuse_bit_at_offset(newp, newsize);
    }
    __malloc_unlock(reent_ptr);
    return chunk2mem(newp);
}
