/* SelectShader__11AglMaterialR22AglSubMeshRenderParams -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the material's owned shader object, through its method table, to
 * select a shader for the given sub-mesh render parameters, and returns
 * the result.
 * Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_174150.c
 * (same item-plus-virtual-call shape).
 */

typedef struct VT {
    char pad_00[0x20];          /* 0x00 */
    short off;                  /* 0x20 */
    short pad_22;               /* 0x22 */
    int (*fn)(char *, void *, void *);  /* 0x24 */
} VT;

typedef struct Item {
    char pad_00[0x1C];          /* 0x00 */
    VT *vt;                     /* 0x1C */
} Item;

struct AglMaterial {
    char pad_00[0x10];          /* 0x00 */
    Item *item;                 /* 0x10 */
};

struct AglSubMeshRenderParams;

int SelectShader__11AglMaterialR22AglSubMeshRenderParams(struct AglMaterial *self,
                                                         struct AglSubMeshRenderParams *params)
{
    Item *item;
    VT *vt;

    item = self->item;
    vt = item->vt;
    return vt->fn((char *)item + vt->off, self, params);
}
