/* SetMaterial__25AglPostProcScreenWarpBaseP11AglMaterial -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the screen warp its own copy of the material.
 */

struct AglMaterial;

typedef struct AglPostProcScreenWarpBase {
    char pad_00[0x14];
    struct AglMaterial *material;           /* 0x14 */
} AglPostProcScreenWarpBase;

extern struct AglMaterial *Clone__15AglMaterialBase(struct AglMaterial *self);

void SetMaterial__25AglPostProcScreenWarpBaseP11AglMaterial(AglPostProcScreenWarpBase *self, struct AglMaterial *material)
{
    self->material = Clone__15AglMaterialBase(material);
}
