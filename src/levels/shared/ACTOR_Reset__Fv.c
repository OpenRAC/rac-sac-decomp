/* ACTOR_Reset__Fv -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears every live troupe, rebuilds the free chain of actor slots, marks
 * every slot's field at 0x10 as empty and clears the slot block.
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_09F780.c.
 */

extern void ACTOR_ClearTroupe__FP12ACTOR_Troupe(void *troupe);
extern void *memset(void *dst, int c, unsigned int n);

typedef struct ActorLink {
    char pad_00[4];             /* 0x00 */
    struct ActorLink *next;     /* 0x04 */
} ActorLink;

typedef struct ActorPool {
    char pad_00[4];             /* 0x00 */
    char *freeList;            /* 0x04: head of the free chain */
    char *nodes;                /* 0x08: first actor slot */
    int count;                  /* 0x0C: slots in the block */
    char pad_10[4];             /* 0x10 */
    char *memBuf;               /* 0x14 */
    unsigned int memSize;       /* 0x18 */
    ActorLink head;             /* 0x1C: list sentinel */
} ActorPool;

extern ActorPool D_L01_0031F560;

void ACTOR_Reset__Fv(void)
{
    char *p;
    char *last;
    char *end;
    char *q;

    while (D_L01_0031F560.head.next != &D_L01_0031F560.head)
        ACTOR_ClearTroupe__FP12ACTOR_Troupe(D_L01_0031F560.head.next);

    p = D_L01_0031F560.nodes;
    end = D_L01_0031F560.nodes + D_L01_0031F560.count * 0x1C;
    last = end - 0x1C;
    while (p != last) {
        *(char **)p = p + 0x1C;
        p = p + 0x1C;
    }
    *(char **)p = 0;

    D_L01_0031F560.freeList = D_L01_0031F560.nodes;

    q = D_L01_0031F560.nodes;
    end = D_L01_0031F560.nodes + D_L01_0031F560.count * 0x1C;
    while (q != end) {
        *(int *)(q + 0x10) = 0;
        q += 0x1C;
    }

    memset(D_L01_0031F560.memBuf, 0, D_L01_0031F560.memSize);
}
