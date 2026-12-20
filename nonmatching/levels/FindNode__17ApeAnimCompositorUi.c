/* FindNode__17ApeAnimCompositorUi -- 92 bytes. FE.REL 0x0E7F60 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x32; 4 of 23 words differ.
 * Prologue and call match. After the index test, the compiled code reloads
 * the items pointer into a different register than retail and consequently
 * shifts the scaled index and add registers. Mismatch class: register
 * allocation.
 *
 * Looks up an animation node by key in the compositor's embedded map,
 * caching the found index for the next lookup and returning the node, or
 * null when absent.
 *
 * Reopen by reading the items pointer into a local before the cache write
 * and indexing that local after the write, so the reload is a separate
 * value the compiler can place in the register retail uses. Computing the
 * scaled index earlier is not the lever, since the compiled code already
 * computes it before the cache store; only the final address add and the
 * reload remain to vary.
 */
struct ApeTBinMapEntry {
    unsigned int key;  /* 0x00 */
    void *value;       /* 0x04 */
};

struct ApeTBinMap {
    unsigned short count;             /* 0x00 */
    unsigned short capacity;          /* 0x02 */
    unsigned char pad_04[0x0C];       /* 0x04 */
    struct ApeTBinMapEntry *items;    /* 0x10 */
    int flags;                        /* 0x14 */
    unsigned char pad_18[0x04];       /* 0x18 */
    int lastIndex;                    /* 0x1C */
};

struct ApeAnimCompositor {
    unsigned char pad_00[0x50];
    struct ApeTBinMap nodes;          /* 0x50 */
};

extern int FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(struct ApeTBinMap *self,
                                                              const unsigned int *key,
                                                              int *index);

void *FindNode__17ApeAnimCompositorUi(struct ApeAnimCompositor *self, unsigned int key)
{
    struct ApeTBinMap *map = &self->nodes;
    int index = FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(map, &key, &map->lastIndex);

    if (index != -1) {
        map->lastIndex = index;
        return map->items[index].value;
    }
    return 0;
}
