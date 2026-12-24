/* func_0018C5F8 -- 612 bytes.
 *
 * A function of the boot executable at 0x0018C5F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Enlarges the heap so that its top chunk can hold a request. Asks the
 * system for whole pages, joins the new memory with the old top chunk when
 * it follows directly, otherwise aligns the start, makes a new top chunk and
 * frees the rest of the old one. Keeps the totals and their maximum values.
 * The algorithm is that of Doug Lea malloc 2.6.4 as in newlib
 * libc/stdlib/mallocr.c, a version released to the public domain.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ECD0A0.c.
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

struct mallinfo {
    int arena;
    int others[9];
};

extern mchunkptr D_001CFC88[];
extern u64 D_001D0098;
extern char *D_001D00A0;
extern u64 D_001D00A8;
extern u64 D_001D00B0;
extern struct mallinfo D_001D00B8;
extern void *func_0018F0C8(s32 reent_ptr, s32 size);
extern void func_0018CF90(s32 reent_ptr, void *mem);

#define MINSIZE 16
#define NO_MEMORY ((char *)-1)
#define av_ D_001CFC88
#define bin_at(i) ((mchunkptr)((char *)&av_[2 * (i) + 2] - 8))
#define initial_top (bin_at(0))
#define top (bin_at(0)->fd)
#define sbrked_mem (D_001D00B8.arena)
#define chunksize(p) ((p)->size & ~3)
#define chunk_at_offset(p, s) ((mchunkptr)((char *)(p) + (s)))
#define set_head(p, s) ((p)->size = (s))
#define set_head_size(p, s) ((p)->size = (((p)->size & 1) | (s)))

void func_0018C5F8(s32 reent_ptr, u32 nb)
{
    char *brk;
    char *new_brk;
    u32 front_misalign;
    u32 correction;
    u64 page_rest;
    u64 page = 4096;
    u32 top_size;
    mchunkptr old_top = top;
    u32 old_top_size = chunksize(old_top);
    char *old_end = (char *)chunk_at_offset(old_top, old_top_size);
    u32 sbrk_size = nb + D_001D0098 + MINSIZE;

    if (D_001D00A0 != NO_MEMORY)
        sbrk_size = (sbrk_size + (page - 1)) & ~(page - 1);
    brk = func_0018F0C8(reent_ptr, sbrk_size);
    if (brk == NO_MEMORY || (brk < old_end && old_top != initial_top))
        return;
    sbrked_mem += sbrk_size;
    if (brk == old_end) {
        top_size = sbrk_size + old_top_size;
        set_head(top, top_size | 1);
    } else {
        if (D_001D00A0 == NO_MEMORY)
            D_001D00A0 = brk;
        else
            sbrked_mem += brk - old_end;

        front_misalign = (u32)(brk + 8) & 15;
        if (front_misalign > 0) {
            correction = 16 - front_misalign;
            brk += correction;
        } else {
            correction = 0;
        }
        page_rest = page - ((u32)(brk + sbrk_size) & (page - 1));
        correction += page_rest;
        new_brk = func_0018F0C8(reent_ptr, correction);
        if (new_brk == NO_MEMORY)
            return;
        sbrked_mem += correction;
        top = (mchunkptr)brk;
        top_size = new_brk - brk + correction;
        set_head(top, top_size | 1);

        if (old_top != initial_top) {
            if (old_top_size < MINSIZE) {
                set_head(top, 1);
                return;
            }
            old_top_size = (old_top_size - 12) & ~15;
            set_head_size(old_top, old_top_size);
            chunk_at_offset(old_top, old_top_size)->size = 5;
            chunk_at_offset(old_top, old_top_size + 4)->size = 5;
            if (old_top_size >= MINSIZE)
                func_0018CF90(reent_ptr, (char *)old_top + 8);
        }
    }
    if (sbrked_mem > D_001D00A8)
        D_001D00A8 = sbrked_mem;
    if (sbrked_mem > D_001D00B0)
        D_001D00B0 = sbrked_mem;
}
