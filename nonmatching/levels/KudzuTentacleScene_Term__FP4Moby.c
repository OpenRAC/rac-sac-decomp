/* KudzuTentacleScene_Term__FP4Moby -- 140 bytes. LEVEL23.REL 0x0C82D8 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x36; 8 of 35 words differ.
 * Loop structure, offsets and the final call match retail. The info pointer
 * is kept in v0 rather than v1, so the first hook's callee is loaded into
 * v1 where retail uses v0, and the second hook's callee is loaded into v1
 * where retail keeps it in a2. Mismatch class is register allocation inside
 * the loop body.
 *
 * Walks the child list in the scene's data block, calling each child's two
 * termination hooks (offset 0x24 then 0x14 of its info block) until the
 * list is empty, then calls LEVEL_DontRespawnMobyImmediate on the moby.
 *
 * Reopen by loading the second hook's function pointer into its own local
 * at the top of the loop body, before the first hook call, then re-measure
 * the callee registers at both hook calls. The attempt currently loads each
 * callee directly from the list element.
 */
extern void LEVEL_DontRespawnMobyImmediate__FP4Moby(void *moby);

struct KudzuElemInfo {
    char pad_00[0x10];
    short adjust10;                       /* 0x10 */
    char pad_12[0x14 - 0x12];
    void (*fn14)(void *self, void *moby); /* 0x14 */
    char pad_18[0x20 - 0x18];
    short adjust20;                       /* 0x20 */
    char pad_22[0x24 - 0x22];
    void (*fn24)(void *self, void *moby); /* 0x24 */
};

struct KudzuElem {
    char pad_00[0x08];
    struct KudzuElemInfo *info;           /* 0x08 */
};

struct KudzuData {
    char pad_00[0xD4];
    struct KudzuElem *list;               /* 0xD4 */
};

struct KudzuMoby {
    char pad_00[0x58];
    struct KudzuData *data;               /* 0x58 */
};

void KudzuTentacleScene_Term__FP4Moby(struct KudzuMoby *self)
{
    struct KudzuData *d = self->data;
    struct KudzuElem **listp = &d->list;
    struct KudzuElem *e;

    while (*listp != 0) {
        e = *listp;
        e->info->fn24((char *)e + e->info->adjust20, self);
        e->info->fn14((char *)e + e->info->adjust10, self);
    }
    LEVEL_DontRespawnMobyImmediate__FP4Moby(self);
}
