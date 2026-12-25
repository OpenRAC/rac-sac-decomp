/* SetAnimMtx__17ApeAnimCompositorP6ApeObjRC4AMtx -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a matrix into the animated matrix of the given object, when the compositor knows the object.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct AMtx { u128 row[4]; } AMtx;

static __inline__ void CopyMtx(AMtx *dst, const AMtx *src)
{
    u128 row0 = src->row[0];
    u128 row1 = src->row[1];
    u128 row2 = src->row[2];
    u128 row3 = src->row[3];

    dst->row[0] = row0;
    dst->row[1] = row1;
    dst->row[2] = row2;
    dst->row[3] = row3;
}

typedef struct MapEntry {
    unsigned int key;               /* 0x00 */
    void *value;                    /* 0x04 */
} MapEntry;

typedef struct ApeTBinMap {
    char pad_00[0x10];
    MapEntry *items;                /* 0x10 */
    char pad_14[8];
    int lastIndex;                  /* 0x1C */
} ApeTBinMap;

typedef struct ApeAnimCompositor {
    char pad_00[0x30];
    ApeTBinMap matrices;            /* 0x30 */
} ApeAnimCompositor;

struct ApeObj;
extern int FindIndex__t10ApeTBinMap2ZP6ApeObjZP10ApeAnimMtxRCP6ApeObjRi(ApeTBinMap *self, struct ApeObj *const *key, int *hint);

static __inline__ int Contains(ApeTBinMap *map, struct ApeObj *const *key)
{
    int index = FindIndex__t10ApeTBinMap2ZP6ApeObjZP10ApeAnimMtxRCP6ApeObjRi(map, key, &map->lastIndex);

    if (index < 0) {
        return 0;
    }
    map->lastIndex = index;
    return 1;
}

static __inline__ void *GetValue(ApeTBinMap *map, int index)
{
    MapEntry *items = map->items;

    map->lastIndex = index;
    return items[index].value;
}

static __inline__ void *Find(ApeTBinMap *map, struct ApeObj *const *key)
{
    int index = FindIndex__t10ApeTBinMap2ZP6ApeObjZP10ApeAnimMtxRCP6ApeObjRi(map, key, &map->lastIndex);

    if (index == -1) {
        return 0;
    }
    return GetValue(map, index);
}

void SetAnimMtx__17ApeAnimCompositorP6ApeObjRC4AMtx(ApeAnimCompositor *self, struct ApeObj *object, const AMtx *mtx)
{
    if ((unsigned char)Contains(&self->matrices, &object)) {
        CopyMtx(Find(&self->matrices, &object), mtx);
    }
}
