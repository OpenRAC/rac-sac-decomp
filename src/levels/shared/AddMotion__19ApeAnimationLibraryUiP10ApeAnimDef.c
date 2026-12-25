/* AddMotion__19ApeAnimationLibraryUiP10ApeAnimDef -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a motion in the library under its hash, in place of the one that had it. The
 * retail code also looks the old motion up a second time and does not use it.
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
extern void Add__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiP10ApeAnimDef(DefMap *self, const unsigned int *key, ApeAnimDef *def);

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

void AddMotion__19ApeAnimationLibraryUiP10ApeAnimDef(ApeAnimationLibrary *self, unsigned int hash, ApeAnimDef *def)
{
    if (HasMotion(&self->motions, &hash)) {
        FindMotion(&self->motions, &hash);
        Remove__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUi(&self->motions, &hash);
    }
    Add__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiP10ApeAnimDef(&self->motions, &hash, def);
}
