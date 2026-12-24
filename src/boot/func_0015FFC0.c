/* func_0015FFC0 -- 188 bytes.
 *
 * A function of the boot executable at 0x0015FFC0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Changes one of the tuning values of the allocator: -1 is the trim threshold,
 * -2 the granularity, which must be a power of two and at least the page size,
 * and -3 the size from which blocks are mapped. Returns 1 if the value was
 * taken, otherwise 0.
 * Follows mspace_mallopt and change_mparam of Doug Lea's malloc (dlmalloc) 2.8,
 * which its author released to the public domain.
 */

typedef struct Settings {
    unsigned int magic;          /* 0x00 */
    unsigned int pageSize;       /* 0x04 */
    unsigned int granularity;    /* 0x08 */
    unsigned int mapThreshold;   /* 0x0C */
    unsigned int trimThreshold;  /* 0x10 */
    int flags;                   /* 0x14 */
} Settings;

extern Settings *D_001B7E90;
extern int func_0015D730(void);

static __inline__ int ChangeSetting(int number, int value)
{
    unsigned int size = value;

    func_0015D730();
    switch (number) {
    case -1:
        D_001B7E90->trimThreshold = size;
        return 1;
    case -2:
        if (size >= D_001B7E90->pageSize && (size & (size - 1)) == 0) {
            D_001B7E90->granularity = size;
            return 1;
        }
        return 0;
    case -3:
        D_001B7E90->mapThreshold = size;
        return 1;
    default:
        return 0;
    }
}

int func_0015FFC0(int number, int value)
{
    return ChangeSetting(number, value);
}
