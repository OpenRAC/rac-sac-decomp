/* ACTOR_PostInit__Fv -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the actor pool has a non-zero count and per-entry size, allocates
 * and clears the entry table and the shared buffer, links every entry to its
 * slice of the buffer, then resets the actors.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/ENGINE/actor/LEVEL_01_09F6A8.c.
 */

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, void *pool, int align);
extern void *memset(void *s, int c, unsigned int n);
extern void ACTOR_Reset__Fv(void);

struct ActorEnt {
    char pad_00[0xC];
    char *buf;                      /* 0x0C */
    char pad_10[0xC];
};

struct ActorPool {
    char flag;                      /* 0x00 */
    char pad_01[7];
    struct ActorEnt *ents;          /* 0x08 */
    int count;                      /* 0x0C */
    int per;                        /* 0x10 */
    char *buf;                      /* 0x14 */
    int total;                      /* 0x18 */
};

extern struct ActorPool D_L01_0031F560;

void ACTOR_PostInit__Fv(void)
{
    struct ActorPool *g = &D_L01_0031F560;
    int n = g->count;
    int m = g->per;

    if (n > 0 && m > 0) {
        struct ActorEnt *p;
        struct ActorEnt *end;
        char *b;
        int size = n * 0x1C;

        g->flag = 1;
        g->ents = _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 0x10);
        memset(g->ents, 0, size);
        g->total = m * n;
        g->buf = _Alloc__6ApeMemUi10ApeMemPooli(g->total, 0, 0x10);
        memset(g->buf, 0, g->total);
        b = g->buf;
        p = g->ents;
        end = (struct ActorEnt *)((char *)p + size);
        while (p != end) {
            p->buf = b;
            p++;
            b += m;
        }
        ACTOR_Reset__Fv();
    }
}
