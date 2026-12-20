/* AddTexture__15AglMaterialBaseP10AglTexture -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a texture to the material's texture list.
 */

typedef struct AglTexture AglTexture;

typedef struct AglMaterialBase {
    char pad_00[0x28];
    unsigned char numTexture;   /* 0x28 */
} AglMaterialBase;

extern void SetTexture__15AglMaterialBaseP10AglTexturei(AglMaterialBase *self, AglTexture *texture,
                                                       int index);

void AddTexture__15AglMaterialBaseP10AglTexture(AglMaterialBase *self, AglTexture *texture)
{
    self->numTexture++;
    SetTexture__15AglMaterialBaseP10AglTexturei(self, texture, self->numTexture - 1);
}
