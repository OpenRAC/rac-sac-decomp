/* SetTexture__15AglMaterialBaseP10AglTexturei -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Assigns a texture to the material's reference-counted texture slot i.
 */

typedef struct AglTexture AglTexture;

typedef struct ApeTRefPtr_AglTexture {
    AglTexture *ptr;
} ApeTRefPtr_AglTexture;

typedef struct AglMaterialBase {
    char pad_00[0x14];
    ApeTRefPtr_AglTexture textures[1]; /* 0x14 */
} AglMaterialBase;

extern void *__as__t10ApeTRefPtr1Z10AglTextureP10AglTexture(ApeTRefPtr_AglTexture *self, AglTexture *texture);

void SetTexture__15AglMaterialBaseP10AglTexturei(AglMaterialBase *self, AglTexture *texture, int i)
{
    __as__t10ApeTRefPtr1Z10AglTextureP10AglTexture(&self->textures[i], texture);
}
