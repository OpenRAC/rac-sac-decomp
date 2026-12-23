/* func_FE_0A9988 -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the heap segment that holds an address, and tells whether a segment
 * holds any of the heap's segment records.
 */

typedef struct MallocSegment {
    char *base;                     /* 0x00 */
    unsigned int size;              /* 0x04 */
    struct MallocSegment *next;     /* 0x08 */
    unsigned int sflags;            /* 0x0C */
} MallocSegment;

typedef struct MallocState {
    char pad_000[0x1B8];
    MallocSegment seg;              /* 0x1B8 */
} MallocState;

MallocSegment *func_FE_0A9988(MallocState *m, char *addr)
{
    MallocSegment *sp = &m->seg;

    for (;;) {
        if (addr >= sp->base && addr < sp->base + sp->size)
            return sp;
        if ((sp = sp->next) == 0)
            return 0;
    }
}

int func_FE_0A99CC(MallocState *m, MallocSegment *ss)
{
    MallocSegment *sp = &m->seg;

    for (;;) {
        if ((char *)sp >= ss->base && (char *)sp < ss->base + ss->size)
            return 1;
        if ((sp = sp->next) == 0)
            return 0;
    }
}
