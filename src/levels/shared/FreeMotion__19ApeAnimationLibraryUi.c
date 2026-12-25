/* FreeMotion__19ApeAnimationLibraryUi -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees the motion with the given hash and removes it from the library.
 */

typedef struct ApeAnimDef ApeAnimDef;

typedef struct DefEntry {
    unsigned int key;               /* 0x00 */
    ApeAnimDef *value;              /* 0x04 */
} DefEntry;

typedef struct DefMap {
    unsigned short count;           /* 0x00 */
    unsigned short capacity;        /* 0x02 */
    short itemSize;                 /* 0x04 */
    int field_08;                   /* 0x08 */
    const void *vtable;             /* 0x0C */
    DefEntry *items;                /* 0x10 */
    unsigned int flags;             /* 0x14 */
    int field_18;                   /* 0x18 */
    int cursor;                     /* 0x1C */
} DefMap;

typedef struct ApeAnimationLibrary {
    unsigned int hash;              /* 0x00 */
    DefMap motions;                 /* 0x04 */
} ApeAnimationLibrary;

extern int FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(DefMap *self, const unsigned int *key, int *index);
extern void Remove__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUi(DefMap *self, const unsigned int *key);
extern void _Free__6ApeMemPv10ApeMemPool(void *block, int pool);

static __inline__ unsigned char HasMotion(DefMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(map, key, &map->cursor);

    if (index < 0)
        return 0;
    map->cursor = index;
    return 1;
}

static __inline__ ApeAnimDef *FindMotion(DefMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(map, key, &map->cursor);

    if (index == -1)
        return 0;
    map->cursor = index;
    return map->items[index].value;
}

static __inline__ ApeAnimDef *GetMotion(ApeAnimationLibrary *self, unsigned int hash)
{
    if (!HasMotion(&self->motions, &hash)) {
        return 0;
    }
    return FindMotion(&self->motions, &hash);
}

void FreeMotion__19ApeAnimationLibraryUi(ApeAnimationLibrary *self, unsigned int hash)
{
    ApeAnimDef *def = GetMotion(self, hash);

    if (def != 0) {
        _Free__6ApeMemPv10ApeMemPool(def, 0);
        Remove__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUi(&self->motions, &hash);
    }
}
