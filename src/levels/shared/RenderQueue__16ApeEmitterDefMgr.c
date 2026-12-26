/* RenderQueue__16ApeEmitterDefMgr -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sorts the queued emitters, renders each one through the virtual render method
 * of its definition and empties the queue.
 */

struct ApeEmitterSubVt {
    char pad_00[0x18];
    short adjust;                   /* 0x18 */
    char pad_1A[2];
    int (*render)(void *self, void *entry, unsigned int a2, int a3);   /* 0x1C */
};

struct ApeEmitterSub {
    char pad_00[0x44];
    struct ApeEmitterSubVt *vt;     /* 0x44 */
};

struct ApeEmitterDefEntry {
    char pad_00[0x40];
    struct ApeEmitterSub *sub;      /* 0x40 */
    unsigned int a44;               /* 0x44 */
    unsigned int a48;               /* 0x48 */
    int a4C;                        /* 0x4C */
};

extern unsigned int D_FE_00251C20;
extern struct ApeEmitterDefEntry *D_FE_00251820[];
extern int func_FE_0B3B08(const void *a, const void *b);
extern void qsort(void *base, unsigned int count, unsigned int size,
                  int (*compare)(const void *a, const void *b));

void RenderQueue__16ApeEmitterDefMgr(void)
{
    unsigned int i;

    if (D_FE_00251C20 != 0) {
        qsort(D_FE_00251820, D_FE_00251C20, 4, func_FE_0B3B08);
        for (i = 0; i < D_FE_00251C20; i++) {
            struct ApeEmitterDefEntry *entry = D_FE_00251820[i];
            struct ApeEmitterSub *sub = entry->sub;

            sub->vt->render((char *)sub + sub->vt->adjust, entry, entry->a48, entry->a4C);
        }
        D_FE_00251C20 = 0;
    }
}

