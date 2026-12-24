/* func_FE_0AA7C0 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The system allocation fallback of the heap, which has no memory source and
 * reports ENOMEM, followed by the walk that would release unused segments.
 * The parameters m and nb of the first function are ignored.
 */

#define ENOMEM 12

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

extern int func_FE_0A9A10(void);
extern int *__errno(void);

void *func_FE_0AA7C0(MallocState *m, unsigned int nb)
{
    func_FE_0A9A10();
    *__errno() = ENOMEM;
    return 0;
}

unsigned int func_FE_0AA7F0(MallocState *m)
{
    unsigned int released = 0;
    MallocSegment *sp = m->seg.next;

    while (sp != 0) {
        sp = sp->next;
    }
    return released;
}
