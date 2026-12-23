/* Find__t10ApeTBinMap2ZUiZP11AglMaterialRCUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the value stored under a key, or the map's default value when the
 * key is absent.
 *
 * Adapted from rac-sac-decomp src/levels/shared/FindIndex__t10ApeTBinMap2ZUiZP11AglMaterialRCUi.c.
 */

struct AglMaterial;

struct MapEntry {
    unsigned int key;               /* 0x00 */
    struct AglMaterial *value;      /* 0x04 */
};

struct ApeBinMap {
    unsigned short count;           /* 0x00 */
    unsigned short capacity;        /* 0x02 */
    unsigned char pad_04[0x0C];     /* 0x04 */
    struct MapEntry *items;         /* 0x10 */
    int flags;                      /* 0x14 */
    struct AglMaterial *defaultValue;/* 0x18 */
};

extern int FindIndex__t10ApeTBinMap2ZUiZP11AglMaterialRCUi(struct ApeBinMap *self, const unsigned int *key);

struct AglMaterial *Find__t10ApeTBinMap2ZUiZP11AglMaterialRCUi(struct ApeBinMap *self, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP11AglMaterialRCUi(self, key);

    return index >= 0 ? self->items[index].value : self->defaultValue;
}
